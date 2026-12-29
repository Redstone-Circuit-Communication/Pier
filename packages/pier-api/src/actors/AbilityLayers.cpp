/** AbilityLayers.cpp: keeps the server-only LoadingScreen ability layer out of
 * the abilities serialized for clients. While a client is in a loading screen,
 * at join and at every dimension change, the engine sets a LoadingScreen layer
 * on the server that denies build, mine, doors, containers and both attacks and
 * grants invulnerable. It removes the layer one or two ticks after the client
 * sends EndLoadingScreen, and sends no UpdateAbilitiesPacket for either change.
 * A packet built while the layer is set carries it, since
 * SerializedAbilitiesData copies every layer that sets anything. The client
 * keeps that layer after the server removed it and cannot mine or attack until
 * the next UpdateAbilitiesPacket. isPlayerInitialized is already true for part
 * of that window: about 50 ms at join, about 500 ms after a dimension change.
 * Dropping the layer from the serialized copy leaves the server's
 * LayeredAbilities as they are, so the server still refuses those actions until
 * it removes the layer itself.
 */
#ifndef PIER_BUILD_CLIENT

#include <vector>

#include "ll/api/memory/Hook.h"

#include "mc/legacy/ActorUniqueID.h"
#include "mc/world/actor/SerializedAbilitiesData.h"
#include "mc/world/actor/player/LayeredAbilities.h"

#include "pier/host/spi.h"
#include "pier/support/log.h"

namespace pier::api_impl {
namespace {

using Layer = SerializedAbilitiesData::SerializedLayer;
using LayerKind = SerializedAbilitiesData::SerializedAbilitiesLayer;

// LeviLamina's UpdateAbilitiesPacket constructor builds its payload through
// this constructor, and so do Player::setAbility and every Pier slot that sends
// abilities through it.
LL_TYPE_INSTANCE_HOOK(StripLoadingScreenLayer, ll::memory::HookPriority::Normal,
                      SerializedAbilitiesData, &SerializedAbilitiesData::$ctor,
                      void *, ::ActorUniqueID targetPlayer,
                      ::LayeredAbilities const &layeredAbilities) {
  void *result = origin(targetPlayer, layeredAbilities);
  std::vector<Layer> &layers = mLayers.get();
  std::erase_if(layers, [](Layer const &layer) {
    return layer.mSerializedLayer == LayerKind::LoadingScreen;
  });
  return result;
}

void install() {
  if (StripLoadingScreenLayer::hook() != 0)
    hostLogger().error(
        "[abilities] could not attach the SerializedAbilitiesData detour; "
        "an ability written during a loading screen can leave the client "
        "unable to mine or attack until its next ability update");
}

// Any stage works: the detour needs only the symbol. It is attached before any
// mod loads, so no mod can send abilities ahead of it.
[[maybe_unused]] spi::BootstrapReg boot{{45, "ability-layers", &install}};

} // namespace
} // namespace pier::api_impl

#endif // !PIER_BUILD_CLIENT
