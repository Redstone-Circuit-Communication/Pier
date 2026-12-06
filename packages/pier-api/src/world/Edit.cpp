/** world/Edit.cpp: server-side block edits, ray tracing and actor snapshot placement. */

#include <algorithm>
#include <cmath>
#include <limits>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "WorldSnapshot.h"
#include "mc/dataloadhelper/DefaultDataLoadHelper.h"
#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/core/string/HashedString.h"
#include "mc/deps/ecs/gamerefs_entity/EntityContext.h"
#include "mc/deps/nbt/CompoundTag.h"
#include "mc/deps/nbt/CompoundTagVariant.h"
#include "mc/deps/nbt/ListTag.h"
#include "mc/legacy/ActorUniqueID.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/level/BlockPos.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/BlockChangeContext.h"
#include "mc/world/level/block/actor/BlockActor.h"
#include "mc/world/level/block/actor/component/IVanillaMainBlockActorComponent.h"
#include "mc/world/level/material/Material.h"
#include "mc/world/phys/HitResult.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
bool api_edit_set_block_nbt(int32_t dim, int32_t x, int32_t y, int32_t z,
                            PierStr snbt, int32_t update_flags) {
  PIER_API_GUARD_BEGIN
  auto *bs = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!bs)
    return false;
  auto parsed = CompoundTag::fromSnbt(sv(snbt));
  if (!parsed)
    return false;
  Block const *block = bridge::blockFromTag(*parsed);
  if (!block)
    return false;
  return bs->setBlock(BlockPos{x, y, z}, *block, update_flags, nullptr,
                      bridge::blockEditContext());
  PIER_API_GUARD_END
}

bool api_edit_set_block_states(int32_t dim, int32_t x, int32_t y, int32_t z,
                               PierStr name, PierStr states_snbt,
                               int32_t update_flags) {
  PIER_API_GUARD_BEGIN
  auto *bs = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!bs)
    return false;
  Block const *def = bridge::defaultBlockNamed(sv(name));
  if (!def)
    return false;

  std::string_view states = sv(states_snbt);
  if (states.empty()) {
    // No state to override, so the default state is the answer and
    // no parsing is needed at all.
    return bs->setBlock(BlockPos{x, y, z}, *def, update_flags, nullptr,
                        bridge::blockEditContext());
  }

  // Starts from the serialization tag of the default block and overrides
  // only the states the caller supplied, rather than having the caller
  // assemble the whole {name,states,version}. version must be the current
  // one and a caller has no reliable way to know it. A wrong or missing
  // version makes the engine treat the write as an ancient save and run
  // the upgrade table, which shows up as writing one state and getting a
  // different one.
  // mSerializationId is the tag getSerializationId returned.
  CompoundTag tag = def->mSerializationId.get();
  auto extra = CompoundTag::fromSnbt(states);
  if (!extra)
    return false;
  auto &target = tag["states"];
  if (target.hold<CompoundTag>()) {
    auto &base = target.get<CompoundTag>();
    for (auto const &kv : extra->mTags)
      base[kv.first] = kv.second;
  } else {
    tag["states"] = std::move(*extra);
  }

  Block const *block = bridge::blockFromTag(tag);
  if (!block)
    return false;
  return bs->setBlock(BlockPos{x, y, z}, *block, update_flags, nullptr,
                      bridge::blockEditContext());
  PIER_API_GUARD_END
}

bool api_edit_set_block_entity(int32_t dim, int32_t x, int32_t y, int32_t z,
                               PierStr snbt) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  auto *bs = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!level || !bs)
    return false;
  BlockPos pos{x, y, z};
  auto *be = bs->getBlockEntity(pos);
  // There is no block entity at that cell, either because the caller has
  // the order wrong and should place the block before filling it, or
  // because the block placed has no block entity at all. Reported as
  // false rather than pretending to succeed.
  if (!be)
    return false;
  // Verify change notification is available before mutating the live actor.
  auto *main = be->_getMainComponent();
  if (!main)
    return false;

  auto parsed = CompoundTag::fromSnbt(sv(snbt));
  if (!parsed)
    return false;

  // The x, y and z in the snapshot are the source position. Left
  // unchanged, some block entities such as pistons and command blocks
  // look themselves up at that coordinate, and the result is right
  // contents with wrong behavior.
  (*parsed)["x"] = x;
  (*parsed)["y"] = y;
  (*parsed)["z"] = z;

  DefaultDataLoadHelper helper{};
  be->load(*level, *parsed, helper);
  main->setChanged();
  // setChanged only marks it dirty. Without this step the server is
  // correct while the client still shows an empty chest until the chunk
  // reloads, by which time the player has concluded the copy failed.
  main->onChanged(*bs);
  return true;
  PIER_API_GUARD_END
}

bool api_edit_spawn_entity_nbt(int32_t dim, PierStr snbt, bool usePos, double x,
                               double y, double z, PierActorId *out) {
  PIER_API_GUARD_BEGIN
  auto *bs = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!bs || !out)
    return false;
  auto tag = CompoundTag::fromSnbt(sv(snbt));
  if (!tag || !tag->contains("identifier", Tag::String))
    return false;
  if (usePos) {
    Vec3 pos{static_cast<float>(x), static_cast<float>(y),
             static_cast<float>(z)};
    (*tag)["Pos"] = ListTag{pos.x, pos.y, pos.z};
  }
  if (!tag->contains("Pos", Tag::List))
    return false;
  auto const &pos = (*tag)["Pos"].get<ListTag>();
  if (pos.size() != 3 ||
      !std::all_of(pos.begin(), pos.end(), [](auto const &axis) {
        return axis.getId() == Tag::Float &&
               std::isfinite(static_cast<float>(axis));
      }))
    return false;
  // LeviLamina remaps saved actor IDs before inserting the actor into the
  // level.
  auto actor = bs->spawnActor(*tag);
  if (!actor)
    return false;
  *out = actor->getOrCreateUniqueID().rawID;
  return true;
  PIER_API_GUARD_END
}

/** Resolves a block spec the way set_block does: a leading '{' means SNBT and
 *  anything else is a block name, "minecraft:" implied. */
Block const *resolveSpec(std::string_view spec) {
  while (!spec.empty() && (spec.front() == ' ' || spec.front() == '\t'))
    spec.remove_prefix(1);
  if (spec.empty())
    return nullptr;
  return spec.front() == '{' ? bridge::blockFromSnbt(spec)
                             : bridge::defaultBlockNamed(spec);
}

int64_t api_edit_fill_region(int32_t dim, int32_t x1, int32_t y1, int32_t z1,
                             int32_t x2, int32_t y2, int32_t z2,
                             PierStr blockSpec, int32_t updateFlags) {
  PIER_API_GUARD_BEGIN
  auto *bs = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!bs)
    return -1;
  Block const *block = resolveSpec(sv(blockSpec));
  if (!block)
    return -1;
  int const minX = std::min(x1, x2), maxX = std::max(x1, x2);
  int const minY = std::min(y1, y2), maxY = std::max(y1, y2);
  int const minZ = std::min(z1, z2), maxZ = std::max(z1, z2);
  constexpr int64_t kMaxVolume = int64_t{1} << 24;
  int64_t const volume = (int64_t{maxX} - minX + 1) *
                         (int64_t{maxY} - minY + 1) *
                         (int64_t{maxZ} - minZ + 1);
  if (volume > kMaxVolume) {
    hostLogger().error("[api] {}", pier::trf("api.edit.1", volume, kMaxVolume));
    return -1;
  }
  auto const context = bridge::blockEditContext();
  int64_t written = 0;
  // y innermost keeps consecutive writes inside one sub-chunk column, the
  // access pattern the chunk storage is laid out for.
  for (int x = minX; x <= maxX; ++x) {
    for (int z = minZ; z <= maxZ; ++z) {
      for (int y = minY; y <= maxY; ++y) {
        if (bs->setBlock(BlockPos{x, y, z}, *block, updateFlags, nullptr,
                         context))
          ++written;
      }
    }
  }
  return written;
  PIER_API_GUARD_END_VAL(-1)
}

int64_t api_edit_set_blocks(int32_t dim, PierStr const *palette,
                            uint32_t paletteCount, PierBlockCell const *cells,
                            size_t cellCount, int32_t updateFlags) {
  PIER_API_GUARD_BEGIN
  if ((paletteCount != 0 && !palette) || (cellCount != 0 && !cells))
    return -1;
  auto *bs = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!bs)
    return -1;
  // Each spec is resolved exactly once. A spec that fails resolves to null
  // and every cell naming it is skipped, which the return value reveals.
  std::vector<Block const *> resolved(paletteCount, nullptr);
  for (uint32_t i = 0; i < paletteCount; ++i)
    resolved[i] = resolveSpec(sv(palette[i]));
  auto const context = bridge::blockEditContext();
  int64_t written = 0;
  for (size_t i = 0; i < cellCount; ++i) {
    PierBlockCell const &c = cells[i];
    if (c.index >= paletteCount)
      continue;
    Block const *block = resolved[c.index];
    if (!block)
      continue;
    if (bs->setBlock(BlockPos{c.x, c.y, c.z}, *block, updateFlags, nullptr,
                     context))
      ++written;
  }
  return written;
  PIER_API_GUARD_END_VAL(-1)
}

enum class RayQuery { Position, BlockCell, NonLiquidBlock };

bool traceRay(PierActorId id, float distance, bool actors, bool blocks,
              RayQuery query, void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  // LL doubles the integer distance plus one for the maximum number of clip steps.
  constexpr float distanceLimit = static_cast<float>(std::numeric_limits<int>::max() / 2);
  if (!a || !sink || !(distance >= 0 && distance < distanceLimit))
    return false;
  auto acceptNonLiquid = [](BlockSource const &, Block const &block, bool) {
    return !block.getMaterial().mLiquid;
  };
  auto hit = query == RayQuery::NonLiquidBlock ? a->traceRay(distance, actors, blocks, acceptNonLiquid)
                                               : a->traceRay(distance, actors, blocks);
  // An actor-only ray can leave the default Tile result on a miss, with no block tested.
  auto kind = !blocks && hit.mType == HitResultType::Tile ? HitResultType::NoHit : hit.mType;
  std::string out = "{type:" + snbtNum(static_cast<int>(kind));
  if (query != RayQuery::Position) {
    out += ",block:[" + snbtNum(hit.mBlock.x) + "," + snbtNum(hit.mBlock.y) + "," + snbtNum(hit.mBlock.z) + "]";
    out += ",facing:" + snbtNum(static_cast<int>(hit.mFacing));
  }
  out += ",pos:[" + snbtDouble(hit.mPos.x) + "," + snbtDouble(hit.mPos.y) + "," + snbtDouble(hit.mPos.z) + "]";
  if (query != RayQuery::Position) {
    int64_t entityId = 0;
    if (kind == HitResultType::Tile)
      out += ",block_name:" + snbtStr(a->getDimensionBlockSource().getBlock(hit.mBlock).getTypeName());
    if (kind == HitResultType::Entity) {
      if (auto actor = hit.mEntity.tryUnwrap<Actor>())
        entityId = actor->getOrCreateUniqueID().rawID;
    }
    out += ",entity:" + snbtNum(entityId) + "L";
  }
  out += '}';
  sink(ctx, ps(out));
  return true;
  PIER_API_GUARD_END
}

bool api_actor_trace_ray(PierActorId id, float distance, bool actors, bool blocks,
                         void *ctx, PierStrSink sink) {
  return traceRay(id, distance, actors, blocks, RayQuery::Position, ctx, sink);
}

bool api_edit_trace_ray(PierActorId id, float distance, bool actors, bool blocks,
                        void *ctx, PierStrSink sink) {
  return traceRay(id, distance, actors, blocks, RayQuery::BlockCell, ctx, sink);
}

bool api_actor_trace_without_liquids(PierActorId id, float distance, bool actors,
                                     void *ctx, PierStrSink sink) {
  return traceRay(id, distance, actors, true, RayQuery::NonLiquidBlock, ctx, sink);
}

//  The liquid layer, meaning waterlogging
//
// Waterlogging in Bedrock is a second block on the same cell and not a block
// state: the main layer holds the stairs and the liquid layer holds water.
// get_block and set_block see the main layer only, so copying a waterlogged
// block loses the water. The main layer is entirely correct and the other layer
// is what is missing.

bool api_get_extra_block(int32_t dim, int32_t x, int32_t y, int32_t z,
                         void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  if (!sink)
    return false;
  auto *bs = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!bs)
    return false;
  auto const &block = bs->getExtraBlock(BlockPos{x, y, z});
  // An empty liquid layer returns air and that is passed through as is,
  // which is how a caller tells that the cell is not waterlogged.
  sink(ctx, ps(block.getTypeName()));
  return true;
  PIER_API_GUARD_END
}

bool api_set_extra_block(int32_t dim, int32_t x, int32_t y, int32_t z,
                         PierStr blockSpec, int32_t updateFlags) {
  PIER_API_GUARD_BEGIN
  auto *bs = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!bs)
    return false;

  std::string_view spec = sv(blockSpec);
  while (!spec.empty() && (spec.front() == ' ' || spec.front() == '\t'))
    spec.remove_prefix(1);
  if (spec.empty())
    return false;

  Block const *block = spec.front() == '{' ? bridge::blockFromSnbt(spec)
                                           : bridge::defaultBlockNamed(spec);
  if (!block)
    return false;
  return bs->setExtraBlock(BlockPos{x, y, z}, *block, updateFlags);
  PIER_API_GUARD_END
}

bool api_replace_block_preserving_entity(int32_t dim, int32_t x, int32_t y,
                                         int32_t z, PierStr spec, int32_t flags) {
  PIER_API_GUARD_BEGIN
  auto *region = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  BlockPos const pos{x, y, z};
  if (!region || !snapshot::loadedChunk(*region, ChunkPos(pos))) return false;
  auto *replacement = bridge::blockFromSnbt(sv(spec));
  if (!replacement) return false;
  if (&region->getBlock(pos) == replacement) return true;
  if (auto *actor = region->getBlockEntity(pos);
      actor && actor->getType() != replacement->getBlockType().getBlockEntityType())
    return false;
  return region->setBlockAndRetainCompatibleBlockActor(pos, *replacement, flags);
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.replace_block_preserving_entity=&api_replace_block_preserving_entity;
  api.edit_set_block_nbt = &api_edit_set_block_nbt;
  api.edit_set_block_states = &api_edit_set_block_states;
  api.edit_set_block_entity = &api_edit_set_block_entity;
  api.edit_spawn_entity_nbt = &api_edit_spawn_entity_nbt;
  api.actor_trace_ray = &api_actor_trace_ray;
  api.edit_trace_ray = &api_edit_trace_ray;
  api.actor_trace_without_liquids = &api_actor_trace_without_liquids;
  api.edit_fill_region = &api_edit_fill_region;
  api.edit_set_blocks = &api_edit_set_blocks;
  api.get_extra_block = &api_get_extra_block;
  api.set_extra_block = &api_set_extra_block;
}

spi::SlotPackReg reg{{"edit", &fill}};
} // namespace
} // namespace pier::api_impl
