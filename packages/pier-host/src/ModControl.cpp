/** Runtime load, unload and reload of Pier mods and the /pier command.
 * LeviLamina's manager operations are private, so ModHost wraps its protected
 * interface. These mods live outside the dependency graph; checks read their
 * manifests. Reload unloads the mod, freeing its dll, and loads it again; the
 * code that runs afterwards is the dll on disk unless Windows kept the old
 * image mapped. Only reload_safe mods may reload; dependent mods require
 * --cascade to unload.
 */
#include "pier/host/mod_control.h"

#include <algorithm>
#include <deque>
#include <filesystem>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "ll/api/Config.h" // Pulls in nlohmann/json.hpp
#include "ll/api/io/FileUtils.h"
#include "ll/api/mod/Mod.h"
#include "ll/api/mod/ModManagerRegistry.h"
#include "ll/api/reflection/Deserialization.h"
#include "ll/api/utils/StringUtils.h"

#ifndef PIER_BUILD_CLIENT
#include "ll/api/command/CommandHandle.h"
#include "ll/api/command/CommandRegistrar.h"
#include "ll/api/command/runtime/ParamKind.h"
#include "ll/api/command/runtime/RuntimeCommand.h"
#include "ll/api/command/runtime/RuntimeOverload.h"
#include "ll/api/event/EventBus.h"
#include "mc/server/commands/CommandOutput.h"
#include "mc/server/commands/CommandPermissionLevel.h"
#endif

#include "sdk/abi.h"

#include "pier/host/api_table.h"
#include "pier/host/hosted_mod.h"
#include "pier/host/mod_host.h"
#include "pier/host/spi.h"
#include "pier/support/log.h"
#include "pier/support/str.h"

namespace pier::mod_control {

#ifndef PIER_BUILD_CLIENT
namespace {
/**
 * Base address of each mod at the time it was last unloaded.
 *
 * The development workflow is unload, rebuild, load, which spans two commands
 * and is invisible to the checks on the reload path. Keeping the address here
 * lets `/pier load` answer the one question that matters after a rebuild,
 * whether the new dll was really mapped in or Windows handed back the old
 * image.
 */
std::unordered_map<std::string, void const *> gLastUnloadBase;
/** The dll file's stamp at the last unload of each name, to say whether the
 * file changed. */
std::unordered_map<std::string, std::string> gLastUnloadStamp;

/**
 * FreeLibrary on Windows is reference counted and does not force an unmap. An
 * unfinished TLS destructor, a live COM object or a CRT pointer into the image
 * each keep the dll mapped, and the next LoadLibrary hands back the same base
 * address. The freshly built dll on disk is then never read and the server
 * keeps running the old code silently.
 *
 * Comparing the base address across one unload and load is the only cheap way
 * to catch this, and it is the exact failure mode of the rebuild-then-load
 * workflow.
 */
void checkImageSwapped(CommandOutput &output, std::string const &name,
                       void const *before) {
  auto *mgr = ModHost::instance();
  if (!mgr || before == nullptr)
    return;
  void const *after = mgr->moduleBase(name);
  auto const stamp = gLastUnloadStamp.find(name);
  bool const fileChanged = stamp != gLastUnloadStamp.end() &&
                           !stamp->second.empty() &&
                           stamp->second != dllStamp(name);
  // A base address that repeats is a hint and not a proof: a fresh image can be
  // mapped at the same address. It matters only when the file on disk changed,
  // which is the rebuild case.
  if (after != nullptr && after == before && fileChanged) {
    output.error(
        "'" + name +
        "' was rebuilt on disk, and its dll came back at the same base "
        "address, so Windows may have handed back the old image: FreeLibrary "
        "is reference counted. If the new behavior does not show, the old code "
        "is still running; common causes are mod-spawned threads that were not "
        "joined, TLS destructors that did not finish, and handles left open. "
        "Restarting the server is the reliable way to make new code take "
        "effect.");
  } else if (stamp != gLastUnloadStamp.end() && !fileChanged) {
    output.success(
        "note: the dll on disk is the same file as at the unload, so "
        "the same code was loaded again");
  }
  gLastUnloadStamp.erase(name);
}

struct ParsedArgs {
  std::string sub;
  std::string name;
  bool cascade = false;
  bool unknownFlag = false;
  std::string unknownFlagText;
  /** The first word past the mod name. Dropping it would unload modA of
   *  `unload modA modB` and report success for a command that did half its job.
   */
  std::string extra;
};

ParsedArgs parseArgs(std::string const &raw) {
  ParsedArgs a;
  std::vector<std::string> tokens;
  std::string cur;
  for (char ch : raw) {
    if (ch == ' ' || ch == '\t') {
      if (!cur.empty())
        tokens.push_back(std::exchange(cur, {}));
    } else {
      cur += ch;
    }
  }
  if (!cur.empty())
    tokens.push_back(std::move(cur));

  for (auto const &t : tokens) {
    if (t.rfind("--", 0) == 0) {
      if (t == "--cascade") {
        a.cascade = true;
      } else {
        a.unknownFlag = true;
        a.unknownFlagText = t;
      }
    } else if (a.sub.empty()) {
      a.sub = t;
    } else if (a.name.empty()) {
      a.name = t;
    } else if (a.extra.empty()) {
      a.extra = t;
    }
  }
  return a;
}

void cmdList(CommandOutput &output) {
  // A real rescan of the disk and not a cache dump. A mod directory added or
  // rebuilt after startup becomes visible through this command.
  auto found = rescan();
  auto *mgr = ModHost::instance();

  output.success("pier mods (mods/ rescanned)");
  if (found.empty()) {
    output.success("no \"type\": \"" + std::string(ModHostName) +
                   "\" mod found");
    return;
  }
  size_t loaded = 0;
  for (auto const &c : found) {
    bool const isLoaded = mgr && mgr->hasMod(c.name);
    if (isLoaded)
      loaded++;

    std::string line = c.name;
    if (!c.version.empty())
      line += " v" + c.version;
    line += isLoaded ? "  [loaded" : "  [not loaded";
    if (isLoaded) {
      auto mod = mgr->getMod(c.name);
      line += (mod && mod->isEnabled()) ? "/enabled" : "/disabled";
    }
    line += "]";
    line += c.reloadSafe ? "  [reload_safe]" : "  [not reload_safe]";
    // Only when it is not the default. Printing [level 0] on every line
    // would be noise on the mods that never asked for an ordering, and the
    // list is read to find the one that did.
    if (c.loadLevel != 0)
      line += "  [level " + std::to_string(c.loadLevel) + "]";
    if (!c.problem.empty())
      line += "  problem: " + c.problem;
    output.success(line);
  }
  output.success("scanned " + std::to_string(found.size()) + " mod(s), " +
                 std::to_string(loaded) + " loaded");
}

void cmdLoad(CommandOutput &output, std::string const &name) {
  auto *mgr = ModHost::instance();
  if (!mgr) {
    output.error("pier host is not ready yet");
    return;
  }
  if (mgr->hasMod(name)) {
    output.error("'" + name +
                 "' is already loaded; to replace its code run /pier unload " +
                 name);
    return;
  }
  if (isLoadedAnywhere(name)) {
    output.error("'" + name +
                 "' is already loaded by another mod manager and is not taken "
                 "over here");
    return;
  }

  auto cand = readCandidate(name);
  if (!cand) {
    output.error(cand.error().message());
    return;
  }
  // Refuse what cannot load instead of loading and waiting for the failure: the
  // same test a reload and an adoption apply, so one mod is judged the same on
  // every path.
  auto manifest = readManifest(name);
  if (!manifest) {
    output.error(manifest.error().message());
    return;
  }
  if (auto e = loadable(*manifest); !e) {
    output.error(e.error().message());
    return;
  }
  if (auto e = mgr->controlLoad(std::move(*manifest)); !e) {
    output.error("loading '" + name + "' failed: " + e.error().message());
    return;
  }
  output.success("loaded and enabled '" + name + "'");
  // If this name was unloaded during this session, the base address tells
  // whether the rebuilt dll really replaced the old one or Windows handed
  // the old image back.
  if (auto it = gLastUnloadBase.find(name); it != gLastUnloadBase.end()) {
    checkImageSwapped(output, name, it->second);
    gLastUnloadBase.erase(it);
  }
  if (!cand->reloadSafe) {
    output.success(
        "note: '" + name +
        "' does not declare \"reload_safe\": true in its "
        "manifest, so /pier reload is not available for it and unload plus "
        "load is the only path");
  }
}

/** Shared unload path. Returns false when nothing was done. */
bool doUnload(CommandOutput &output, std::string const &name, bool cascade,
              std::vector<std::string> *unloadedOut) {
  auto *mgr = ModHost::instance();
  if (!mgr || !mgr->hasMod(name)) {
    output.error("'" + name + "' is not loaded as a pier mod");
    return false;
  }

  auto dependents = dependentsOf(name);
  if (!dependents.empty()) {
    std::string list;
    for (auto const &d : dependents) {
      if (!list.empty())
        list += ", ";
      list += d;
      if (!isHostedMod(d))
        list += "(C++)";
    }
    if (!cascade) {
      // Refusing is the default. Unloading it from under a dependent
      // leaves that dependent holding function pointers into a freed
      // dylib, which only shows up on the next call into it.
      output.error("refusing to unload '" + name +
                   "', mods still depend on it: " + list +
                   ". Add --cascade to unload them together.");
      return false;
    }
    // A cascade can only take down mods this host manages. A native C++
    // mod belongs to another manager and there is no path to unload it
    // from here.
    std::vector<std::string> foreign;
    for (auto const &d : dependents) {
      if (!isHostedMod(d))
        foreign.push_back(d);
    }
    if (!foreign.empty()) {
      std::string flist;
      for (auto const &f : foreign) {
        if (!flist.empty())
          flist += ", ";
        flist += f;
      }
      output.error(
          "--cascade cannot proceed either, some dependents are not managed "
          "by this host (" +
          flist +
          ") and cannot be unloaded from here; handle them manually or "
          "restart.");
      return false;
    }
  }

  // Dependents first, then the target. The order from dependentsOf() already
  // places a mod ahead of everything it depends on.
  std::vector<std::string> order = dependents;
  order.push_back(name);

  // Every veto that can be known beforehand is asked for the whole group first,
  // so a cascade that would stop halfway does not start.
  for (auto const &m : order) {
    if (auto veto = mgr->unloadVeto(m); !veto.empty()) {
      output.error("nothing was unloaded: '" + m +
                   "' cannot be unloaded now, vetoed by " + veto);
      return false;
    }
  }

  std::vector<std::string> done;
  for (auto const &m : order) {
    if (!mgr->hasMod(m))
      continue;
    gLastUnloadBase[m] = mgr->moduleBase(m);
    gLastUnloadStamp[m] = dllStamp(m);
    if (auto e = mgr->controlUnload(m); !e) {
      output.error("unloading '" + m + "' failed: " + e.error().message());
      // The state each mod of the group ended in, so the operator does not have
      // to guess.
      std::string left;
      for (auto const &other : order) {
        if (std::ranges::find(done, other) != done.end())
          continue;
        auto const held =
            std::static_pointer_cast<HostedMod>(mgr->getMod(other));
        if (!held)
          continue;
        if (!left.empty())
          left += ", ";
        left += other + (held->pendingRelease ? " (torn down, dylib not freed)"
                         : held->isEnabled()  ? " (enabled)"
                                              : " (disabled)");
      }
      std::string gone;
      for (auto const &d : done)
        gone += (gone.empty() ? "" : ", ") + d;
      output.error(
          "unloaded: " + (gone.empty() ? std::string("none") : gone) +
          "; still loaded: " + (left.empty() ? std::string("none") : left));
      return false;
    }
    done.push_back(m);
    output.success("unloaded '" + m + "'");
    if (unloadedOut)
      unloadedOut->push_back(m);
  }
  return true;
}

void cmdUnload(CommandOutput &output, std::string const &name, bool cascade) {
  if (doUnload(output, name, cascade, nullptr)) {
    output.success("note: to switch to a rebuilt dll, replace the file now, "
                   "run /pier list "
                   "to refresh, then /pier load " +
                   name);
  }
}

void cmdReload(CommandOutput &output, std::string const &name, bool cascade) {
  auto *mgr = ModHost::instance();
  if (!mgr || !mgr->hasMod(name)) {
    output.error("'" + name + "' is not loaded as a pier mod");
    return;
  }

  auto cand = readCandidate(name);
  if (!cand) {
    output.error(cand.error().message());
    return;
  }
  // The gate. reload is offered only to mods that declare they survive it.
  // Everything else takes the cold path.
  if (!cand->reloadSafe) {
    output.error("'" + name +
                 "' does not declare \"reload_safe\": true in manifest.json, "
                 "so reload is refused.");
    output.error(
        "reload reruns " PIER_MAIN_SYMBOL
        ", so the mod must join every thread, "
        "close every handle and cancel every timer through schedule_cancel in "
        "on_unload, and its global state must be re-enterable. Add the field "
        "only once that holds. Until then use /pier unload " +
        name + " followed by /pier load " + name + ".");
    return;
  }

  // A cascade reloads the dependents too, and what they go through is the
  // same reload the gate above guards, so each one is checked as well and an
  // unmarked mod cannot slip in through the back door.
  if (cascade) {
    for (auto const &dep : dependentsOf(name)) {
      if (!isHostedMod(dep))
        continue; // Reported later by doUnload
      auto dc = readCandidate(dep);
      if (!dc || !dc->reloadSafe) {
        output.error("'" + dep +
                     "' in the cascade does not declare \"reload_safe\": "
                     "true and cannot be reloaded with it. Use /pier unload " +
                     name + " --cascade instead, then load each one.");
        return;
      }
    }
  }

  // The manifests the group comes back with are read and judged before anything
  // is taken down: a manifest edited since the load could otherwise unload a
  // mod that cannot return.
  std::vector<std::string> group{name};
  if (cascade) {
    for (auto const &dep : dependentsOf(name)) {
      if (isHostedMod(dep))
        group.push_back(dep);
    }
  }
  std::vector<ll::mod::Manifest> coming;
  for (auto const &m : group) {
    auto manifest = readManifest(m);
    if (!manifest) {
      output.error("nothing was unloaded: " + manifest.error().message());
      return;
    }
    coming.push_back(std::move(*manifest));
  }
  for (auto const &m : coming) {
    if (auto e = loadable(m, coming); !e) {
      output.error("nothing was unloaded: " + e.error().message());
      return;
    }
  }

  std::vector<std::string> unloaded;
  if (!doUnload(output, name, cascade, &unloaded))
    return;

  // Bring them back in the reverse of the order they went down.
  std::reverse(unloaded.begin(), unloaded.end());
  bool allOk = true;
  for (auto const &m : unloaded) {
    auto manifest = readManifest(m);
    if (!manifest) {
      output.error("reloading '" + m +
                   "' failed: " + manifest.error().message());
      allOk = false;
      break;
    }
    if (auto e = mgr->controlLoad(std::move(*manifest)); !e) {
      output.error("reloading '" + m + "' failed: " + e.error().message());
      output.error("'" + m + "' is now unloaded; fix it, then run /pier load " +
                   m + " to bring it up.");
      allOk = false;
      break;
    }
    // A reload is a state reset, so an unchanged base address on this path
    // is the expected result and not a symptom. Running checkImageSwapped
    // here would warn every time. That check belongs to the unload,
    // rebuild, load path, where an unchanged base address does mean the new
    // dll was never read. The stored address is dropped so that a later
    // /pier load of the same mod does not compare against it.
    gLastUnloadBase.erase(m);
    gLastUnloadStamp.erase(m);
    output.success("reloaded '" + m + "' (its dll was freed and loaded again)");
  }
  if (allOk) {
    output.success("'" + name +
                   "' reloaded: its dll was freed and loaded again, state "
                   "reset and config reread");
  }
}

/** /pier events lists every subscribable event id in one place, both the ones
 *  in the LeviLamina dynamic registry and the ones synthesized by each event
 *  provider such as hooks and command events. Anyone tracking down what an
 *  event is called needs the complete list. */
void cmdEvents(CommandOutput &output) {
  size_t n = 0;
  for (auto &&[modName, id] : ll::event::EventBus::getInstance().events()) {
    output.success(std::string{id.name} + "  (from " + std::string{modName} +
                   ")");
    n++;
  }
  struct Ctx {
    CommandOutput *out;
    size_t *n;
  } ctx{&output, &n};
  spi::forEachEventProvider(
      [](spi::EventProvider const &p, void *raw) {
        auto *c = static_cast<Ctx *>(raw);
        struct SinkCtx {
          CommandOutput *out;
          size_t *n;
          std::string_view provider;
        } sc{c->out, c->n, p.name};
        p.list(&sc, [](void *rawSink, PierStr s) {
          auto *k = static_cast<SinkCtx *>(rawSink);
          k->out->success(toString(s) + "  (synthetic, provider " +
                          std::string(k->provider) + ")");
          (*k->n)++;
        });
        return false; // Visit every provider
      },
      &ctx);
  output.success("total " + std::to_string(n) + " event(s)");
}

void cmdAbi(CommandOutput &output) {
  auto const *api = bridgeApi();
  output.success("Pier ABI v" + std::to_string(PIER_ABI_VERSION) +
                 ", api table " + std::to_string(api->struct_size) +
                 " bytes, target " +
                 ((api->host_flags & PIER_FLAG_CLIENT) ? "client" : "server"));
}
} // namespace

void registerCommand() {
  using namespace ll::command;
  auto &handle = CommandRegistrar::getServerInstance().getOrCreateCommand(
      "pier", "pier mod control: list / load / unload / reload / events / abi",
      CommandPermissionLevel::Host);
  handle.runtimeOverload()
      .optional("args", ParamKind::RawText)
      .execute([](CommandOrigin const &, CommandOutput &output,
                  RuntimeCommand const &rt) {
        std::string raw;
        if (auto const &p = rt["args"]; p.hold(ParamKind::RawText)) {
          raw = p.get<ParamKind::RawText>().mText;
        }
        auto args = parseArgs(raw);

        if (!args.extra.empty()) {
          output.error("unexpected argument " + args.extra +
                       "; one mod name per command");
          return;
        }
        if (args.unknownFlag) {
          output.error("unrecognized argument " + args.unknownFlagText +
                       " (only --cascade is supported)");
          return;
        }

        auto needName = [&output, &args](char const *verb) {
          if (args.name.empty()) {
            output.error(std::string{"usage: /pier "} + verb + " <mod_name>");
            return false;
          }
          return true;
        };

        if (args.sub == "list" || args.sub.empty()) {
          cmdList(output);
          if (args.sub.empty()) {
            output.success(
                "usage: /pier list | load <n> | unload <n> [--cascade] | "
                "reload <n> [--cascade] | events | abi");
          }
        } else if (args.sub == "load") {
          if (needName("load"))
            cmdLoad(output, args.name);
        } else if (args.sub == "unload") {
          if (needName("unload"))
            cmdUnload(output, args.name, args.cascade);
        } else if (args.sub == "reload") {
          if (needName("reload"))
            cmdReload(output, args.name, args.cascade);
        } else if (args.sub == "events") {
          cmdEvents(output);
        } else if (args.sub == "abi") {
          cmdAbi(output);
        } else {
          output.error(
              "unknown subcommand '" + args.sub +
              "'. usage: /pier list | load <n> | unload <n> [--cascade] | "
              "reload <n> [--cascade] | events | abi");
        }
      });
  hostLogger().debug("[host] /pier command registered");
}
#else
void registerCommand() {}
#endif // !PIER_BUILD_CLIENT
} // namespace pier::mod_control
