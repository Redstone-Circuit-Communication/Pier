/** Resolves chunk choices and prefetches block data while the chunk is
 * borrowed. */
#include "EngineAccess.h"
#include "EngineImage.h"
#include "mc/util/Random.h"
#include "mc/world/level/ILevel.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/BlockType.h"
#include "mc/world/level/block/registry/BlockTypeRegistry.h"
#include "mc/world/level/chunk/LevelChunk.h"
#include "mc/world/level/chunk/MainChunkSource.h"
#include "mc/world/level/chunk/SubChunk.h"
#include "mc/world/level/chunk/SubChunkStorage.h"
#include "mc/world/level/storage/GameRule.h"
#include "mc/world/level/storage/GameRules.h"
#include "pier/hooks/hook_events.h"
#include <array>
#include <atomic>
#include <climits>
#include <xmmintrin.h>

namespace pier::hooks::engine {
bool installPublisher();
namespace {
using ll::memory::HookPriority;
using ChunkMap = std::unordered_map<ChunkPos, std::weak_ptr<LevelChunk>>;
struct Choice {
  ChunkMap const &map;
  Random &rng;
};
size_t copyKeys(void *ctx, PierChunkPos *out, size_t capacity) {
  auto const &map = static_cast<Choice *>(ctx)->map;
  size_t i = 0;
  if (out)
    for (auto const &[pos, chunk] : map) {
      if (i == capacity)
        break;
      out[i++] = {pos.x, pos.z};
    }
  return map.size();
}
uint64_t nextIndex(void *ctx) {
  auto &choice = *static_cast<Choice *>(ctx);
  return choice.map.empty()
             ? 0
             : choice.rng.nextInt(static_cast<int>(choice.map.size()));
}
LL_TYPE_INSTANCE_HOOK(PickChunk, HookPriority::Normal, MainChunkSource,
                      &MainChunkSource::$getRandomChunk,
                      std::shared_ptr<LevelChunk>, Random &rng) {
  auto binding = listener(PIER_ENGINE_CHUNK_CHOICE);
  if (!binding)
    return origin(rng);
  auto *map = getChunkMap();
  if (!map || map->size() > INT_MAX)
    return origin(rng);
  Choice context{*map, rng};
  PierChunkChoice input{reinterpret_cast<uintptr_t>(this), map->size(),
                        &context, copyKeys, nextIndex};
  PierChunkSelection selected{};
  if (!notify(binding, &input, &selected) || selected.action == 0)
    return origin(rng);
  if (selected.action == 1)
    return {};
  if (selected.action != 2)
    return origin(rng);
  auto chunk = getExistingChunk({selected.position.x, selected.position.z});
  if (chunk && chunk->mLoadState->load() >= ChunkState::Loaded)
    return chunk;
  return {};
}
std::atomic<int> *tickSeed() {
  using namespace ll::literals;
  static auto *seed = []() -> std::atomic<int> * {
    auto *site = uniqueInstruction(
        "05 5F F3 6E 3C 87 05 ?? ?? ?? ?? 8B 05 ?? ?? ?? ?? C1 F8 02"_sig);
    if (!site)
      return nullptr;
    int32_t store, load;
    std::memcpy(&store, site + 7, 4);
    std::memcpy(&load, site + 13, 4);
    auto base = reinterpret_cast<uintptr_t>(site);
    auto addr = base + 17 + load;
    auto data = imageSection(".data");
    auto start = reinterpret_cast<uintptr_t>(data.data());
    if (addr != base + 11 + store || addr % alignof(std::atomic<int>) ||
        data.size() < 4 || addr < start || addr - start > data.size() - 4)
      return nullptr;
    return reinterpret_cast<std::atomic<int> *>(addr);
  }();
  return seed;
}
void prefetch(void *ctx, PierTickLocation const *positions, size_t count) {
  if (!positions || !count)
    return;
  auto const &layers = *static_cast<LevelChunk *>(ctx)->mSubChunks;
  std::array<SubChunk const *, 256> chunks;
  std::array<SubChunkStorage<Block> const *, 256> stores;
  std::array<Block const *, 256> blocks;
  std::array<uint16_t, 256> indices;
  size_t n = 0;
  for (size_t i = 0; i < std::min(count, chunks.size()); ++i) {
    auto [layer, index] = positions[i];
    if (layer >= layers.size() || index >= 4096)
      continue;
    chunks[n] = &layers[layer];
    indices[n++] = index;
    _mm_prefetch(
        reinterpret_cast<char const *>(&layers[layer].mBlocksReadPtr[0]),
        _MM_HINT_T0);
  }
  for (size_t i = 0; i < n; ++i) {
    stores[i] = chunks[i]->mBlocksReadPtr[0];
    if (stores[i])
      _mm_prefetch(reinterpret_cast<char const *>(stores[i]), _MM_HINT_T0);
  }
  for (size_t i = 0; i < n; ++i)
    blocks[i] = stores[i] ? &stores[i]->getElement(indices[i]) : nullptr;
  for (size_t i = 0; i < n; ++i)
    if (blocks[i])
      _mm_prefetch(reinterpret_cast<char const *>(
                       &blocks[i]->getBlockType().mEventManager),
                   _MM_HINT_T0);
}
void sample(LevelChunk &chunk, Subscription const &binding) {
  auto const &rules = *chunk.mLevel.getGameRules().mGameRules;
  auto key = static_cast<size_t>(GameRules::GameRulesIndex::RandomTickSpeed);
  if (key >= rules.size())
    return;
  auto speed = std::get_if<int>(&*rules[key].mValue);
  if (!speed || *speed <= 0)
    return;
  auto *registry = chunk.mLevel.getBlockTypeRegistry().get().get();
  if (!registry || !registry->mDirectAccessBlocks)
    return;
  auto *air = registry->mDirectAccessBlocks->mAirBlock.mDefaultState;
  if (!air)
    return;
  auto const &layers = *chunk.mSubChunks;
  for (auto i = layers.size(); i > 0; --i) {
    auto const &layer = layers[i - 1];
    auto *base = layer.mBlocksReadPtr[0];
    auto *extra = layer.mBlocksReadPtr[1];
    if (!base)
      return;
    if (base->isPaletteUniform(*air) &&
        (!extra || extra->isPaletteUniform(*air)))
      continue;
    PierRandomTickAccess input{
        static_cast<uint32_t>(tickSeed()->load(std::memory_order_relaxed)),
        static_cast<uint32_t>(i), static_cast<uint32_t>(*speed), &chunk,
        prefetch};
    notify(binding, &input);
    return;
  }
}
LL_TYPE_INSTANCE_HOOK(RandomTick, HookPriority::Normal, LevelChunk,
                      &LevelChunk::tickImpl, void, BlockSource &region,
                      Tick const &tick, std::function<void()> spawn) {
  auto binding = listener(PIER_ENGINE_RANDOM_TICKS);
  if (!binding)
    return origin(region, tick, std::move(spawn));
  origin(region, tick, [&] {
    if (spawn)
      spawn();
    sample(*this, binding);
  });
}
} // namespace
bool installChunks(int32_t point) {
  if (point == PIER_ENGINE_PUBLISHER)
    return installPublisher();
  if (point == PIER_ENGINE_CHUNK_CHOICE)
    return installHookSet<PickChunk>();
  return point == PIER_ENGINE_RANDOM_TICKS && tickSeed() &&
         installHookSet<RandomTick>();
}
} // namespace pier::hooks::engine
