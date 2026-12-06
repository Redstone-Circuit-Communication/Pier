/** WorldSnapshot.h: common loaded-chunk lookup and synchronous JSON replies. */
#pragma once
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/chunk/ChunkState.h"
#include "mc/world/level/chunk/LevelChunk.h"
#include "nlohmann/json.hpp"
#include "pier/support/str.h"

namespace pier::api_impl::snapshot {
using Json = nlohmann::json;
// The sink may call back into the game. Finish copying live engine data before
// invoking it.
inline bool emit(Json const &value, void *ctx, PierStrSink sink) {
  auto text = value.dump();
  sink(ctx, ps(text));
  return true;
}

inline LevelChunk *loadedChunk(BlockSource &region, ChunkPos pos) {
  if (pos.x < INT32_MIN / 16 || pos.x > INT32_MAX / 16 ||
      pos.z < INT32_MIN / 16 || pos.z > INT32_MAX / 16)
    return nullptr;
  auto *chunk = region.getChunk(pos);
  return chunk && chunk->mLoadState->load() == ChunkState::Loaded ? chunk
                                                                  : nullptr;
}

} // namespace pier::api_impl::snapshot
