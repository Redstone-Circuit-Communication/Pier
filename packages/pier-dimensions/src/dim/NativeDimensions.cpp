#include "pier/dimensions/base/native_dimensions.h"

#include <algorithm> // std::max in highestKnownDimensionId
#include <cstdlib>
#include <functional>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#include "ll/api/service/Bedrock.h"

#include "mc/deps/game_refs/OwnerPtr.h"
#include "mc/platform/UUID.h"
#include "mc/world/level/DimensionManager.h"
#include "mc/world/level/IDimensionFactory.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/dimension/DimensionDefinitionGroup.h"
#include "mc/world/level/dimension/DimensionIdType.h"
#include "mc/world/level/dimension/DimensionRegistry.h"
#include "mc/world/level/dimension/DimensionType.h"
#include "mc/world/level/dimension/VanillaDimensions.h"

#include "native_shared.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"

namespace pier::dimensions {
namespace detail {

DimensionManager *managerOrNull() {
  auto level = ll::service::getLevel();
  if (!level)
    return nullptr;
  return &level->getDimensionManager();
}

/** A Dimension carries two numbers. `mId` is a DimensionType, a signed int, and
 *  is what commands, saves and this host speak. `mRegistryId` is a
 *  DimensionIdType, an unsigned short, and is the key of
 *  DimensionRegistry::mDimensions, which is what registerDimension takes. The
 *  only thing mapping between them is DimensionManager::mDimensionNameIdStore,
 *  the table `serverRegisterCustomDimension` wrote until 26.20 and that nothing
 *  exported writes now, so a dimension built for a name that table has never
 *  held comes out with the two disagreeing.
 *
 *  The field is declared `DimensionIdType const`, and ll::TypedStorage runs the
 *  type through std::remove_cv, so the storage member is not const and the
 * value is writable through it. */
int registryIdOf(Dimension &d) {
  return static_cast<int>(d.mRegistryId.get().mValue);
}

} // namespace detail

namespace {
using detail::managerOrNull;
using detail::registryIdOf;
using pier::hostLogger;

/** The dimensions the level is holding right now, by both of their numbers.
 *
 *  Through ILevel::forEachDimension, a pure virtual, so it goes through the
 *  vtable and reads no private field. It sees instances and not definitions:
 * the nether and the end are built on first use, so a boot with nobody in them
 * lists the overworld alone and that is healthy. The overworld is the one that
 * must always be there, and `found` reports on it alone. */
std::string dimensionCensus(bool *overworldPresent, Dimension const *lookFor,
                            bool *found) {
  if (overworldPresent)
    *overworldPresent = false;
  if (found)
    *found = false;
  auto level = ll::service::getLevel();
  if (!level)
    return "(Level is not open)";

  std::string out;
  bool overworld = false;
  try {
    level->forEachDimension([&](Dimension &d) -> bool {
      int const type = static_cast<int>(d.mId.get());
      int const reg = static_cast<int>(d.mRegistryId.get().mValue);
      if (type == 0)
        overworld = true;
      if (found && lookFor == &d)
        *found = true;
      if (!out.empty())
        out += ", ";
      out += d.mName.get() + " type=" + std::to_string(type) +
             " registry=" + std::to_string(reg);
      return true;
    });
  } catch (...) {
    return "(walking the level's dimensions threw)";
  }
  if (overworldPresent)
    *overworldPresent = overworld;
  return out.empty() ? std::string{"(none)"} : out;
}

struct DimensionOwners {
  std::mutex mutex;
  std::map<int, ::OwnerPtr<::Dimension>> active;
  // Initialized dimensions can still have engine borrowers after retirement or
  // refusal.
  std::vector<::OwnerPtr<::Dimension>> retired;
};

DimensionOwners &owners() {
  static DimensionOwners state;
  return state;
}

void quarantine(::OwnerPtr<::Dimension> dimension) {
  auto &state = owners();
  std::lock_guard lock{state.mutex};
  state.retired.push_back(std::move(dimension));
}
} // namespace

namespace native {

/** Three answers about the instance registered under an id, and the difference
 *  between the last two decides whether anything may be built.
 *
 *  Present:   the engine holds a Dimension under this id and it must be used.
 *  Absent:    the engine answered and holds nothing, so building is safe.
 *  Unknown:   the engine could not be asked, so building is not safe either. */
enum class Registered { Present, Absent, Unknown };

void rememberInstance(int id, ::OwnerPtr<::Dimension> owner) {
  auto &state = owners();
  std::lock_guard lock{state.mutex};
  state.active.insert_or_assign(id, std::move(owner));
}

/** The dimension this host registered under an id, null when there is none.
 *
 *  A strong reference. A weak one here answers empty the moment
 *  the registry lets go, and every path that reads it treats empty as
 * permission to build: a live server built one dimension twice within a
 * millisecond that way, and the second registration destroyed the object the
 * first one had already handed to the engine. The dimension a host registered
 * stays until it is retired, and answering Present for one that is really gone
 * is the safer of the two mistakes, because the other one ends the process. */
Dimension *rememberedPointer(int id) {
  auto &state = owners();
  std::lock_guard lock{state.mutex};
  auto it = state.active.find(id);
  return it == state.active.end() ? nullptr : it->second.get();
}

::WeakRef<::Dimension> rememberedInstance(int id) {
  auto &state = owners();
  std::lock_guard lock{state.mutex};
  auto it = state.active.find(id);
  if (it == state.active.end())
    return {};
  return ::WeakRef<::Dimension>{it->second};
}

/** The instance under an id, without creating one: the engine's own lookup
 * first, then what this host registered itself, for the reason above.
 *
 *  Present must be used, Absent may be built, Unknown may not be built either.
 *  registerDimension assigns into the registry, so building for an id that
 * already has an instance destroys the Dimension the level and the chunk
 * threads hold. */
Registered registeredInstance(DimensionManager *mgr, int id, Dimension **out) {
  if (out)
    *out = nullptr;
  // The host's own memory first for the ids it registered. It is the authority
  // for them, and asking the engine ahead of it is what let a second instance
  // be built for an id while the first was live and in use.
  if (id >= firstCustomDimensionId) {
    if (auto *held = rememberedPointer(id)) {
      if (out)
        *out = held;
      return Registered::Present;
    }
  }
  if (!mgr)
    return Registered::Unknown;
  try {
    auto ref = mgr->getDimension(::DimensionType{id});
    auto locked = ref.lock();
    if (auto *ptr = locked.get()) {
      if (out)
        *out = ptr;
      return Registered::Present;
    }
  } catch (std::exception const &e) {
    hostLogger().error("[dim] {}",
                       pier::trf("dim.native_dimensions.17", id, e.what()));
    return Registered::Unknown;
  } catch (...) {
    hostLogger().error("[dim] {}", pier::trf("dim.native_dimensions.18", id));
    return Registered::Unknown;
  }

  return Registered::Absent;
}

/** Build the dimension through the factory and put it in the registry under an
 *  id already in hand, without asking the engine to resolve the name.
 *  Returns nullptr and says which step failed. The three steps fail for
 *  different reasons and only the first one involves Pier's own closure.
 *  An id that already carries an instance is never built again: see
 *  registeredInstance. */
Dimension *buildAndRegister(std::string const &rawName, int id) {
  auto const name = engineNameOf(rawName);
  auto *mgr = managerOrNull();
  auto level = ll::service::getLevel();
  if (!mgr || !level)
    return nullptr;

  Dimension *live = nullptr;
  switch (registeredInstance(mgr, id, &live)) {
  case Registered::Present:
    // Reached when a caller asked to build a dimension that is already
    // running. Handing back the live one is correct and building a second
    // is not survivable, so the request is refused rather than served.
    hostLogger().warn("[dim] {}",
                      pier::trf("dim.native_dimensions.19", name, id));
    return live;
  case Registered::Unknown:
    return nullptr; // registeredInstance said why
  case Registered::Absent:
    break;
  }

  try {
    // ILevel::getDimensionFactory returns the OwnerPtrFactory, the
    // name-to-closure map CustomDimensionManager writes into. The object
    // carrying create and initializeDimension is IDimensionFactory, held by
    // the manager in mDimensionFactory; both are pure virtuals, so they go
    // through the vtable and no symbol has to resolve. Three unwraps, each a
    // different wrapper: TypedStorage::get to Bedrock::NotNullNonOwnerPtr,
    // gsl::not_null::get to NonOwnerPointer, NonOwnerPointer::get to
    // IDimensionFactory*.
    auto *facPtr = mgr->mDimensionFactory.get().get().get();
    if (!facPtr) {
      hostLogger().error("[dim] {}",
                         pier::trf("dim.native_dimensions.20", name));
      return nullptr;
    }
    ::IDimensionFactory &factory = *facPtr;
    ::OwnerPtr<::Dimension> owner = factory.create(name);
    if (!owner) {
      // This one really is Pier's closure: create() looks it up in
      // mFactoryMap by name and calls it. Empty here means the closure
      // returned empty, and the closure logs its own reason.
      hostLogger().error("[dim] {}",
                         pier::trf("dim.native_dimensions.21", name));
      return nullptr;
    }

    auto ptr = owner.get();
    if (!ptr) {
      hostLogger().error("[dim] {}",
                         pier::trf("dim.native_dimensions.22", name));
      return nullptr;
    }
    // The object must carry the id it is about to be registered under. One
    // registered under a key other than its own id is found by the key and
    // reports the id, and the two disagree from then on: a live server ended
    // up with two instances for one name that way and died in the level tick.
    if (auto const built = static_cast<int>(ptr->getDimensionId());
        built != id) {
      hostLogger().error(
          "[dim] {}", pier::trf("dim.native_dimensions.23", name, built, id));
      return nullptr;
    }
    int const builtRegistryId = registryIdOf(*ptr);
    // The key and the object's own registry id have to be one number, and
    // until this line they are not. registerDimension assigns into the
    // registry, so a dimension carrying registry id 0, which is what the
    // constructor produces for a name the engine's table has never held, is
    // stored over the overworld's slot and destroys what was there.
    // claimRegistryKey sets it; the read below is the refusal that has to
    // exist if it did not take, because that store is not survivable.
    claimRegistryKey(*ptr);
    if (int const after = registryIdOf(*ptr); after != id) {
      hostLogger().error(
          "[dim] {}", pier::trf("dim.native_dimensions.24", name, id, after));
      return nullptr;
    }

    factory.initializeDimension(*ptr);

    // Same shape one wrapper shallower:
    //   TypedStorage   .get() ->
    //   gsl::not_null<std::unique_ptr<DimensionRegistry>>& gsl::not_null .get()
    //   -> std::unique_ptr<DimensionRegistry> const& unique_ptr     *      ->
    //   DimensionRegistry&
    auto &registry = *mgr->mDimensionRegistry.get().get();
    // A copy and not a move. On the failure path the reference this call
    // consumed would be the last one, and the object is initialized by now,
    // which means the engine holds references to it that it does not own.
    auto keep = owner;
    // Called with the id as the unsigned short the engine passes by value; see
    // DimensionRegistryRegisterHook for why the SDK's DimensionIdType cannot be
    // used in this call.
    using RegisterById = ::WeakRef<::Dimension> (::DimensionRegistry::*)(
        ushort, ::OwnerPtr<::Dimension>);
    auto const registerById =
        reinterpret_cast<RegisterById>(&::DimensionRegistry::registerDimension);
    auto ref =
        (registry.*registerById)(static_cast<ushort>(id), std::move(owner));
    // Whether the registration took is a different question from what the
    // call returned, and the level answers it. Nothing is ever put into the
    // registry by hand when it declines: registerDimension does more than
    // store a pointer, and a Dimension placed beside it is one the engine
    // never finished wiring.
    bool overworldPresent = false;
    bool stored = false;
    auto const census = dimensionCensus(&overworldPresent, ptr, &stored);
    auto locked = ref.lock();

    if (!overworldPresent) {
      hostLogger().error(
          "[dim] {}", pier::trf("dim.native_dimensions.25", name, id, census));
    }

    if (locked.get() || stored) {
      if (!locked.get()) {
        hostLogger().warn("[dim] {}",
                          pier::trf("dim.native_dimensions.26", name, id));
      }
      // Remembered before anything else can ask: the next question about this
      // id arrives on the chunk threads within the millisecond.
      rememberInstance(id, keep);
      hostLogger().debug(
          "[dim] {}", pier::trf("dim.registered", name, id, builtRegistryId));
      hostLogger().debug("[dim] the level now holds: {}", census);
      return ptr;
    }

    Dimension *live = nullptr;
    if (registeredInstance(mgr, id, &live) == Registered::Present && live) {
      hostLogger().warn("[dim] {}",
                        pier::trf("dim.native_dimensions.27", name, id));
      return live;
    }

    // Held rather than dropped: see quarantine. The dimension is unusable
    // either way, but a refused registration must not also end the process.
    quarantine(std::move(keep));
    hostLogger().error("[dim] {}",
                       pier::trf("dim.native_dimensions.28", name, id, census));
    return nullptr;
  } catch (std::exception const &e) {
    hostLogger().error("[dim] {}",
                       pier::trf("dim.native_dimensions.29", name, e.what()));
    return nullptr;
  } catch (...) {
    hostLogger().error("[dim] {}", pier::trf("dim.native_dimensions.30", name));
    return nullptr;
  }
}

Dimension *ensureBuilt(std::string const &rawName, int id) {
  auto *mgr = managerOrNull();
  if (!mgr)
    return nullptr;

  Dimension *live = nullptr;
  switch (registeredInstance(mgr, id, &live)) {
  case Registered::Present:
    return live;
  case Registered::Unknown:
    return nullptr; // registeredInstance said why
  case Registered::Absent:
    break;
  }
  return buildAndRegister(rawName, id);
}

bool hasInstance(int dimId) {
  auto *mgr = managerOrNull();
  if (!mgr)
    return false;
  return registeredInstance(mgr, dimId, nullptr) == Registered::Present;
}

::WeakRef<::Dimension> instanceRef(int dimId) {
  if (auto ref = rememberedInstance(dimId); ref.lock())
    return ref;
  auto *mgr = managerOrNull();
  if (!mgr)
    return {};
  try {
    auto ref = mgr->getDimension(::DimensionType{dimId});
    if (ref.lock())
      return ref;
  } catch (...) {
    // Not fatal here: the host's own memory was asked first and the throw
    // itself is reported by registeredInstance, which every build path goes
    // through before this one.
    hostLogger().debug("[dim] instanceRef({}): the engine lookup threw", dimId);
  }
  return {};
}

::WeakRef<::Dimension> rememberedInstanceRef(int dimId) {
  return rememberedInstance(dimId);
}

void forgetInstance(int dimId) {
  auto &state = owners();
  std::lock_guard lock{state.mutex};
  auto it = state.active.find(dimId);
  if (it != state.active.end()) {
    state.retired.push_back(std::move(it->second));
    state.active.erase(it);
  }
}

void forgetAllInstances() {
  DimensionOwners released;
  auto &state = owners();
  {
    std::lock_guard lock{state.mutex};
    released.active.swap(state.active);
    released.retired.swap(state.retired);
  }
  // Dimension destruction may call back into the registry. Release outside the
  // lock.
}

Dimension *getOrCreateByName(std::string const &rawName) {
  auto const name = engineNameOf(rawName);
  auto *mgr = managerOrNull();
  if (!mgr) {
    hostLogger().error("[dim] {}", pier::trf("dim.native_dimensions.31", name));
    return nullptr;
  }

  // The definition group is the only readable table, so it is also the only
  // place an id can come from before the dimension exists. Missing is not fatal
  // here: on the first half of a fresh registration the definition is going in
  // and building the instance is exactly what this call is for.
  auto const id = engineDimensionId(rawName);
  if (!id) {
    hostLogger().debug("[dim] getOrCreateByName('{}'): not in the definition "
                       "group yet, trying anyway",
                       name);
  } else if (!isActive(*id)) {
    hostLogger().debug("[dim] getOrCreateByName('{}'): id {} is currently "
                       "active=false, creating anyway",
                       name, *id);
  }

  // The plain lookup first, before any of the create paths. On this engine both
  // getOrCreateDimension overloads come back empty for a custom dimension, so
  // every call used to reach buildAndRegister and register a second instance
  // over the first: at startup that discarded the dimension the probe had just
  // built, and on the first teleport it destroyed the one the player was being
  // sent into, which faulted on a chunk worker thread seconds later.
  if (id) {
    Dimension *live = nullptr;
    switch (registeredInstance(mgr, *id, &live)) {
    case Registered::Present:
      return live;
    case Registered::Unknown:
      return nullptr; // registeredInstance said why
    case Registered::Absent:
      break;
    }
  }

  // Two overloads that fail for different reasons. By name, the engine resolves
  // the name through NameIdStore first, the one table nothing here can write
  // now that serverRegisterCustomDimension is gone, so it can come back empty
  // with the definition and the factory both in place. By id, the resolution is
  // skipped and the call goes straight to the factory. The id is tried first as
  // the shorter path: Pier keeps its own name-to-id ledger, so the engine's
  // name table is needed for nothing else here.
  auto attempt = [&](char const *how, auto &&key) -> Dimension * {
    try {
      auto ref = mgr->getOrCreateDimension(key);
      auto ptr = ref.lock();
      if (!ptr) {
        hostLogger().debug(
            "[dim] getOrCreateByName('{}'): {} returned an empty reference",
            name, how);
        return nullptr;
      }
      return &*ptr;
    } catch (std::exception const &e) {
      hostLogger().debug("[dim] getOrCreateByName('{}'): {} threw: {}", name,
                         how, e.what());
      return nullptr;
    } catch (...) {
      hostLogger().debug(
          "[dim] getOrCreateByName('{}'): {} threw an unknown exception", name,
          how);
      return nullptr;
    }
  };

  if (id) {
    if (auto *d = attempt("getOrCreateDimension(id)", ::DimensionType{*id}))
      return d;
  }
  if (auto *d = attempt("getOrCreateDimension(name)", std::string_view{name}))
    return d;

  // Both overloads reach NameIdStore before anything else, so the last path
  // builds the dimension the way the engine would and registers it directly.
  // DimensionFactory::create assembles DerivedDimensionArguments and calls the
  // closure in mFactoryMap by name, with no id lookup; initializeDimension is
  // the step the engine takes between create and registration; and
  // DimensionRegistry::registerDimension takes the id explicitly. Pier's own
  // name-to-id ledger is what makes that id available, which is what makes
  // NameIdStore unnecessary here rather than worked around.
  if (!id)
    return nullptr;
  if (auto *d = buildAndRegister(rawName, *id))
    return d;

  // Both are out, so say which wall was hit. The two causes need different
  // answers and folding them into one line is what made this undiagnosable
  // the first time round.
  if (id) {
    hostLogger().error("[dim] {}",
                       pier::trf("dim.native_dimensions.32", name, *id));
  } else {
    hostLogger().error("[dim] {}", pier::trf("dim.native_dimensions.33", name));
  }
  return nullptr;
}
} // namespace native
} // namespace pier::dimensions
