/** Enumerates and releases actor trackers in the current level's saved maps. */
#ifndef PIER_BUILD_CLIENT
#include "mc/server/ServerLevel.h"
#include "mc/world/level/MapDataManager.h"
#include "mc/world/level/saveddata/maps/MapItemSavedData.h"
#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/str.h"
#include <nlohmann/json.hpp>
#include <thread>

namespace pier::api_impl {
namespace {
bool api_map_entity_trackers(void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *level = static_cast<ServerLevel *>(bridge::serverLevelReady());
  if (!level)
    return false;
  auto entries = nlohmann::json::array();
  for (auto const &[id, data] : *level->_getMapDataManager().mMapData) {
    if (!data)
      continue;
    for (auto const &tracker : *data->mTrackedEntities) {
      if (tracker &&
          tracker->mUniqueId->type == MapItemTrackedActor::Type::Entity)
        entries.push_back({id.rawID, tracker->mUniqueId->keyEntityId->rawID});
    }
  }
  auto text = entries.dump();
  sink(ctx, ps(text));
  return true;
  PIER_API_GUARD_END
}
int64_t api_map_remove_entity_trackers(PierActorId actor, bool single,
                                       int64_t mapId) {
  PIER_API_GUARD_BEGIN
  auto *level = static_cast<ServerLevel *>(bridge::serverLevelReady());
  if (!level)
    return -1;
  int64_t count = 0;
  std::vector<MapItemTrackedActor::UniqueId> keys;
  for (auto &[id, data] : *level->_getMapDataManager().mMapData) {
    if (!data || (single && id.rawID != mapId))
      continue;
    keys.clear();
    for (auto const &tracker : *data->mTrackedEntities) {
      if (!tracker)
        continue;
      auto const &key = *tracker->mUniqueId;
      if (key.type == MapItemTrackedActor::Type::Entity &&
          key.keyEntityId->rawID == actor)
        keys.push_back(key);
    }
    for (auto const &key : keys)
      data->_removeTrackedMapEntity(key);
    count += static_cast<int64_t>(keys.size());
  }
  return count;
  PIER_API_GUARD_END_VAL(-1)
}
void fill(PierApi &api) {
  api.map_entity_trackers = &api_map_entity_trackers;
  api.map_remove_entity_trackers = &api_map_remove_entity_trackers;
}
[[maybe_unused]] spi::SlotPackReg slots{{"map-trackers", &fill}};
} // namespace
} // namespace pier::api_impl
#endif
