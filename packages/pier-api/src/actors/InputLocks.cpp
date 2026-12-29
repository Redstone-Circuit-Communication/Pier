/** actors/InputLocks.cpp: which of a player's own inputs the server has locked.
 *
 * The locks are a component of the player on the server, the one
 * /inputpermission and the script API's inputPermissions write, and the client
 * is told in a packet. The engine's setter is not exported, so both sets of the
 * component are written here: the locked categories, and the inputs they add up
 * to.
 */
#include <cstdint>

#include "mc/deps/ecs/gamerefs_entity/EntityContext.h"
#include "mc/entity/components/ClientInputLockComponent.h"
#include "mc/entity/components/ClientInputLockType.h"
#include "mc/entity/enums/ClientInputLockCategory.h"
#include "mc/network/MinecraftPacketIds.h"
#include "mc/network/MinecraftPackets.h"
#include "mc/network/packet/UpdateClientInputLocksPacket.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/level/Level.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "player_shared.h"

namespace pier::api_impl {
namespace {
using Category = ClientInputLockCategory;
using Input = ClientInputLockType;

static_assert(PIER_INPUT_CAMERA == static_cast<int>(Category::Camera));
static_assert(PIER_INPUT_JUMP == static_cast<int>(Category::Jump));
static_assert(PIER_INPUT_MOVE_RIGHT == static_cast<int>(Category::MoveRight));

constexpr uint32_t bit(Input input) {
  return 1u << static_cast<uint32_t>(input);
}

/** The inputs a category stands for, as Mojang documents them for
 * InputPermissionCategory; 0 for a value that is no category. */
constexpr uint32_t inputsOf(int32_t category) {
  switch (category) {
  case PIER_INPUT_CAMERA:
    return bit(Input::FreeLook);
  case PIER_INPUT_MOVEMENT:
    return bit(Input::Move) | bit(Input::Jump) | bit(Input::Sneak) |
           bit(Input::Mount) | bit(Input::Dismount);
  case PIER_INPUT_LATERAL_MOVEMENT:
    return bit(Input::Move);
  case PIER_INPUT_SNEAK:
    return bit(Input::Sneak);
  case PIER_INPUT_JUMP:
    return bit(Input::Jump);
  case PIER_INPUT_MOUNT:
    return bit(Input::Mount);
  case PIER_INPUT_DISMOUNT:
    return bit(Input::Dismount);
  case PIER_INPUT_MOVE_FORWARD:
    return bit(Input::MoveForward);
  case PIER_INPUT_MOVE_BACKWARD:
    return bit(Input::MoveBackward);
  case PIER_INPUT_MOVE_LEFT:
    return bit(Input::MoveLeft);
  case PIER_INPUT_MOVE_RIGHT:
    return bit(Input::MoveRight);
  default:
    return 0;
  }
}

/** The locked categories, bit n for category n: what the packet carries. */
uint32_t bitsOf(ClientInputLockComponent const &locks) {
  uint32_t bits = 0;
  for (int32_t c = 0; c < static_cast<int32_t>(Category::Count); ++c) {
    if (locks.mActiveCategories->contains(static_cast<Category>(c)))
      bits |= 1u << c;
  }
  return bits;
}

bool api_player_set_input_lock(PierPlayerSel sel, int32_t category,
                               bool locked) {
  PIER_API_GUARD_BEGIN
  auto *player = bridge::resolvePlayer(sel, bridge::serverLevelReady());
  if (!player || inputsOf(category) == 0)
    return false;
  // A player nothing was ever locked for may not have the component yet.
  auto &locks =
      player->getEntityContext().getOrAddComponent<ClientInputLockComponent>();
  locks.mActiveCategories->mContainer.set(static_cast<size_t>(category),
                                          locked);
  // From the start and not only what this category adds or frees: two of them
  // can stand for the same input, and it stays locked while one of them is.
  uint32_t const categories = bitsOf(locks);
  uint32_t inputs = 0;
  for (int32_t c = 0; c < static_cast<int32_t>(Category::Count); ++c) {
    if ((categories & (1u << c)) != 0)
      inputs |= inputsOf(c);
  }
  for (uint32_t i = 0; i < static_cast<uint32_t>(Input::Count); ++i)
    locks.mClientInputLocks->mContainer.set(i, (inputs & (1u << i)) != 0);

  auto packet = MinecraftPackets::createPacket(
      MinecraftPacketIds::PlayerClientInputPermissions);
  if (!packet)
    return false;
  auto &update = static_cast<UpdateClientInputLocksPacket &>(*packet);
  update.mInputLockComponentData = categories;
  update.sendTo(*player);
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.player_set_input_lock = &api_player_set_input_lock;
}
[[maybe_unused]] spi::SlotPackReg reg{{"input-locks", &fill}};
} // namespace

uint32_t inputLocks(Player &player) {
  auto locks =
      player.getEntityContext().tryGetComponent<ClientInputLockComponent>();
  // Without the component nothing of this player is locked.
  return locks ? bitsOf(*locks) : 0;
}
} // namespace pier::api_impl
