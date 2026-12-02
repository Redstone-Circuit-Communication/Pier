/** protect/ArmorStandEvent.cpp: a player swapping equipment with an armor stand.
 * An armor stand is a hole in protection: it is not a container, so
 * PlayerOpenContainerEvent does not see it, and not a block, so block protection does not
 * cover it, while one right click moves a whole set of equipment onto the player. On a
 * server that displays gear, that is emptying a display case with a single click.
 *
 * The current LeviLamina SDK does not expose ArmorStand::_trySwapItem. The swap is
 * represented by the Interaction callback returned from ArmorStand::$getInteraction, so
 * cancelling that callback gives the same externally visible result: no equipment moves.
 */
#ifndef PIER_BUILD_CLIENT

#include "pier/hooks/hook_events.h"

#include <string>

#include "ll/api/memory/Hook.h"

#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/shared_types/legacy/EquipmentSlot.h"
#include "mc/entity/components_json_legacy/Interaction.h"
#include "mc/world/SimpleContainer.h"
#include "mc/world/actor/ArmorStand.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/actor/provider/ActorEquipment.h"
#include "mc/world/item/HandSlot.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/level/dimension/DimensionType.h"

#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/snbt.h"

namespace pier::hooks
{
namespace
{
HookEventDef& armorStandDef(); // Forward declaration

LL_TYPE_INSTANCE_HOOK(ArmorStandSwapItemHook, ll::memory::HookPriority::Normal, ArmorStand,
                      &ArmorStand::$getInteraction, Interaction, ::Player& player, ::Vec3 const& location,
                      ::HandSlot handSlot)
{
    auto interaction = origin(player, location, handSlot);

    // getInteraction is also used for armor-stand actions that are not an
    // equipment swap. Only inspect/cancel interactions backed by a callback.
    if (!interaction.mCallback.get())
        return interaction;

    auto const& held = handSlot == ::HandSlot::Offhand
                           ? ::ActorEquipment::getHandContainer(player.mEntityContext).getItem(1)
                           : player.getCarriedItem();
    if (held.isNull() || !held.isHumanoidWearableItem())
        return interaction;

    auto const slot = static_cast<::SharedTypes::Legacy::EquipmentSlot>(static_cast<int>(held.getArmorSlot()) + 2);

    auto& def = armorStandDef();
    if (!def.live())
        return interaction;

    auto const& pos = this->getPosition();
    std::string snbt = "{\"eventId\":\"ArmorStandSwapItemEvent\""
                       ",\"x\":" +
                       snbtDouble(pos.x) + ",\"y\":" + snbtDouble(pos.y) + ",\"z\":" + snbtDouble(pos.z) +
                       ",\"dim\":" + snbtNum(static_cast<int>(this->getDimensionId())) +
                       ",\"slot\":" + snbtNum(static_cast<int>(slot)) +
                       ",\"standId\":" + snbtNum(static_cast<int64_t>(this->getOrCreateUniqueID().rawID)) + "L" + "," +
                       playerRefSnbt(player) + "}";

    if (dispatchHookEventCancellable(def, snbt))
        interaction.mCallback.get() = nullptr;
    return interaction;
}

HookEventDef gDef{"ArmorStandSwapItemEvent", []
                  {
                      int const r = ArmorStandSwapItemHook::hook();
                      if (r != 0)
                      {
                          hostLogger().error("{}", pier::trf("hooks.armor_stand_event.1", r));
                      }
                      return r == 0;
                  }};
HookEventDef& armorStandDef() { return gDef; }

HookEventRegistrar gReg{gDef};
} // namespace
} // namespace pier::hooks

#endif // !PIER_BUILD_CLIENT
