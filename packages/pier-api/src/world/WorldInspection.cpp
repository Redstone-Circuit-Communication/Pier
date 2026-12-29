/** Snapshots of live block queues, structures, circuits and settlements. */
#include <tuple>
#include <vector>

#include "WorldSnapshot.h"
#include "mc/legacy/ActorUniqueID.h"
#include "mc/platform/UUID.h"
#include "mc/world/actor/ai/village/POIInstance.h"
#include "mc/world/actor/ai/village/Village.h"
#include "mc/world/actor/ai/village/VillageManager.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/BlockTickingQueue.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/PortalForcer.h"
#include "mc/world/level/PortalRecord.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/actor/BlockActor.h"
#include "mc/world/level/chunk/ChunkSource.h"
#include "mc/world/level/chunk/ChunkState.h"
#include "mc/world/level/chunk/LevelChunk.h"
#include "mc/world/level/chunk/LevelChunkVolumeData.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/levelgen/v2/StructureSpawnOverride.h"
#include "mc/world/phys/AABB.h"
#include "mc/world/redstone/circuit/ChunkCircuitComponentList.h"
#include "mc/world/redstone/circuit/CircuitSceneGraph.h"
#include "mc/world/redstone/circuit/CircuitSystem.h"
#include "mc/world/redstone/circuit/components/BaseCircuitComponent.h"

#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
using snapshot::emit;
using snapshot::Json;
using snapshot::loadedChunk;

template <typename T> Json coord(T const &p) { return {p.x, p.y, p.z}; }

template <typename T> Json bounds(T const &b) {
  return {{"min", coord(b.min)}, {"max", coord(b.max)}};
}

bool api_chunk_ticks(int32_t dim, int32_t cx, int32_t cz, bool random,
                     void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *region = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  auto *chunk = region ? loadedChunk(*region, {cx, cz}) : nullptr;
  if (!sink || !chunk)
    return false;
  auto const &queue =
      random ? chunk->mRandomTickQueue.get() : chunk->mTickQueue.get();
  if (!queue)
    return false;
  Json rows = Json::array();
  for (auto const &tick : queue->mNextTickQueue->mC) {
    auto const &entry = tick.mData;
    if (!entry.mBlock)
      return false;
    rows.push_back({{"pos", coord(entry.pos)},
                    {"block", entry.mBlock->getTypeName()},
                    {"due", entry.tick.tickID},
                    {"priority", entry.priorityOffset},
                    {"removed", tick.mIsRemoved}});
  }
  return emit(rows, ctx, sink);
  PIER_API_GUARD_END
}

bool api_chunk_structures(int32_t dim, int32_t cx, int32_t cz, void *ctx,
                          PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *region = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  auto *chunk = region ? loadedChunk(*region, {cx, cz}) : nullptr;
  if (!sink || !chunk)
    return false;
  auto const &volume = chunk->mLevelChunkVolumeData.get();
  Json positions = Json::array(), pieces = Json::array();
  for (auto const &p : volume.structureSpawnPos())
    positions.push_back(coord(p));
  auto const &boxes = std::get<1>(volume.mDataRegistry->mData.get());
  for (auto [entity, piece] : boxes.each())
    pieces.push_back(bounds(piece.box.get()));
  return emit({{"spawn_positions", std::move(positions)},
               {"pieces", std::move(pieces)}},
              ctx, sink);
  PIER_API_GUARD_END
}

bool api_chunk_circuits(int32_t dim, int32_t cx, int32_t cz, void *ctx,
                        PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *region = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!sink || !region || !loadedChunk(*region, {cx, cz}))
    return false;
  auto const &system = region->getDimension().mCircuitSystem.get();
  if (!system)
    return false;
  auto const &active = system->mSceneGraph->mActiveComponentsPerChunk;
  Json rows = Json::array();
  auto found = active.find(BlockPos{cx * 16, 0, cz * 16});
  if (found != active.end())
    for (auto const &entry : found->second.mComponents.get())
      rows.push_back(coord(entry.mPos.get()));
  return emit(rows, ctx, sink);
  PIER_API_GUARD_END
}

bool api_circuit_component(int32_t dim, int32_t x, int32_t y, int32_t z,
                           void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *region = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  BlockPos pos{x, y, z};
  if (!sink || !region || !loadedChunk(*region, ChunkPos(pos)))
    return false;
  auto const &system = region->getDimension().mCircuitSystem.get();
  if (!system)
    return false;
  auto const &graph = system->mSceneGraph.get();
  auto it = graph.mAllComponents.find(pos);
  if (it == graph.mAllComponents.end() || !it->second)
    return emit(nullptr, ctx, sink);
  auto const &component = *it->second;
  Json sources = Json::array(), associated = Json::array();
  for (auto const &link : component.mSources->mComponents) {
    // Pending removals may leave links whose component has left the live map.
    auto live = graph.mAllComponents.find(link.mPos);
    Json strength = nullptr;
    if (link.mComponent && live != graph.mAllComponents.end() &&
        live->second.get() == link.mComponent)
      strength = live->second->getStrength();
    sources.push_back({{"pos", coord(link.mPos)},
                       {"dampening", link.mDampening},
                       {"direct", link.mDirectlyPowered},
                       {"strength", strength}});
  }
  auto downstream = graph.mPowerAssociationMap.find(pos);
  if (downstream != graph.mPowerAssociationMap.end())
    for (auto const &link : downstream->second.mComponents)
      associated.push_back(coord(link.mPos));
  return emit({{"strength", component.getStrength()},
               {"direction", component.mDirection},
               {"secondary", component.isSecondaryPowered()},
               {"consumer", component.canConsumerPower()},
               {"stops_power", component.canStopPower()},
               {"half_pulse", component.isHalfPulse()},
               {"sources", std::move(sources)},
               {"associated", std::move(associated)}},
              ctx, sink);
  PIER_API_GUARD_END
}

bool api_village_details(int32_t dim, PierStr uuid, void *ctx,
                         PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *region = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!sink || !region || !uuid.ptr || uuid.len == 0)
    return false;
  auto const &manager = region->getDimension().mVillageManager.get();
  if (!manager)
    return false;
  auto village =
      manager->getVillageByID(mce::UUID::fromString(sv(uuid))).lock();
  if (!village)
    return emit(nullptr, ctx, sink);
  Json dwellers = Json::array(), pois = Json::array();
  auto const &roles = village->mDwellers.get();
  for (size_t role = 0; role < roles.size(); ++role)
    for (auto const &[id, data] : roles[role])
      dwellers.push_back({{"actor", id.rawID},
                          {"role", role},
                          {"last_pos", coord(data.mLastSavedPosition.get())},
                          {"last_tick", data.mLastTicked->tickID}});
  auto add = [&](std::weak_ptr<POIInstance> const &weak, Json owner,
                 size_t slot) {
    if (auto poi = weak.lock())
      pois.push_back({{"pos", coord(poi->mPosition.get())},
                      {"kind", static_cast<int>(poi->mType)},
                      {"name", poi->mName->getString()},
                      {"owner", std::move(owner)},
                      {"slot", slot},
                      {"owner_count", poi->mOwnerCount},
                      {"capacity", poi->mOwnerCapacity},
                      {"radius", poi->mRadius},
                      {"weight", poi->mWeight}});
  };
  for (auto const &[owner, slots] : village->mClaimedPOIs.get())
    for (size_t i = 0; i < slots.size(); ++i)
      add(slots[i], owner.rawID, i);
  auto const &unclaimed = village->mUnclaimedPOIStacks.get();
  for (size_t i = 0; i < unclaimed.size(); ++i)
    for (auto const &poi : unclaimed[i])
      add(poi, nullptr, i);
  return emit({{"raid_bounds", bounds(village->mStaticRaidBounds.get())},
               {"dwellers", std::move(dwellers)},
               {"points_of_interest", std::move(pois)}},
              ctx, sink);
  PIER_API_GUARD_END
}

bool api_portal_records(void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level)
    return false;
  Json rows = Json::array();
  for (auto const &[dim, records] :
       level->getPortalForcer().mPortalRecords.get())
    for (auto const &r : records)
      rows.push_back({{"dimension", static_cast<int>(dim)},
                      {"pos", coord(r.mBaseBlockPos.get())},
                      {"span", r.mSpan},
                      {"x_step", r.mXInc},
                      {"z_step", r.mZInc}});
  return emit(rows, ctx, sink);
  PIER_API_GUARD_END
}

bool api_block_entities_in_box(int32_t dim, double minX, double minY,
                               double minZ, double maxX, double maxY,
                               double maxZ, void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto validAxis = [](double lo, double hi) {
    // The block source converts the floating corners to signed block
    // coordinates.
    return lo >= INT32_MIN && lo <= hi && hi <= INT32_MAX &&
           static_cast<double>(static_cast<float>(hi)) <= INT32_MAX;
  };
  if (!sink || !validAxis(minX, maxX) || !validAxis(minY, maxY) ||
      !validAxis(minZ, maxZ))
    return false;
  auto dimension = bridge::loadedDimension(dim, bridge::serverLevelReady());
  if (!dimension)
    return false;
  AABB box{{float(minX), float(minY), float(minZ)},
           {float(maxX), float(maxY), float(maxZ)}};
  std::vector<BlockActor *> actors;
  dimension->getBlockSourceFromMainChunkSource().fetchBlockEntities(box, actors,
                                                                    false);
  Json rows = Json::array();
  for (auto *actor : actors)
    if (actor)
      rows.push_back(coord(actor->getPosition()));
  return emit(rows, ctx, sink);
  PIER_API_GUARD_END
}

bool api_chunk_saved(int32_t dim, int32_t cx, int32_t cz, bool *saved) {
  PIER_API_GUARD_BEGIN
  auto *region = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!region || !saved)
    return false;
  auto *source = region->getDimension().mChunkSource.get();
  auto *storage = source ? source->mOwnedParent.get() : nullptr;
  if (!storage)
    return false;
  *saved = storage->isChunkSaved({cx, cz});
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.block_entities_in_box = &api_block_entities_in_box;
  api.chunk_saved = &api_chunk_saved;
  api.chunk_ticks = &api_chunk_ticks;
  api.chunk_structures = &api_chunk_structures;
  api.circuit_component = &api_circuit_component;
  api.chunk_circuits = &api_chunk_circuits;
  api.village_details = &api_village_details;
  api.portal_records = &api_portal_records;
}
[[maybe_unused]] spi::SlotPackReg registration{{"world-inspection", &fill}};
} // namespace
} // namespace pier::api_impl
