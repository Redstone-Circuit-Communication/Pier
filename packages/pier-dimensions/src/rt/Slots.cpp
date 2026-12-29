/** Native dimension registration and plugin-supplied generation. */
#include <atomic>
#include <chrono>
#include <cstdint>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "mc/deps/nbt/CompoundTag.h"
#include "mc/deps/nbt/CompoundTagVariant.h"
#include "mc/deps/nbt/Tag.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/biome/registry/BiomeRegistry.h"

#include "ll/api/service/Bedrock.h"

#include "sdk/abi.h"

#include "pier/dimensions/base/native_dimensions.h"
#include "pier/dimensions/dim/custom_dimension_config.h"
#include "pier/dimensions/dim/custom_dimension_manager.h"
#include "pier/dimensions/dim/dimension_rules.h"
#include "pier/dimensions/dim/dimension_suspend.h"
#include "pier/dimensions/gen/cell_confine.h"
#include "pier/dimensions/gen/supplied_generator.h"
#include "pier/dimensions/spawn/native_spawning.h"
#include "pier/dimensions/spec/dimension_spec.h"
#include "pier/dimensions/spec/spec_dimension.h"

#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::dimensions::rt {
int idByName(std::string const &name);

namespace {

bool api_spawn_set_native_profile(PierModHandle mod, std::int32_t dim,
                                  PierStr profileSnbt) {
  PIER_API_GUARD_BEGIN
  if (!profileSnbt.ptr && profileSnbt.len != 0)
    return false;
  return setNativeSpawnProfile(
      mod, dim, profileSnbt.len ? sv(profileSnbt) : std::string_view{});
  PIER_API_GUARD_END_VAL(false)
}
using pier::hostLogger;
using pier::ps;
using pier::toString;
using spec::DimensionSpec;

// Both registration paths keep the parsed tag for the factory. Parsing a
// structure's entire template palette twice would cost memory at enable time.
struct ParsedRecipe {
  CompoundTag tag;
  DimensionSpec spec;
};
std::optional<ParsedRecipe> parseRecipe(std::string const &name, PierStr input,
                                        std::string_view message) {
  if (!input.ptr || !input.len) {
    hostLogger().warn("[dim] {}",
                      pier::trf(message, name, "the spec is empty"));
    return std::nullopt;
  }
  auto tag = CompoundTag::fromSnbt(sv(input));
  if (!tag) {
    hostLogger().warn("[dim] {}",
                      pier::trf(message, name, "the spec is not valid SNBT"));
    return std::nullopt;
  }
  auto [spec, problems] = DimensionSpec::fromNbt(*tag);
  for (auto const &p : problems)
    hostLogger().warn("[dim] {}", pier::trf(message, name, p));
  if (!spec)
    return std::nullopt;
  return ParsedRecipe{std::move(*tag), std::move(*spec)};
}

bool biomeExists(std::string const &dimName, std::string const &biome) {
  // Before the level exists there is no biome registry to ask, and a dimension
  // registered from on_load arrives exactly then, so the name is let through
  // unchecked and that is logged once; refusing would make on_load registration
  // impossible.
  auto level = ll::service::getLevel();
  if (!level) {
    static std::atomic<bool> told{false};
    if (!told.exchange(true)) {
      hostLogger().info(
          "[dim] biome names registered before the level exists are "
          "not checked against the biome registry");
    }
    return true;
  }
  if (level->getBiomeRegistry().lookupByName(biome))
    return true;
  hostLogger().error("[dim] {}", pier::trf("dim.slots.1", dimName, biome));
  return false;
}

int32_t api_md_add_dimension(PierStr name, PierStr specSnbt) {
  PIER_API_GUARD_BEGIN
  std::string const dimName = toString(name);
  auto recipe = parseRecipe(dimName, specSnbt, "dim.slots.2");
  if (!recipe) {
    hostLogger().error("[dim] {}", pier::trf("dim.slots.3", dimName));
    return -1;
  }
  if (recipe->spec.isSupplied() ||
      std::get<spec::Native>(recipe->spec.terrain).postProcess) {
    // A payload with no terrain section belongs to the other slot. Taking
    // it here would register a dimension nothing fills, and the world
    // would come up void with the registration having reported success.
    hostLogger().error("[dim] {}", pier::trf("dim.slots.5", dimName));
    return -1;
  }
  if (auto const *n = std::get_if<spec::Native>(&recipe->spec.terrain)) {
    if (n->generator == GeneratorType::Void && !biomeExists(dimName, n->biome))
      return -1;
  }
  // Named here rather than left to the outer guard. That one catches every
  // slot, so all it can say is the exception type, and a registration that
  // fails with `bad variant access` and nothing else names neither the
  // dimension nor the recipe that produced it.
  try {
    auto id = CustomDimensionManager::getInstance().addDimension<SpecDimension>(
        dimName, std::move(recipe->tag));
    return id.mValue;
  } catch (std::exception const &e) {
    hostLogger().error(
        "[dim] {}", pier::trf("dim.slots.6", dimName, e.what(), sv(specSnbt)));
    return -1;
  }
  PIER_API_GUARD_END_VAL(-1)
}

int32_t api_md_retire_dimension(PierStr name) {
  PIER_API_GUARD_BEGIN
  std::string const dimName = toString(name);
  auto const done =
      CustomDimensionManager::getInstance().retireDimension(dimName);
  if (done.status != PIER_RETIRE_OK)
    return done.status;
  forgetSuppliedTerrain(dimName);
  // The cell grid goes with it. Leaving it behind keeps confining actors in
  // a dimension the host no longer registers.
  if (done.id >= 0)
    clearCellGrid(done.id);
  return PIER_RETIRE_OK;
  PIER_API_GUARD_END_VAL(PIER_RETIRE_UNVERIFIED)
}

int32_t api_md_get_dimension_id(PierStr name) {
  PIER_API_GUARD_BEGIN
  return idByName(toString(name));
  PIER_API_GUARD_END_VAL(-1)
}

bool api_md_is_available() {
  PIER_API_GUARD_BEGIN
  // Probe the definition group once Level is open. The engine allocator is
  // necessary but not sufficient: callers must also see this save's ledger
  // before deciding whether a name is free or a previous ID can be restored.
  // Only a success is kept, and only for the level it was seen on: a probe that
  // failed while the level was still coming up is tried again, at most once a
  // second, and another save is probed afresh.
  static std::mutex probeMutex;
  static void const *readableFor = nullptr;
  static std::chrono::steady_clock::time_point lastTry{};
  if (!native::available())
    return false;
  void const *level = ll::service::getLevel().as_ptr();
  {
    std::lock_guard lock{probeMutex};
    if (readableFor != level || level == nullptr) {
      auto const now = std::chrono::steady_clock::now();
      if (now - lastTry < std::chrono::seconds(1))
        return false;
      lastTry = now;
      if (!native::definitionGroupReadable())
        return false;
      readableFor = level;
    }
  }
  (void)CustomDimensionManager::getInstance();
  return true;
  PIER_API_GUARD_END
}

void api_md_set_dimension_rule(int32_t dimension, int32_t rule, bool allow) {
  PIER_API_GUARD_BEGIN
  setDimensionRule(dimension, rule, allow);
  PIER_API_GUARD_END_VOID
}
bool api_md_get_dimension_rule(int32_t dimension, int32_t rule,
                               bool *outAllow) {
  PIER_API_GUARD_BEGIN
  return getDimensionRule(dimension, rule, outAllow);
  PIER_API_GUARD_END_VAL(false)
}
void api_md_clear_dimension_rules(int32_t dimension) {
  PIER_API_GUARD_BEGIN
  clearDimensionRules(dimension);
  PIER_API_GUARD_END_VOID
}
/** Live: which cells are merged is runtime data of the mod that owns the cells.
 *  The name is history, the mechanism is cell merging. */
void api_md_set_plot_merges(int32_t dimension, int32_t const *entries,
                            int32_t count) {
  PIER_API_GUARD_BEGIN
  // An empty table is valid input, meaning this world has no merges at all,
  // but count above zero with a null pointer is a caller bug and must not be
  // used for pointer arithmetic.
  if (entries == nullptr)
    count = 0;
  setCellMerges(dimension, entries, count);
  PIER_API_GUARD_END_VOID
}
void api_md_list_dimensions(void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  if (!sink || !api_md_is_available())
    return;
  for (auto const &[name, info] :
       CustomDimensionConfig::getConfig().dimensionList) {
    // Both the name and the sNbt may contain quotes and backslashes, and
    // without escaping one malformed record ruins the whole JSON array.
    std::string line = "{\"name\":\"" + pier::snbtEscape(name) +
                       "\",\"dim\":" + std::to_string(info.dimId) +
                       ",\"snbt\":\"" + pier::snbtEscape(info.sNbt) + "\"}";
    sink(ctx, ps(line));
  }
  PIER_API_GUARD_END_VOID
}

std::int32_t api_md_add_dimension_generated(PierModHandle mod, PierStr name,
                                            PierStr specSnbt,
                                            PierStr materialPalette,
                                            PierStr biomePalette,
                                            PierGenerateChunkFn fn, void *user,
                                            PierTaskCb release) {
  PIER_API_GUARD_BEGIN
  auto const dimName = toString(name);
  auto recipe = parseRecipe(dimName, specSnbt, "dim.slots.14");
  if (!recipe)
    return -1;
  if (!recipe->spec.isSupplied() &&
      !std::get<spec::Native>(recipe->spec.terrain).postProcess) {
    hostLogger().error("[dim] {}", pier::trf("dim.slots.15", dimName));
    return -1;
  }
  if (auto *n = std::get_if<spec::Native>(&recipe->spec.terrain);
      n && !enableOverlayHook(n->generator)) {
    hostLogger().error("[dim] {}", pier::trf("dim.generator.hook", dimName));
    return -1;
  }
  auto *owner = asMod(mod);
  if (!owner || owner->unloading.load() ||
      terrainOwnedByAnother(dimName, owner))
    return -1;
  std::vector<std::string> palette;
  auto terrain = resolveSuppliedTerrain(dimName, toString(materialPalette),
                                        toString(biomePalette), fn, user,
                                        *owner, release, palette);
  for (auto const &p : palette)
    hostLogger().error("[dim] {}", pier::trf("dim.slots.16", dimName, p));
  if (!terrain)
    return -1;

  try {
    auto id = CustomDimensionManager::getInstance().addDimension<SpecDimension>(
        dimName, std::move(recipe->tag));
    terrain->dimension = id.mValue;
    rememberSuppliedTerrain(dimName, std::move(terrain));
    return id.mValue;
  } catch (std::exception const &e) {
    hostLogger().error("[dim] {}",
                       pier::trf("dim.slots.17", dimName, e.what()));
    return -1;
  }
  PIER_API_GUARD_END_VAL(-1)
}

bool api_md_set_dimension_cells(std::int32_t dimId, std::int32_t cell,
                                std::int32_t gap) {
  PIER_API_GUARD_BEGIN
  // Checked first: setCellGrid takes any number, so an id this host never
  // registered would install geometry that nothing ever asks about, and
  // the caller would be told it worked.
  bool known = false;
  for (auto const &[name, info] :
       CustomDimensionConfig::getConfig().dimensionList) {
    (void)name;
    if (info.dimId == dimId) {
      known = true;
      break;
    }
  }
  if (!known)
    return false;
  setCellGrid(dimId, cell, gap);
  return true;
  PIER_API_GUARD_END_VAL(false)
}

bool api_md_set_dimension_suspended(PierModHandle mod, std::int32_t dim,
                                    bool suspended) {
  PIER_API_GUARD_BEGIN
  return setDimensionSuspended(mod, dim, suspended);
  PIER_API_GUARD_END_VAL(false)
}

std::int32_t api_md_dimension_suspended(std::int32_t dim) {
  PIER_API_GUARD_BEGIN
  return dimensionSuspended(dim);
  PIER_API_GUARD_END_VAL(-1)
}

void fill(PierApi &api) {
  api.md_set_dimension_suspended = &api_md_set_dimension_suspended;
  api.md_dimension_suspended = &api_md_dimension_suspended;
  api.spawn_set_native_profile = &api_spawn_set_native_profile;

  api.md_add_dimension_generated = &api_md_add_dimension_generated;
  api.md_set_dimension_cells = &api_md_set_dimension_cells;
  api.md_add_dimension = &api_md_add_dimension;
  api.md_retire_dimension = &api_md_retire_dimension;
  api.md_get_dimension_id = &api_md_get_dimension_id;
  api.md_set_dimension_rule = &api_md_set_dimension_rule;
  api.md_get_dimension_rule = &api_md_get_dimension_rule;
  api.md_clear_dimension_rules = &api_md_clear_dimension_rules;
  api.md_list_dimensions = &api_md_list_dimensions;
  api.md_set_plot_merges = &api_md_set_plot_merges;
  api.md_is_available = &api_md_is_available;
}

[[maybe_unused]] spi::SlotPackReg reg{{"dimensions", &fill}};
} // namespace
} // namespace pier::dimensions::rt
