/** actors/Equipment.cpp: the stack in one of the equipment slots the ABI
 * numbers. */
#include <cmath>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "magic_enum.hpp"
#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/core/string/HashedString.h"
#include "mc/deps/nbt/CompoundTagVariant.h"
#include "mc/deps/shared_types/legacy/EquipmentSlot.h"
#include "mc/deps/shared_types/legacy/actor/ArmorSlot.h"
#include "mc/entity/components_json_legacy/NavigationComponent.h"
#include "mc/network/NetworkIdentifier.h"
#include "mc/network/NetworkPeer.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/ActorFlags.h"
#include "mc/world/actor/player/Inventory.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/actor/provider/SynchedActorDataAccess.h"
#include "mc/world/effect/MobEffectIds.h"
#include "mc/world/effect/MobEffectInstance.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/item/enchanting/EnchantmentInstance.h"
#include "mc/world/item/enchanting/ItemEnchants.h"
#include "mc/world/level/BlockPos.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/ChunkPos.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/PlayerSleepStatus.h"
#include "mc/world/level/biome/Biome.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/BlockChangeContext.h"
#include "mc/world/level/block/states/BlockState.h"
#include "mc/world/level/chunk/LevelChunkTag.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/pathfinder/Path.h"
#include "mc/world/level/storage/LevelStorage.h"
#include "mc/world/level/storage/db_helpers/Category.h"
#include "mc/world/phys/AABB.h"

#include "sdk/abi.h"

#include "equipment.h"
#include "pier/api/bridge.h"
#include "pier/support/guard.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {

/** The stack in one of the six slots this ABI numbers 0..5.
 *
 *  Actor::getEquippedSlot took the whole EquipmentSlot vocabulary and is
 * inlined away in 26.32. The three accessors that survive cover exactly the six
 * the ABI exposes, so the mapping is written out rather than the vocabulary
 * rebuilt. An index outside 0..5 is the caller's error and yields the empty
 * stack the main hand reports for an empty hand. */
ItemStack const &equippedSlot(Actor &a, int slot) {
  using Armor = ::SharedTypes::Legacy::ArmorSlot;
  switch (slot) {
  case 1:
    return a.getOffhandSlot();
  case 2:
    return a.getArmor(Armor::Head);
  case 3:
    return a.getArmor(Armor::Torso);
  case 4:
    return a.getArmor(Armor::Legs);
  case 5:
    return a.getArmor(Armor::Feet);
  default:
    return a.getCarriedItem();
  }
}

} // namespace pier::api_impl
