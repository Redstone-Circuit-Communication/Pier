/** CustomDimensionManager.cpp owns custom dimension registration.
 * Registration uses the engine NameIdStore, installs the factory first, and
 * reads ids back from native registration so saved dimensions keep their ids.
 * Invalid config data or failed registration must not leave a saved id behind;
 * the engine's Undefined() sentinel remains reserved.
 */
#include "pier/dimensions/dim/custom_dimension_manager.h"

#include <algorithm>
#include <atomic>
#include <functional>
#include <limits>
#include <mutex>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>

#include "ll/api/command/CommandRegistrar.h"
#include "ll/api/event/EventBus.h"
#include "ll/api/event/server/ServerStoppingEvent.h"
#include "ll/api/memory/Hook.h"
#include "ll/api/memory/Memory.h"
#include "ll/api/service/Bedrock.h"
#include "pier/support/player_save_read.h"

#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/game_refs/WeakRef.h"
#include "mc/server/DedicatedServer.h"
#include "mc/server/PropertiesSettings.h"
#include "mc/util/BidirectionalUnorderedMap.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/level/ChangeDimensionRequest.h"
#include "mc/world/level/DimensionManager.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/biome/registry/BiomeRegistry.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/dimension/DimensionIdType.h"
#include "mc/world/level/dimension/DimensionRegistry.h"
#include "mc/world/level/dimension/DimensionType.h"
#include "mc/world/level/dimension/VanillaDimensions.h"
#include "mc/world/level/storage/LevelStorage.h"

#include "pier/dimensions/base/native_dimensions.h"
#include "pier/dimensions/dim/chunk_trace.h"
#include "pier/dimensions/dim/custom_dimension_config.h"
#include "pier/dimensions/dim/dimension_height.h"
#include "pier/dimensions/dim/dimension_rules.h"
#include "pier/dimensions/gen/supplied_generator.h"
#include "pier/dimensions/spawn/native_spawning.h"
#include "pier/dimensions/spec/dimension_spec.h"

#include "dimension_hooks.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "sdk/abi.h"

namespace pier::dimensions {
namespace {
using ::pier::hostLogger;

/** Announces ready once per dimension name. A reload calls addDimension
 *  again. */
void announceReady(std::string const &name, int id) {
  static std::mutex mtx;
  static std::unordered_set<std::string> announced;
  {
    std::lock_guard lock{mtx};
    if (!announced.insert(name).second)
      return;
  }
  // The one info line per dimension. The steps that led here are at debug:
  // they are read when something went wrong, and printing them on every boot
  // trains an operator to skip the whole [dim] block, warnings included.
  hostLogger().info("[dim] {}", pier::trf("dim.ready", name, id));
}
} // namespace

struct CustomDimensionManager::Impl {
  std::mutex mMapMutex;

  struct DimensionInfo {
    DimensionType id;
    CompoundTag nbt;
    std::optional<uint64_t> structureHash;
  };

  /** name to {id, payload}, for every entry that could be fully restored. */
  std::unordered_map<std::string, DimensionInfo> customDimensionMap;

  /** Unreadable records reserve their names until repaired offline. */
  std::unordered_set<std::string> unreadable;

  /** Every id the config declares, so one reload cannot hand out the same
   * number twice. */
  std::unordered_set<int> usedIds;

  std::unordered_set<std::string> registeredDimension;
};

CustomDimensionManager::CustomDimensionManager()
    : impl(std::make_unique<Impl>()) {
  CustomDimensionConfig::setDimensionConfigPath();
  if (!CustomDimensionConfig::loadConfigFile()) {
    throw std::runtime_error("cannot read the dimension ledger for this save");
  }
  auto const &retired = CustomDimensionConfig::getConfig().retiredIds;
  for (int id : retired) {
    if (id < native::firstCustomDimensionId ||
        id == std::numeric_limits<int>::max()) {
      throw std::runtime_error("invalid retired ID in the dimension ledger");
    }
    impl->usedIds.insert(id);
  }
  // The level must still exist when the last dimension owner is released.
  if (!ll::event::EventBus::getInstance()
           .emplaceListener<ll::event::ServerStoppingEvent>(
               [](auto &) {
                 clearSuppliedTerrains();
                 native::forgetAllInstances();
               },
               ll::event::EventPriority::Lowest)) {
    throw std::runtime_error(
        "cannot attach dimension cleanup to ServerStoppingEvent");
  }
  std::lock_guard lock{impl->mMapMutex};

  // The config mirror is used only to remember the previous id and data, to
  // deduplicate, and to warn when the engine table has drifted. The id itself
  // is always allocated by the engine DimensionManager, see step 3 of
  // addDimension.

  for (auto &[name, info] : CustomDimensionConfig::getConfig().dimensionList) {
    if (info.dimId < native::firstCustomDimensionId) {
      impl->unreadable.emplace(name);
      hostLogger().warn("[dim] {}",
                        pier::trf("dim.custom_dimension_manager.4", name,
                                  info.dimId, native::firstCustomDimensionId));
      continue;
    }
    if (std::ranges::find(retired, info.dimId) != retired.end()) {
      impl->unreadable.emplace(name);
      hostLogger().error("[dim] dimension_config: '{}' claims a retired id {}",
                         name, info.dimId);
      continue;
    }
    if (!impl->usedIds.insert(info.dimId).second) {
      impl->unreadable.emplace(name);
      std::string other;
      for (auto const &[otherName, otherInfo] :
           CustomDimensionConfig::getConfig().dimensionList) {
        if (otherName != name && otherInfo.dimId == info.dimId) {
          impl->unreadable.emplace(otherName);
          impl->customDimensionMap.erase(otherName);
          if (!other.empty())
            other += ", ";
          other += otherName;
        }
      }
      hostLogger().error("[dim] {}", pier::trf("dim.custom_dimension_manager.5",
                                               info.dimId, name, other));
      continue;
    }

    auto nbtTag = CompoundTag::fromSnbt(info.sNbt);
    if (!nbtTag) {
      hostLogger().error("[dim] {}", pier::trf("dim.custom_dimension_manager.6",
                                               name, info.dimId));
      impl->unreadable.emplace(name);
      continue;
    }
    impl->customDimensionMap.emplace(
        name, Impl::DimensionInfo{DimensionType{info.dimId}, *nbtTag, {}});
  }

  // From 26.20 the engine supports custom dimensions natively and no packet
  // rewriting of the FakeDimensionId kind is involved. The client learns these
  // dimensions through DimensionDataPacket, and chunks, subchunks and
  // transitions all carry the real dimension id along the vanilla flow.
  installDimensionHooks();

  // Diagnostics, not installed by default. See chunk_trace.h.
  registerChunkTraceHooks();

  // Per-dimension behavior rules. A dimension with no rule set goes straight to
  // origin(), so installing them has no effect on the vanilla dimensions. The
  // first setDimensionRule installs them too, for a server that never registers
  // a dimension, so this call is the second way in and registering twice is
  // harmless.
  registerDimensionRuleHooks();
}

CustomDimensionManager::~CustomDimensionManager() {
  unregisterNativeSpawnHooks();
  removeOverlayHooks();
  unregisterDimensionRuleHooks();
  unregisterChunkTraceHooks();
  uninstallDimensionHooks();
}

CustomDimensionManager &CustomDimensionManager::getInstance() {
  static CustomDimensionManager instance{};
  return instance;
}

/*
 * Retiring undoes the four places addDimension writes and stops there.
 *
 * The engine side is left alone on purpose. The dimension it built for this
 * session still exists, a player inside it is not moved, and the chunks stay in
 * the save. There is no engine call that unregisters a dimension, and reaching
 * into DimensionRegistry to remove one while chunks of it may still be in
 * flight is not a trade worth making for a bookkeeping operation.
 *
 * The ID is kept both in usedIds and in the save's retiredIds list. A new
 * dimension must not read chunks written before retirement, even after a
 * server restart removes the old definition from the engine table.
 */
CustomDimensionManager::Retired
CustomDimensionManager::retireDimension(std::string const &dimName) {
  std::lock_guard lock{impl->mMapMutex};

  // Read before anything is dropped: forgetDimension below clears the ledger
  // this goes through, and the caller needs the number to release what hangs
  // off it.
  int liveId = dimensionIdOf(dimName);
  auto &config = CustomDimensionConfig::getConfig();
  auto const row = config.dimensionList.find(dimName);
  bool const inConfig = row != config.dimensionList.end();
  bool const knownHere = impl->customDimensionMap.contains(dimName);
  bool const salvaged = impl->unreadable.contains(dimName);
  if (!knownHere && !salvaged && !inConfig) {
    hostLogger().warn("[dim] {}",
                      pier::trf("dim.custom_dimension_manager.7", dimName));
    return {PIER_RETIRE_NOT_FOUND};
  }

  int const id = liveId >= 0 ? liveId : (inConfig ? row->second.dimId : -1);
  if (id < native::firstCustomDimensionId ||
      id == std::numeric_limits<int>::max() ||
      (inConfig && row->second.dimId != id)) {
    hostLogger().error("[dim] cannot retire '{}': dimension ID is unverified",
                       dimName);
    return {PIER_RETIRE_UNVERIFIED};
  }

  // Commit the reservation before removing any live state. A failed write
  // leaves the pre-retirement ledger and factories in place for a retry.
  auto previous = config;
  config.dimensionList.erase(dimName);
  if (std::ranges::find(config.retiredIds, id) == config.retiredIds.end()) {
    config.retiredIds.push_back(id);
    std::ranges::sort(config.retiredIds);
  }
  if (!CustomDimensionConfig::saveConfigFile()) {
    config = std::move(previous);
    hostLogger().error("[dim] {}",
                       pier::trf("dim.custom_dimension_manager.8", dimName));
    return {PIER_RETIRE_SAVE_FAILED};
  }
  impl->usedIds.insert(id);
  impl->customDimensionMap.erase(dimName);
  impl->unreadable.erase(dimName);
  impl->registeredDimension.erase(dimName);

  // The factory closure goes last of the in-memory drops: while it is in the
  // map the engine can still build the dimension, which is what should happen
  // for a player who is standing in it right now.
  if (auto level = ll::service::getLevel()) {
    level->getDimensionFactory().mFactoryMap.erase(
        native::engineNameOf(dimName));
  }
  // The remembered instance goes with it, or every later resolution of this id
  // would keep handing out a dimension nothing is meant to enter any more.
  if (id >= 0)
    native::forgetInstance(id);
  forgetDimension(dimName);

  // Retiring is a success and §5.3 keeps info off the success path, but this
  // one is a destructive edit to a file the operator did not open, so it stays
  // at info as the only record of who removed the dimension and when.
  hostLogger().info("[dim] {}",
                    pier::trf("dim.custom_dimension_manager.9", dimName));
  return {PIER_RETIRE_OK, id};
}

DimensionType
CustomDimensionManager::addDimension(std::string const &dimName,
                                     std::function<DimensionFactoryT> factory,
                                     CompoundTag requested) {
  std::lock_guard lock{impl->mMapMutex};

  auto level = ll::service::getLevel();
  if (!level) {
    throw std::runtime_error("Level is not ready, cannot register dimension " +
                             dimName);
  }

  Impl::DimensionInfo info;

  //  1. Prepare the payload, meaning seed, layout and the rest
  //
  // The payload must exist before an id is allocated, because native
  // registration reads the generator type out of it to construct the
  // DimensionDefinition.

  NativeStructures structures;
  // Templates belong to the mod, not dimension_config.json. Resolve them before
  // allocating an id; an invalid asset must not leave a half-registered
  // dimension.
  std::optional<uint64_t> structureHash;
  if (requested.contains("terrain", Tag::Compound)) {
    auto &terrain = requested.at("terrain").get<CompoundTag>();
    if (terrain.contains("kind", Tag::String) &&
        static_cast<std::string_view>(terrain.at("kind")) == "supplied") {
      auto range = spec::dimensionHeightOf(requested);
      structureHash = terrain.hash();
      structures = readNativeStructures(terrain, range.mMin, range.mMax, *level,
                                        dimName);
      requested.erase("terrain");
    }
  }
  bool const knownLocally = impl->customDimensionMap.contains(dimName);
  if (knownLocally) {
    info = impl->customDimensionMap.at(dimName);
    if (impl->registeredDimension.contains(dimName) &&
        info.structureHash != structureHash)
      throw std::runtime_error(
          "native structures are immutable while the generator is live: " +
          dimName);
    auto storedTerrain = info.nbt;
    auto requestedTerrain = requested;
    // The default biome is registration metadata. Updating it preserves stored
    // blocks and their biomes, including saves whose recipe omits this field.
    storedTerrain.erase("default_biome");
    requestedTerrain.erase("default_biome");
    if (storedTerrain != requestedTerrain)
      throw std::runtime_error(
          "saved dimension recipe differs; refusing to replace terrain for " +
          dimName);
    info.nbt = std::move(requested);
  } else if (impl->unreadable.contains(dimName)) {
    throw std::runtime_error(
        "saved dimension recipe is unreadable; repair offline: " + dimName);
  } else {
    info.nbt = std::move(requested);
  }

  info.structureHash = structureHash;
  auto const defaultBiome = spec::defaultBiomeOf(info.nbt);
  if (!level->getBiomeRegistry().lookupByName(defaultBiome)) {
    throw std::runtime_error("default biome '" + defaultBiome +
                             "' is not registered for dimension '" + dimName +
                             "'; enable its behavior pack before registering");
  }

  // 2. The factory closure must be in place before native registration.
  //    serverRegisterCustomDimension reaches DimensionFactory::create(name),
  //    and create() looks the closure up in mFactoryMap by name. Registering
  //    first and writing the map afterwards leaves the name absent at that
  //    moment, the engine completes registration without a closure,
  //    DimensionRegistry gains an entry pointing at nothing, the surrounding
  //    catch(...) swallows the exception, and the server feeds broken data as
  //    soon as a player enters.
  auto shared = std::make_shared<Impl::DimensionInfo>(info);

  // insert_or_assign and not emplace. A second registration within one boot, or
  // one after a reload, must replace the old closure, otherwise the engine
  // builds the dimension with the closure from the previous round. Keyed by the
  // engine-facing name, because DimensionFactory::create is called by the
  // engine with the name the engine knows, and that is the qualified one. Bound
  // here and bound again from inside native registration, right after the
  // engine call that registers its own factory over this one.
  std::function<OwnerPtr<Dimension>(DerivedDimensionArguments &&)> closure =
      [dimName, shared, structures, factory = std::move(factory)](
          DerivedDimensionArguments &&arguments) -> OwnerPtr<Dimension> {
    // The id comes from the engine's definition group, not from the record:
    // the definition is what this boot registered the name under and what
    // registerDimension is about to be called with, while shared->id is the
    // number from dimension_config.json, which is the previous boot's answer.
    // A live server built the Dimension as 1001 off the record while the
    // engine had allocated 1000, registered the object under 1000, then built
    // a second one under 1001 when a player asked, and died in the level tick.
    DimensionType id = shared->id;
    if (auto engineId = native::engineDimensionId(dimName)) {
      id = DimensionType{*engineId};
    }
    if (id.mValue < native::firstCustomDimensionId) {
      hostLogger().error("[dim] {}",
                         pier::trf("dim.custom_dimension_manager.11", dimName));
      return {};
    }

    // An id that already has an instance gets that instance back, not a second
    // one. The engine calls this closure itself, on paths this host does not
    // see, and a Dimension built here goes on to be assigned into the registry
    // over the one the level, the players and the chunk threads are holding.
    // Handing back the same object makes that assignment a no-op instead.
    if (::std::shared_ptr<::Dimension> existing =
            native::rememberedInstanceRef(id.mValue).lock()) {
      hostLogger().info("[dim] {}", pier::trf("dim.custom_dimension_manager.12",
                                              dimName, id.mValue));
      return OwnerPtr<Dimension>{std::move(existing)};
    }
    // debug, not info. Seven lines per dimension on every boot say the same
    // thing every time, and an operator who starts skipping them skips their
    // neighbours too -- including the warnings. The one line that reports the
    // outcome is at dim.ready; these are for someone reading a bug report.
    hostLogger().debug("[dim] {}",
                       pier::trf("dim.factory.building", dimName, id.mValue));
    return factory(
        DimensionFactoryInfo{arguments, shared->nbt, id, structures});
  };
  auto const bindFactory = [dimName, closure]() {
    ll::service::getLevel()->getDimensionFactory().mFactoryMap.insert_or_assign(
        native::engineNameOf(dimName), closure);
  };
  bindFactory();

  // 3. Native registration alone allocates ids. Since BDS 26.20 the engine
  //    persists them in NameIdStore; locally allocated ids are ignored by
  //    getOrCreateDimension. The old fake-dimension path updated only maps and
  //    could overwrite Undefined(). Registration failure throws; Slots.cpp's
  //    GUARD converts it to -1.

  // Height and client sky both come from the stored payload, through the same
  // two readers the SpecDimension base constructor uses. When the two consumers
  // read different sources the client requests subchunks outside its buffer and
  // crashes on entering.
  auto const range = spec::dimensionHeightOf(info.nbt, dimName.c_str());

  // The ids other dimensions hold, which is usedIds without this one's own.
  // Leaving its own number in there made the suggestion step over it: a
  // dimension recorded as 1000 was handed 1001, the record was corrected to
  // 1001, and the next boot handed it 1000 again. It changed id on every start,
  // and the chunks it had written stayed behind under the number it no longer
  // had.
  auto taken = impl->usedIds;
  if (shared->id.mValue >= native::firstCustomDimensionId) {
    taken.erase(shared->id.mValue);
  }
  auto const nativeId = native::registerCustomDimension(
      dimName, static_cast<int>(range.mMin), static_cast<int>(range.mMax),
      spec::clientGeneratorOf(info.nbt), defaultBiome, taken, bindFactory,
      shared->id.mValue);

  if (!nativeId) {
    hostLogger().error("[dim] {}",
                       pier::trf("dim.custom_dimension_manager.13", dimName));
    throw std::runtime_error("native registration of dimension '" + dimName +
                             "' failed");
  }

  if (knownLocally && info.id.mValue != *nativeId) {
    // The id the engine gave differs from the one in the config. The engine
    // wins and the config is corrected. Such an id can only come from a config
    // written by locally-allocating logic, and those ids were never in effect
    // on the engine side, so there is no save compatibility concern.
    hostLogger().warn("[dim] {}",
                      pier::trf("dim.custom_dimension_manager.14", dimName,
                                info.id.mValue, *nativeId));
  }
  info.id = DimensionType{*nativeId};
  impl->usedIds.insert(*nativeId);
  noteDimensionAvailable(*nativeId);

  // Written back. The closure reads this copy, so it must be updated before any
  // dimension is actually created.
  shared->id = info.id;
  shared->nbt = info.nbt;

  impl->customDimensionMap.insert_or_assign(dimName, info);
  rememberDimension(dimName, info.id.mValue);

  ll::memory::modify(VanillaDimensions::DimensionMap(), [&](auto &dimMap) {
    // insert_or_assign on a BidirectionalUnorderedMap only overwrites the two
    // entries it touches. If this name previously mapped to a different id, the
    // old id-to-name entry stays in mLeft and keeps resolving to a dimension
    // that no longer exists.
    if (auto it = dimMap.mRight.find(dimName); it != dimMap.mRight.end()) {
      if (it->second.mValue != info.id.mValue)
        dimMap.mLeft.erase(it->second);
    }
    dimMap.insert_or_assign(dimName, info.id);
  });

  // Undefined() is a sentinel the engine uses itself and is never rewritten.
  // The MoreDimensions rewrite compensates for versions without native support,
  // and this path is native only.

  impl->registeredDimension.emplace(dimName);

  // Persisted whenever any field differs. Writing only when the dimension looks
  // new, and doing it with emplace(), which is a no-op on an existing key,
  // leaves a config that has drifted from the runtime id permanently
  // uncorrectable.
  {
    auto &list = CustomDimensionConfig::getConfig().dimensionList;
    auto snbt = info.nbt.toSnbt(SnbtFormat::Minimize);
    auto cur = list.find(dimName);
    if (cur == list.end() || cur->second.dimId != info.id.mValue ||
        cur->second.sNbt != snbt) {
      list.insert_or_assign(
          dimName, CustomDimensionConfig::DimensionInfo{info.id.mValue, snbt});
      if (!CustomDimensionConfig::saveConfigFile()) {
        hostLogger().error(
            "[dim] {}", pier::trf("dim.custom_dimension_manager.15", dimName));
      }
    }
  }

  try {
    ll::command::CommandRegistrar::getInstance(false).addEnumValues(
        "Dimension", {{dimName, info.id}},
        Bedrock::type_id<CommandRegistry, DimensionType>());
  } catch (...) {
    // The command enum only affects forms that select a dimension by name, such
    // as `/execute in <name>`, while the dimension itself keeps working. This
    // degrades rather than fails, but it must say so, otherwise a working
    // dimension whose name cannot be typed in a command becomes a report with
    // no findable cause.
    hostLogger().warn("[dim] {}",
                      pier::trf("dim.custom_dimension_manager.16", dimName));
  }

  // Completion is optional: failing here must not prevent attachment of the
  // terrain provider to the dimension that has already been registered.
  if (!structures.empty()) {
    bool advertised = false;
    try {
      advertised = publishStructureNames(structures);
    } catch (std::exception const &e) {
      hostLogger().debug("[dim] /locate: {}", e.what());
    }
    if (!advertised)
      hostLogger().warn(
          "[dim] {}", pier::trf("dim.structures.locate_unavailable", dimName));
  }

  try {
    // The engine NameIdStore is the only test. `VanillaDimensions::fromString`
    // has a std::string ABI problem in this build and reads back garbage for a
    // custom dimension, observed as -1870061440, so it is not trusted for the
    // self-check.
    if (auto const engineId = native::engineDimensionId(dimName);
        !engineId || *engineId != info.id.mValue) {
      hostLogger().error("[dim] {}",
                         pier::trf("dim.custom_dimension_manager.17", dimName,
                                   info.id.mValue,
                                   engineId ? std::to_string(*engineId)
                                            : std::string{"(not registered)"}));
    } else {
      hostLogger().debug(
          "[dim] '{}' passed its self-check with id {}, engine active={}",
          dimName, info.id.mValue, native::isActive(info.id.mValue));
    }
  } catch (...) {
    hostLogger().warn("[dim] {}",
                      pier::trf("dim.custom_dimension_manager.18", dimName));
  }

  // The only authoritative test: the id reported by the Dimension the engine
  // really built. The name-to-id table, DimensionMap, this package's ledger and
  // the config file can all disagree, and this object is the one a player is
  // actually teleported into.
  auto *probe = native::getOrCreateByName(dimName);
  if (!probe) {
    hostLogger().error("[dim] {}",
                       pier::trf("dim.custom_dimension_manager.19", dimName));
    throw std::runtime_error("dimension '" + dimName +
                             "' could not be instantiated");
  }

  int const realId = probe->getDimensionId().mValue;
  if (realId != info.id.mValue) {
    hostLogger().error("[dim] {}",
                       pier::trf("dim.custom_dimension_manager.20", dimName,
                                 info.id.mValue, realId, info.id.mValue));
    // The ledger is already dirty and is rolled back, so dimensionSelector can
    // no longer find it.
    rememberDimension(dimName, -1);
    throw std::runtime_error("the id of dimension '" + dimName +
                             "' does not match the engine instance");
  }

  announceReady(dimName, realId);
  return info.id;
}
} // namespace pier::dimensions
