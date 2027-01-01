# 客户端

??? note "abi.h 里的分节说明"

    **能力组：客户端（`client_*`）。在服务器宿主上全部为 NULL（`Capability group: client (client_*). All NULL on a server host.`）**

    客户端和维度两个能力组在两端的表中位置固定。如果未编入某个包，宿主用签名匹配的桩函数填充其槽位。

    所有回调都在客户端线程上触发。

    **客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）**

    放在这里是因为槽位只会追加在末尾。只能在客户端线程调用。

    **客户端能力组：选项。在服务端宿主上为 NULL，只能在客户端线程调用。（`Client capability group, options. NULL on a server host. Client thread only. An`）**

    选项用 options.txt 保存它时所用的键来指定，值以 options.txt 中的文本形式传递。引擎没有为 OptionID 声明任何名字，所以每次调用都会遍历注册表报告为有效的那些 id。

    **宿主信息。线程安全。（`Host information. Thread-safe.`）**

    世界快照。服务器线程。成功的调用向 sink 写入一个 UTF-8 JSON 值。
    返回 false 表示世界或区块不可用，或参数无效。
    区块查询从不加载区块。快照与之后的世界变化无关。

    **ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）**

    宿主的函数表如果在其中某个槽位之前就结束了，会拒绝照着它编译的 mod。

## 槽位 {#slots}

### `client_get_local_player` {#client_get_local_player}

```c
bool (*client_get_local_player)(void* ctx, PierStrSink sink);
```

通过 `ll::service::getClientInstance()->getLocalPlayer()` 取本地玩家的名字。输出回调收到名字；不在世界里时调用返回 false。

- 调用形式：`api->client_get_local_player(ctx, sink)`
- 参数：
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：能力组：客户端（`client_*`）。在服务器宿主上全部为 NULL（`Capability group: client (client_*). All NULL on a server host.`）
- 表内序号：第 239 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientLocalPlayerName`](../go/client.md#ClientLocalPlayerName)、[`Raw.ClientGetLocalPlayer`](../go/raw.md#Raw.ClientGetLocalPlayer)
    - Zig：[`client.localPlayerName`](../zig/client.md#client.localPlayerName)

### `client_is_in_level` {#client_is_in_level}

```c
bool (*client_is_in_level)(void);
```

客户端在世界里（已经加载了一个世界）时为 true。

- 调用形式：`api->client_is_in_level()`
- 返回值类型：`bool`
- 所在分节：能力组：客户端（`client_*`）。在服务器宿主上全部为 NULL（`Capability group: client (client_*). All NULL on a server host.`）
- 表内序号：第 240 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientIsInLevel`](../go/client.md#ClientIsInLevel)、[`Raw.ClientIsInLevel`](../go/raw.md#Raw.ClientIsInLevel)
    - Zig：[`client.isInLevel`](../zig/client.md#client.isInLevel)

### `client_get_screen_name` {#client_get_screen_name}

```c
bool (*client_get_screen_name)(void* ctx, PierStrSink sink);
```

通过 IClientInstance::getScreenName 读取当前界面名，例如 "hud_screen" 或 "pause_screen"。客户端还没有实例时返回 false，sink 不会被调用。client_get_str 的 PIER_CSTR_TOP_SCREEN_NAME 读取的则是界面栈最顶层的界面。

- 调用形式：`api->client_get_screen_name(ctx, sink)`
- 参数：
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：能力组：客户端（`client_*`）。在服务器宿主上全部为 NULL（`Capability group: client (client_*). All NULL on a server host.`）
- 表内序号：第 241 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.ClientGetScreenName`](../go/raw.md#Raw.ClientGetScreenName)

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

通过 `ll::input::KeyRegistry::getOrCreateKey` 注册一个按键绑定。失败时返回 NULL。句柄归调用方所有，用 `client_unregister_key` 释放。`down_cb`/`up_cb` 在客户端线程上触发。

- 调用形式：`api->client_register_key(mod, name, key_codes, key_count, allow_remap, down_cb, up_cb, user)`
- 参数：
    - mod : `PierModHandle`
    - name : `PierStr`
    - key_codes : `int32_t const*`
    - key_count : `int32_t`
    - allow_remap : `bool`
    - down_cb : `PierKeyCb`
    - up_cb : `PierKeyCb`
    - user : `void*`
- 返回值类型：`PierKeyHandle`
- 所在分节：能力组：客户端（`client_*`）。在服务器宿主上全部为 NULL（`Capability group: client (client_*). All NULL on a server host.`）
- 表内序号：第 242 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`RegisterKey`](../go/client.md#RegisterKey)
    - Zig：[`client.registerKey`](../zig/client.md#client.registerKey)

### `client_unregister_key` {#client_unregister_key}

```c
bool (*client_unregister_key)(PierKeyHandle handle);
```

取消一个按键绑定：这个模组的处理函数不再触发，句柄被释放。`ll::input::KeyHandle` 本身不会被销毁，因为按键注册表每个名字只保留一个按键，也没有提供删除的办法；用同一个名字再注册时会复用那个按键。

- 调用形式：`api->client_unregister_key(handle)`
- 参数：
    - handle : `PierKeyHandle`
- 返回值类型：`bool`
- 所在分节：能力组：客户端（`client_*`）。在服务器宿主上全部为 NULL（`Capability group: client (client_*). All NULL on a server host.`）
- 表内序号：第 243 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`KeyBinding.Unregister`](../go/client.md#KeyBinding.Unregister)、[`Raw.ClientUnregisterKey`](../go/raw.md#Raw.ClientUnregisterKey)
    - Zig：[`client.KeyBinding.unregister`](../zig/client.md#client.KeyBinding.unregister)

### `client_get_key_codes` {#client_get_key_codes}

```c
bool (*client_get_key_codes)(PierKeyHandle handle, void* ctx, PierStrSink sink);
```

当前分配的按键码（被玩家重新映射过时可能和默认值不同）。输出回调收到一个 JSON 风格的数组字符串 `"[1,2,3]"`。

- 调用形式：`api->client_get_key_codes(handle, ctx, sink)`
- 参数：
    - handle : `PierKeyHandle`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：能力组：客户端（`client_*`）。在服务器宿主上全部为 NULL（`Capability group: client (client_*). All NULL on a server host.`）
- 表内序号：第 244 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`KeyBinding.KeyCodes`](../go/client.md#KeyBinding.KeyCodes)、[`Raw.ClientGetKeyCodes`](../go/raw.md#Raw.ClientGetKeyCodes)
    - Zig：[`client.KeyBinding.keyCodes`](../zig/client.md#client.KeyBinding.keyCodes)

### `client_get_num` {#client_get_num}

```c
bool (*client_get_num)(int32_t prop, double* out);
```

把一个 PIER_CPROP_* 值读进 *out。键未知、客户端还没有实例，或者询问本地玩家相关的键而客户端不在世界里
 时，返回 false，*out 不变。标志读为 1 或 0。

- 调用形式：`api->client_get_num(prop, out)`
- 参数：
    - prop : `int32_t`
    - out : `double*`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 299 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientPosX`](../go/client.md#ClientPosX)、[`ClientPosY`](../go/client.md#ClientPosY)、[`ClientPosZ`](../go/client.md#ClientPosZ)、[`ClientPitch`](../go/client.md#ClientPitch)、[`ClientYaw`](../go/client.md#ClientYaw)、[`ClientDimension`](../go/client.md#ClientDimension) 等，共 70 个
    - Zig：[`client.property`](../zig/client.md#client.property)、[`client.localPosition`](../zig/client.md#client.localPosition)、[`client.localRotation`](../zig/client.md#client.localRotation)、[`client.localDimension`](../zig/client.md#client.localDimension)、[`client.guiScale`](../zig/client.md#client.guiScale)、[`client.serverPingMs`](../zig/client.md#client.serverPingMs) 等，共 67 个

### `client_get_str` {#client_get_str}

```c
bool (*client_get_str)(int32_t prop, void* ctx, PierStrSink sink);
```

通过 `sink` 读出一个 PIER_CSTR_* 值，sink 只调用一次。键未知或客户端还没有实例时返回 false，
 不写入任何内容。

- 调用形式：`api->client_get_str(prop, ctx, sink)`
- 参数：
    - prop : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 300 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientScreenName`](../go/client.md#ClientScreenName)、[`ClientTopScreenName`](../go/client.md#ClientTopScreenName)、[`ClientPlatformId`](../go/client.md#ClientPlatformId)、[`ClientPlatformOnlineId`](../go/client.md#ClientPlatformOnlineId)、[`ClientLocalXuid`](../go/client.md#ClientLocalXuid)、[`ClientLocalUuid`](../go/client.md#ClientLocalUuid) 等，共 14 个
    - Zig：[`client.topScreenName`](../zig/client.md#client.topScreenName)、[`client.platformId`](../zig/client.md#client.platformId)、[`client.platformOnlineId`](../zig/client.md#client.platformOnlineId)、[`client.localXuid`](../zig/client.md#client.localXuid)、[`client.localUuid`](../zig/client.md#client.localUuid)、[`client.localNameTag`](../zig/client.md#client.localNameTag) 等，共 7 个

### `client_show_message` {#client_show_message}

```c
bool (*client_show_message)(PierStr message);
```

在本地玩家的聊天中显示 `message`。GuiData::displayClientMessage。

- 调用形式：`api->client_show_message(message)`
- 参数：
    - message : `PierStr`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 301 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientShowMessage`](../go/client.md#ClientShowMessage)、[`Raw.ClientShowMessage`](../go/raw.md#Raw.ClientShowMessage)
    - Zig：[`client.showMessage`](../zig/client.md#client.showMessage)

### `client_set_action_bar` {#client_set_action_bar}

```c
bool (*client_set_action_bar)(PierStr message);
```

在快捷栏上方显示 `message`。GuiData::setActionBarMessage。

- 调用形式：`api->client_set_action_bar(message)`
- 参数：
    - message : `PierStr`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 302 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientSetActionBar`](../go/client.md#ClientSetActionBar)、[`Raw.ClientSetActionBar`](../go/raw.md#Raw.ClientSetActionBar)
    - Zig：[`client.setActionBar`](../zig/client.md#client.setActionBar)

### `client_send_command` {#client_send_command}

```c
bool (*client_send_command)(PierStr command);
```

像本地玩家亲手输入一样执行 `command`。

- 调用形式：`api->client_send_command(command)`
- 参数：
    - command : `PierStr`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 303 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientSendCommand`](../go/client.md#ClientSendCommand)、[`Raw.ClientSendCommand`](../go/raw.md#Raw.ClientSendCommand)
    - Zig：[`client.sendCommand`](../zig/client.md#client.sendCommand)

### `client_play_ui_sound` {#client_play_ui_sound}

```c
bool (*client_play_ui_sound)(PierStr sound, float volume, float pitch);
```

以 `volume` 和 `pitch` 播放名为 `sound` 的界面音效。IClientInstance::playUI。

- 调用形式：`api->client_play_ui_sound(sound, volume, pitch)`
- 参数：
    - sound : `PierStr`
    - volume : `float`
    - pitch : `float`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 304 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientPlayUiSound`](../go/client.md#ClientPlayUiSound)、[`Raw.ClientPlayUiSound`](../go/raw.md#Raw.ClientPlayUiSound)
    - Zig：[`client.playUiSound`](../zig/client.md#client.playUiSound)

### `client_grab_mouse` {#client_grab_mouse}

```c
bool (*client_grab_mouse)(void);
```

让游戏捕获鼠标。IClientInstance::grabMouse。

- 调用形式：`api->client_grab_mouse()`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 305 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientGrabMouse`](../go/client.md#ClientGrabMouse)、[`Raw.ClientGrabMouse`](../go/raw.md#Raw.ClientGrabMouse)
    - Zig：[`client.grabMouse`](../zig/client.md#client.grabMouse)

### `client_release_mouse` {#client_release_mouse}

```c
bool (*client_release_mouse)(void);
```

把鼠标释放给界面。IClientInstance::releaseMouse。

- 调用形式：`api->client_release_mouse()`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 306 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientReleaseMouse`](../go/client.md#ClientReleaseMouse)、[`Raw.ClientReleaseMouse`](../go/raw.md#Raw.ClientReleaseMouse)
    - Zig：[`client.releaseMouse`](../zig/client.md#client.releaseMouse)

### `client_set_input_disabled` {#client_set_input_disabled}

```c
bool (*client_set_input_disabled)(bool value);
```

禁用游戏输入，或重新启用。IClientInstance::setDisableInput。

- 调用形式：`api->client_set_input_disabled(value)`
- 参数：
    - value : `bool`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 307 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientSetInputDisabled`](../go/client.md#ClientSetInputDisabled)、[`Raw.ClientSetInputDisabled`](../go/raw.md#Raw.ClientSetInputDisabled)
    - Zig：[`client.setInputDisabled`](../zig/client.md#client.setInputDisabled)

### `client_leave_level` {#client_leave_level}

```c
bool (*client_leave_level)(void);
```

离开世界回到菜单，异步进行。IClientInstance::requestLeaveGame。

- 调用形式：`api->client_leave_level()`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 308 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientLeaveLevel`](../go/client.md#ClientLeaveLevel)、[`Raw.ClientLeaveLevel`](../go/raw.md#Raw.ClientLeaveLevel)
    - Zig：[`client.leaveLevel`](../zig/client.md#client.leaveLevel)

### `client_set_suspend_input` {#client_set_suspend_input}

```c
bool (*client_set_suspend_input)(bool value);
```

暂停输入，或恢复。IClientInstance::setSuspendInput。

- 调用形式：`api->client_set_suspend_input(value)`
- 参数：
    - value : `bool`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 309 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientSetSuspendInput`](../go/client.md#ClientSetSuspendInput)、[`Raw.ClientSetSuspendInput`](../go/raw.md#Raw.ClientSetSuspendInput)
    - Zig：[`client.setSuspendInput`](../zig/client.md#client.setSuspendInput)

### `client_set_suspend_directional_input` {#client_set_suspend_directional_input}

```c
bool (*client_set_suspend_directional_input)(bool value);
```

暂停移动输入，或恢复。IClientInstance::setSuspendDirectionalInput。

- 调用形式：`api->client_set_suspend_directional_input(value)`
- 参数：
    - value : `bool`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 310 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientSetSuspendDirectionalInput`](../go/client.md#ClientSetSuspendDirectionalInput)、[`Raw.ClientSetSuspendDirectionalInput`](../go/raw.md#Raw.ClientSetSuspendDirectionalInput)
    - Zig：[`client.setSuspendDirectionalInput`](../zig/client.md#client.setSuspendDirectionalInput)

### `client_set_game_input_enabled` {#client_set_game_input_enabled}

```c
bool (*client_set_game_input_enabled)(bool value);
```

启用游戏内输入，或禁用。IClientInstance::setInGameInputEnabled。

- 调用形式：`api->client_set_game_input_enabled(value)`
- 参数：
    - value : `bool`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 311 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientSetGameInputEnabled`](../go/client.md#ClientSetGameInputEnabled)、[`Raw.ClientSetGameInputEnabled`](../go/raw.md#Raw.ClientSetGameInputEnabled)
    - Zig：[`client.setGameInputEnabled`](../zig/client.md#client.setGameInputEnabled)

### `client_refocus_mouse` {#client_refocus_mouse}

```c
bool (*client_refocus_mouse)(bool value);
```

重新聚焦鼠标；`value` 表示焦点是否曾丢失。IClientInstance::refocusMouse。

- 调用形式：`api->client_refocus_mouse(value)`
- 参数：
    - value : `bool`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 312 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientRefocusMouse`](../go/client.md#ClientRefocusMouse)、[`Raw.ClientRefocusMouse`](../go/raw.md#Raw.ClientRefocusMouse)
    - Zig：[`client.refocusMouse`](../zig/client.md#client.refocusMouse)

### `client_mute_audio` {#client_mute_audio}

```c
bool (*client_mute_audio)(void);
```

把游戏音频静音。IClientInstance::muteAudio。

- 调用形式：`api->client_mute_audio()`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 313 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientMuteAudio`](../go/client.md#ClientMuteAudio)、[`Raw.ClientMuteAudio`](../go/raw.md#Raw.ClientMuteAudio)
    - Zig：[`client.muteAudio`](../zig/client.md#client.muteAudio)

### `client_unmute_audio` {#client_unmute_audio}

```c
bool (*client_unmute_audio)(void);
```

取消游戏音频静音。IClientInstance::unMuteAudio。

- 调用形式：`api->client_unmute_audio()`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 314 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientUnmuteAudio`](../go/client.md#ClientUnmuteAudio)、[`Raw.ClientUnmuteAudio`](../go/raw.md#Raw.ClientUnmuteAudio)
    - Zig：[`client.unmuteAudio`](../zig/client.md#client.unmuteAudio)

### `client_fade_out_music` {#client_fade_out_music}

```c
bool (*client_fade_out_music)(void);
```

让音乐淡出。IClientInstance::fadeOutMusic。

- 调用形式：`api->client_fade_out_music()`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 315 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientFadeOutMusic`](../go/client.md#ClientFadeOutMusic)、[`Raw.ClientFadeOutMusic`](../go/raw.md#Raw.ClientFadeOutMusic)
    - Zig：[`client.fadeOutMusic`](../zig/client.md#client.fadeOutMusic)

### `client_set_gui_scale_offset` {#client_set_gui_scale_offset}

```c
bool (*client_set_gui_scale_offset)(int32_t offset);
```

设置界面缩放偏移。IClientInstance::setGuiScaleOffset。

- 调用形式：`api->client_set_gui_scale_offset(offset)`
- 参数：
    - offset : `int32_t`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 316 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientSetGuiScaleOffset`](../go/client.md#ClientSetGuiScaleOffset)、[`Raw.ClientSetGuiScaleOffset`](../go/raw.md#Raw.ClientSetGuiScaleOffset)
    - Zig：[`client.setGuiScaleOffset`](../zig/client.md#client.setGuiScaleOffset)

### `client_reset_player_movement` {#client_reset_player_movement}

```c
bool (*client_reset_player_movement)(void);
```

重置本地玩家的移动输入。IClientInstance::resetPlayerMovement。

- 调用形式：`api->client_reset_player_movement()`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 317 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientResetPlayerMovement`](../go/client.md#ClientResetPlayerMovement)、[`Raw.ClientResetPlayerMovement`](../go/raw.md#Raw.ClientResetPlayerMovement)
    - Zig：[`client.resetPlayerMovement`](../zig/client.md#client.resetPlayerMovement)

### `client_push_leave_game_screen` {#client_push_leave_game_screen}

```c
bool (*client_push_leave_game_screen)(void);
```

打开离开游戏的界面。IClientInstance::tryPushLeaveGameScreen。

- 调用形式：`api->client_push_leave_game_screen()`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 318 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientPushLeaveGameScreen`](../go/client.md#ClientPushLeaveGameScreen)、[`Raw.ClientPushLeaveGameScreen`](../go/raw.md#Raw.ClientPushLeaveGameScreen)
    - Zig：[`client.pushLeaveGameScreen`](../zig/client.md#client.pushLeaveGameScreen)

### `client_open_content_log_history` {#client_open_content_log_history}

```c
bool (*client_open_content_log_history)(void);
```

打开内容日志历史。IClientInstance::openContentLogHistory。

- 调用形式：`api->client_open_content_log_history()`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 319 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientOpenContentLogHistory`](../go/client.md#ClientOpenContentLogHistory)、[`Raw.ClientOpenContentLogHistory`](../go/raw.md#Raw.ClientOpenContentLogHistory)
    - Zig：[`client.openContentLogHistory`](../zig/client.md#client.openContentLogHistory)

### `client_navigate_how_to_play` {#client_navigate_how_to_play}

```c
bool (*client_navigate_how_to_play)(PierStr topic);
```

打开“游戏指南”界面并定位到 `topic`；`topic` 为空时定位到开头。
 IClientInstance::navigateToHowToPlayScreen。

- 调用形式：`api->client_navigate_how_to_play(topic)`
- 参数：
    - topic : `PierStr`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 320 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientNavigateHowToPlay`](../go/client.md#ClientNavigateHowToPlay)、[`Raw.ClientNavigateHowToPlay`](../go/raw.md#Raw.ClientNavigateHowToPlay)
    - Zig：[`client.navigateHowToPlay`](../zig/client.md#client.navigateHowToPlay)

### `client_set_clipboard` {#client_set_clipboard}

```c
bool (*client_set_clipboard)(PierStr message);
```

把 `message` 放进剪贴板；空消息会清空剪贴板。AppPlatform::setClipboard。

- 调用形式：`api->client_set_clipboard(message)`
- 参数：
    - message : `PierStr`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 321 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientSetClipboard`](../go/client.md#ClientSetClipboard)、[`Raw.ClientSetClipboard`](../go/raw.md#Raw.ClientSetClipboard)
    - Zig：[`client.setClipboard`](../zig/client.md#client.setClipboard)

### `client_list_keys` {#client_list_keys}

```c
bool (*client_list_keys)(void* ctx, PierStrSink sink);
```

把 ll::input::KeyRegistry 中每个按键绑定的名字交给 `sink`，每个一次，不管是哪个 mod 注册的。

- 调用形式：`api->client_list_keys(ctx, sink)`
- 参数：
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；（`Client capability group, continued. NULL on a server host, like client_* above;`）
- 表内序号：第 322 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.ClientListKeys`](../go/raw.md#Raw.ClientListKeys)
    - Zig：[`client.registeredKeys`](../zig/client.md#client.registeredKeys)

### `client_option_list` {#client_option_list}

```c
bool (*client_option_list)(void* ctx, PierKvSink sink);
```

把每个选项交给 `sink`，每次一对（键, 值），与 Option::save 写出的一致。一个选项存多个键时
 （例如每种输入方式一个值），每个键都会交出。客户端还没有实例时返回 false。

- 调用形式：`api->client_option_list(ctx, sink)`
- 参数：
    - ctx : `void*`
    - sink : `PierKvSink`
- 返回值类型：`bool`
- 所在分节：客户端能力组：选项。在服务端宿主上为 NULL，只能在客户端线程调用。（`Client capability group, options. NULL on a server host. Client thread only. An`）
- 表内序号：第 334 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClientOptions`](../go/client.md#ClientOptions)
    - Zig：[`client.options`](../zig/client.md#client.options)

### `client_option_get` {#client_option_get}

```c
bool (*client_option_get)(PierStr key, void* ctx, PierStrSink sink);
```

通过 `sink` 读出 options.txt 中某个键的选项值，sink 只调用一次。键未知或客户端还没有实例时
 返回 false，不写入任何内容。

- 调用形式：`api->client_option_get(key, ctx, sink)`
- 参数：
    - key : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：客户端能力组：选项。在服务端宿主上为 NULL，只能在客户端线程调用。（`Client capability group, options. NULL on a server host. Client thread only. An`）
- 表内序号：第 335 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.ClientOptionGet`](../go/raw.md#Raw.ClientOptionGet)
    - Zig：[`client.option`](../zig/client.md#client.option)

### `client_option_set` {#client_option_set}

```c
bool (*client_option_set)(PierStr key, PierStr value);
```

写入保存着 key 的选项，把 value 交给 Option::load，也就是读取 options.txt 时使用的解析器。键不存在或客户端尚未初始化时返回 false。当前客户端目标未导出 Option::canModify，因此无法检查选项是否被锁定。引擎会保留能解析的内容但不报告结果；需要确认时请再读取该键。宿主不会自行写入 options.txt。

- 调用形式：`api->client_option_set(key, value)`
- 参数：
    - key : `PierStr`
    - value : `PierStr`
- 返回值类型：`bool`
- 所在分节：客户端能力组：选项。在服务端宿主上为 NULL，只能在客户端线程调用。（`Client capability group, options. NULL on a server host. Client thread only. An`）
- 表内序号：第 336 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.ClientOptionSet`](../go/raw.md#Raw.ClientOptionSet)
    - Zig：[`client.setOption`](../zig/client.md#client.setOption)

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

使用本地客户端注册器，参数和返回值与 register_command 相同。在客户端线程调用。

- 调用形式：`api->client_register_command(mod, name, description, permission, cb, user)`
- 参数：
    - mod : `PierModHandle`
    - name : `PierStr`
    - description : `PierStr`
    - permission : `int32_t`
    - cb : `PierCommandCb`
    - user : `void*`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 378 个槽位（从 0 数起）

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

使用本地客户端注册器，参数和返回值与 register_command_ex 相同。在客户端线程调用。

- 调用形式：`api->client_register_command_ex(mod, name, description, permission, overloads_snbt, cb, user)`
- 参数：
    - mod : `PierModHandle`
    - name : `PierStr`
    - description : `PierStr`
    - permission : `int32_t`
    - overloads_snbt : `PierStr`
    - cb : `PierCommandCb`
    - user : `void*`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 379 个槽位（从 0 数起）

### `client_register_command_enum` {#client_register_command_enum}

```c
bool (*client_register_command_enum)(PierStr name, PierStr values_snbt);
```

使用本地客户端注册器，参数和返回值与 register_command_enum 相同。在客户端线程调用。

- 调用形式：`api->client_register_command_enum(name, values_snbt)`
- 参数：
    - name : `PierStr`
    - values_snbt : `PierStr`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 380 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.ClientRegisterCommandEnum`](../go/raw.md#Raw.ClientRegisterCommandEnum)

### `client_register_command_soft_enum` {#client_register_command_soft_enum}

```c
bool (*client_register_command_soft_enum)(PierStr name, PierStr values_snbt);
```

使用本地客户端注册器，参数和返回值与 register_command_soft_enum 相同。在客户端线程调用。

- 调用形式：`api->client_register_command_soft_enum(name, values_snbt)`
- 参数：
    - name : `PierStr`
    - values_snbt : `PierStr`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 381 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.ClientRegisterCommandSoftEnum`](../go/raw.md#Raw.ClientRegisterCommandSoftEnum)

### `client_update_command_soft_enum` {#client_update_command_soft_enum}

```c
bool (*client_update_command_soft_enum)(PierStr name, int32_t op, PierStr values_snbt);
```

使用本地客户端注册器，参数和返回值与 update_command_soft_enum 相同。在客户端线程调用。

- 调用形式：`api->client_update_command_soft_enum(name, op, values_snbt)`
- 参数：
    - name : `PierStr`
    - op : `int32_t`
    - values_snbt : `PierStr`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 382 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.ClientUpdateCommandSoftEnum`](../go/raw.md#Raw.ClientUpdateCommandSoftEnum)

### `client_surface_create` {#client_surface_create}

```c
uint64_t (*client_surface_create)(PierModHandle mod, PierStr screen, PierSurfaceLayout const* layout);
```

在指定的客户端界面（如 start_screen 或 hud_screen）上创建归本模组所有的图片叠层，失败时返回 0。
只有光标自由移动且落在可见、可交互的画面上时，叠层才会拦截鼠标按键和滚轮；游戏锁定鼠标时不会拦截。
所有画面操作都可以跨线程调用，只有客户端线程会操作纹理。

- 调用形式：`api->client_surface_create(mod, screen, layout)`
- 参数：
    - mod : `PierModHandle`
    - screen : `PierStr`
    - layout : `PierSurfaceLayout const*`
- 返回值类型：`uint64_t`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 403 个槽位（从 0 数起）

### `client_surface_set_layout` {#client_surface_set_layout}

```c
bool (*client_surface_set_layout)(PierModHandle mod, uint64_t surface, PierSurfaceLayout const* layout);
```

提交位置、尺寸、层级和标志，在下一次渲染时应用。线程安全。宽高必须是有限正数。隐藏画面会释放指针捕获，但保留图片。

- 调用形式：`api->client_surface_set_layout(mod, surface, layout)`
- 参数：
    - mod : `PierModHandle`
    - surface : `uint64_t`
    - layout : `PierSurfaceLayout const*`
- 返回值类型：`bool`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 404 个槽位（从 0 数起）

### `client_surface_present` {#client_surface_present}

```c
bool (*client_surface_present)(PierModHandle mod, uint64_t surface, PierSurfaceImage const* image);
```

返回前复制完整的一帧图片。线程安全。新帧可以替换尚未绘制的帧。宽、高分别限于 1 到 4096。
参数无效或画面不属于调用方时返回 false。成功仅表示已接收图片，不保证该帧一定会显示。

- 调用形式：`api->client_surface_present(mod, surface, image)`
- 参数：
    - mod : `PierModHandle`
    - surface : `uint64_t`
    - image : `PierSurfaceImage const*`
- 返回值类型：`bool`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 405 个槽位（从 0 数起）

### `client_surface_poll_event` {#client_surface_poll_event}

```c
bool (*client_surface_poll_event)(PierModHandle mod, uint64_t surface, PierSurfaceEvent* out);
```

取出队首指针事件，连续的移动事件会合并。没有待处理事件或画面不属于调用方时返回 false。线程安全。

- 调用形式：`api->client_surface_poll_event(mod, surface, out)`
- 参数：
    - mod : `PierModHandle`
    - surface : `uint64_t`
    - out : `PierSurfaceEvent*`
- 返回值类型：`bool`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 406 个槽位（从 0 数起）

### `client_surface_get_metrics` {#client_surface_get_metrics}

```c
bool (*client_surface_get_metrics)(PierModHandle mod, uint64_t surface, float* width, float* height, float* scale);
```

返回最近一次匹配的视图的逻辑宽高，以及每个界面单位对应的物理像素数。线程安全。
尚未遇到匹配的视图或画面不属于调用方时返回 false。

- 调用形式：`api->client_surface_get_metrics(mod, surface, width, height, scale)`
- 参数：
    - mod : `PierModHandle`
    - surface : `uint64_t`
    - width : `float*`
    - height : `float*`
    - scale : `float*`
- 返回值类型：`bool`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 407 个槽位（从 0 数起）

### `client_surface_destroy` {#client_surface_destroy}

```c
bool (*client_surface_destroy)(PierModHandle mod, uint64_t surface);
```

句柄立即失效，客户端在渲染时回收纹理。句柄已失效或不属于调用方时返回 false。卸载模组时也会移除它的所有画面。

- 调用形式：`api->client_surface_destroy(mod, surface)`
- 参数：
    - mod : `PierModHandle`
    - surface : `uint64_t`
- 返回值类型：`bool`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 408 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.ClientSurfaceDestroy`](../go/raw.md#Raw.ClientSurfaceDestroy)

### `client_screen_open` {#client_screen_open}

```c
bool (*client_screen_open)(PierModHandle mod);
```

在当前界面上打开一个名为 "pier_screen" 的空白游戏界面，用来承载模组在这个名字上创建的浮层。游戏会像对待自己的界面那样放开鼠标、停止接收玩家的操作，并在后面画出世界。如果只是在 hud_screen 上放一个浮层再手动放开鼠标，游戏每一帧都会把鼠标抓回去。

它位于最上层时，client_get_screen_name 读到的是 "pier_screen"。按 Esc 会关闭它，除非模组拦下了这个键；离开世界也会关闭它。

别的模组已经打开了它，或者客户端还没有界面时返回 false。在客户端线程调用。

- 调用形式：`api->client_screen_open(mod)`
- 参数：
    - mod : `PierModHandle`
- 返回值类型：`bool`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 417 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.ClientScreenOpen`](../go/raw.md#Raw.ClientScreenOpen)

### `client_screen_close` {#client_screen_close}

```c
bool (*client_screen_close)(PierModHandle mod);
```

关闭它。调用的模组没有打开它时返回 false。在客户端线程调用。

- 调用形式：`api->client_screen_close(mod)`
- 参数：
    - mod : `PierModHandle`
- 返回值类型：`bool`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 418 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.ClientScreenClose`](../go/raw.md#Raw.ClientScreenClose)

### `client_world_lines` {#client_world_lines}

```c
bool (*client_world_lines)(PierModHandle mod, uint32_t set, int32_t dimension,
                           PierWorldLine const* lines, uint32_t count);
```

世界里的线，由游戏和世界里的其他东西一起画。贴在屏幕上的图片比镜头慢一帧以上，也总在所有方块前面；这些线不管镜头转多快都待在原处，会被方块挡住。每次调用替换调用者编号为 `set` 的那一组线，编号由模组自己定，数量给 0 就是去掉这一组。线会被复制下来，一直留到被替换或者模组卸载。本地玩家在 `dimension` 这个维度时才显示，在所有菜单和 HUD 的下面。一组最多 16384 条。超过上限、坐标或粗细超出范围，或者游戏里没有画线要用的那一步时，返回 false。只能在客户端线程调用。

- 调用形式：`api->client_world_lines(mod, set, dimension, lines, count)`
- 参数：
    - mod : `PierModHandle`
    - set : `uint32_t`
    - dimension : `int32_t`
    - lines : `PierWorldLine const*`
    - count : `uint32_t`
- 返回值类型：`bool`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 419 个槽位（从 0 数起）

## 类型 {#types}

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

client_world_lines 的一条直线，用世界坐标。
  color        : 0xRRGGBB，线没有透明度。
  width        : 看得见的部分有多粗，最大 16。按 1080 像素高的屏幕算，屏幕更高就跟着变粗。
  hidden_width : 被方块挡住的部分有多粗。0 就是挡住了就看不见，和世界里的其他东西一样；给一个细的，隔着墙也能看出一个框的位置。
  reserved     : 0。

### `PierKeyHandle` {#PierKeyHandle}

```c
typedef void* PierKeyHandle;
```

指向一个已注册按键绑定的不透明句柄，绑定归加载器的 `ll::input::KeyRegistry` 所有。用 `client_unregister_key` 释放。

### `PierKeyAction` {#PierKeyAction}

```c
typedef int32_t PierKeyAction;
```

按键动作：0 = 松开（up），1 = 按下（down）。对应 `ll::event::KeyInputEvent::Action`。

### `PierFocusImpact` {#PierFocusImpact}

```c
typedef int32_t PierFocusImpact;
```

焦点影响级别：0=Neutral，1=ActivateFocus，2=DeactivateFocus。对应 `::FocusImpact`。

### `PierKeyCb` {#PierKeyCb}

```c
typedef void (*PierKeyCb)(void* user, PierKeyAction action, PierFocusImpact impact);
```

按键按下和松开事件的回调，在客户端线程上运行。

- `user`：传给 `client_register_key` 的指针
- `action`：0=松开，1=按下（见 `PierKeyAction`）
- `impact`：当前的焦点影响（见 `PierFocusImpact`）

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

位置从左上角算起，位置和尺寸都用界面逻辑单位。层级越高越晚绘制；同层中最后创建的画面在最上方。
flags 是位掩码。整个矩形都参与命中测试，包括完全透明的像素。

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

从上到下排列的 sRGB 像素，除非格式标明预乘，否则使用非预乘透明度。stride 是相邻两行起点的字节间距，至少为 width * 4。
length 必须覆盖最后一行的像素，不必包含该行尾部的填充。事件中的 frame_id 取自实际绘制的那一帧，由提交方指定。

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

坐标单位是图片像素，不是界面逻辑单位。捕获指针后拖动可超出图片边界。button 的 1 到 5 依次表示左键、右键、中键、后退键、前进键，其他情况为 0。
wheel 带符号。收到 CANCEL 时应清除所有按下状态，例如切换界面或事件队列已满时。

## `PierClientNumProp` {#PierClientNumProp}

client_get_num 的键。每个值都读自这个客户端自身的状态，所以连接远程服务器时，它描述的是这个客户端看到的情况。只能追加，和本文件中所有键枚举一样；未知的键会让调用返回 false。键 0 到 5 以及 13 到 27 读取本地玩家，客户端不在世界里时会失败。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_CPROP_POS_X"></span>`PIER_CPROP_POS_X` | `0` | 本地玩家的 Actor::getFeetPos |
| <span id="PIER_CPROP_POS_Y"></span>`PIER_CPROP_POS_Y` | `1` | 脚下的高度，与 get_player_position 报告的是同一个点 |
| <span id="PIER_CPROP_POS_Z"></span>`PIER_CPROP_POS_Z` | `2` |  |
| <span id="PIER_CPROP_PITCH"></span>`PIER_CPROP_PITCH` | `3` | Actor::getRotation，单位为度；为负表示向上看 |
| <span id="PIER_CPROP_YAW"></span>`PIER_CPROP_YAW` | `4` | Actor::getRotation，单位为度 |
| <span id="PIER_CPROP_DIMENSION"></span>`PIER_CPROP_DIMENSION` | `5` | 本地玩家的 Actor::getDimensionId |
| <span id="PIER_CPROP_GUI_SCALE"></span>`PIER_CPROP_GUI_SCALE` | `6` | IClientInstance::getGuiScale |
| <span id="PIER_CPROP_SERVER_PING_MS"></span>`PIER_CPROP_SERVER_PING_MS` | `7` | IClientInstance::getServerPingTime |
| <span id="PIER_CPROP_IS_SHOWING_MENU"></span>`PIER_CPROP_IS_SHOWING_MENU` | `8` | IClientInstance::isShowingMenu，1 或 0 |
| <span id="PIER_CPROP_IS_SHOWING_PAUSE_SCREEN"></span>`PIER_CPROP_IS_SHOWING_PAUSE_SCREEN` | `9` | IClientInstance::isShowingPauseScreen |
| <span id="PIER_CPROP_IS_PLAYING"></span>`PIER_CPROP_IS_PLAYING` | `10` | IClientInstance::isPlaying |
| <span id="PIER_CPROP_IS_IN_REALM"></span>`PIER_CPROP_IS_IN_REALM` | `11` | IClientInstance::isInRealm |
| <span id="PIER_CPROP_IS_GAME_INPUT_ENABLED"></span>`PIER_CPROP_IS_GAME_INPUT_ENABLED` | `12` | IClientInstance::isInGameInputEnabled |
| <span id="PIER_CPROP_HEALTH"></span>`PIER_CPROP_HEALTH` | `13` | 本地玩家的 `Actor::getHealth` |
| <span id="PIER_CPROP_MAX_HEALTH"></span>`PIER_CPROP_MAX_HEALTH` | `14` | 本地玩家的 `Actor::getMaxHealth` |
| <span id="PIER_CPROP_IS_ON_GROUND"></span>`PIER_CPROP_IS_ON_GROUND` | `15` | 本地玩家的 `Actor::isOnGround` |
| <span id="PIER_CPROP_IS_IN_WATER"></span>`PIER_CPROP_IS_IN_WATER` | `16` | 本地玩家的 `Actor::isInWater` |
| <span id="PIER_CPROP_IS_SNEAKING"></span>`PIER_CPROP_IS_SNEAKING` | `17` | 本地玩家的 `Actor::isSneaking` |
| <span id="PIER_CPROP_IS_SPRINTING"></span>`PIER_CPROP_IS_SPRINTING` | `18` | 本地玩家的 `Actor::isSprinting` |
| <span id="PIER_CPROP_IS_SWIMMING"></span>`PIER_CPROP_IS_SWIMMING` | `19` | 本地玩家的 `Actor::isSwimming` |
| <span id="PIER_CPROP_IS_ON_FIRE"></span>`PIER_CPROP_IS_ON_FIRE` | `20` | 本地玩家的 `Actor::isOnFire` |
| <span id="PIER_CPROP_IS_FLYING"></span>`PIER_CPROP_IS_FLYING` | `21` | 本地玩家的 `Player::isFlying` |
| <span id="PIER_CPROP_GAME_TYPE"></span>`PIER_CPROP_GAME_TYPE` | `22` | 本地玩家的 `Player::getPlayerGameType` |
| <span id="PIER_CPROP_SELECTED_SLOT"></span>`PIER_CPROP_SELECTED_SLOT` | `23` | 本地玩家的 `Player::getSelectedItemSlot` |
| <span id="PIER_CPROP_VEL_X"></span>`PIER_CPROP_VEL_X` | `24` | 本地玩家的 `Actor::getPosDelta`，单位为方块每刻 |
| <span id="PIER_CPROP_VEL_Y"></span>`PIER_CPROP_VEL_Y` | `25` | `Actor::getPosDelta` 的竖直分量 |
| <span id="PIER_CPROP_VEL_Z"></span>`PIER_CPROP_VEL_Z` | `26` | `Actor::getPosDelta` 的 z 分量 |
| <span id="PIER_CPROP_XP_NEEDED_NEXT_LEVEL"></span>`PIER_CPROP_XP_NEEDED_NEXT_LEVEL` | `27` | 本地玩家的 `Player::getXpNeededForNextLevel` |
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
| <span id="PIER_CPROP_FRAME_ALPHA"></span>`PIER_CPROP_FRAME_ALPHA` | `63` | `IClientInstance::getFrameAlpha`，当前帧处在两刻之间的位置 |
| <span id="PIER_CPROP_GAME_UPDATE_SECONDS"></span>`PIER_CPROP_GAME_UPDATE_SECONDS` | `64` | `IClientInstance::getGameUpdateDurationInSeconds` |
| <span id="PIER_CPROP_IS_PRIMARY_CLIENT"></span>`PIER_CPROP_IS_PRIMARY_CLIENT` | `65` | `IClientInstance::isPrimaryClient` |
| <span id="PIER_CPROP_USER_ID"></span>`PIER_CPROP_USER_ID` | `66` | `IClientInstance::getUserId` |
| <span id="PIER_CPROP_IS_GAMEPLAY_TIPS_ENABLED"></span>`PIER_CPROP_IS_GAMEPLAY_TIPS_ENABLED` | `67` | `IClientInstance::isGamePlayTipsEnabled` |
| <span id="PIER_CPROP_HAS_COMMANDS"></span>`PIER_CPROP_HAS_COMMANDS` | `68` | `IClientInstance::hasCommands` |

## `PierClientStrProp` {#PierClientStrProp}

client_get_str 的键。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_CSTR_SCREEN_NAME"></span>`PIER_CSTR_SCREEN_NAME` | `0` | IClientInstance::getScreenName，与 client_get_screen_name 相同 |
| <span id="PIER_CSTR_TOP_SCREEN_NAME"></span>`PIER_CSTR_TOP_SCREEN_NAME` | `1` | IClientInstance::getTopScreenName |
| <span id="PIER_CSTR_PLATFORM_ID"></span>`PIER_CSTR_PLATFORM_ID` | `2` | `IClientInstance::getPlatformId` |
| <span id="PIER_CSTR_PLATFORM_ONLINE_ID"></span>`PIER_CSTR_PLATFORM_ONLINE_ID` | `3` | `IClientInstance::getPlatformOnlineId` |
| <span id="PIER_CSTR_LOCAL_XUID"></span>`PIER_CSTR_LOCAL_XUID` | `4` | 本地玩家的 `Player::getXuid`；不在世界里时失败 |
| <span id="PIER_CSTR_LOCAL_UUID"></span>`PIER_CSTR_LOCAL_UUID` | `5` | 本地玩家的 `Player::getUuid`，规范字符串形式 |
| <span id="PIER_CSTR_LOCAL_NAME_TAG"></span>`PIER_CSTR_LOCAL_NAME_TAG` | `6` | 本地玩家的 `Actor::getNameTag` |
| <span id="PIER_CSTR_CLIPBOARD"></span>`PIER_CSTR_CLIPBOARD` | `7` | `AppPlatform::getClipboardText`，系统剪贴板 |
| <span id="PIER_CSTR_SELECTED_ITEM_ID"></span>`PIER_CSTR_SELECTED_ITEM_ID` | `8` | 本地玩家主手物品的序列化标识，空手时为空字符串。 |
| <span id="PIER_CSTR_TARGET_BLOCK"></span>`PIER_CSTR_TARGET_BLOCK` | `9` | 客户端最近一次命中的方块坐标，以空格分隔的十进制 x y z 表示。未命中或命中实体时为空字符串。 |
| <span id="PIER_CSTR_WORLD_CAMERA"></span>`PIER_CSTR_WORLD_CAMERA` | `10` | 以空格分隔的世界相机数据：视点、右、上、前方向各三个分量，以及水平和垂直投影倍率。 |
| <span id="PIER_CSTR_PLACEMENT_TARGET"></span>`PIER_CSTR_PLACEMENT_TARGET` | `11` | 命中方块面相邻格的 x y z 坐标；未命中或命中实体时为空字符串。 |
| <span id="PIER_CSTR_LANGUAGE"></span>`PIER_CSTR_LANGUAGE` | `12` | 游戏界面用的语言的代码，如 zh_CN；游戏还没选定语言时读不到 |

## `PIER_SURFACE_*` {#PIER_SURFACE_VISIBLE-group}

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_SURFACE_VISIBLE"></span>`PIER_SURFACE_VISIBLE` | `1u` |  |
| <span id="PIER_SURFACE_INTERACTIVE"></span>`PIER_SURFACE_INTERACTIVE` | `2u` |  |

## `PIER_SURFACE_*` {#PIER_SURFACE_RGBA8-group}

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_SURFACE_RGBA8"></span>`PIER_SURFACE_RGBA8` | `0u` |  |
| <span id="PIER_SURFACE_BGRA8"></span>`PIER_SURFACE_BGRA8` | `1u` |  |
| <span id="PIER_SURFACE_BGRA8_PREMULTIPLIED"></span>`PIER_SURFACE_BGRA8_PREMULTIPLIED` | `2u` |  |

## `PIER_SURFACE_*` {#PIER_SURFACE_MOVE-group}

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_SURFACE_MOVE"></span>`PIER_SURFACE_MOVE` | `1u` |  |
| <span id="PIER_SURFACE_DOWN"></span>`PIER_SURFACE_DOWN` | `2u` |  |
| <span id="PIER_SURFACE_UP"></span>`PIER_SURFACE_UP` | `3u` |  |
| <span id="PIER_SURFACE_WHEEL"></span>`PIER_SURFACE_WHEEL` | `4u` |  |
| <span id="PIER_SURFACE_LEAVE"></span>`PIER_SURFACE_LEAVE` | `5u` |  |
| <span id="PIER_SURFACE_CANCEL"></span>`PIER_SURFACE_CANCEL` | `6u` |  |
