/** ModDiscovery.cpp: finding Pier mods on disk, reading their manifests, and
 * the dependency order between them, for the /pier command in ModControl.cpp.
 *
 * Runtime load, unload and reload of Pier mods and the /pier command.
 * LeviLamina's manager operations are private, so ModHost wraps its protected
 * interface. These mods live outside the dependency graph; checks read their
 * manifests. Reload reruns pier_main_v3 and config but does not swap DLLs. A
 * rebuilt DLL must be unloaded before loading again. Only reload_safe mods may
 * reload; dependent mods require --cascade to unload.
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
namespace fs = std::filesystem;

namespace {
fs::path manifestPathOf(std::string_view name) {
  return ll::mod::getModsRoot() / ll::string_utils::sv2u8sv(name) /
         u8"manifest.json";
}

/** Parses one manifest.json into a Candidate. Failures go to `problem`. */
Candidate parseCandidate(fs::path const &file, std::string const &dirName) {
  Candidate c;
  c.name = dirName;

  auto text = ll::file_utils::readFile(file);
  if (!text) {
    c.problem = "manifest.json could not be read";
    return c;
  }
  nlohmann::json j;
  try {
    // (text, cb, allow_exceptions, ignore_comments), the same call shape
    // the LeviLamina config loader itself uses.
    j = nlohmann::json::parse(*text, nullptr, true, true);
  } catch (std::exception const &e) {
    c.problem = std::string{"manifest.json is not valid JSON: "} + e.what();
    return c;
  }
  if (!j.is_object()) {
    c.problem = "manifest.json top level is not an object";
    return c;
  }
  if (!j.contains("type") || !j["type"].is_string() ||
      j["type"].get<std::string>() != ModHostName) {
    c.problem = "not-pier"; // Sentinel, filtered silently and not reported
    return c;
  }
  if (j.contains("name") && j["name"].is_string()) {
    c.name = j["name"].get<std::string>();
  }
  if (j.contains("entry") && j["entry"].is_string()) {
    c.entry = j["entry"].get<std::string>();
  } else {
    c.problem = "manifest.json has no entry";
    return c;
  }
  if (j.contains("version") && j["version"].is_string()) {
    c.version = j["version"].get<std::string>();
  }
  // reload_safe is a plain bool at the top level. The LeviLamina
  // deserializer walks the members of the Manifest struct and looks each one
  // up in the JSON, never the keys of the JSON, so this extra field is
  // invisible to it and does not affect normal startup loading.
  if (j.contains("reload_safe")) {
    if (j["reload_safe"].is_boolean()) {
      c.reloadSafe = j["reload_safe"].get<bool>();
    } else {
      c.problem = "reload_safe must be true or false";
    }
  }
  // load_level is a plain integer at the top level, invisible to the
  // LeviLamina deserializer for the same reason reload_safe is. A value that
  // is not an integer is reported rather than rounded or ignored: a manifest
  // saying "load_level": "early" means the author expected an ordering and
  // silently giving them 0 is the shape contract §5.1 refuses.
  if (j.contains("load_level")) {
    if (j["load_level"].is_number_integer()) {
      c.loadLevel = j["load_level"].get<int>();
    } else {
      c.problem = "load_level must be an integer";
    }
  }
  if (j.contains("dependencies") && j["dependencies"].is_array()) {
    for (auto const &d : j["dependencies"]) {
      if (d.is_object() && d.contains("name") && d["name"].is_string()) {
        c.dependencies.push_back(d["name"].get<std::string>());
      } else if (d.is_string()) {
        c.dependencies.push_back(d.get<std::string>());
      }
    }
  }
  // getModsRoot()/<dir>/entry resolves by directory name, so a mod whose
  // manifest "name" disagrees with its directory cannot be loaded by path at
  // all. Catching it here keeps it from surfacing later as an opaque
  // file-not-found.
  if (c.name != dirName) {
    c.problem = "manifest name (\"" + c.name +
                "\") does not match directory (\"" + dirName + "\")";
  }
  return c;
}

/** Name of each loaded mod mapped to the dependencies it declares. */
std::unordered_map<std::string, std::vector<std::string>>
loadedDependencyMap() {
  std::unordered_map<std::string, std::vector<std::string>> out;

  auto absorb = [&out](ll::mod::Mod &mod) {
    auto const &mf = mod.getManifest();
    auto &deps = out[mod.getName()];
    if (mf.dependencies) {
      for (auto const &d : *mf.dependencies) {
        deps.push_back(d.name);
      }
    }
  };

  // The registry covers everything LeviLamina loaded at startup, native C++
  // mods included, which matters because a C++ mod can depend on a pier mod
  // just as easily as another pier mod can.
  for (auto &mod : ll::mod::ModManagerRegistry::getInstance().mods()) {
    absorb(mod);
  }
  // Union with this host's own table. A mod brought up by /pier load may be
  // outside the registry's view and must not be lost here.
  if (auto *mgr = ModHost::instance()) {
    for (auto &mod : mgr->mods()) {
      absorb(mod);
    }
  }
  return out;
}
} // namespace

std::vector<Candidate> rescan() {
  std::vector<Candidate> found;
  std::error_code ec;
  auto root = ll::mod::getModsRoot();
  if (!fs::is_directory(root, ec))
    return found;
  for (auto const &entry : fs::directory_iterator(root, ec)) {
    if (ec)
      break;
    if (!entry.is_directory(ec))
      continue;
    auto file = entry.path() / u8"manifest.json";
    if (!fs::is_regular_file(file, ec))
      continue;

    auto dirName =
        ll::string_utils::u8str2str(entry.path().filename().u8string());
    auto c = parseCandidate(file, dirName);
    if (c.problem == "not-pier")
      continue; // Belongs to another manager
    found.push_back(std::move(c));
  }
  // Level first, name second. The name comparison is what the order was before
  // load_level existed, so mods that declare nothing keep the order they had
  // and one manifest gaining a level does not reshuffle its neighbours.
  std::sort(found.begin(), found.end(),
            [](Candidate const &a, Candidate const &b) {
              if (a.loadLevel != b.loadLevel)
                return a.loadLevel < b.loadLevel;
              return a.name < b.name;
            });
  return found;
}

ll::Expected<Candidate> readCandidate(std::string_view name) {
  // Deliberately bypasses any cache. `/pier load` must see the manifest as it
  // is on disk right now, not as it was at the last `/pier list`.
  auto file = manifestPathOf(name);
  std::error_code ec;
  if (!fs::is_regular_file(file, ec)) {
    return ll::makeStringError(ll::string_utils::u8str2str(file.u8string()) +
                               " not found");
  }
  auto c = parseCandidate(file, std::string(name));
  if (c.problem == "not-pier") {
    return ll::makeStringError("'" + std::string(name) +
                               "' is not a \"type\": \"" +
                               std::string(ModHostName) + "\" mod");
  }
  if (!c.problem.empty()) {
    return ll::makeStringError("'" + std::string(name) + "': " + c.problem);
  }
  return c;
}

ll::Expected<ll::mod::Manifest> readManifest(std::string_view name) {
  auto file = manifestPathOf(name);
  auto text = ll::file_utils::readFile(file);
  if (!text) {
    return ll::makeStringError(ll::string_utils::u8str2str(file.u8string()) +
                               " could not be read");
  }
  nlohmann::json j;
  try {
    j = nlohmann::json::parse(*text, nullptr, true, true);
  } catch (std::exception const &e) {
    return ll::makeStringError(
        std::string{"manifest.json could not be parsed: "} + e.what());
  }
  ll::mod::Manifest manifest;
  // Reuses the LeviLamina reflection deserializer, so a hot-loaded mod gets a
  // manifest identical in meaning to one loaded at startup.
  if (auto e = ll::reflection::deserialize<ll::mod::Manifest>(manifest, j);
      !e) {
    return ll::forwardError(e.error());
  }
  return manifest;
}

bool isHostedMod(std::string_view name) {
  auto *mgr = ModHost::instance();
  return mgr && mgr->hasMod(name);
}

bool isLoadedAnywhere(std::string_view name) {
  if (isHostedMod(name))
    return true;
  return ll::mod::ModManagerRegistry::getInstance().hasMod(name);
}

std::vector<std::string> dependentsOf(std::string_view name) {
  auto deps = loadedDependencyMap();
  std::string const target{name};

  // Reverse edges, from a dependency to the mods that depend on it
  std::unordered_map<std::string, std::vector<std::string>> dependedBy;
  for (auto const &[mod, list] : deps) {
    for (auto const &d : list) {
      dependedBy[d].push_back(mod);
    }
  }

  // Transitive closure of everything that needs target, directly or not
  std::unordered_set<std::string> affected;
  std::deque<std::string> queue{target};
  while (!queue.empty()) {
    auto cur = queue.front();
    queue.pop_front();
    auto it = dependedBy.find(cur);
    if (it == dependedBy.end())
      continue;
    for (auto const &dep : it->second) {
      if (dep == target)
        continue;
      if (affected.insert(dep).second)
        queue.push_back(dep);
    }
  }

  // Order so that a mod always precedes what it depends on, which is the order
  // an unload must follow. Kahn's algorithm on the induced subgraph. Naive BFS
  // depth gets diamond dependencies wrong.
  std::unordered_map<std::string, int> indeg;
  for (auto const &m : affected)
    indeg[m] = 0;
  for (auto const &m : affected) {
    for (auto const &d : deps[m]) {
      if (affected.count(d))
        indeg[d]++;
    }
  }
  std::vector<std::string> ready;
  for (auto const &[m, n] : indeg) {
    if (n == 0)
      ready.push_back(m);
  }
  std::sort(ready.begin(), ready.end()); // Deterministic output

  std::vector<std::string> ordered;
  while (!ready.empty()) {
    auto cur = ready.back();
    ready.pop_back();
    ordered.push_back(cur);
    for (auto const &d : deps[cur]) {
      if (!affected.count(d))
        continue;
      if (--indeg[d] == 0)
        ready.push_back(d);
    }
  }
  // A dependency cycle leaves nodes that were never emitted. They are appended
  // at the end instead of dropped silently, because the caller still needs to
  // know they exist.
  for (auto const &m : affected) {
    if (std::find(ordered.begin(), ordered.end(), m) == ordered.end()) {
      ordered.push_back(m);
    }
  }
  return ordered;
}
bool versionFits(ll::mod::Dependency const &dep,
                 std::optional<ll::data::Version> const &have) {
  return !dep.version || (have && dep.version->matches(*have));
}

bool platformFits(ll::mod::Manifest const &m) {
  if (!m.platform || *m.platform == "universal")
    return true;
#ifdef PIER_BUILD_CLIENT
  return *m.platform == "client";
#else
  return *m.platform == "server";
#endif
}

ll::Expected<> loadable(ll::mod::Manifest const &m,
                        std::vector<ll::mod::Manifest> const &coming) {
  std::string problems;
  auto const add = [&problems](std::string const &p) {
    problems += (problems.empty() ? "" : "; ") + p;
  };
  if (!platformFits(m))
    add("it is for platform '" + m.platform.value_or("") + "'");
  // `dependencies` is an optional set; a manifest without the key depends on
  // nothing.
  using Deps = decltype(ll::mod::Manifest::dependencies)::value_type;
  static Deps const noDeps{};
  Deps const &deps = m.dependencies ? *m.dependencies : noDeps;
  for (auto const &d : deps) {
    std::optional<ll::data::Version> have;
    bool present = false;
    for (auto const &c : coming) {
      if (c.name == d.name) {
        present = true;
        have = c.version;
      }
    }
    if (!present) {
      auto live = ll::mod::ModManagerRegistry::getInstance().getMod(d.name);
      if (!live)
        if (auto *host = ModHost::instance())
          live = host->getMod(d.name);
      if (live) {
        present = true;
        have = live->getManifest().version;
      }
    }
    if (!present)
      add("dependency '" + d.name + "' is not loaded");
    else if (!versionFits(d, have))
      add("dependency '" + d.name + "' is at " +
          (have ? have->to_string() : std::string("no version")) +
          ", outside the range it asks for");
  }
  if (problems.empty())
    return {};
  return ll::makeStringError("'" + m.name + "' cannot be loaded: " + problems);
}

std::string dllStamp(std::string_view name) {
  // The loaded mod's own directory and entry, as the loader keeps them; not a
  // path built from the name.
  auto *mgr = ModHost::instance();
  auto const mod = mgr ? mgr->getMod(name) : nullptr;
  if (!mod)
    return {};
  std::error_code ec;
  auto const file =
      mod->getModDir() / ll::string_utils::sv2u8sv(mod->getManifest().entry);
  auto const size = fs::file_size(file, ec);
  if (ec)
    return {};
  auto const time = fs::last_write_time(file, ec);
  if (ec)
    return {};
  return std::to_string(size) + "@" +
         std::to_string(time.time_since_epoch().count());
}

} // namespace pier::mod_control
