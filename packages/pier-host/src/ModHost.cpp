/** ModHost.cpp: loading a pier mod through the pier_main_v3 handshake, and
 * unloading it. */
#include "pier/host/mod_host.h"

#include <chrono>
#include <cstddef>
#include <cstring>
#include <filesystem>
#include <memory>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "ll/api/event/EventBus.h"
#include "ll/api/mod/ModManagerRegistry.h"
#include "ll/api/utils/ErrorUtils.h"
#include "ll/api/utils/StringUtils.h"

#include "pier/host/api_table.h"
#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/host/watchdog.h"
#include "pier/support/config.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"

namespace pier {
using ll::mod::Manifest;

namespace {
ModHost *gInstance = nullptr;

/** The vtable length every mod since ABI v1 fills: the header scalars, the
 *  instance and the three lifecycle callbacks. A later append to PierModVTable
 *  raises sizeof and leaves this alone, so an older mod keeps loading. */
constexpr std::size_t kVTableMin =
    offsetof(PierModVTable, on_unload) + sizeof(void *);

/** What pier_main_v3 writes into. Any vtable a future SDK fills fits inside it,
 * and a write past sizeof(PierModVTable) lands here instead of in HostedMod. */
constexpr std::size_t kVTableScratch = 512;
static_assert(sizeof(PierModVTable) <= kVTableScratch);

/** A lifecycle callback under the watchdog and the callback counter. An
 * exception out of a mod is undefined behavior on its side already; catching it
 * here turns it into a refusal the loader can report instead of a terminate. */
bool runLifecycle(HostedMod &mod, bool (*fn)(void *), char const *site) {
  if (fn == nullptr)
    return true;
  CallbackScope scope{&mod, site};
  try {
    return fn(mod.vtable.instance);
  } catch (...) {
    hostLogger().error("[host] {}",
                       pier::trf("host.mod_host.threw", mod.getName(), site));
    ll::error_utils::printCurrentException(hostLogger());
    return false;
  }
}
} // namespace

ModHost::ModHost() : ModManager(ModHostName) { gInstance = this; }

ModHost::~ModHost() { gInstance = nullptr; }

ModHost *ModHost::instance() { return gInstance; }

ll::Expected<> ModHost::load(Manifest manifest) {
  // Before the dylib is mapped, so a mod named in mods.disabled runs no code at
  // all: not a static constructor, not DllMain. Refusing later would still load
  // whatever ran on the way in, which is the half of a mod an operator
  // disabling it is usually trying to stop.
  if (modDisabled(manifest.name)) {
    return ll::makeStringError(trv("mod.disabled", {manifest.name}));
  }
  auto mod = std::make_shared<HostedMod>(std::move(manifest));

  std::error_code ec;
  auto modDir =
      ll::mod::getModsRoot() / ll::string_utils::sv2u8sv(mod->getName());
  if (auto c = std::filesystem::canonical(modDir, ec); ec.value() == 0) {
    modDir = c;
  } else {
    modDir = modDir.lexically_normal();
  }
  auto entry = modDir / ll::string_utils::sv2u8sv(mod->getManifest().entry);

  // Tracked before the dylib is mapped: DllMain and static constructors run
  // inside LoadLibrary, and a mod that hangs there is reported by name like any
  // other.
  watchdog::track(mod.get(), mod->getName());
  auto const loadError = [&] {
    watchdog::Scope watch{mod.get(), "LoadLibrary"};
    return mod->lib.load(entry);
  }();
  if (loadError) {
    watchdog::untrack(mod.get());
    return ll::makeExceptionError(std::make_exception_ptr(*loadError));
  }

  // The only entry symbol. A miss is refused outright, with no fallback to a
  // legacy alias (contract §2.4, a fallback means neither name can ever
  // change).
  auto main = mod->lib.getAddress<PierMainFn>(PIER_MAIN_SYMBOL);
  if (!main) {
    // pier_main_v3 has not been called, so the mod ran no code and there is
    // nothing registered to tear down.
    {
      watchdog::Scope watch{mod.get(), "FreeLibrary"};
      (void)mod->lib.free();
    }
    watchdog::untrack(mod.get());
    return ll::makeStringError(
        "'" + mod->getName() +
        "' does not export " PIER_MAIN_SYMBOL
        "; the entry symbol is exported by the SDK registration macro");
  }

  // A mod writes its vtable with the sizeof it compiled. A mod built after the
  // vtable grows writes past a host-sized struct, so pier_main_v3 fills an
  // oversized zeroed scratch area and only the prefix this host knows is copied
  // out of it.
  alignas(PierModVTable) unsigned char scratch[kVTableScratch]{};
  auto *out = reinterpret_cast<PierModVTable *>(scratch);

  /*  Single exit for every rejection path
   * Once pier_main_v3 has been called the mod may already have subscribed to
   * events, registered bus, service and packet hooks, and scheduled tasks.
   * Every rejection path from here on must tear all of that down before
   * FreeLibrary, otherwise EventBus and the registries keep callbacks pointing
   * into an unmapped code section and the next event is a use-after-free.
   * The SDK side in pier-rs does check version and flags before on_load, but
   * the ABI faces any language and the host cannot rely on that. Returning
   * failure from on_load after partial registration is a normal case that
   * contract §5.3 discusses. */
  auto abandon = [&](std::string why) -> ll::Expected<> {
    auto &bus = ll::event::EventBus::getInstance();
    for (auto &slot : mod->listeners) {
      if (slot.listener && !bus.removeListener(slot.listener)) {
        mod->getLogger().error(
            "[host] load rollback for '{}' could not remove listener {}; "
            "it may remain on the EventBus with a callback into an image "
            "about to be unmapped",
            mod->getName(), slot.id);
      }
    }
    mod->listeners.clear();
    spi::runTeardown(mod.get());
    {
      watchdog::Scope watch{mod.get(), "FreeLibrary"};
      (void)mod->lib.free();
    }
    watchdog::untrack(mod.get());
    return ll::makeStringError(std::move(why));
  };

  bool entered = false;
  bool threw = false;
  {
    CallbackScope scope{mod.get(), PIER_MAIN_SYMBOL};
    try {
      entered = main(bridgeApi(), static_cast<PierModHandle>(mod.get()), out);
    } catch (...) {
      ll::error_utils::printCurrentException(hostLogger());
      threw = true;
    }
  }
  if (threw) {
    return abandon("'" + mod->getName() +
                   "': an exception left " PIER_MAIN_SYMBOL);
  }
  if (!entered) {
    // A mod that refused the host's table may have said which table it was
    // built against before it refused; then the operator is told to rebuild
    // rather than left to guess.
    PierModVTable stated{};
    std::memcpy(&stated, scratch, sizeof(PierModVTable));
    if (stated.struct_size >= kVTableMin &&
        (stated.abi_version != PIER_ABI_VERSION ||
         !slotsBeyond(stated.layout))) {
      return abandon("'" + mod->getName() +
                     "' refused this host: it was built against ABI v" +
                     std::to_string(stated.abi_version) + " layout 0x" +
                     ll::string_utils::intToHexStr(stated.layout) +
                     ", this host is v" + std::to_string(PIER_ABI_VERSION) +
                     " layout 0x" +
                     ll::string_utils::intToHexStr(PIER_ABI_TABLE_LAYOUT) +
                     "; update Pier if the mod needs a newer one, or rebuild "
                     "the mod against this Pier's SDK");
    }
    return abandon("'" + mod->getName() +
                   "': " PIER_MAIN_SYMBOL " returned false");
  }
  std::memcpy(&mod->vtable, scratch, sizeof(PierModVTable));

  /*  Handshake: size first, then version, then target
   * The vtable carries its own struct_size (contract §2.3) and the host reads
   * only fields within the length the mod declares. The order matters, because
   * when the length is too small even abi_version is untrustworthy, so the
   * length check comes first. */
  auto const &vt = mod->vtable;
  if (vt.struct_size < kVTableMin) {
    return abandon("'" + mod->getName() + "' filled in a vtable of " +
                   std::to_string(vt.struct_size) +
                   " bytes, the host requires at least " +
                   std::to_string(kVTableMin) +
                   "; its SDK does not set struct_size, or predates ABI v1");
  }
  if (vt.struct_size > kVTableScratch) {
    return abandon(
        "'" + mod->getName() + "' declares a vtable of " +
        std::to_string(vt.struct_size) + " bytes, larger than the " +
        std::to_string(kVTableScratch) +
        " this host lends to pier_main_v3; its SDK sets struct_size wrongly");
  }

  // A mod of another version was built against a table where slots this host
  // has were removed, moved or changed, or the other way round (contract
  // section 2.2), whichever of the two is newer.
  if (vt.abi_version != PIER_ABI_VERSION) {
    return abandon("'" + mod->getName() + "' was built against Pier ABI v" +
                   std::to_string(vt.abi_version) + ", this host is v" +
                   std::to_string(PIER_ABI_VERSION) +
                   "; build the mod against the pier SDK of this host");
  }

  // Target matching uses bit 0 of flags (contract §2.3). The layout is the same
  // on every target, so a mismatch cannot misalign slots. This check guards
  // against a semantic absurdity instead. A mod that only ever calls empty
  // client_* slots would run in a server host and fail safely at every step,
  // which is worse than saying so at load time.
  uint32_t const hostFlags = bridgeApi()->host_flags;
  if ((vt.mod_flags ^ hostFlags) & PIER_FLAG_CLIENT) {
    bool const modIsClient = (vt.mod_flags & PIER_FLAG_CLIENT) != 0;
    return abandon("'" + mod->getName() + "' was built for the " +
                   (modIsClient ? "client" : "server") +
                   " target, this host is a " +
                   (modIsClient ? "server" : "client") +
                   " build; rebuild the mod for the matching target");
  }
  // Within a version the table only grows, so a mod built against an earlier
  // one finds each slot it knows where it was. A fingerprint this host never
  // had is a longer table, or one that grew by other slots, and the mod would
  // call the wrong slot.
  auto const beyond = slotsBeyond(vt.layout);
  if (!beyond) {
    return abandon("'" + mod->getName() +
                   "' was built against another table of ABI v" +
                   std::to_string(PIER_ABI_VERSION) + " (layout 0x" +
                   ll::string_utils::intToHexStr(vt.layout) + ", this host 0x" +
                   ll::string_utils::intToHexStr(PIER_ABI_TABLE_LAYOUT) +
                   "); update Pier if the mod needs a newer one, or rebuild "
                   "the mod against this Pier's SDK");
  }
  // Unknown bits must be zero, which is the entire meaning of "reserved". Being
  // lax now would make those bits unusable later, because older mods would
  // carry arbitrary values in them.
  if ((vt.mod_flags & ~PIER_FLAG_CLIENT) != 0) {
    return abandon(
        "'" + mod->getName() +
        "' has non-zero reserved bits in its vtable (mod_flags=0x" +
        ll::string_utils::intToHexStr(vt.mod_flags) +
        "); its SDK is faulty, or it was built against a future ABI");
  }
  if (*beyond != 0) {
    // Accepted, with the difference recorded so that a report from the field
    // can be checked at a glance.
    hostLogger().debug("[host] {}", pier::trf("host.mod_host.1", mod->getName(),
                                              PIER_ABI_VERSION, *beyond));
  }

  // Wire the Mod lifecycle callbacks onto the mod's vtable. The default
  // enable() and disable() of ModManager call them (see
  // ll/api/mod/ModManager.cpp).
  mod->onEnable([](ll::mod::Mod &self) {
    auto &hosted = static_cast<HostedMod &>(self);
    hosted.commandsMuted = false;
    return runLifecycle(hosted, hosted.vtable.on_enable, "on_enable");
  });
  mod->onDisable([](ll::mod::Mod &self) {
    auto &hosted = static_cast<HostedMod &>(self);
    bool const ok =
        runLifecycle(hosted, hosted.vtable.on_disable, "on_disable");
    if (ok)
      hosted.commandsMuted = true;
    return ok;
  });

  addMod(mod->getName(), mod);
  return {};
}

ll::Expected<> ModHost::unload(std::string_view name) {
  auto const mod = std::static_pointer_cast<HostedMod>(getMod(name));
  if (!mod) {
    return ll::makeStringError("no pier mod named '" + std::string(name) +
                               "' is loaded");
  }

  if (mod->pendingRelease)
    return releaseLibrary(name, *mod);

  // Vetoes are asked before on_unload and not after. A veto means the mod
  // cannot be unloaded at all right now, so the mod should not first run its
  // own teardown only to be told the unload is refused. The typical veto comes
  // from lane, when a stack frame is sitting inside a lane entry this mod
  // provides, most often the current call chain itself, where the provider's
  // entry triggered a command dispatch and that command unloads the provider.
  // FreeLibrary would then unmap a code section that is still executing.
  if (auto veto = spi::askUnloadVetoes(mod.get())) {
    return ll::makeStringError("'" + std::string(name) +
                               "' cannot be unloaded now, vetoed by " +
                               std::string(veto->who) + ": " + veto->reason);
  }

  // The general veto: a callback of this mod is executing, on this call chain
  // or on another thread, and FreeLibrary would unmap its code. The gate closes
  // first so no new callback enters while the counter is read, then a short
  // grace period lets the ones inside finish; without the gate one could start
  // between the read and FreeLibrary. The lane busy flag covers lanes only,
  // this covers every site.
  mod->unloading.store(true, std::memory_order_seq_cst);
  int depth = mod->inCallback.load(std::memory_order_seq_cst);
  for (int waited = 0; depth > 0 && waited < 200; waited += 5) {
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
    depth = mod->inCallback.load(std::memory_order_seq_cst);
  }
  if (depth > 0) {
    mod->unloading.store(false, std::memory_order_seq_cst);
    return ll::makeStringError(
        "'" + std::string(name) + "' cannot be unloaded now, " +
        std::to_string(depth) +
        " of its callbacks are executing, either unloading itself from inside "
        "a callback or another thread dispatching one; retry once they return");
  }

  if (!runLifecycle(*mod, mod->vtable.on_unload, "on_unload")) {
    mod->unloading.store(false, std::memory_order_seq_cst);
    return ll::makeStringError("'" + std::string(name) +
                               "' refused to unload, on_unload returned false");
  }
  mod->tornDown = true;
  mod->commandsMuted = true;

  // `listeners.clear()` drops only the host's own shared_ptr. The EventStorage
  // of EventBus holds a strong reference in an OrderedSet<ListenerPtr>, so
  // clearing this vector removes no listener at all. They stay on the bus along
  // with callbacks into a dylib that is about to be unmapped, which is why
  // removeListener is called explicitly.
  for (auto const &l : mod->listeners) {
    if (!ll::event::EventBus::getInstance().removeListener(l.listener)) {
      mod->getLogger().error(
          "[host] unloading '{}' could not remove listener {}; it may remain "
          "on the event bus with a callback into a dylib about to be unloaded",
          name, l.id);
    }
  }
  mod->listeners.clear();

  // Each capability package clears everything it holds for this mod, in
  // ascending stage order (contract §1 rule 2; the invariant behind the order
  // is documented in spi.h).
  spi::runTeardown(mod.get());

  return releaseLibrary(name, *mod);
}

ll::Expected<> ModHost::enable(std::string_view name) {
  if (auto const mod = std::static_pointer_cast<HostedMod>(getMod(name))) {
    if (mod->tornDown || mod->pendingRelease) {
      return ll::makeStringError("'" + std::string(name) +
                                 "' was already torn down and cannot be "
                                 "enabled again; unload it, then load it");
    }
  }
  auto done = ll::mod::ModManager::enable(name);
  // From here on a mod that is not enabled is disabled, and its services stop
  // answering. Set after onEnable returns, so they answer during it as during
  // on_load.
  if (auto const mod = std::static_pointer_cast<HostedMod>(getMod(name)))
    mod->pastLoad.store(true, std::memory_order_release);
  return done;
}

/** The last step of an unload: frees the dylib and takes the entry away. A
 * dylib that will not free leaves the entry marked pendingRelease, so the next
 * unload retries this step alone. */
ll::Expected<> ModHost::releaseLibrary(std::string_view name, HostedMod &mod) {
  auto const freeError = [&] {
    watchdog::Scope watch{&mod, "FreeLibrary"};
    return mod.lib.free();
  }();
  if (freeError) {
    mod.pendingRelease = true;
    return ll::makeExceptionError(std::make_exception_ptr(*freeError));
  }
  watchdog::untrack(&mod);
  mod.pendingRelease = false;
  eraseMod(name);
  return {};
}

/*  Runtime mod control  */

ll::Expected<> ModHost::controlLoad(Manifest manifest) {
  std::string const name = manifest.name;
  if (auto e = load(std::move(manifest)); !e) {
    return e;
  }
  // The LeviLamina flow is load then enable, and ModManager::load only brings
  // the dylib up and runs pier_main_v3. Without this step the mod stays loaded
  // but disabled, with its commands muted and on_enable never delivered.
  if (auto e = enable(name); !e) {
    // Roll back instead of leaving a half-live mod behind. One that is
    // loaded but never enabled still holds its dylib and its listeners.
    if (auto back = unload(name); !back) {
      return ll::makeStringError(
          e.error().message() +
          "; unloading it again failed too, so it stays loaded "
          "and disabled: " +
          back.error().message());
    }
    return e;
  }
  return {};
}

std::string ModHost::unloadVeto(std::string_view name) const {
  auto const mod = std::static_pointer_cast<HostedMod>(getMod(name));
  if (!mod || mod->pendingRelease)
    return {};
  if (auto veto = spi::askUnloadVetoes(mod.get()))
    return std::string(veto->who) + ": " + veto->reason;
  return {};
}

ll::Expected<> ModHost::controlUnload(std::string_view name) {
  auto const mod = std::static_pointer_cast<HostedMod>(getMod(name));
  if (!mod) {
    return ll::makeStringError("'" + std::string(name) + "' is not loaded");
  }
  // What would refuse the unload is asked before anything changes: a veto found
  // after disable() would leave a mod that was running disabled.
  if (!mod->pendingRelease) {
    if (auto veto = spi::askUnloadVetoes(mod.get())) {
      return ll::makeStringError("'" + std::string(name) +
                                 "' cannot be unloaded now, vetoed by " +
                                 std::string(veto->who) + ": " + veto->reason);
    }
  }
  // disable() runs first so that on_disable is actually delivered. A direct
  // unload() would fire on_unload only and the mod would never see its own
  // disable phase.
  bool const wasEnabled = mod->isEnabled();
  if (wasEnabled) {
    if (auto e = disable(name); !e) {
      return e;
    }
  }
  auto done = unload(name);
  if (!done && wasEnabled && !mod->tornDown) {
    // Refused before the mod's own teardown ran: it is put back the way it was.
    if (auto back = enable(name); !back) {
      return ll::makeStringError(
          done.error().message() +
          "; enabling it again failed too: " + back.error().message());
    }
  }
  return done;
}

void const *ModHost::moduleBase(std::string_view name) const {
  auto const mod = std::static_pointer_cast<HostedMod>(getMod(name));
  if (!mod)
    return nullptr;
  return mod->lib.handle(); // HandleT is void*, only a qualifier conversion
}

std::vector<std::string> ModHost::loadedNames() const {
  std::vector<std::string> out;
  for (auto &mod : mods()) {
    out.push_back(mod.getName());
  }
  return out;
}

std::vector<std::shared_ptr<HostedMod>> ModHost::hostedMods() const {
  std::vector<std::shared_ptr<HostedMod>> out;
  for (auto const &name : loadedNames()) {
    if (auto m = std::static_pointer_cast<HostedMod>(getMod(name)))
      out.push_back(std::move(m));
  }
  return out;
}
} // namespace pier
