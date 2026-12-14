/** dim/NativeRegistry.cpp: registering a custom dimension with the engine: its
 * name, its id and its definition. */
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
namespace {
using detail::managerOrNull;
using detail::registryIdOf;
using pier::hostLogger;

/**
 * The height advertised to the client. It affects only the copy written into
 * the DimensionDefinition, not the Dimension::mHeightRange the server generates
 * and validates against. A diagnostic knob and not a feature. With the same
 * -64..320 definition, the overworld client requests subchunks -4..4, which is
 * correct, while a custom dimension client requests -32..-24, treating the
 * bottom as subchunk -32, y=-512. More than one formula fits a single data
 * point, so this pair can be overridden through PIER_DIM_DEF_MIN and
 * PIER_DIM_DEF_MAX to fix the line with a second data point.
 *
 * It is not persisted: dimension_config.json holds the seed and the layout, the
 * dimension definition is rebuilt on every boot, a change can simply be changed
 * back, and blocks in the save are unaffected. */
std::pair<int, int> advertisedRange(int minY, int maxY) {
  static auto const override_ = []() -> std::optional<std::pair<int, int>> {
    auto const *lo = std::getenv("PIER_DIM_DEF_MIN");
    auto const *hi = std::getenv("PIER_DIM_DEF_MAX");
    if (!lo || !hi)
      return std::nullopt;
    try {
      return std::pair<int, int>{std::stoi(lo), std::stoi(hi)};
    } catch (...) {
      return std::nullopt;
    }
  }();

  if (!override_)
    return {minY, maxY};

  hostLogger().warn("[dim] {}",
                    pier::trf("dim.native_dimensions.1", override_->first,
                              override_->second, minY, maxY));
  return *override_;
}

/** Aligns the engine definition with the stored dimension spec.
 * The engine reads both layouts. A conflicting height or generator can crash
 * a chunk worker. The registered id is verified before updating the fields.
 */
bool alignDefinition(DimensionManager *mgr, std::string const &name, int id,
                     int minY, int maxY, GeneratorType gen,
                     std::string const &defaultBiome) {
  using Definition = ::DimensionDefinitionGroup::DimensionDefinition;
  auto &group = mgr->mDimensionDefinitionGroup.get();

  Definition *entry = nullptr;
  bool found = false;
  group.forEachDimensionDefinition(
      [&](std::string const &n, Definition const &d) {
        if (n != name)
          return;
        found = true;
        if (d.mDimensionType.get().mValue != id) {
          hostLogger().error("[dim] {}",
                             pier::trf("dim.native_dimensions.2", name,
                                       d.mDimensionType.get().mValue, id));
          return;
        }
        // debug: it fires for every custom dimension on every boot, because a
        // definition the engine has not seen before always disagrees. The case
        // worth an operator's attention is the one the generator cannot honour,
        // and that is already a warn above.
        hostLogger().debug("[dim] '{}': the engine's definition says height "
                           "{}..{}, generator {}; the spec "
                           "asks for {}..{}, generator {}",
                           name, d.mMinY, d.mMinY + d.mHeightRange,
                           static_cast<int>(d.mGeneratorType), minY, maxY,
                           static_cast<int>(gen));
        entry = const_cast<Definition *>(&d);
      });

  if (!found) {
    hostLogger().error("[dim] {}", pier::trf("dim.native_dimensions.3", name));
    return false;
  }
  if (!entry)
    return false;

  entry->mMinY = minY;
  entry->mHeightRange = maxY - minY;
  entry->mGeneratorType = gen;
  entry->mDefaultBiome = defaultBiome;

  bool agrees = false;
  group.forEachDimensionDefinition([&](std::string const &n,
                                       Definition const &d) {
    if (n != name)
      return;
    agrees = d.mMinY == minY && d.mMinY + d.mHeightRange == maxY &&
             d.mGeneratorType == gen && d.mDefaultBiome.get() == defaultBiome;
  });
  if (!agrees) {
    hostLogger().error("[dim] {}",
                       pier::trf("dim.native_dimensions.4", name, minY, maxY));
    return false;
  }
  hostLogger().debug("[dim] {}", pier::trf("dim.height.set", name, minY, maxY));
  return true;
}

void setRegistryId(Dimension &d, int id) {
  d.mRegistryId.get().mValue = static_cast<ushort>(id);
}
} // namespace

namespace native {
bool available() { return managerOrNull() != nullptr; }

std::string engineNameOf(std::string const &name) {
  if (name.find(':') != std::string::npos)
    return name;
  return "pier:" + name;
}

/** The engine's own answer, read out of DimensionDefinitionGroup.
 *  Util::NameIdStore is an empty class in the generated headers of both 26.20
 *  and 26.32 and DimensionManager::getDimensionId is inlined away. The number
 *  also lives in the definition group: forEachDimensionDefinition is MCAPI,
 *  every DimensionDefinition carries mDimensionType, and
 *  mDimensionDefinitionGroup is a direct member of DimensionManager at an
 *  offset the generated header states.
 *  The number is the engine's and not the host's, which is what the note above
 *  registerCustomDimension requires. Reading it out of the host ledger would
 *  make the drift check in CustomDimensionManager compare the ledger against
 *  itself; this source is independent of the ledger, so that check still means
 *  something. nullopt means the engine does not know this name, not that the
 *  question cannot be asked. */
std::optional<int> engineDimensionId(std::string const &rawName) {
  auto const name = engineNameOf(rawName);
  auto *mgr = managerOrNull();
  if (!mgr)
    return std::nullopt;

  std::optional<int> found;
  try {
    mgr->mDimensionDefinitionGroup->forEachDimensionDefinition(
        [&](std::string const &defName,
            ::DimensionDefinitionGroup::DimensionDefinition const &def) {
          // forEachDimensionDefinition has no early exit, so short-circuit
          // here.
          if (found)
            return;
          // `.get()` is not optional. mDimensionType is a
          // ll::TypedStorage, and going from it to int needs two
          // user-defined conversions (TypedStorage -> DimensionType ->
          // int); a cast only ever performs one. `.get()` spends the first
          // one explicitly and leaves DimensionType::operator int() as the
          // only implicit step.
          if (defName == name)
            found = static_cast<int>(def.mDimensionType.get());
        });
  } catch (std::exception const &e) {
    hostLogger().error("[dim] {}",
                       pier::trf("dim.native_dimensions.5", e.what()));
    return std::nullopt;
  } catch (...) {
    hostLogger().error("[dim] {}", pier::trf("dim.native_dimensions.6"));
    return std::nullopt;
  }
  return found;
}

/*
 * Whether the definition group can be read at all. The single probe behind
 * md_is_available.
 *
 * Level being open is not the same question: the manager can be there while the
 * definition group is not reachable, and that combination used to surface as
 * "the host refused this dimension", which sends every caller off to doubt its
 * own recipe. Ask once, cache, and let md_is_available say the true thing.
 */
bool definitionGroupReadable() {
  auto *mgr = managerOrNull();
  if (!mgr)
    return false;
  try {
    mgr->mDimensionDefinitionGroup->forEachDimensionDefinition(
        [](std::string const &,
           ::DimensionDefinitionGroup::DimensionDefinition const &) {});
    return true;
  } catch (...) {
    return false;
  }
}

/*
 * The largest DimensionType the engine currently knows, or one below the first
 * custom id when it knows only the vanilla three. The suggestion for a new
 * registration starts one past it.
 */
int highestKnownDimensionId() {
  int highest = native::firstCustomDimensionId - 1;
  auto *mgr = managerOrNull();
  if (!mgr)
    return highest;
  try {
    mgr->mDimensionDefinitionGroup->forEachDimensionDefinition(
        [&](std::string const &,
            ::DimensionDefinitionGroup::DimensionDefinition const &def) {
          highest =
              std::max(highest, static_cast<int>(def.mDimensionType.get()));
        });
  } catch (...) {
    // A throw leaves highest at whatever the walk reached, at worst the
    // vanilla 2. The value is a starting suggestion and the registration
    // reads the id the engine settled on back off the Dimension.
  }
  return highest;
}

/** The key a Dimension of this host's must go into the registry under, with the
 *  object's own registry id set to match. nullopt for anything else, which is
 *  left exactly as the engine built it.
 *
 *  The test is the dimension's own DimensionType against the floor, not the
 * host ledger: the ledger is written after a registration returns, so during
 * the first one for a name it does not hold it yet, while the DimensionType is
 * set by the factory closure before the object exists. It is the same test the
 *  resolution hooks already make.
 *
 *  Said once per id. The engine calls the factory on paths this host does not
 *  see, and a line per chunk load would be the only thing in the log. */
std::optional<int> claimRegistryKey(Dimension &d) {
  int const type = static_cast<int>(d.mId.get());
  if (type < firstCustomDimensionId)
    return std::nullopt;

  int const reg = registryIdOf(d);
  if (reg != type) {
    static std::mutex mtx;
    static std::unordered_set<int> said;
    bool first = false;
    {
      std::lock_guard lock{mtx};
      first = said.insert(type).second;
    }
    if (first) {
      hostLogger().warn("[dim] {}",
                        pier::trf("dim.native_dimensions.7", d.mName.get(), reg,
                                  type, reg, type));
    }
    setRegistryId(d, type);
  }
  return type;
}

bool isActive(int dimId) {
  auto *mgr = managerOrNull();
  if (!mgr)
    return false;
  try {
    // isDimensionTypeActive moved off DimensionManager in 26.32 and is a
    // virtual on ILevel now, which is the one the manager forwarded to.
    auto level = ll::service::getLevel();
    if (!level)
      return false;
    return level->isDimensionTypeActive(DimensionType{dimId});
  } catch (...) {
    return false;
  }
}

/** Registration in three moves: put the definition in, build the instance, then
 *  ask the instance what its id is.
 *  serverRegisterCustomDimension, which did all three at once, is inlined away
 *  with no symbol left, and so is DimensionManager::getDimensionId. What
 *  survives is enough: _registerCustomDimensionWithDimensionDefinitionGroup and
 *  _registerCustomDimensionWithFactory are MCAPI, getOrCreateDimension takes a
 *  string_view and is MCAPI, and Dimension::getDimensionId is virtual, so it is
 *  reachable through the vtable whatever else is inlined.
 *  The id has to agree with the one the engine persists, since a disagreement
 *  renames a dimension a player has already built in. The suggestion below does
 *  not settle it. The engine does, and the last step reads it back off the
 *  Dimension and logs loudly when the two differ. An id is never invented for a
 *  name the engine already knows: that case returns before registering. */
std::optional<int> registerCustomDimension(
    std::string const &rawName, int minY, int maxY, GeneratorType gen,
    std::string const &defaultBiome, std::unordered_set<int> const &taken,
    std::function<void()> const &bindFactory, int preferred) {
  auto const name = engineNameOf(rawName);
  auto *mgr = managerOrNull();
  if (!mgr) {
    hostLogger().error("[dim] {}", pier::trf("dim.native_dimensions.8", name));
    return std::nullopt;
  }
  if (!definitionGroupReadable()) {
    static bool said = false;
    if (!said) {
      said = true;
      hostLogger().error("[dim] {}", pier::trf("dim.native_dimensions.9"));
    }
    hostLogger().error("[dim] {}", pier::trf("dim.native_dimensions.10", name));
    return std::nullopt;
  }

  // Already in the definition group, so this save has held it before. Return
  // the engine's number and register nothing: re-registering a live name is how
  // a second id gets handed to a dimension players have already built in.
  if (auto const existing = engineDimensionId(rawName)) {
    if (taken.contains(*existing)) {
      hostLogger().error("[dim] '{}' conflicts with reserved dimension id {}",
                         name, *existing);
      return std::nullopt;
    }
    auto const advertised = advertisedRange(minY, maxY);
    if (!alignDefinition(mgr, name, *existing, advertised.first,
                         advertised.second, gen, defaultBiome))
      return std::nullopt;
    // The engine may have bound a factory of its own for the name by now;
    // the caller's closure has to be the one create() finds.
    bindFactory();
    // In the ledger before anything builds it: the detours on the resolution
    // calls decide whether an id is this host's by asking the ledger, and one
    // that is not in it yet is handed straight to the engine, which then builds
    // and registers the dimension on a path this host never sees.
    rememberDimension(rawName, *existing);
    if (auto *d = getOrCreateByName(rawName)) {
      return static_cast<int>(d->getDimensionId());
    }
    hostLogger().warn("[dim] {}",
                      pier::trf("dim.native_dimensions.11", name, *existing));
    return existing;
  }

  // A suggestion, not a decision: the engine confirms it below and the id is
  // read back off the Dimension it built. One past the highest the engine
  // knows, never below the floor that keeps it off
  // VanillaDimensions::Undefined(), and never one `taken` already holds. That
  // last one matters because the definition group holds only what this boot has
  // registered so far, so a dimension named in dimension_config.json but not
  // yet registered is invisible to the walk, and handing its number to another
  // puts two dimensions on one id, each reading the other's chunks.
  int suggested =
      std::max(highestKnownDimensionId() + 1, native::firstCustomDimensionId);
  while (taken.contains(suggested))
    ++suggested;
  // The number this dimension already holds wins when nothing else has it: its
  // saved chunks are under that number and nowhere else.
  if (preferred >= native::firstCustomDimensionId &&
      !taken.contains(preferred)) {
    suggested = preferred;
  }
  // The height the definition carries, which is the one the client is told
  // about.
  auto const advertised = advertisedRange(minY, maxY);

  try {
    // 26.51 takes the whole definition at registration, so its height and
    // generator agree with the dimension from the start. mPackId is provenance,
    // the resource pack a definition came from, and nothing selects a dimension
    // by it; this one comes from no pack, and a zero UUID is what the engine's
    // own emptiness check reads as none.
    ::DimensionDefinitionGroup::DimensionDefinition def{
        .mMinY = advertised.first,
        .mHeightRange = advertised.second - advertised.first,
        .mGeneratorType = gen,
        .mDimensionType = ::DimensionType{suggested},
        .mPackId = ::mce::UUID{},
        .mDefaultBiome = defaultBiome,
    };

    // The third argument, from 26.40, is the resource pack the definition
    // came from. This one comes from no pack, and a zero UUID is what the
    // engine's own emptiness check reads as none; the field is provenance
    // and nothing selects a dimension by it.
    if (!mgr->_registerDimensionWithDimensionDefinitionGroup(
            std::string_view{name}, def)) {
      hostLogger().error("[dim] {}",
                         pier::trf("dim.native_dimensions.12", name));
      return std::nullopt;
    }
    if (auto const registered = engineDimensionId(rawName);
        !registered || taken.contains(*registered)) {
      hostLogger().error("[dim] '{}' did not receive an unreserved ID", name);
      return std::nullopt;
    }
    mgr->_registerCustomDimensionWithFactory(std::string_view{name},
                                             ::DimensionType{suggested});
    // After, not before: that call registers the engine's own factory for the
    // name over whatever was in the map. On a live server the closure bound
    // ahead of it never ran, and what create() built for the name was a
    // vanilla-class dimension for the definition, which is what the player
    // then entered.
    bindFactory();
    // Before the instance is built: the Dimension takes its height from the
    // spec and the engine takes it from here, and they have to be one shape.
    // A shape that cannot be aligned is refused here: the line it logs says
    // entering the dimension is not safe, and registering it anyway would let
    // a player in.
    if (!alignDefinition(mgr, name, suggested, advertised.first,
                         advertised.second, gen, defaultBiome)) {
      return std::nullopt;
    }
  } catch (std::exception const &e) {
    hostLogger().error("[dim] {}",
                       pier::trf("dim.native_dimensions.13", name, e.what()));
    return std::nullopt;
  } catch (...) {
    hostLogger().error("[dim] {}", pier::trf("dim.native_dimensions.14", name));
    return std::nullopt;
  }

  // In the ledger before the instance is built, for the reason above. Taken
  // back out when nothing could be built, so a name that is not registered does
  // not keep answering to an id.
  rememberDimension(rawName, suggested);

  auto *d = getOrCreateByName(rawName);
  if (!d) {
    forgetDimension(rawName);
    hostLogger().error("[dim] {}", pier::trf("dim.native_dimensions.15", name));
    return std::nullopt;
  }

  int const actual = static_cast<int>(d->getDimensionId());
  if (actual != suggested) {
    // Not fatal, and not silent. The engine decides; this line is what makes a
    // disagreement diagnosable instead of a dimension quietly changing number.
    hostLogger().warn("[dim] {}", pier::trf("dim.native_dimensions.16", name,
                                            suggested, actual));
  }
  return actual;
}
} // namespace native
} // namespace pier::dimensions
