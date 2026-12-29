/** runtime/CommandExecute.cpp: running a command as the server or as a player.
 */
#include <algorithm>
#include <array>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#include "ll/api/command/CommandHandle.h"
#include "ll/api/command/CommandRegistrar.h"
#include "ll/api/command/runtime/ParamKind.h"
#include "ll/api/command/runtime/RuntimeCommand.h"
#include "ll/api/command/runtime/RuntimeOverload.h"
#include "ll/api/service/Bedrock.h"
#include "ll/api/utils/ErrorUtils.h"

#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/json/Value.h"
#include "mc/deps/nbt/CompoundTag.h"
#include "mc/platform/UUID.h"
#include "mc/server/ServerLevel.h"
#include "mc/server/commands/CommandFilePath.h"
#include "mc/server/commands/CommandItem.h"
#include "mc/server/commands/CommandMessage.h"
#include "mc/server/commands/CommandOrigin.h"
#include "mc/server/commands/CommandOutput.h"
#include "mc/server/commands/CommandOutputMessage.h"
#include "mc/server/commands/CommandPermissionLevel.h"
#include "mc/server/commands/CommandPosition.h"
#include "mc/server/commands/CommandPositionFloat.h"
#include "mc/server/commands/CommandRawText.h"
#include "mc/server/commands/CommandSelector.h"
#include "mc/server/commands/CommandSelectorResults.h"
#include "mc/server/commands/GenerateMessageResult.h"
#include "mc/server/commands/PlayerCommandOrigin.h"
#include "mc/server/commands/RelativeFloat.h"
#include "mc/server/commands/ServerCommandOrigin.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/ActorDefinitionIdentifier.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/effect/MobEffect.h"
#include "mc/world/item/Item.h"
#include "mc/world/item/registry/ItemRegistryManager.h"
#include "mc/world/item/registry/ItemRegistryRef.h"
#include "mc/world/level/BlockPos.h"
#include "mc/world/level/Level.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
/** Folds the engine's output into the one text the sink takes: the localized
 *  message id plus its parameters, which is simple and stable. mSuccessCount
 *  decides success. */
void sinkCommandOutput(CommandOutput const &output, void *ctx,
                       PierCmdOutputSink sink) {
  if (!sink)
    return;
  std::string text;
  for (auto const &msg : output.mMessages) {
    if (!text.empty())
      text += '\n';
    text += msg.mMessageId;
    for (auto const &param : msg.mParams) {
      text += ' ';
      text += param;
    }
  }
  sink(ctx, output.mSuccessCount > 0, ps(text));
}

bool api_execute_command(PierStr cmd, void *ctx, PierCmdOutputSink sink) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level)
    return false;

  ServerCommandOrigin origin{
      "Server", static_cast<ServerLevel &>(*level),
      CommandPermissionLevel::Owner,
      0 // Overworld. Selectors and coordinates in the command can reach
        // elsewhere.
  };
  auto output =
      ll::command::CommandRegistrar::getServerInstance().executeCommand(
          toString(cmd), origin);
  sinkCommandOutput(output, ctx, sink);
  return true;
  PIER_API_GUARD_END
}

bool api_player_execute_command(PierPlayerSel sel, PierStr cmd, void *ctx,
                                PierCmdOutputSink sink) {
  PIER_API_GUARD_BEGIN
  Player *player = bridge::resolvePlayer(sel, bridge::serverLevelReady());
  if (!player)
    return false;

  // A player types the slash, so one leading slash is accepted; the engine's
  // parser takes the command without it.
  std::string text = toString(cmd);
  if (!text.empty() && text.front() == '/')
    text.erase(0, 1);

  // The origin carries the player's own permission level, where the console
  // slot above runs at Owner.
  PlayerCommandOrigin origin{player->getLevel(), player->getOrCreateUniqueID()};
  auto output =
      ll::command::CommandRegistrar::getServerInstance().executeCommand(text,
                                                                        origin);
  sinkCommandOutput(output, ctx, sink);
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.execute_command = &api_execute_command;
  api.player_execute_command = &api_player_execute_command;
}

[[maybe_unused]] spi::SlotPackReg reg{{"command-execute", &fill}};
} // namespace
} // namespace pier::api_impl
