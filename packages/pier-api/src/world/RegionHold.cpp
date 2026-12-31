/** RegionHold.cpp: refuses changes inside held boxes where they are made. The
 * hooks of UpdateGuard.cpp keep the blocks themselves from ticking; these stop
 * what reaches in from outside.
 */
#include "UpdateGuard.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include <typeinfo>
#include <variant>
#include <vector>

#include "ll/api/event/EventBus.h"
#include "ll/api/event/server/ServerStoppingEvent.h"
#include "ll/api/event/world/ServerLevelTickEvent.h"
#include "ll/api/memory/Hook.h"
#include "mc/deps/core/math/Vec3.h"
#include "mc/network/MinecraftPackets.h"
#include "mc/network/packet/BlockActorDataPacket.h"
#include "mc/network/packet/UpdateBlockPacket.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/ActorHurtResult.h"
#include "mc/world/actor/Hopper.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/gamemode/GameMode.h"
#include "mc/world/gamemode/InteractionResult.h"
#include "mc/world/level/BlockPos.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/Explosion.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/BlockChangeContext.h"
#include "mc/world/level/block/LiquidBlock.h"
#include "mc/world/level/block/actor/BlockActor.h"
#include "mc/world/level/block/actor/PistonBlockActor.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/dimension/DimensionType.h"
#include "pier/api/bridge.h"
#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/log.h"
#include "sdk/abi.h"

namespace pier::updates {
namespace {
using ll::memory::HookPriority;

/** A player's action running on this thread, and the cells it was refused.
 * The client has already shown the change, so it is told afterwards. */
struct Acting {
  Player &player;
  Acting *outer;
  std::vector<BlockPos> refused;
};
thread_local Acting *acting = nullptr;

struct ActingScope {
  Acting now;
  explicit ActingScope(Player &player) : now{player, acting, {}} {
    acting = &now;
  }
  ActingScope(ActingScope const &) = delete;
  ActingScope &operator=(ActingScope const &) = delete;
  ~ActingScope() {
    acting = now.outer;
    if (now.refused.empty())
      return;
    PIER_API_GUARD_BEGIN
    // A door or a bed went from the client's screen with both its halves.
    auto &region = now.player.getDimensionBlockSource();
    for (auto const &p : now.refused)
      for (BlockPos const &pos :
           {p, BlockPos{p.x + 1, p.y, p.z}, BlockPos{p.x - 1, p.y, p.z},
            BlockPos{p.x, p.y + 1, p.z}, BlockPos{p.x, p.y - 1, p.z},
            BlockPos{p.x, p.y, p.z + 1}, BlockPos{p.x, p.y, p.z - 1}})
        sendCell(region, pos);
    PIER_API_GUARD_END_VOID
  }
};

/** Commands, scripts and structure loads are edits someone asked for. Nothing
 * in a world makes them by itself. */
bool onPurpose(BlockChangeContext const &how) {
  auto const *source =
      std::get_if<StatelessBlockChangeContext>(&how.mContextSource.get());
  if (!source)
    return false;
  switch (*source) {
  case StatelessBlockChangeContext::Commands:
  case StatelessBlockChangeContext::Scripts:
  case StatelessBlockChangeContext::ScriptsPermutation:
  case StatelessBlockChangeContext::Structure:
    return true;
  default:
    return false;
  }
}

bool refuses(BlockSource &r, BlockPos const &pos,
             BlockChangeContext const *how = nullptr) {
  if (!holds.active())
    return false;
  auto const kind = holds.at(worldOf(r), pos.x, pos.y, pos.z);
  if (!kind || mayEdit(*kind) ||
      (*kind == HoldKind::Freeze && how && onPurpose(*how)))
    return false;
  if (acting && acting->refused.size() < 64)
    acting->refused.push_back(pos);
  return true;
}
/** For changes no player makes directly. */
bool still(BlockSource &r, BlockPos const &pos) {
  return holds.active() && holds.covers(worldOf(r), pos.x, pos.y, pos.z);
}

// Block writes. The virtual one forwards to the one that takes a block entity,
// and either can be called directly, so both ask.
using SetBlock = bool (BlockSource::*)(BlockPos const &, Block const &, int,
                                       std::shared_ptr<BlockActor>,
                                       ActorBlockSyncMessage const *,
                                       BlockChangeContext const &);
LL_TYPE_INSTANCE_HOOK(HoldSet, HookPriority::High, BlockSource,
                      &BlockSource::$setBlock, bool, BlockPos const &pos,
                      Block const &block, int flags,
                      ActorBlockSyncMessage const *sync,
                      BlockChangeContext const &how) {
  return !refuses(*this, pos, &how) && origin(pos, block, flags, sync, how);
}
LL_TYPE_INSTANCE_HOOK(HoldSetEntity, HookPriority::High, BlockSource,
                      static_cast<SetBlock>(&BlockSource::setBlock), bool,
                      BlockPos const &pos, Block const &block, int flags,
                      std::shared_ptr<BlockActor> entity,
                      ActorBlockSyncMessage const *sync,
                      BlockChangeContext const &how) {
  return !refuses(*this, pos, &how) &&
         origin(pos, block, flags, std::move(entity), sync, how);
}
LL_TYPE_INSTANCE_HOOK(HoldRetain, HookPriority::High, BlockSource,
                      &BlockSource::setBlockAndRetainCompatibleBlockActor, bool,
                      BlockPos const &pos, Block const &block, int flags) {
  return !refuses(*this, pos) && origin(pos, block, flags);
}
LL_TYPE_INSTANCE_HOOK(HoldExtra, HookPriority::High, BlockSource,
                      &BlockSource::$setExtraBlock, bool, BlockPos const &pos,
                      Block const &block, int flags) {
  return !refuses(*this, pos) && origin(pos, block, flags);
}
LL_TYPE_INSTANCE_HOOK(HoldRemove, HookPriority::High, BlockSource,
                      &BlockSource::$removeBlock, bool, BlockPos const &pos,
                      BlockChangeContext const &how) {
  return !refuses(*this, pos, &how) && origin(pos, how);
}

// Refusing single cells of these would tear them in half, so the whole step is
// refused when it reaches into a box.
LL_TYPE_INSTANCE_HOOK(HoldLiquid, HookPriority::High, LiquidBlock,
                      &LiquidBlock::_trySpreadTo, void, BlockSource &region,
                      BlockPos const &pos, int neighbor, BlockPos const &from,
                      uchar direction) {
  if (!still(region, pos))
    origin(region, pos, neighbor, from, direction);
}
LL_TYPE_INSTANCE_HOOK(HoldPiston, HookPriority::High, PistonBlockActor,
                      &PistonBlockActor::_checkAttachedBlocks, bool,
                      BlockSource &region) {
  // The engine lists what would move first; false is its own answer for a
  // piston that cannot.
  if (!origin(region))
    return false;
  if (!holds.active())
    return true;
  auto const world = worldOf(region);
  auto const step = getFacingDir(region);
  auto covers = [&](BlockPos const &p, int by) {
    return holds.covers(world, p.x + step.x * by, p.y + step.y * by,
                        p.z + step.z * by);
  };
  // A piston at rest pushes ahead, one that is out pulls back. The arm is in
  // the cell ahead either way.
  int const way = mProgress < 0.5f ? 1 : -1;
  auto moves = [&](BlockPos const &p) {
    return covers(p, 0) || covers(p, way);
  };
  return !covers(mPosition.get(), 1) &&
         std::ranges::none_of(mAttachedBlocks.get(), moves) &&
         std::ranges::none_of(mBreakBlocks.get(),
                              [&](BlockPos const &p) { return covers(p, 0); });
}
LL_TYPE_INSTANCE_HOOK(HoldExplosion, HookPriority::High, Explosion,
                      &Explosion::explode, bool, IRandom &random) {
  // The blocks and their drops are settled inside the call. One that reaches a
  // box still hurts and pushes; it breaks and lights nothing, there or beside.
  if (holds.active()) {
    auto const &at = mPos.get();
    auto const reach = mRadius * 2.f + 1.f;
    if (std::isfinite(reach) && reach < 1024.f && std::abs(at.x) < 3e7f &&
        std::abs(at.y) < 3e7f && std::abs(at.z) < 3e7f) {
      auto cell = [](float v) { return static_cast<int>(std::floor(v)); };
      Box const blast{
          {cell(at.x - reach), cell(at.y - reach), cell(at.z - reach)},
          {cell(at.x + reach), cell(at.y + reach), cell(at.z + reach)}};
      if (holds.meets(worldOf(mRegion), blast))
        mBreaking = mFire = mCanToggleBlocks = false;
    }
  }
  return origin(random);
}
// A hopper outside finds no container inside. Held hoppers do not tick.
LL_TYPE_INSTANCE_HOOK(HoldHopper, HookPriority::High, Hopper,
                      &Hopper::_getContainerInBlock, Container *,
                      BlockSource &region, Vec3 const &pos) {
  return still(region, BlockPos{pos}) ? nullptr : origin(region, pos);
}
LL_TYPE_INSTANCE_HOOK(HoldHurt, HookPriority::High, Actor, &Actor::hurt,
                      ActorHurtResult, ActorDamageSource const &source,
                      float damage, HurtParameters const &how) {
  if (auto const kind = holdOf(*this); kind && !mayEdit(*kind))
    return ActorHurtResult{};
  return origin(source, damage, how);
}

// Everything a player does with their own hands runs inside one of these.
LL_TYPE_INSTANCE_HOOK(ActUseOn, HookPriority::High, GameMode,
                      &GameMode::$useItemOn, InteractionResult, ItemStack &item,
                      BlockPos const &at, uchar face, Vec3 const &hit,
                      HandSlot hand, Block const *target, bool first) {
  ActingScope scope{mPlayer};
  return origin(item, at, face, hit, hand, target, first);
}
LL_TYPE_INSTANCE_HOOK(ActUse, HookPriority::High, GameMode, &GameMode::$useItem,
                      bool, ItemStack &item, HandSlot hand) {
  ActingScope scope{mPlayer};
  return origin(item, hand);
}
LL_TYPE_INSTANCE_HOOK(ActDestroy, HookPriority::High, GameMode,
                      &GameMode::$destroyBlock, bool, BlockPos const &pos,
                      uchar face) {
  ActingScope scope{mPlayer};
  return origin(pos, face);
}
LL_TYPE_INSTANCE_HOOK(ActCreativeDestroy, HookPriority::High, GameMode,
                      &GameMode::_creativeDestroyBlock, bool,
                      BlockPos const &pos, uchar face) {
  ActingScope scope{mPlayer};
  return origin(pos, face);
}
LL_TYPE_INSTANCE_HOOK(ActAttack, HookPriority::High, GameMode,
                      &GameMode::$attack, bool, Actor &entity,
                      Vec3 const &hit) {
  ActingScope scope{mPlayer};
  return origin(entity, hit);
}
LL_TYPE_INSTANCE_HOOK(ActInteract, HookPriority::High, GameMode,
                      &GameMode::$interact, bool, Actor &entity,
                      Vec3 const &where, HandSlot hand) {
  ActingScope scope{mPlayer};
  return origin(entity, where, hand);
}

template <class First, class... Rest> bool attach() {
  if (auto code = First::hook(); code != 0) {
    hostLogger().error("[region-hold] hook {} failed ({})",
                       typeid(First).name(), code);
    return false;
  }
  if constexpr (sizeof...(Rest) != 0) {
    if (!attach<Rest...>()) {
      First::unhook();
      return false;
    }
  }
  return true;
}
} // namespace

std::optional<HoldKind> holdOf(Actor &actor) {
  if (!holds.active() || actor.isPlayer())
    return {};
  auto const &at = actor.getPosition();
  constexpr float edge = 3e7f; // Past the world border; also false for NaN.
  if (!(std::abs(at.x) < edge && std::abs(at.y) < edge &&
        std::abs(at.z) < edge))
    return {};
  auto const kind =
      holds.at({&actor.getLevel(), static_cast<int>(actor.getDimensionId())},
               static_cast<int>(std::floor(at.x)),
               static_cast<int>(std::floor(at.y)),
               static_cast<int>(std::floor(at.z)));
  // What a player rides stays theirs to move.
  return kind && actor.hasPlayerPassenger() ? std::nullopt : kind;
}

bool mayEdit(HoldKind kind) {
  return OwnEdit::active() || (kind == HoldKind::Freeze && acting);
}

WorldKey worldOf(BlockSource &r) {
  return {&r.getLevel(), static_cast<int>(r.getDimensionId())};
}

void sendCell(BlockSource &region, BlockPos const &pos) {
  auto &dimension = region.getDimension();
  auto packet = MinecraftPackets::createPacket(MinecraftPacketIds::UpdateBlock);
  if (!packet)
    return;
  auto &update = static_cast<UpdateBlockPacket &>(*packet);
  update.mPos = pos;
  update.mUpdateFlags = 3; // neighbors and network, as the engine sends it
  for (uint layer : {0u, 1u}) {
    auto const &block =
        layer ? region.getExtraBlock(pos) : region.getBlock(pos);
    update.mLayer = layer;
    update.mRuntimeId = block.mNetworkId;
    dimension.sendPacketForPosition(pos, update, nullptr);
  }
  if (auto *entity = region.getBlockEntity(pos))
    if (auto data = entity->_getUpdatePacket(region))
      dimension.sendPacketForPosition(pos, *data, nullptr);
}

namespace {
void onTick(ll::event::ServerLevelTickEvent &) {
  PIER_API_GUARD_BEGIN
  if (!holds.active())
    return;
  auto *level = bridge::serverLevelReady();
  holds.letGo([&](Hold const &h) {
    auto dimension = level == h.world.level
                         ? bridge::loadedDimension(h.world.dimension, level)
                         : nullptr;
    return !dimension || dimension->mCircuitSystemTickRate == h.phase;
  });
  PIER_API_GUARD_END_VOID
}
} // namespace

bool installHoldHooks() {
  static bool const ready = [] {
    if (!attach<HoldSet, HoldSetEntity, HoldRetain, HoldExtra, HoldRemove,
                HoldLiquid, HoldPiston, HoldExplosion, HoldHopper, HoldHurt,
                ActUseOn, ActUse, ActDestroy, ActCreativeDestroy, ActAttack,
                ActInteract>())
      return false;
    // Levels are told apart by address, and the next world can get the same.
    auto &bus = ll::event::EventBus::getInstance();
    return bus.emplaceListener<ll::event::ServerStoppingEvent>(
               [](auto &) { holds.clear(); }) != nullptr &&
           bus.emplaceListener<ll::event::ServerLevelTickEvent>(&onTick) !=
               nullptr;
  }();
  return ready;
}
} // namespace pier::updates

namespace pier::api_impl {
namespace {
using namespace pier::updates;
constexpr int32_t kLongestSide = 1024;

uint64_t api_region_hold(PierModHandle mod, int32_t dim, int32_t minX,
                         int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY,
                         int32_t maxZ) {
  PIER_API_GUARD_BEGIN
  auto *owner = asMod(mod);
  auto *level = bridge::serverLevelReady();
  Box const box{{minX, minY, minZ}, {maxX, maxY, maxZ}};
  for (size_t i = 0; i < 3; ++i)
    if (box.lo[i] > box.hi[i] ||
        int64_t{box.hi[i]} - box.lo[i] >= kLongestSide)
      return 0;
  if (!owner || owner->unloading.load() || !level)
    return 0;
  auto *region = bridge::blockSourceOf(dim, level);
  if (!region || !installHooks())
    return 0;
  auto &dimension = region->getDimension();
  return holds.add({owner, worldOf(*region), dimension.mCircuitSystem.get(),
                    box, HoldKind::Freeze, dimension.mCircuitSystemTickRate});
  PIER_API_GUARD_END
}

bool api_region_release(PierModHandle mod, uint64_t hold) {
  PIER_API_GUARD_BEGIN
  auto *owner = asMod(mod);
  return owner && holds.end(owner, hold);
  PIER_API_GUARD_END
}

void teardown(HostedMod *owner) { holds.release(owner); }

void fill(PierApi &api) {
  api.region_hold = &api_region_hold;
  api.region_release = &api_region_release;
}
[[maybe_unused]] spi::SlotPackReg reg{{"region-hold", &fill}};
[[maybe_unused]] spi::TeardownReg cleanup{{36, "region-hold", &teardown}};
} // namespace
} // namespace pier::api_impl
