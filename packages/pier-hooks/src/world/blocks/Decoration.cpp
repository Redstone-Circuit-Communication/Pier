/** Copies feature placements from world-generation workers for server-thread
 * readers. */
#include "ll/api/base/ScopedValue.h"
#include "ll/api/memory/Hook.h"
#include "mc/deps/core/math/Random.h"
#include "mc/util/Random.h"
#include "mc/world/Facing.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/IBlockWorldGenAPI.h"
#include "mc/world/level/ILevel.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/ChorusFlowerBlock.h"
#include "mc/world/level/chunk/ChunkViewSource.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/levelgen/feature/EndGatewayFeature.h"
#include "mc/world/level/levelgen/feature/EndIslandFeature.h"
#include "mc/world/level/levelgen/feature/GlowStoneFeature.h"
#include "mc/world/level/levelgen/feature/MushroomFeature.h"
#include "mc/world/level/levelgen/feature/NetherFireFeature.h"
#include "mc/world/level/levelgen/feature/NetherSpringFeature.h"
#include "mc/world/level/levelgen/feature/NoSurfaceOreFeature.h"
#include "mc/world/level/levelgen/feature/OreFeature.h"
#include "mc/world/level/levelgen/v1/NetherGenerator.h"
#include "mc/world/level/levelgen/v1/TheEndGenerator.h"
#include "nlohmann/json.hpp"
#include "pier/hooks/hook_events.h"
#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/str.h"
#include <atomic>
#include <map>
#include <mutex>
#include <optional>
#include <vector>

namespace pier::hooks {
namespace {
using Json = nlohmann::json;
using Batch = std::shared_ptr<Json const>;
constexpr size_t maxPendingPasses = 4096;
struct Reader {
  uint64_t since;
  bool bounded;
  std::vector<Batch> pending;
  bool overflow = false;
};
std::map<HostedMod *, Reader> readers;
std::mutex readersMutex;
std::atomic<uint64_t> epoch = 0;
std::atomic<bool> recording = false;
struct Pass {
  ChunkPos origin;
  Json features = Json::array();
  bool inChorus = false;
};
thread_local Pass *current = nullptr;
Json xyz(BlockPos p) { return {p.x, p.y, p.z}; }
Json &placement(char const *kind, BlockPos pos) {
  return current->features.emplace_back(
      Json{{"kind", kind}, {"pos", xyz(pos)}});
}

template <class F> bool withPass(ChunkViewSource &view, int dim, F process) {
  if (!recording.load(std::memory_order_acquire) || !view.mDimension ||
      view.mDimension->mLevel.isClientSide())
    return process();
  uint64_t start = epoch.load(std::memory_order_acquire);
  auto &box = view.mArea->mChunkDataBox;
  ChunkPos chunk;
  {
    std::shared_lock lock(box.mMutex);
    auto min = box.mContent.mBounds.mMin.get();
    chunk = {min.x + 1, min.z + 1};
  }
  auto *storage = view.mDimension && view.mDimension->mChunkSource
                      ? view.mDimension->mChunkSource->mOwnedParent.get()
                      : nullptr;
  if (!storage)
    return process();
  std::array<bool, 9> saved{};
  for (int dz = -1; dz <= 1; ++dz)
    for (int dx = -1; dx <= 1; ++dx)
      saved[(dz + 1) * 3 + dx + 1] =
          storage->isChunkSaved({chunk.x + dx, chunk.z + dz});
  Pass pass{chunk};
  bool result;
  {
    ll::ScopedValue scope(current, &pass);
    result = process();
  }
  auto batch =
      std::make_shared<Json>(Json{{"dim", dim},
                                  {"chunk", {chunk.x, chunk.z}},
                                  {"saved", saved},
                                  {"completed", result},
                                  {"features", std::move(pass.features)}});
  std::lock_guard lock(readersMutex);
  for (auto &[owner, reader] : readers) {
    if (reader.since > start || reader.overflow)
      continue;
    if (reader.bounded && reader.pending.size() == maxPendingPasses) {
      reader.overflow = true;
      continue;
    }
    reader.pending.push_back(batch);
  }
  return result;
}
LL_TYPE_INSTANCE_HOOK(NetherPass, ll::memory::HookPriority::Normal,
                      NetherGenerator,
                      &NetherGenerator::$decorationPostProcessChunk, bool,
                      ChunkViewSource &view) {
  return withPass(view, 1, [&] { return origin(view); });
}
LL_TYPE_INSTANCE_HOOK(EndPass, ll::memory::HookPriority::Normal,
                      TheEndGenerator,
                      &TheEndGenerator::$decorationPostProcessChunk, bool,
                      ChunkViewSource &view) {
  return withPass(view, 2, [&] { return origin(view); });
}

LL_TYPE_INSTANCE_HOOK(SpringPlacement, ll::memory::HookPriority::Normal,
                      NetherSpringFeature, &NetherSpringFeature::$place, bool,
                      BlockSource &region, BlockPos const &pos, Random &rng) {
  if (current)
    placement("spring", pos);
  return origin(region, pos, rng);
}
LL_TYPE_INSTANCE_HOOK(FirePlacement, ll::memory::HookPriority::Normal,
                      NetherFireFeature, &NetherFireFeature::$place, bool,
                      BlockSource &region, BlockPos const &pos, Random &rng) {
  if (current)
    placement("fire", pos);
  return origin(region, pos, rng);
}
LL_TYPE_INSTANCE_HOOK(GatewayPlacement, ll::memory::HookPriority::Normal,
                      EndGatewayFeature, &EndGatewayFeature::$place, bool,
                      BlockSource &region, BlockPos const &pos, Random &rng) {
  if (current)
    placement("end_gateway", pos);
  return origin(region, pos, rng);
}
LL_TYPE_INSTANCE_HOOK(GlowPlacement, ll::memory::HookPriority::Normal,
                      GlowStoneFeature, &GlowStoneFeature::$place, bool,
                      BlockSource &region, BlockPos const &pos, Random &rng) {
  if (current) {
    auto &e = placement("glowstone", pos);
    e["at"] = region.getBlock(pos).getTypeName();
    e["above"] = region.getBlock(pos + BlockPos{0, 1, 0}).getTypeName();
  }
  return origin(region, pos, rng);
}
LL_TYPE_INSTANCE_HOOK(MushroomPlacement, ll::memory::HookPriority::Normal,
                      MushroomFeature, &MushroomFeature::$place, bool,
                      BlockSource &region, BlockPos const &pos, Random &rng) {
  if (current)
    placement("mushroom", pos)["block"] = mMushroomBlock.getTypeName();
  return origin(region, pos, rng);
}
LL_TYPE_INSTANCE_HOOK(OrePlacement, ll::memory::HookPriority::Normal,
                      OreFeature, &OreFeature::$place, std::optional<BlockPos>,
                      IFeature::PlacementContext const &ctx) {
  if (current && !mReplaceRules->empty())
    placement("ore", ctx.mPos.get())["block"] =
        mReplaceRules->front().mBlock->getBlockOrUnknownBlock().getTypeName();
  return origin(ctx);
}
LL_TYPE_INSTANCE_HOOK(IslandPlacement, ll::memory::HookPriority::Normal,
                      EndIslandFeature, &EndIslandFeature::$place, bool,
                      BlockSource &region, BlockPos const &pos, Random &rng) {
  if (current) {
    auto copy = rng.mRandom->mObject;
    auto &radii = placement("end_island", pos)["layer_radii"] = Json::array();
    // The game's own steps, a random half more or less each time.
    for (float r = 4.0f + static_cast<float>(copy.nextInt(3)); r > 0.5f;
         r -= 0.5f + static_cast<float>(copy.nextInt(2)))
      radii.push_back(r);
  }
  return origin(region, pos, rng);
}
LL_TYPE_STATIC_HOOK(ChorusPlacement, ll::memory::HookPriority::Normal,
                    ChorusFlowerBlock, &ChorusFlowerBlock::_growTreeRecursive,
                    void, BlockSource &region, BlockPos const &pos,
                    BlockPos const &root, Random &rng, int spread, int depth) {
  if (!current || current->inChorus)
    return origin(region, pos, root, rng, spread, depth);
  placement("chorus", pos)["root"] = xyz(root);
  ll::ScopedValue scope(current->inChorus, true);
  origin(region, pos, root, rng, spread, depth);
}
LL_TYPE_INSTANCE_HOOK(ScatterPlacement, ll::memory::HookPriority::Normal,
                      NoSurfaceOreFeature, &NoSurfaceOreFeature::$place,
                      std::optional<BlockPos>,
                      IFeature::PlacementContext const &ctx) {
  if (current) {
    auto &entry = placement("scattered_ore", ctx.mPos.get());
    auto &samples = entry["samples"] = Json::array();
    auto *block = mPlaceBlock->tryGetBlock();
    if (block) {
      entry["block"] = block->getTypeName();
      auto copy = ctx.mRandom.mRandom->mObject;
      int lo = mCount->rangeMin, hi = mCount->rangeMax;
      int count = lo + (hi > lo ? copy.nextInt(hi - lo) : 0);
      for (int i = 0; i < count; ++i) {
        BlockPos candidate = ctx.mPos.get();
        for (int step = 0; step < 2 * i; ++step)
          candidate += Facing::DIRECTION()[copy.nextInt(6)];
        auto delta = candidate - ctx.mPos.get();
        if (delta.x * delta.x + delta.y * delta.y + delta.z * delta.z > 36)
          continue;
        auto target = ChunkPos(candidate);
        auto rel = current->origin - target;
        auto lookup = candidate + BlockPos{rel.x, 0, rel.z};
        bool solid = ChunkPos(lookup) == current->origin &&
                     !ctx.mTarget.getBlock(lookup).isAir();
        samples.push_back(
            {{"pos", xyz(candidate)}, {"neighbor_test_solid", solid}});
      }
    }
  }
  return origin(ctx);
}

bool install() {
  return installHookSet<NetherPass, EndPass, SpringPlacement, FirePlacement,
                        GatewayPlacement, GlowPlacement, MushroomPlacement,
                        OrePlacement, IslandPlacement, ChorusPlacement,
                        ScatterPlacement>();
}
void teardown(HostedMod *owner) {
  std::lock_guard lock(readersMutex);
  readers.erase(owner);
  recording.store(!readers.empty(), std::memory_order_release);
}
bool startWatch(PierModHandle mod, bool bounded) {
  if (!mod || !install())
    return false;
  std::lock_guard lock(readersMutex);
  if (readers.contains(asMod(mod)))
    return false;
  readers.try_emplace(asMod(mod), Reader{++epoch, bounded, {}});
  recording.store(true, std::memory_order_release);
  return true;
}
bool api_decoration_watch(PierModHandle mod, bool enable) {
  PIER_API_GUARD_BEGIN
  if (enable)
    return startWatch(mod, true);
  if (!mod)
    return false;
  teardown(asMod(mod));
  return true;
  PIER_API_GUARD_END
}
bool api_decoration_watch_all(PierModHandle mod) {
  PIER_API_GUARD_BEGIN
  return startWatch(mod, false);
  PIER_API_GUARD_END
}
bool api_decoration_take(PierModHandle mod, void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  std::vector<Batch> pending;
  bool overflow;
  {
    std::lock_guard lock(readersMutex);
    auto it = readers.find(asMod(mod));
    if (it == readers.end())
      return false;
    pending.swap(it->second.pending);
    overflow = std::exchange(it->second.overflow, false);
  }
  if (overflow)
    return false;
  std::string text = "[";
  for (auto const &batch : pending) {
    if (text.size() > 1)
      text += ',';
    text += batch->dump();
  }
  text += ']';
  sink(ctx, ps(text));
  return true;
  PIER_API_GUARD_END
}
void fill(PierApi &api) {
  api.decoration_watch = &api_decoration_watch;
  api.decoration_watch_all = &api_decoration_watch_all;
  api.decoration_take = &api_decoration_take;
}
[[maybe_unused]] spi::SlotPackReg slots{{"decoration", &fill}};
[[maybe_unused]] spi::TeardownReg cleanup{{35, "decoration", &teardown}};
} // namespace
} // namespace pier::hooks
