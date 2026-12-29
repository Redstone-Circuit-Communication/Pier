/** ClientVerbs.cpp: one slot per client verb, each with typed parameters
 *  (contract section 2).
 */
#ifdef PIER_BUILD_CLIENT
#include <algorithm>
#include <chrono>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "ll/api/input/KeyHandle.h"
#include "ll/api/input/KeyRegistry.h"
#include "ll/api/mod/NativeMod.h"
#include "ll/api/service/TargetedBedrock.h"
#include "ll/api/utils/StringUtils.h"

#include "mc/client/game/ClientInstance.h"
#include "mc/client/game/IClientInstance.h"
#include "mc/client/gui/GuiData.h"
#include "mc/client/options/IOptionRegistry.h"
#include "mc/client/player/LocalPlayer.h"
#include "mc/deps/application/AppPlatform.h"
#include "mc/deps/input/enums/FocusImpact.h"
#include "mc/network/MinecraftPackets.h"
#include "mc/network/packet/CommandRequestPacket.h"
#include "mc/options/option_types/Option.h"
#include "mc/options/option_types/OptionID.h"
#include "mc/platform/UUID.h"
#include "mc/world/actor/player/Player.h"

#include "sdk/abi.h"

#include "client_shared.h"
#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
/** Text on the HUD through the GuiData methods the client binary exports: a
 * chat message, or the action bar. */
bool hudText(::IClientInstance &ci, std::string const &text, bool actionBar) {
  if (text.empty() || !ci.getLocalPlayer())
    return false;
  auto gui = ci.getGuiData();
  if (actionBar)
    gui->setActionBarMessage(text, std::nullopt);
  else
    gui->displayClientMessage(text, std::nullopt, false);
  return true;
}

bool api_client_show_message(PierStr message) {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  auto const text = toString(message);
  return hudText(*ci, text, false);
  PIER_API_GUARD_END
}

bool api_client_set_action_bar(PierStr message) {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  auto const text = toString(message);
  return hudText(*ci, text, true);
  PIER_API_GUARD_END
}

bool api_client_send_command(PierStr command) {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  auto const text = toString(command);
  {
    auto *player = ci->getLocalPlayer();
    if (!player || text.empty() || text == "/")
      return false;
    auto packet =
        MinecraftPackets::createPacket(MinecraftPacketIds::CommandRequest);
    if (!packet)
      return false;
    auto &request = static_cast<CommandRequestPacket &>(*packet);
    request.mCommand = text.front() == '/' ? text : "/" + text;
    request.mOrigin->mType = CommandOriginType::Player;
    request.mOrigin->mUUID = player->getUuid();
    request.mInternalSource = false;
    request.mVersion = CurrentCmdVersion::Latest;
    player->sendNetworkPacket(request);
    return true;
  }
  PIER_API_GUARD_END
}

bool api_client_play_ui_sound(PierStr sound, float volume, float pitch) {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  auto const text = toString(sound);
  if (text.empty())
    return false;
  ci->playUI(text, static_cast<float>(volume), static_cast<float>(pitch));
  return true;
  PIER_API_GUARD_END
}

bool api_client_grab_mouse() {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  ci->grabMouse();
  return true;
  PIER_API_GUARD_END
}

bool api_client_release_mouse() {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  ci->releaseMouse();
  return true;
  PIER_API_GUARD_END
}

bool api_client_set_input_disabled(bool value) {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  ci->setDisableInput(value);
  return true;
  PIER_API_GUARD_END
}

bool api_client_leave_level() {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  ci->requestLeaveGame(true, false);
  return true;
  PIER_API_GUARD_END
}

bool api_client_set_suspend_input(bool value) {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  ci->setSuspendInput(value);
  return true;
  PIER_API_GUARD_END
}

bool api_client_set_suspend_directional_input(bool value) {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  ci->setSuspendDirectionalInput(value);
  return true;
  PIER_API_GUARD_END
}

bool api_client_set_game_input_enabled(bool value) {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  ci->setInGameInputEnabled(value);
  return true;
  PIER_API_GUARD_END
}

bool api_client_refocus_mouse(bool value) {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  ci->refocusMouse(value);
  return true;
  PIER_API_GUARD_END
}

bool api_client_mute_audio() {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  ci->muteAudio();
  return true;
  PIER_API_GUARD_END
}

bool api_client_unmute_audio() {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  ci->unMuteAudio();
  return true;
  PIER_API_GUARD_END
}

bool api_client_fade_out_music() {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  ci->fadeOutMusic();
  return true;
  PIER_API_GUARD_END
}

bool api_client_set_gui_scale_offset(int32_t offset) {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  ci->setGuiScaleOffset(static_cast<int>(offset));
  return true;
  PIER_API_GUARD_END
}

bool api_client_reset_player_movement() {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  ci->resetPlayerMovement();
  return true;
  PIER_API_GUARD_END
}

bool api_client_push_leave_game_screen() {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  ci->tryPushLeaveGameScreen();
  return true;
  PIER_API_GUARD_END
}

bool api_client_open_content_log_history() {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  ci->openContentLogHistory();
  return true;
  PIER_API_GUARD_END
}

bool api_client_navigate_how_to_play(PierStr topic) {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  auto const text = toString(topic);
  ci->navigateToHowToPlayScreen(text);
  return true;
  PIER_API_GUARD_END
}

bool api_client_set_clipboard(PierStr message) {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci)
    return false;
  auto const text = toString(message);
  {
    auto app = ll::service::getAppPlatform();
    if (!app)
      return false;
    app->setClipboard(text);
    return true;
  }
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.client_show_message = &api_client_show_message;
  api.client_set_action_bar = &api_client_set_action_bar;
  api.client_send_command = &api_client_send_command;
  api.client_play_ui_sound = &api_client_play_ui_sound;
  api.client_grab_mouse = &api_client_grab_mouse;
  api.client_release_mouse = &api_client_release_mouse;
  api.client_set_input_disabled = &api_client_set_input_disabled;
  api.client_leave_level = &api_client_leave_level;
  api.client_set_suspend_input = &api_client_set_suspend_input;
  api.client_set_suspend_directional_input =
      &api_client_set_suspend_directional_input;
  api.client_set_game_input_enabled = &api_client_set_game_input_enabled;
  api.client_refocus_mouse = &api_client_refocus_mouse;
  api.client_mute_audio = &api_client_mute_audio;
  api.client_unmute_audio = &api_client_unmute_audio;
  api.client_fade_out_music = &api_client_fade_out_music;
  api.client_set_gui_scale_offset = &api_client_set_gui_scale_offset;
  api.client_reset_player_movement = &api_client_reset_player_movement;
  api.client_push_leave_game_screen = &api_client_push_leave_game_screen;
  api.client_open_content_log_history = &api_client_open_content_log_history;
  api.client_navigate_how_to_play = &api_client_navigate_how_to_play;
  api.client_set_clipboard = &api_client_set_clipboard;
}

[[maybe_unused]] spi::SlotPackReg reg{{"client-verbs", &fill}};
} // namespace
} // namespace pier::api_impl

#endif // PIER_BUILD_CLIENT
