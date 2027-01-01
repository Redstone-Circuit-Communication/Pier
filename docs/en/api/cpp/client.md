# Client

??? note "Section notes in abi.h"

    **Capability group: client (client\_\*). All NULL on a server host.**

    The client and dimension groups have fixed positions on both targets. If a package is omitted, the host fills its slots with typed stubs.

    Every callback fires on the client thread.

    **Client capability group, continued. NULL on a server host, like client\_\* above;**

    these sit here because a slot only ever goes at the end. Client thread only.

    **Client capability group, options. NULL on a server host. Client thread only. An**

    option is addressed by the key options.txt stores it under, and its value travels in the text form options.txt holds. The engine declares no names for OptionID, so each call walks the ids the registry reports valid.

    **Host information. Thread-safe.**

    World snapshots. Server thread. A successful call sinks one UTF-8 JSON value. False indicates an unavailable world or chunk, or invalid arguments. Chunk queries never load a chunk. The snapshot is independent of later world changes.

    **Added since ABI v3 was released.**

    A host whose table ends before one of these refuses a mod that was built against it.

## Slots {#slots}

### `client_get_local_player` {#client_get_local_player}

```c
bool (*client_get_local_player)(void* ctx, PierStrSink sink);
```

Local player's name via `ll::service::getClientInstance()`-&gt;getLocalPlayer(). sink receives the name, or the call returns false if not in a level.

- Call: `api->client_get_local_player(ctx, sink)`
- Parameters:
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Capability group: client (client\_\*). All NULL on a server host.
- Position in the table: slot 239, counting from 0
- Callers in each binding:
    - Go: [`ClientLocalPlayerName`](../go/client.md#ClientLocalPlayerName), [`Raw.ClientGetLocalPlayer`](../go/raw.md#Raw.ClientGetLocalPlayer)
    - Zig: [`client.localPlayerName`](../zig/client.md#client.localPlayerName)

### `client_is_in_level` {#client_is_in_level}

```c
bool (*client_is_in_level)(void);
```

True when the client is inside a level (a world is loaded).

- Call: `api->client_is_in_level()`
- Return type: `bool`
- Section of abi.h: Capability group: client (client\_\*). All NULL on a server host.
- Position in the table: slot 240, counting from 0
- Callers in each binding:
    - Go: [`ClientIsInLevel`](../go/client.md#ClientIsInLevel), [`Raw.ClientIsInLevel`](../go/raw.md#Raw.ClientIsInLevel)
    - Zig: [`client.isInLevel`](../zig/client.md#client.isInLevel)

### `client_get_screen_name` {#client_get_screen_name}

```c
bool (*client_get_screen_name)(void* ctx, PierStrSink sink);
```

Current screen name through `IClientInstance::getScreenName`, such as "`hud_screen`" or "`pause_screen`". Returns false, sinking nothing, before the client has an instance. `PIER_CSTR_TOP_SCREEN_NAME` of `client_get_str` reads the topmost screen of the stack instead.

- Call: `api->client_get_screen_name(ctx, sink)`
- Parameters:
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Capability group: client (client\_\*). All NULL on a server host.
- Position in the table: slot 241, counting from 0
- Callers in each binding:
    - Go: [`Raw.ClientGetScreenName`](../go/raw.md#Raw.ClientGetScreenName)

### `client_register_key` {#client_register_key}

```c
PierKeyHandle (*client_register_key)(
    PierModHandle mod,
    PierStr name,
    int32_t const* key_codes,
    int32_t key_count,
    bool allow_remap,
    PierKeyCb down_cb,
    PierKeyCb up_cb,
    void* user
);
```

Register a key binding via `ll::input::KeyRegistry::getOrCreateKey`. Returns NULL on failure. The handle is owned by the caller; drop with `client_unregister_key`. `down_cb`/`up_cb` fire on the client thread.

- Call: `api->client_register_key(mod, name, key_codes, key_count, allow_remap, down_cb, up_cb, user)`
- Parameters:
    - mod : `PierModHandle`
    - name : `PierStr`
    - key_codes : `int32_t const*`
    - key_count : `int32_t`
    - allow_remap : `bool`
    - down_cb : `PierKeyCb`
    - up_cb : `PierKeyCb`
    - user : `void*`
- Return type: `PierKeyHandle`
- Section of abi.h: Capability group: client (client\_\*). All NULL on a server host.
- Position in the table: slot 242, counting from 0
- Callers in each binding:
    - Go: [`RegisterKey`](../go/client.md#RegisterKey)
    - Zig: [`client.registerKey`](../zig/client.md#client.registerKey)

### `client_unregister_key` {#client_unregister_key}

```c
bool (*client_unregister_key)(PierKeyHandle handle);
```

Unregister a key binding: this mod's handler stops firing and the handle is freed. The `ll::input::KeyHandle` itself is not destroyed, since the key registry keeps one key per name and offers no removal; registering the same name again reuses that key.

- Call: `api->client_unregister_key(handle)`
- Parameters:
    - handle : `PierKeyHandle`
- Return type: `bool`
- Section of abi.h: Capability group: client (client\_\*). All NULL on a server host.
- Position in the table: slot 243, counting from 0
- Callers in each binding:
    - Go: [`KeyBinding.Unregister`](../go/client.md#KeyBinding.Unregister), [`Raw.ClientUnregisterKey`](../go/raw.md#Raw.ClientUnregisterKey)
    - Zig: [`client.KeyBinding.unregister`](../zig/client.md#client.KeyBinding.unregister)

### `client_get_key_codes` {#client_get_key_codes}

```c
bool (*client_get_key_codes)(PierKeyHandle handle, void* ctx, PierStrSink sink);
```

Currently assigned key codes (may differ from defaults if remapped). sink receives a JSON-style array string "\[1,2,3\]".

- Call: `api->client_get_key_codes(handle, ctx, sink)`
- Parameters:
    - handle : `PierKeyHandle`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Capability group: client (client\_\*). All NULL on a server host.
- Position in the table: slot 244, counting from 0
- Callers in each binding:
    - Go: [`KeyBinding.KeyCodes`](../go/client.md#KeyBinding.KeyCodes), [`Raw.ClientGetKeyCodes`](../go/raw.md#Raw.ClientGetKeyCodes)
    - Zig: [`client.KeyBinding.keyCodes`](../zig/client.md#client.KeyBinding.keyCodes)

### `client_get_num` {#client_get_num}

```c
bool (*client_get_num)(int32_t prop, double* out);
```

Reads one PIER\_CPROP\_\* value into \*out. Returns false, leaving \*out alone, for an unknown key, a client that has no instance yet, or a key about the local player while the client is not in a world. A flag reads 1 or 0.

- Call: `api->client_get_num(prop, out)`
- Parameters:
    - prop : `int32_t`
    - out : `double*`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 299, counting from 0
- Callers in each binding:
    - Go: [`ClientPosX`](../go/client.md#ClientPosX), [`ClientPosY`](../go/client.md#ClientPosY), [`ClientPosZ`](../go/client.md#ClientPosZ), [`ClientPitch`](../go/client.md#ClientPitch), [`ClientYaw`](../go/client.md#ClientYaw), [`ClientDimension`](../go/client.md#ClientDimension) and more, 70 in all
    - Zig: [`client.property`](../zig/client.md#client.property), [`client.localPosition`](../zig/client.md#client.localPosition), [`client.localRotation`](../zig/client.md#client.localRotation), [`client.localDimension`](../zig/client.md#client.localDimension), [`client.guiScale`](../zig/client.md#client.guiScale), [`client.serverPingMs`](../zig/client.md#client.serverPingMs) and more, 67 in all

### `client_get_str` {#client_get_str}

```c
bool (*client_get_str)(int32_t prop, void* ctx, PierStrSink sink);
```

Reads one PIER\_CSTR\_\* value through `sink`, called once. Returns false, sinking nothing, for an unknown key or a client that has no instance yet.

- Call: `api->client_get_str(prop, ctx, sink)`
- Parameters:
    - prop : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 300, counting from 0
- Callers in each binding:
    - Go: [`ClientScreenName`](../go/client.md#ClientScreenName), [`ClientTopScreenName`](../go/client.md#ClientTopScreenName), [`ClientPlatformId`](../go/client.md#ClientPlatformId), [`ClientPlatformOnlineId`](../go/client.md#ClientPlatformOnlineId), [`ClientLocalXuid`](../go/client.md#ClientLocalXuid), [`ClientLocalUuid`](../go/client.md#ClientLocalUuid) and more, 14 in all
    - Zig: [`client.topScreenName`](../zig/client.md#client.topScreenName), [`client.platformId`](../zig/client.md#client.platformId), [`client.platformOnlineId`](../zig/client.md#client.platformOnlineId), [`client.localXuid`](../zig/client.md#client.localXuid), [`client.localUuid`](../zig/client.md#client.localUuid), [`client.localNameTag`](../zig/client.md#client.localNameTag) and more, 7 in all

### `client_show_message` {#client_show_message}

```c
bool (*client_show_message)(PierStr message);
```

Shows `message` in the chat of the local player. `GuiData::displayClientMessage`.

- Call: `api->client_show_message(message)`
- Parameters:
    - message : `PierStr`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 301, counting from 0
- Callers in each binding:
    - Go: [`ClientShowMessage`](../go/client.md#ClientShowMessage), [`Raw.ClientShowMessage`](../go/raw.md#Raw.ClientShowMessage)
    - Zig: [`client.showMessage`](../zig/client.md#client.showMessage)

### `client_set_action_bar` {#client_set_action_bar}

```c
bool (*client_set_action_bar)(PierStr message);
```

Shows `message` above the hotbar. `GuiData::setActionBarMessage`.

- Call: `api->client_set_action_bar(message)`
- Parameters:
    - message : `PierStr`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 302, counting from 0
- Callers in each binding:
    - Go: [`ClientSetActionBar`](../go/client.md#ClientSetActionBar), [`Raw.ClientSetActionBar`](../go/raw.md#Raw.ClientSetActionBar)
    - Zig: [`client.setActionBar`](../zig/client.md#client.setActionBar)

### `client_send_command` {#client_send_command}

```c
bool (*client_send_command)(PierStr command);
```

Runs `command` as the local player typed it.

- Call: `api->client_send_command(command)`
- Parameters:
    - command : `PierStr`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 303, counting from 0
- Callers in each binding:
    - Go: [`ClientSendCommand`](../go/client.md#ClientSendCommand), [`Raw.ClientSendCommand`](../go/raw.md#Raw.ClientSendCommand)
    - Zig: [`client.sendCommand`](../zig/client.md#client.sendCommand)

### `client_play_ui_sound` {#client_play_ui_sound}

```c
bool (*client_play_ui_sound)(PierStr sound, float volume, float pitch);
```

Plays the interface sound named `sound` at `volume` and `pitch`. `IClientInstance::playUI`.

- Call: `api->client_play_ui_sound(sound, volume, pitch)`
- Parameters:
    - sound : `PierStr`
    - volume : `float`
    - pitch : `float`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 304, counting from 0
- Callers in each binding:
    - Go: [`ClientPlayUiSound`](../go/client.md#ClientPlayUiSound), [`Raw.ClientPlayUiSound`](../go/raw.md#Raw.ClientPlayUiSound)
    - Zig: [`client.playUiSound`](../zig/client.md#client.playUiSound)

### `client_grab_mouse` {#client_grab_mouse}

```c
bool (*client_grab_mouse)(void);
```

Captures the mouse for the game. `IClientInstance::grabMouse`.

- Call: `api->client_grab_mouse()`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 305, counting from 0
- Callers in each binding:
    - Go: [`ClientGrabMouse`](../go/client.md#ClientGrabMouse), [`Raw.ClientGrabMouse`](../go/raw.md#Raw.ClientGrabMouse)
    - Zig: [`client.grabMouse`](../zig/client.md#client.grabMouse)

### `client_release_mouse` {#client_release_mouse}

```c
bool (*client_release_mouse)(void);
```

Releases the mouse to the screen. `IClientInstance::releaseMouse`.

- Call: `api->client_release_mouse()`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 306, counting from 0
- Callers in each binding:
    - Go: [`ClientReleaseMouse`](../go/client.md#ClientReleaseMouse), [`Raw.ClientReleaseMouse`](../go/raw.md#Raw.ClientReleaseMouse)
    - Zig: [`client.releaseMouse`](../zig/client.md#client.releaseMouse)

### `client_set_input_disabled` {#client_set_input_disabled}

```c
bool (*client_set_input_disabled)(bool value);
```

Disables game input, or enables it again. `IClientInstance::setDisableInput`.

- Call: `api->client_set_input_disabled(value)`
- Parameters:
    - value : `bool`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 307, counting from 0
- Callers in each binding:
    - Go: [`ClientSetInputDisabled`](../go/client.md#ClientSetInputDisabled), [`Raw.ClientSetInputDisabled`](../go/raw.md#Raw.ClientSetInputDisabled)
    - Zig: [`client.setInputDisabled`](../zig/client.md#client.setInputDisabled)

### `client_leave_level` {#client_leave_level}

```c
bool (*client_leave_level)(void);
```

Leaves the world for the menus, asynchronously. `IClientInstance::requestLeaveGame`.

- Call: `api->client_leave_level()`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 308, counting from 0
- Callers in each binding:
    - Go: [`ClientLeaveLevel`](../go/client.md#ClientLeaveLevel), [`Raw.ClientLeaveLevel`](../go/raw.md#Raw.ClientLeaveLevel)
    - Zig: [`client.leaveLevel`](../zig/client.md#client.leaveLevel)

### `client_set_suspend_input` {#client_set_suspend_input}

```c
bool (*client_set_suspend_input)(bool value);
```

Suspends input, or resumes it. `IClientInstance::setSuspendInput`.

- Call: `api->client_set_suspend_input(value)`
- Parameters:
    - value : `bool`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 309, counting from 0
- Callers in each binding:
    - Go: [`ClientSetSuspendInput`](../go/client.md#ClientSetSuspendInput), [`Raw.ClientSetSuspendInput`](../go/raw.md#Raw.ClientSetSuspendInput)
    - Zig: [`client.setSuspendInput`](../zig/client.md#client.setSuspendInput)

### `client_set_suspend_directional_input` {#client_set_suspend_directional_input}

```c
bool (*client_set_suspend_directional_input)(bool value);
```

Suspends movement input, or resumes it. `IClientInstance::setSuspendDirectionalInput`.

- Call: `api->client_set_suspend_directional_input(value)`
- Parameters:
    - value : `bool`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 310, counting from 0
- Callers in each binding:
    - Go: [`ClientSetSuspendDirectionalInput`](../go/client.md#ClientSetSuspendDirectionalInput), [`Raw.ClientSetSuspendDirectionalInput`](../go/raw.md#Raw.ClientSetSuspendDirectionalInput)
    - Zig: [`client.setSuspendDirectionalInput`](../zig/client.md#client.setSuspendDirectionalInput)

### `client_set_game_input_enabled` {#client_set_game_input_enabled}

```c
bool (*client_set_game_input_enabled)(bool value);
```

Enables in-game input, or disables it. `IClientInstance::setInGameInputEnabled`.

- Call: `api->client_set_game_input_enabled(value)`
- Parameters:
    - value : `bool`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 311, counting from 0
- Callers in each binding:
    - Go: [`ClientSetGameInputEnabled`](../go/client.md#ClientSetGameInputEnabled), [`Raw.ClientSetGameInputEnabled`](../go/raw.md#Raw.ClientSetGameInputEnabled)
    - Zig: [`client.setGameInputEnabled`](../zig/client.md#client.setGameInputEnabled)

### `client_refocus_mouse` {#client_refocus_mouse}

```c
bool (*client_refocus_mouse)(bool value);
```

Refocuses the mouse; `value` says whether focus was lost. `IClientInstance::refocusMouse`.

- Call: `api->client_refocus_mouse(value)`
- Parameters:
    - value : `bool`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 312, counting from 0
- Callers in each binding:
    - Go: [`ClientRefocusMouse`](../go/client.md#ClientRefocusMouse), [`Raw.ClientRefocusMouse`](../go/raw.md#Raw.ClientRefocusMouse)
    - Zig: [`client.refocusMouse`](../zig/client.md#client.refocusMouse)

### `client_mute_audio` {#client_mute_audio}

```c
bool (*client_mute_audio)(void);
```

Mutes the game's audio. `IClientInstance::muteAudio`.

- Call: `api->client_mute_audio()`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 313, counting from 0
- Callers in each binding:
    - Go: [`ClientMuteAudio`](../go/client.md#ClientMuteAudio), [`Raw.ClientMuteAudio`](../go/raw.md#Raw.ClientMuteAudio)
    - Zig: [`client.muteAudio`](../zig/client.md#client.muteAudio)

### `client_unmute_audio` {#client_unmute_audio}

```c
bool (*client_unmute_audio)(void);
```

Unmutes the game's audio. `IClientInstance::unMuteAudio`.

- Call: `api->client_unmute_audio()`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 314, counting from 0
- Callers in each binding:
    - Go: [`ClientUnmuteAudio`](../go/client.md#ClientUnmuteAudio), [`Raw.ClientUnmuteAudio`](../go/raw.md#Raw.ClientUnmuteAudio)
    - Zig: [`client.unmuteAudio`](../zig/client.md#client.unmuteAudio)

### `client_fade_out_music` {#client_fade_out_music}

```c
bool (*client_fade_out_music)(void);
```

Fades the music out. `IClientInstance::fadeOutMusic`.

- Call: `api->client_fade_out_music()`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 315, counting from 0
- Callers in each binding:
    - Go: [`ClientFadeOutMusic`](../go/client.md#ClientFadeOutMusic), [`Raw.ClientFadeOutMusic`](../go/raw.md#Raw.ClientFadeOutMusic)
    - Zig: [`client.fadeOutMusic`](../zig/client.md#client.fadeOutMusic)

### `client_set_gui_scale_offset` {#client_set_gui_scale_offset}

```c
bool (*client_set_gui_scale_offset)(int32_t offset);
```

Sets the interface scale offset. `IClientInstance::setGuiScaleOffset`.

- Call: `api->client_set_gui_scale_offset(offset)`
- Parameters:
    - offset : `int32_t`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 316, counting from 0
- Callers in each binding:
    - Go: [`ClientSetGuiScaleOffset`](../go/client.md#ClientSetGuiScaleOffset), [`Raw.ClientSetGuiScaleOffset`](../go/raw.md#Raw.ClientSetGuiScaleOffset)
    - Zig: [`client.setGuiScaleOffset`](../zig/client.md#client.setGuiScaleOffset)

### `client_reset_player_movement` {#client_reset_player_movement}

```c
bool (*client_reset_player_movement)(void);
```

Resets the local player's movement input. `IClientInstance::resetPlayerMovement`.

- Call: `api->client_reset_player_movement()`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 317, counting from 0
- Callers in each binding:
    - Go: [`ClientResetPlayerMovement`](../go/client.md#ClientResetPlayerMovement), [`Raw.ClientResetPlayerMovement`](../go/raw.md#Raw.ClientResetPlayerMovement)
    - Zig: [`client.resetPlayerMovement`](../zig/client.md#client.resetPlayerMovement)

### `client_push_leave_game_screen` {#client_push_leave_game_screen}

```c
bool (*client_push_leave_game_screen)(void);
```

Opens the leave-game screen. `IClientInstance::tryPushLeaveGameScreen`.

- Call: `api->client_push_leave_game_screen()`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 318, counting from 0
- Callers in each binding:
    - Go: [`ClientPushLeaveGameScreen`](../go/client.md#ClientPushLeaveGameScreen), [`Raw.ClientPushLeaveGameScreen`](../go/raw.md#Raw.ClientPushLeaveGameScreen)
    - Zig: [`client.pushLeaveGameScreen`](../zig/client.md#client.pushLeaveGameScreen)

### `client_open_content_log_history` {#client_open_content_log_history}

```c
bool (*client_open_content_log_history)(void);
```

Opens the content log history. `IClientInstance::openContentLogHistory`.

- Call: `api->client_open_content_log_history()`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 319, counting from 0
- Callers in each binding:
    - Go: [`ClientOpenContentLogHistory`](../go/client.md#ClientOpenContentLogHistory), [`Raw.ClientOpenContentLogHistory`](../go/raw.md#Raw.ClientOpenContentLogHistory)
    - Zig: [`client.openContentLogHistory`](../zig/client.md#client.openContentLogHistory)

### `client_navigate_how_to_play` {#client_navigate_how_to_play}

```c
bool (*client_navigate_how_to_play)(PierStr topic);
```

Opens the How to Play screen at `topic`, or at its start when `topic` is empty. `IClientInstance::navigateToHowToPlayScreen`.

- Call: `api->client_navigate_how_to_play(topic)`
- Parameters:
    - topic : `PierStr`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 320, counting from 0
- Callers in each binding:
    - Go: [`ClientNavigateHowToPlay`](../go/client.md#ClientNavigateHowToPlay), [`Raw.ClientNavigateHowToPlay`](../go/raw.md#Raw.ClientNavigateHowToPlay)
    - Zig: [`client.navigateHowToPlay`](../zig/client.md#client.navigateHowToPlay)

### `client_set_clipboard` {#client_set_clipboard}

```c
bool (*client_set_clipboard)(PierStr message);
```

Puts `message` on the clipboard; an empty message empties it. `AppPlatform::setClipboard`.

- Call: `api->client_set_clipboard(message)`
- Parameters:
    - message : `PierStr`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 321, counting from 0
- Callers in each binding:
    - Go: [`ClientSetClipboard`](../go/client.md#ClientSetClipboard), [`Raw.ClientSetClipboard`](../go/raw.md#Raw.ClientSetClipboard)
    - Zig: [`client.setClipboard`](../zig/client.md#client.setClipboard)

### `client_list_keys` {#client_list_keys}

```c
bool (*client_list_keys)(void* ctx, PierStrSink sink);
```

Feeds the name of every binding `ll::input::KeyRegistry` holds to `sink`, one call each, whichever mod registered it.

- Call: `api->client_list_keys(ctx, sink)`
- Parameters:
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Client capability group, continued. NULL on a server host, like client\_\* above;
- Position in the table: slot 322, counting from 0
- Callers in each binding:
    - Go: [`Raw.ClientListKeys`](../go/raw.md#Raw.ClientListKeys)
    - Zig: [`client.registeredKeys`](../zig/client.md#client.registeredKeys)

### `client_option_list` {#client_option_list}

```c
bool (*client_option_list)(void* ctx, PierKvSink sink);
```

Feeds every option to `sink`, one (key, value) pair each, as `Option::save` writes them. An option that stores several keys, such as one value per input mode, feeds each. Returns false for a client that has no instance yet.

- Call: `api->client_option_list(ctx, sink)`
- Parameters:
    - ctx : `void*`
    - sink : `PierKvSink`
- Return type: `bool`
- Section of abi.h: Client capability group, options. NULL on a server host. Client thread only. An
- Position in the table: slot 334, counting from 0
- Callers in each binding:
    - Go: [`ClientOptions`](../go/client.md#ClientOptions)
    - Zig: [`client.options`](../zig/client.md#client.options)

### `client_option_get` {#client_option_get}

```c
bool (*client_option_get)(PierStr key, void* ctx, PierStrSink sink);
```

Reads one option by its options.txt key through `sink`, called once. Returns false, sinking nothing, for an unknown key or a client that has no instance yet.

- Call: `api->client_option_get(key, ctx, sink)`
- Parameters:
    - key : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Client capability group, options. NULL on a server host. Client thread only. An
- Position in the table: slot 335, counting from 0
- Callers in each binding:
    - Go: [`Raw.ClientOptionGet`](../go/raw.md#Raw.ClientOptionGet)
    - Zig: [`client.option`](../zig/client.md#client.option)

### `client_option_set` {#client_option_set}

```c
bool (*client_option_set)(PierStr key, PierStr value);
```

Writes the option that stores `key`, passing `value` to `Option::load`, the parser options.txt is read with. Returns false for an unknown key or a client that has no instance yet. `Option::canModify` has no client export, so the setter cannot check whether an option is locked. The engine keeps what it can parse and reports nothing, so a caller that needs to know reads the key back. The host does not write options.txt.

- Call: `api->client_option_set(key, value)`
- Parameters:
    - key : `PierStr`
    - value : `PierStr`
- Return type: `bool`
- Section of abi.h: Client capability group, options. NULL on a server host. Client thread only. An
- Position in the table: slot 336, counting from 0
- Callers in each binding:
    - Go: [`Raw.ClientOptionSet`](../go/raw.md#Raw.ClientOptionSet)
    - Zig: [`client.setOption`](../zig/client.md#client.setOption)

### `client_register_command` {#client_register_command}

```c
bool (*client_register_command)(
    PierModHandle mod,
    PierStr name,
    PierStr description,
    int32_t permission,
    PierCommandCb cb,
    void* user
);
```

Uses the local client registry with the arguments and return value of `register_command`. Client thread.

- Call: `api->client_register_command(mod, name, description, permission, cb, user)`
- Parameters:
    - mod : `PierModHandle`
    - name : `PierStr`
    - description : `PierStr`
    - permission : `int32_t`
    - cb : `PierCommandCb`
    - user : `void*`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 378, counting from 0

### `client_register_command_ex` {#client_register_command_ex}

```c
bool (*client_register_command_ex)(
    PierModHandle mod,
    PierStr name,
    PierStr description,
    int32_t permission,
    PierStr overloads_snbt,
    PierCommandCb cb,
    void* user
);
```

Uses the local client registry with the arguments and return value of `register_command_ex`. Client thread.

- Call: `api->client_register_command_ex(mod, name, description, permission, overloads_snbt, cb, user)`
- Parameters:
    - mod : `PierModHandle`
    - name : `PierStr`
    - description : `PierStr`
    - permission : `int32_t`
    - overloads_snbt : `PierStr`
    - cb : `PierCommandCb`
    - user : `void*`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 379, counting from 0

### `client_register_command_enum` {#client_register_command_enum}

```c
bool (*client_register_command_enum)(PierStr name, PierStr values_snbt);
```

Uses the local client registry with the arguments and return value of `register_command_enum`. Client thread.

- Call: `api->client_register_command_enum(name, values_snbt)`
- Parameters:
    - name : `PierStr`
    - values_snbt : `PierStr`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 380, counting from 0
- Callers in each binding:
    - Go: [`Raw.ClientRegisterCommandEnum`](../go/raw.md#Raw.ClientRegisterCommandEnum)

### `client_register_command_soft_enum` {#client_register_command_soft_enum}

```c
bool (*client_register_command_soft_enum)(PierStr name, PierStr values_snbt);
```

Uses the local client registry with the arguments and return value of `register_command_soft_enum`. Client thread.

- Call: `api->client_register_command_soft_enum(name, values_snbt)`
- Parameters:
    - name : `PierStr`
    - values_snbt : `PierStr`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 381, counting from 0
- Callers in each binding:
    - Go: [`Raw.ClientRegisterCommandSoftEnum`](../go/raw.md#Raw.ClientRegisterCommandSoftEnum)

### `client_update_command_soft_enum` {#client_update_command_soft_enum}

```c
bool (*client_update_command_soft_enum)(PierStr name, int32_t op, PierStr values_snbt);
```

Uses the local client registry with the arguments and return value of `update_command_soft_enum`. Client thread.

- Call: `api->client_update_command_soft_enum(name, op, values_snbt)`
- Parameters:
    - name : `PierStr`
    - op : `int32_t`
    - values_snbt : `PierStr`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 382, counting from 0
- Callers in each binding:
    - Go: [`Raw.ClientUpdateCommandSoftEnum`](../go/raw.md#Raw.ClientUpdateCommandSoftEnum)

### `client_surface_create` {#client_surface_create}

```c
uint64_t (*client_surface_create)(PierModHandle mod, PierStr screen, PierSurfaceLayout const* layout);
```

Creates a mod-owned image overlay on a named client screen, e.g. `start_screen` or `hud_screen`. Returns zero on failure. Only visible, interactive surfaces under the free cursor consume mouse buttons and wheel, never gameplay with the mouse grabbed. All surface operations are thread-safe. Only the client thread touches textures.

- Call: `api->client_surface_create(mod, screen, layout)`
- Parameters:
    - mod : `PierModHandle`
    - screen : `PierStr`
    - layout : `PierSurfaceLayout const*`
- Return type: `uint64_t`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 403, counting from 0

### `client_surface_set_layout` {#client_surface_set_layout}

```c
bool (*client_surface_set_layout)(PierModHandle mod, uint64_t surface, PierSurfaceLayout const* layout);
```

Queues placement, layer and flags for the next render. Thread-safe. Dimensions must be finite and positive. Hiding drops pointer capture without discarding the image.

- Call: `api->client_surface_set_layout(mod, surface, layout)`
- Parameters:
    - mod : `PierModHandle`
    - surface : `uint64_t`
    - layout : `PierSurfaceLayout const*`
- Return type: `bool`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 404, counting from 0

### `client_surface_present` {#client_surface_present}

```c
bool (*client_surface_present)(PierModHandle mod, uint64_t surface, PierSurfaceImage const* image);
```

Copies one complete image before returning. Thread-safe. A newer submission may replace an undrawn one. Each dimension must be in 1..4096. Returns false on invalid input or wrong ownership. Success queues the image, not a guarantee of presentation.

- Call: `api->client_surface_present(mod, surface, image)`
- Parameters:
    - mod : `PierModHandle`
    - surface : `uint64_t`
    - image : `PierSurfaceImage const*`
- Return type: `bool`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 405, counting from 0

### `client_surface_poll_event` {#client_surface_poll_event}

```c
bool (*client_surface_poll_event)(PierModHandle mod, uint64_t surface, PierSurfaceEvent* out);
```

Pops the oldest pointer event. Consecutive moves coalesce. False if none is pending or the caller does not own the surface. Thread-safe.

- Call: `api->client_surface_poll_event(mod, surface, out)`
- Parameters:
    - mod : `PierModHandle`
    - surface : `uint64_t`
    - out : `PierSurfaceEvent*`
- Return type: `bool`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 406, counting from 0

### `client_surface_get_metrics` {#client_surface_get_metrics}

```c
bool (*client_surface_get_metrics)(PierModHandle mod, uint64_t surface, float* width, float* height, float* scale);
```

The last matching view's logical size and physical pixels per GUI unit. Thread-safe. False before the first matching view or if the caller does not own the surface.

- Call: `api->client_surface_get_metrics(mod, surface, width, height, scale)`
- Parameters:
    - mod : `PierModHandle`
    - surface : `uint64_t`
    - width : `float*`
    - height : `float*`
    - scale : `float*`
- Return type: `bool`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 407, counting from 0

### `client_surface_destroy` {#client_surface_destroy}

```c
bool (*client_surface_destroy)(PierModHandle mod, uint64_t surface);
```

Invalidates the handle immediately. The client reclaims the texture on a render pass. False for a stale or foreign surface. Unloading a mod also removes all its surfaces.

- Call: `api->client_surface_destroy(mod, surface)`
- Parameters:
    - mod : `PierModHandle`
    - surface : `uint64_t`
- Return type: `bool`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 408, counting from 0
- Callers in each binding:
    - Go: [`Raw.ClientSurfaceDestroy`](../go/raw.md#Raw.ClientSurfaceDestroy)

### `client_screen_open` {#client_screen_open}

```c
bool (*client_screen_open)(PierModHandle mod);
```

Opens an empty game screen named "`pier_screen`" over the current one, for the surfaces a mod creates on that name. The game frees the mouse, stops the player's input and draws the world behind, as it does for screens of its own; a surface over `hud_screen` with the mouse released by hand has the game take it back every frame. While it is the top screen, `client_get_screen_name` reads "`pier_screen`". Escape closes it unless the mod cancels the key, and so does leaving the world. False if another mod has it open or the client has no screen yet. Client thread.

- Call: `api->client_screen_open(mod)`
- Parameters:
    - mod : `PierModHandle`
- Return type: `bool`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 417, counting from 0
- Callers in each binding:
    - Go: [`Raw.ClientScreenOpen`](../go/raw.md#Raw.ClientScreenOpen)

### `client_screen_close` {#client_screen_close}

```c
bool (*client_screen_close)(PierModHandle mod);
```

Closes it. False if the calling mod does not have it open. Client thread.

- Call: `api->client_screen_close(mod)`
- Parameters:
    - mod : `PierModHandle`
- Return type: `bool`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 418, counting from 0
- Callers in each binding:
    - Go: [`Raw.ClientScreenClose`](../go/raw.md#Raw.ClientScreenClose)

### `client_world_lines` {#client_world_lines}

```c
bool (*client_world_lines)(PierModHandle mod, uint32_t set, int32_t dimension,
                           PierWorldLine const* lines, uint32_t count);
```

Lines in the world, drawn by the game along with everything else in it. An image over the screen is a frame or more behind the camera and in front of every block; these lines stay where they are however fast the view turns, and blocks hide them. Each call replaces the set `set` of the calling mod, a number the mod picks, and a count of 0 removes it. The lines are copied and stay until then or until the mod unloads. They show while the local player is in `dimension`, below every menu and the HUD. At most 16384 lines in a set. False for more, for a coordinate or width out of range, and where the game does not have the step they are drawn in. Client thread only.

- Call: `api->client_world_lines(mod, set, dimension, lines, count)`
- Parameters:
    - mod : `PierModHandle`
    - set : `uint32_t`
    - dimension : `int32_t`
    - lines : `PierWorldLine const*`
    - count : `uint32_t`
- Return type: `bool`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 419, counting from 0

## Types {#types}

### `PierWorldLine` {#PierWorldLine}

```c
typedef struct PierWorldLine
{
    double x1;
    double y1;
    double z1;
    double x2;
    double y2;
    double z2;
    uint32_t color;
    float width;
    float hidden_width;
    uint32_t reserved;
} PierWorldLine;
```

One straight line of `client_world_lines`, in world coordinates.

```text
color        : 0xRRGGBB. Lines have no transparency.
width        : thickness of what is in sight, up to 16. It counts pixels of a screen 1080
               pixels high and grows with taller ones.
hidden_width : thickness of what blocks hide. 0 leaves it hidden, as with any other thing
               in the world; a thin one lets a box be followed through a wall.
reserved     : 0.
```

### `PierKeyHandle` {#PierKeyHandle}

```c
typedef void* PierKeyHandle;
```

Opaque handle to a registered key binding owned by the loader's `ll::input::KeyRegistry`. Drop via `client_unregister_key`.

### `PierKeyAction` {#PierKeyAction}

```c
typedef int32_t PierKeyAction;
```

Key action: 0 = released (up), 1 = pressed (down). Mirrors `ll::event::KeyInputEvent::Action`.

### `PierFocusImpact` {#PierFocusImpact}

```c
typedef int32_t PierFocusImpact;
```

Focus impact level: 0=Neutral 1=ActivateFocus 2=DeactivateFocus. Mirrors ::FocusImpact.

### `PierKeyCb` {#PierKeyCb}

```c
typedef void (*PierKeyCb)(void* user, PierKeyAction action, PierFocusImpact impact);
```

Callback for key press/release events. Runs on the client thread. user   — pointer passed to `client_register_key` action — 0=released 1=pressed (see PierKeyAction) impact — current focus impact (see PierFocusImpact)

### `PierSurfaceLayout` {#PierSurfaceLayout}

```c
typedef struct PierSurfaceLayout
{
    float x;
    float y;
    float width;
    float height;
    int32_t layer;
    uint32_t flags;
} PierSurfaceLayout;
```

Position and size in logical GUI units from the upper left. Higher layers draw later; at equal layers the most recently created surface is on top. Flags are a bit mask. Hit testing uses the whole rectangle, including transparent pixels.

### `PierSurfaceImage` {#PierSurfaceImage}

```c
typedef struct PierSurfaceImage
{
    uint8_t const* pixels;
    size_t length;
    size_t stride;
    uint32_t width;
    uint32_t height;
    uint32_t format;
    uint64_t frame_id;
} PierSurfaceImage;
```

Top-down sRGB pixels with straight alpha unless marked premultiplied. Stride is the distance in bytes between rows, at least width \* 4. Length must cover the last row, not its padding. The producer's `frame_id` is echoed on events for the drawn image.

### `PierSurfaceEvent` {#PierSurfaceEvent}

```c
typedef struct PierSurfaceEvent
{
    uint64_t frame_id;
    float x;
    float y;
    uint32_t kind;
    int32_t button;
    int32_t wheel;
} PierSurfaceEvent;
```

Image pixels, not GUI units. Captured drags can go outside the image. Button is 1 left, 2 right, 3 middle, 4 back, 5 forward, otherwise zero. Wheel is signed. CANCEL resets all held buttons, for example when the screen changes or the queue fills.

## `PierClientNumProp` {#PierClientNumProp}

`client_get_num` keys. Each value is read from this client's own state, so on a remote server it describes what this client sees. APPEND-ONLY, like every key enumeration in this file; an unknown key makes the call return false. Keys 0 to 5 and 13 to 27 read the local player and fail while the client is not in a world.

| Name | Value | Description |
|---|---|---|
| <span id="PIER_CPROP_POS_X"></span>`PIER_CPROP_POS_X` | `0` | `Actor::getFeetPos` of the local player |
| <span id="PIER_CPROP_POS_Y"></span>`PIER_CPROP_POS_Y` | `1` | feet height, the same point `get_player_position` reports |
| <span id="PIER_CPROP_POS_Z"></span>`PIER_CPROP_POS_Z` | `2` |  |
| <span id="PIER_CPROP_PITCH"></span>`PIER_CPROP_PITCH` | `3` | `Actor::getRotation`, degrees; negative looks up |
| <span id="PIER_CPROP_YAW"></span>`PIER_CPROP_YAW` | `4` | `Actor::getRotation`, degrees |
| <span id="PIER_CPROP_DIMENSION"></span>`PIER_CPROP_DIMENSION` | `5` | `Actor::getDimensionId` of the local player |
| <span id="PIER_CPROP_GUI_SCALE"></span>`PIER_CPROP_GUI_SCALE` | `6` | `IClientInstance::getGuiScale` |
| <span id="PIER_CPROP_SERVER_PING_MS"></span>`PIER_CPROP_SERVER_PING_MS` | `7` | `IClientInstance::getServerPingTime` |
| <span id="PIER_CPROP_IS_SHOWING_MENU"></span>`PIER_CPROP_IS_SHOWING_MENU` | `8` | `IClientInstance::isShowingMenu`, 1 or 0 |
| <span id="PIER_CPROP_IS_SHOWING_PAUSE_SCREEN"></span>`PIER_CPROP_IS_SHOWING_PAUSE_SCREEN` | `9` | `IClientInstance::isShowingPauseScreen` |
| <span id="PIER_CPROP_IS_PLAYING"></span>`PIER_CPROP_IS_PLAYING` | `10` | `IClientInstance::isPlaying` |
| <span id="PIER_CPROP_IS_IN_REALM"></span>`PIER_CPROP_IS_IN_REALM` | `11` | `IClientInstance::isInRealm` |
| <span id="PIER_CPROP_IS_GAME_INPUT_ENABLED"></span>`PIER_CPROP_IS_GAME_INPUT_ENABLED` | `12` | `IClientInstance::isInGameInputEnabled` |
| <span id="PIER_CPROP_HEALTH"></span>`PIER_CPROP_HEALTH` | `13` | `Actor::getHealth` of the local player |
| <span id="PIER_CPROP_MAX_HEALTH"></span>`PIER_CPROP_MAX_HEALTH` | `14` | `Actor::getMaxHealth` of the local player |
| <span id="PIER_CPROP_IS_ON_GROUND"></span>`PIER_CPROP_IS_ON_GROUND` | `15` | `Actor::isOnGround` of the local player |
| <span id="PIER_CPROP_IS_IN_WATER"></span>`PIER_CPROP_IS_IN_WATER` | `16` | `Actor::isInWater` of the local player |
| <span id="PIER_CPROP_IS_SNEAKING"></span>`PIER_CPROP_IS_SNEAKING` | `17` | `Actor::isSneaking` of the local player |
| <span id="PIER_CPROP_IS_SPRINTING"></span>`PIER_CPROP_IS_SPRINTING` | `18` | `Actor::isSprinting` of the local player |
| <span id="PIER_CPROP_IS_SWIMMING"></span>`PIER_CPROP_IS_SWIMMING` | `19` | `Actor::isSwimming` of the local player |
| <span id="PIER_CPROP_IS_ON_FIRE"></span>`PIER_CPROP_IS_ON_FIRE` | `20` | `Actor::isOnFire` of the local player |
| <span id="PIER_CPROP_IS_FLYING"></span>`PIER_CPROP_IS_FLYING` | `21` | `Player::isFlying` of the local player |
| <span id="PIER_CPROP_GAME_TYPE"></span>`PIER_CPROP_GAME_TYPE` | `22` | `Player::getPlayerGameType` of the local player |
| <span id="PIER_CPROP_SELECTED_SLOT"></span>`PIER_CPROP_SELECTED_SLOT` | `23` | `Player::getSelectedItemSlot` of the local player |
| <span id="PIER_CPROP_VEL_X"></span>`PIER_CPROP_VEL_X` | `24` | `Actor::getPosDelta` of the local player, blocks per tick |
| <span id="PIER_CPROP_VEL_Y"></span>`PIER_CPROP_VEL_Y` | `25` | `Actor::getPosDelta`, the vertical part |
| <span id="PIER_CPROP_VEL_Z"></span>`PIER_CPROP_VEL_Z` | `26` | `Actor::getPosDelta`, the z part |
| <span id="PIER_CPROP_XP_NEEDED_NEXT_LEVEL"></span>`PIER_CPROP_XP_NEEDED_NEXT_LEVEL` | `27` | `Player::getXpNeededForNextLevel` of the local player |
| <span id="PIER_CPROP_IS_LEAVING_GAME"></span>`PIER_CPROP_IS_LEAVING_GAME` | `28` | `IClientInstance::isLeavingGame` |
| <span id="PIER_CPROP_IS_EXITING_LEVEL"></span>`PIER_CPROP_IS_EXITING_LEVEL` | `29` | `IClientInstance::isExitingLevel` |
| <span id="PIER_CPROP_IS_IN_BED_SCREEN"></span>`PIER_CPROP_IS_IN_BED_SCREEN` | `30` | `IClientInstance::isInBedScreen` |
| <span id="PIER_CPROP_IS_IN_DEATH_SCREEN"></span>`PIER_CPROP_IS_IN_DEATH_SCREEN` | `31` | `IClientInstance::isInDeathScreen` |
| <span id="PIER_CPROP_IS_SHOWING_LOADING_SCREEN"></span>`PIER_CPROP_IS_SHOWING_LOADING_SCREEN` | `32` | `IClientInstance::isShowingLoadingScreen` |
| <span id="PIER_CPROP_IS_SHOWING_PROGRESS_SCREEN"></span>`PIER_CPROP_IS_SHOWING_PROGRESS_SCREEN` | `33` | `IClientInstance::isShowingProgressScreen` |
| <span id="PIER_CPROP_IS_SHOWING_WORLD_PROGRESS_SCREEN"></span>`PIER_CPROP_IS_SHOWING_WORLD_PROGRESS_SCREEN` | `34` | `IClientInstance::isShowingWorldProgressScreen` |
| <span id="PIER_CPROP_IS_SHOWING_DEATH_SCREEN"></span>`PIER_CPROP_IS_SHOWING_DEATH_SCREEN` | `35` | `IClientInstance::isShowingDeathScreen` |
| <span id="PIER_CPROP_IS_SHOWING_SERVER_FORM"></span>`PIER_CPROP_IS_SHOWING_SERVER_FORM` | `36` | `IClientInstance::isShowingServerForm` |
| <span id="PIER_CPROP_IS_IN_WORLD_WITHOUT_MENU"></span>`PIER_CPROP_IS_IN_WORLD_WITHOUT_MENU` | `37` | `IClientInstance::isInWorldAndNotShowingAnyMenuScreens` |
| <span id="PIER_CPROP_IS_WORLD_ACTIVE"></span>`PIER_CPROP_IS_WORLD_ACTIVE` | `38` | `IClientInstance::isWorldActive` |
| <span id="PIER_CPROP_HAS_LEVEL"></span>`PIER_CPROP_HAS_LEVEL` | `39` | `IClientInstance::hasLevel` |
| <span id="PIER_CPROP_IS_PRE_GAME"></span>`PIER_CPROP_IS_PRE_GAME` | `40` | `IClientInstance::isPreGame` |
| <span id="PIER_CPROP_IS_IN_MULTIPLAYER_GAME"></span>`PIER_CPROP_IS_IN_MULTIPLAYER_GAME` | `41` | `IClientInstance::isInMultiplayerGame` |
| <span id="PIER_CPROP_IS_MULTIPLAYER_CLIENT"></span>`PIER_CPROP_IS_MULTIPLAYER_CLIENT` | `42` | `IClientInstance::isMultiPlayerClient` |
| <span id="PIER_CPROP_IS_PRIMARY_LEVEL_MULTIPLAYER"></span>`PIER_CPROP_IS_PRIMARY_LEVEL_MULTIPLAYER` | `43` | `IClientInstance::isPrimaryLevelMultiplayer` |
| <span id="PIER_CPROP_IS_PRIMARY_LEVEL_CROSS_PLATFORM"></span>`PIER_CPROP_IS_PRIMARY_LEVEL_CROSS_PLATFORM` | `44` | `IClientInstance::isPrimaryLevelCrossPlatformMultiplayer` |
| <span id="PIER_CPROP_IS_KEYBOARD_ENABLED"></span>`PIER_CPROP_IS_KEYBOARD_ENABLED` | `45` | `IClientInstance::isKeyboardEnabled` |
| <span id="PIER_CPROP_IS_USING_CONTROLLER"></span>`PIER_CPROP_IS_USING_CONTROLLER` | `46` | `IClientInstance::useController` |
| <span id="PIER_CPROP_IS_USING_TOUCHSCREEN"></span>`PIER_CPROP_IS_USING_TOUCHSCREEN` | `47` | `IClientInstance::useTouchscreen` |
| <span id="PIER_CPROP_IS_MOUSE_GRABBED"></span>`PIER_CPROP_IS_MOUSE_GRABBED` | `48` | `IClientInstance::getMouseGrabbed` |
| <span id="PIER_CPROP_IS_MOUSE_AND_KEYBOARD"></span>`PIER_CPROP_IS_MOUSE_AND_KEYBOARD` | `49` | `IClientInstance::currentInputModeIsMouseAndKeyboard` |
| <span id="PIER_CPROP_HAS_CONNECTED_CONTROLLER"></span>`PIER_CPROP_HAS_CONNECTED_CONTROLLER` | `50` | `IClientInstance::hasConnectedController` |
| <span id="PIER_CPROP_CONTROLLER_ID"></span>`PIER_CPROP_CONTROLLER_ID` | `51` | `IClientInstance::getControllerId` |
| <span id="PIER_CPROP_IS_TOUCH_GAMEPLAY_ALLOWED"></span>`PIER_CPROP_IS_TOUCH_GAMEPLAY_ALLOWED` | `52` | `IClientInstance::isTouchGameplayAllowed` |
| <span id="PIER_CPROP_IS_SPLIT_SCREEN_ACTIVE"></span>`PIER_CPROP_IS_SPLIT_SCREEN_ACTIVE` | `53` | `IClientInstance::isSplitScreenActive` |
| <span id="PIER_CPROP_SPLIT_SCREEN_COUNT"></span>`PIER_CPROP_SPLIT_SCREEN_COUNT` | `54` | `IClientInstance::getSplitScreenCount` |
| <span id="PIER_CPROP_GUI_SCALE_OFFSET"></span>`PIER_CPROP_GUI_SCALE_OFFSET` | `55` | `IClientInstance::getGuiScaleOffset` |
| <span id="PIER_CPROP_IS_EDU_MODE"></span>`PIER_CPROP_IS_EDU_MODE` | `56` | `IClientInstance::isEduMode` |
| <span id="PIER_CPROP_IS_IN_EDITOR"></span>`PIER_CPROP_IS_IN_EDITOR` | `57` | `IClientInstance::isPlayerInEditor` |
| <span id="PIER_CPROP_IS_READY_TO_RENDER"></span>`PIER_CPROP_IS_READY_TO_RENDER` | `58` | `IClientInstance::isReadyToRender` |
| <span id="PIER_CPROP_IS_FULL_VANILLA_PACK_ON_STACK"></span>`PIER_CPROP_IS_FULL_VANILLA_PACK_ON_STACK` | `59` | `IClientInstance::isFullVanillaPackOnStack` |
| <span id="PIER_CPROP_SERVER_CONNECTION_TIME"></span>`PIER_CPROP_SERVER_CONNECTION_TIME` | `60` | `IClientInstance::getServerConnectionTime` |
| <span id="PIER_CPROP_REMOTE_SERVER_TIME_MS"></span>`PIER_CPROP_REMOTE_SERVER_TIME_MS` | `61` | `IClientInstance::getRemoteServerTimeMs` |
| <span id="PIER_CPROP_REMOTE_SERVER_NETWORK_TIME_MS"></span>`PIER_CPROP_REMOTE_SERVER_NETWORK_TIME_MS` | `62` | `IClientInstance::getRemoteServerNetworkTimeMs` |
| <span id="PIER_CPROP_FRAME_ALPHA"></span>`PIER_CPROP_FRAME_ALPHA` | `63` | `IClientInstance::getFrameAlpha`, how far the frame is between two ticks |
| <span id="PIER_CPROP_GAME_UPDATE_SECONDS"></span>`PIER_CPROP_GAME_UPDATE_SECONDS` | `64` | `IClientInstance::getGameUpdateDurationInSeconds` |
| <span id="PIER_CPROP_IS_PRIMARY_CLIENT"></span>`PIER_CPROP_IS_PRIMARY_CLIENT` | `65` | `IClientInstance::isPrimaryClient` |
| <span id="PIER_CPROP_USER_ID"></span>`PIER_CPROP_USER_ID` | `66` | `IClientInstance::getUserId` |
| <span id="PIER_CPROP_IS_GAMEPLAY_TIPS_ENABLED"></span>`PIER_CPROP_IS_GAMEPLAY_TIPS_ENABLED` | `67` | `IClientInstance::isGamePlayTipsEnabled` |
| <span id="PIER_CPROP_HAS_COMMANDS"></span>`PIER_CPROP_HAS_COMMANDS` | `68` | `IClientInstance::hasCommands` |

## `PierClientStrProp` {#PierClientStrProp}

`client_get_str` keys.

| Name | Value | Description |
|---|---|---|
| <span id="PIER_CSTR_SCREEN_NAME"></span>`PIER_CSTR_SCREEN_NAME` | `0` | `IClientInstance::getScreenName`, as `client_get_screen_name` |
| <span id="PIER_CSTR_TOP_SCREEN_NAME"></span>`PIER_CSTR_TOP_SCREEN_NAME` | `1` | `IClientInstance::getTopScreenName` |
| <span id="PIER_CSTR_PLATFORM_ID"></span>`PIER_CSTR_PLATFORM_ID` | `2` | `IClientInstance::getPlatformId` |
| <span id="PIER_CSTR_PLATFORM_ONLINE_ID"></span>`PIER_CSTR_PLATFORM_ONLINE_ID` | `3` | `IClientInstance::getPlatformOnlineId` |
| <span id="PIER_CSTR_LOCAL_XUID"></span>`PIER_CSTR_LOCAL_XUID` | `4` | `Player::getXuid` of the local player; fails outside a world |
| <span id="PIER_CSTR_LOCAL_UUID"></span>`PIER_CSTR_LOCAL_UUID` | `5` | `Player::getUuid` of the local player in its canonical form |
| <span id="PIER_CSTR_LOCAL_NAME_TAG"></span>`PIER_CSTR_LOCAL_NAME_TAG` | `6` | `Actor::getNameTag` of the local player |
| <span id="PIER_CSTR_CLIPBOARD"></span>`PIER_CSTR_CLIPBOARD` | `7` | `AppPlatform::getClipboardText`, the system clipboard |
| <span id="PIER_CSTR_SELECTED_ITEM_ID"></span>`PIER_CSTR_SELECTED_ITEM_ID` | `8` | Serialized item id of the local player's main hand; empty for no item |
| <span id="PIER_CSTR_TARGET_BLOCK"></span>`PIER_CSTR_TARGET_BLOCK` | `9` | Latest client block hit as decimal x y z separated by spaces; empty on a miss or entity |
| <span id="PIER_CSTR_WORLD_CAMERA"></span>`PIER_CSTR_WORLD_CAMERA` | `10` | World camera as space-separated eye, right, up, forward triples and horizontal and vertical projection scales |
| <span id="PIER_CSTR_PLACEMENT_TARGET"></span>`PIER_CSTR_PLACEMENT_TARGET` | `11` | Cell adjacent to the targeted block face as x y z; empty on a miss or entity |
| <span id="PIER_CSTR_LANGUAGE"></span>`PIER_CSTR_LANGUAGE` | `12` | Code of the language the game is shown in, such as `zh_CN`; fails before it has one |

## `PIER_SURFACE_*` {#PIER_SURFACE_VISIBLE-group}

| Name | Value | Description |
|---|---|---|
| <span id="PIER_SURFACE_VISIBLE"></span>`PIER_SURFACE_VISIBLE` | `1u` |  |
| <span id="PIER_SURFACE_INTERACTIVE"></span>`PIER_SURFACE_INTERACTIVE` | `2u` |  |

## `PIER_SURFACE_*` {#PIER_SURFACE_RGBA8-group}

| Name | Value | Description |
|---|---|---|
| <span id="PIER_SURFACE_RGBA8"></span>`PIER_SURFACE_RGBA8` | `0u` |  |
| <span id="PIER_SURFACE_BGRA8"></span>`PIER_SURFACE_BGRA8` | `1u` |  |
| <span id="PIER_SURFACE_BGRA8_PREMULTIPLIED"></span>`PIER_SURFACE_BGRA8_PREMULTIPLIED` | `2u` |  |

## `PIER_SURFACE_*` {#PIER_SURFACE_MOVE-group}

| Name | Value | Description |
|---|---|---|
| <span id="PIER_SURFACE_MOVE"></span>`PIER_SURFACE_MOVE` | `1u` |  |
| <span id="PIER_SURFACE_DOWN"></span>`PIER_SURFACE_DOWN` | `2u` |  |
| <span id="PIER_SURFACE_UP"></span>`PIER_SURFACE_UP` | `3u` |  |
| <span id="PIER_SURFACE_WHEEL"></span>`PIER_SURFACE_WHEEL` | `4u` |  |
| <span id="PIER_SURFACE_LEAVE"></span>`PIER_SURFACE_LEAVE` | `5u` |  |
| <span id="PIER_SURFACE_CANCEL"></span>`PIER_SURFACE_CANCEL` | `6u` |  |
