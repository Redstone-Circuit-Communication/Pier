# levilamina::plugin::client · 客户端

只在客户端可用的能力。

**运行时检查宿主目标端**

两端共用相同的函数表布局。服务端构建用桩函数填充客户端槽位。宿主在握手时会拒绝为另一端编译的模组。

用 [`is_available`](client.md#fn.is_available) 判断，不要用 `cfg`。

**回调在客户端线程上运行**

不在服务器线程上。热键回调不能碰服务器的状态。回调要求实现 `Fn + Send + Sync`；需要可变捕获状态时使用 `Mutex` 或原子类型。

## 函数 {#functions}

### `plugin::client::is_available` {#fn.is_available}

```rust
pub fn is_available() -> bool
```

此宿主是否为客户端目标构建，即 `client_*` 槽位通到的是客户端，而不是服务器上的桩函数。

- 返回值类型：`bool`

### `plugin::client::is_in_level` {#fn.is_in_level}

```rust
pub fn is_in_level() -> Result<bool>
```

客户端当前是否在一个世界里。

- 返回值类型：`Result<bool>`

### `plugin::client::local_player_name` {#fn.local_player_name}

```rust
pub fn local_player_name() -> Result<String>
```

本地玩家的名字。不在世界里时返回 `Err`。

- 返回值类型：`Result<String>`

### `plugin::client::screen_name` {#fn.screen_name}

```rust
pub fn screen_name() -> Result<String>
```

当前界面的名字，比如 `"hud_screen"` 或 `"pause_screen"`。

- 返回值类型：`Result<String>`

### `plugin::client::open_screen` {#fn.open_screen}

```rust
pub fn open_screen() -> Result<()>
```

在当前界面上打开一个空白的游戏界面，用来承载模组在 [`EMPTY_SCREEN`](client.md#EMPTY_SCREEN) 上创建的浮层。

游戏会像对待自己的界面那样放开鼠标、停止接收玩家的操作，并在后面画出世界。过一两帧它就会成为最上层的界面。按 Esc 会关闭它，除非模组拦下了这个键；离开世界也会关闭它。

# 错误
别的模组已经打开了它，或者客户端还没有界面时返回错误。只能在客户端线程调用。

- 返回值类型：`Result<()>`

### `plugin::client::close_screen` {#fn.close_screen}

```rust
pub fn close_screen() -> bool
```

关闭 [`open_screen`](client.md#fn.open_screen) 打开的界面，返回它之前是否开着。只能在客户端线程调用。

- 返回值类型：`bool`

### `plugin::client::register_key` {#fn.register_key}

```rust
pub fn register_key(
    name: &str,
    key_codes: &[i32],
    allow_remap: bool,
    handler: impl Fn(KeyAction, i32) + Send + Sync + 'static,
) -> Result<KeyBinding>
```

注册一个热键。

`key_codes` 是默认的绑定，`allow_remap` 决定玩家能不能在设置里改它。回调收到（动作，焦点影响），两者都在客户端线程上运行。

- 参数：
    - name : `&str`
    - key_codes : `&[i32]`
    - allow_remap : `bool`
    - handler : `impl Fn(KeyAction, i32) + Send + Sync + 'static`
- 返回值类型：`Result<KeyBinding>`

### `plugin::client::property` {#fn.property}

```rust
pub fn property(prop: i32) -> Result<f64>
```

按 `PIER_CPROP_*` 键读取一个数值型的客户端属性。

宿主没有这个槽位、宿主不认识这个键、或者客户端不在世界里时读取关于本地玩家的键，都会得到 `Err`。

- 参数：
    - prop : `i32`
- 返回值类型：`Result<f64>`

### `plugin::client::local_position` {#fn.local_position}

```rust
pub fn local_position() -> Result<[f64; 3]>
```

本地玩家脚下的位置 `[x, y, z]`，与 `get_player_position` 报告的是同一个点。

- 返回值类型：`Result<[f64; 3]>`

### `plugin::client::local_rotation` {#fn.local_rotation}

```rust
pub fn local_rotation() -> Result<(f32, f32)>
```

本地玩家的 `(pitch, yaw)`，单位为度；pitch 为负表示向上看。

- 返回值类型：`Result<(f32, f32)>`

### `plugin::client::local_dimension` {#fn.local_dimension}

```rust
pub fn local_dimension() -> Result<i32>
```

本地玩家所在维度的 id。

- 返回值类型：`Result<i32>`

### `plugin::client::gui_scale` {#fn.gui_scale}

```rust
pub fn gui_scale() -> Result<f32>
```

这个客户端绘制界面所用的 GUI 缩放。

- 返回值类型：`Result<f32>`

### `plugin::client::server_ping_ms` {#fn.server_ping_ms}

```rust
pub fn server_ping_ms() -> Result<u64>
```

到服务器的往返延迟，单位毫秒，由这个客户端测得。

- 返回值类型：`Result<u64>`

### `plugin::client::is_showing_menu` {#fn.is_showing_menu}

```rust
pub fn is_showing_menu() -> Result<bool>
```

是否正在显示菜单界面。

- 返回值类型：`Result<bool>`

### `plugin::client::is_showing_pause_screen` {#fn.is_showing_pause_screen}

```rust
pub fn is_showing_pause_screen() -> Result<bool>
```

是否正在显示暂停界面。

- 返回值类型：`Result<bool>`

### `plugin::client::is_playing` {#fn.is_playing}

```rust
pub fn is_playing() -> Result<bool>
```

客户端是否正在游玩一个世界。

- 返回值类型：`Result<bool>`

### `plugin::client::is_in_realm` {#fn.is_in_realm}

```rust
pub fn is_in_realm() -> Result<bool>
```

当前世界是否是 Realm。

- 返回值类型：`Result<bool>`

### `plugin::client::is_game_input_enabled` {#fn.is_game_input_enabled}

```rust
pub fn is_game_input_enabled() -> Result<bool>
```

游戏输入是否能到达世界；上层有界面时就不能。

- 返回值类型：`Result<bool>`

### `plugin::client::top_screen_name` {#fn.top_screen_name}

```rust
pub fn top_screen_name() -> Result<String>
```

客户端界面栈最顶层的界面。

- 返回值类型：`Result<String>`

### `plugin::client::send_command` {#fn.send_command}

```rust
pub fn send_command(command: &str) -> Result<()>
```

以本地玩家身份发送命令。成功仅表示已发送，权限由服务器检查，结果由服务器返回。

- 参数：
    - command : `&str`
- 返回值类型：`Result<()>`

### `plugin::client::show_message` {#fn.show_message}

```rust
pub fn show_message(text: &str) -> Result<()>
```

在这个客户端的聊天栏里显示 `text`，不会发送给服务器。

- 参数：
    - text : `&str`
- 返回值类型：`Result<()>`

### `plugin::client::set_action_bar` {#fn.set_action_bar}

```rust
pub fn set_action_bar(text: &str) -> Result<()>
```

在这个客户端的快捷栏上方显示 `text`。

- 参数：
    - text : `&str`
- 返回值类型：`Result<()>`

### `plugin::client::play_ui_sound` {#fn.play_ui_sound}

```rust
pub fn play_ui_sound(name: &str, volume: f32, pitch: f32) -> Result<()>
```

在这个客户端上按名字播放一个界面音效，例如 `"random.click"`。

- 参数：
    - name : `&str`
    - volume : `f32`
    - pitch : `f32`
- 返回值类型：`Result<()>`

### `plugin::client::grab_mouse` {#fn.grab_mouse}

```rust
pub fn grab_mouse() -> Result<()>
```

让游戏捕获鼠标，效果和点击进入世界一样。

- 返回值类型：`Result<()>`

### `plugin::client::release_mouse` {#fn.release_mouse}

```rust
pub fn release_mouse() -> Result<()>
```

把鼠标释放给界面。

- 返回值类型：`Result<()>`

### `plugin::client::set_input_disabled` {#fn.set_input_disabled}

```rust
pub fn set_input_disabled(disabled: bool) -> Result<()>
```

禁用或启用游戏输入。

- 参数：
    - disabled : `bool`
- 返回值类型：`Result<()>`

### `plugin::client::leave_level` {#fn.leave_level}

```rust
pub fn leave_level() -> Result<()>
```

离开当前世界回到菜单。引擎以异步方式完成。

- 返回值类型：`Result<()>`

### `plugin::client::registered_keys` {#fn.registered_keys}

```rust
pub fn registered_keys() -> Result<Vec<String>>
```

按键注册表里所有按键绑定的名字，不论是哪个模组注册的。

- 返回值类型：`Result<Vec<String>>`

### `plugin::client::has_key` {#fn.has_key}

```rust
pub fn has_key(name: &str) -> Result<bool>
```

是否注册了这个名字的按键绑定。

- 参数：
    - name : `&str`
- 返回值类型：`Result<bool>`

### `plugin::client::target_block` {#fn.target_block}

```rust
pub fn target_block() -> Result<Option<[i32; 3]>>
```

读取客户端准星上一次命中的方块坐标，不再向服务端发起射线检测。未命中或命中实体时返回 `None`。

- 返回值类型：`Result<Option<[i32; 3]>>`

### `plugin::client::placement_target` {#fn.placement_target}

```rust
pub fn placement_target() -> Result<Option<[i32; 3]>>
```

准星命中方块表面相邻的格子；未命中或命中实体时返回 `None`。

- 返回值类型：`Result<Option<[i32; 3]>>`

### `plugin::client::world_camera` {#fn.world_camera}

```rust
pub fn world_camera() -> Result<WorldCamera>
```

读取世界渲染的最近一次透视相机。当前没有世界视图时返回错误。

- 返回值类型：`Result<WorldCamera>`

### `plugin::client::set_suspend_input` {#fn.set_suspend_input}

```rust
pub fn set_suspend_input(suspended: bool) -> Result<()>
```

暂停或恢复全部输入。

- 参数：
    - suspended : `bool`
- 返回值类型：`Result<()>`

### `plugin::client::set_suspend_directional_input` {#fn.set_suspend_directional_input}

```rust
pub fn set_suspend_directional_input(suspended: bool) -> Result<()>
```

暂停或恢复移动输入。

- 参数：
    - suspended : `bool`
- 返回值类型：`Result<()>`

### `plugin::client::set_game_input_enabled` {#fn.set_game_input_enabled}

```rust
pub fn set_game_input_enabled(enabled: bool) -> Result<()>
```

启用或禁用游戏输入。

- 参数：
    - enabled : `bool`
- 返回值类型：`Result<()>`

### `plugin::client::refocus_mouse` {#fn.refocus_mouse}

```rust
pub fn refocus_mouse(lost: bool) -> Result<()>
```

把鼠标交还给游戏；`lost` 告诉引擎焦点曾经丢失。

- 参数：
    - lost : `bool`
- 返回值类型：`Result<()>`

### `plugin::client::mute_audio` {#fn.mute_audio}

```rust
pub fn mute_audio() -> Result<()>
```

把客户端静音。

- 返回值类型：`Result<()>`

### `plugin::client::unmute_audio` {#fn.unmute_audio}

```rust
pub fn unmute_audio() -> Result<()>
```

取消客户端静音。

- 返回值类型：`Result<()>`

### `plugin::client::fade_out_music` {#fn.fade_out_music}

```rust
pub fn fade_out_music() -> Result<()>
```

让正在播放的音乐淡出。

- 返回值类型：`Result<()>`

### `plugin::client::set_gui_scale_offset` {#fn.set_gui_scale_offset}

```rust
pub fn set_gui_scale_offset(offset: i32) -> Result<()>
```

设置 GUI 缩放偏移。

- 参数：
    - offset : `i32`
- 返回值类型：`Result<()>`

### `plugin::client::reset_player_movement` {#fn.reset_player_movement}

```rust
pub fn reset_player_movement() -> Result<()>
```

重置本地玩家的移动输入。

- 返回值类型：`Result<()>`

### `plugin::client::push_leave_game_screen` {#fn.push_leave_game_screen}

```rust
pub fn push_leave_game_screen() -> Result<()>
```

打开询问是否离开世界的界面。

- 返回值类型：`Result<()>`

### `plugin::client::open_content_log_history` {#fn.open_content_log_history}

```rust
pub fn open_content_log_history() -> Result<()>
```

打开内容日志历史。

- 返回值类型：`Result<()>`

### `plugin::client::set_clipboard` {#fn.set_clipboard}

```rust
pub fn set_clipboard(text: &str) -> Result<()>
```

把 `text` 写入系统剪贴板。

- 参数：
    - text : `&str`
- 返回值类型：`Result<()>`

### `plugin::client::navigate_how_to_play` {#fn.navigate_how_to_play}

```rust
pub fn navigate_how_to_play(topic: &str) -> Result<()>
```

打开“游戏指南”界面并定位到 `topic`，主题为空时打开首页。

- 参数：
    - topic : `&str`
- 返回值类型：`Result<()>`

### `plugin::client::options` {#fn.options}

```rust
pub fn options() -> Result<Vec<(String, String)>>
```

全部客户端选项，以 `(key, value)` 对的形式给出，值是 `options.txt` 保存时用的文本形式。

- 返回值类型：`Result<Vec<(String, String)>>`

### `plugin::client::option` {#fn.option}

```rust
pub fn option(key: &str) -> Result<String>
```

按 `options.txt` 里的键读取一个客户端选项，例如 `"gfx_field_of_view"`。

- 参数：
    - key : `&str`
- 返回值类型：`Result<String>`

### `plugin::client::set_option` {#fn.set_option}

```rust
pub fn set_option(key: &str, value: &str) -> Result<()>
```

用 `options.txt` 的文本形式写入一个客户端选项。引擎保留它能解析的部分，不报告任何结果，所以需要确认的调用方要把这个键读回来。

- 参数：
    - key : `&str`
    - value : `&str`
- 返回值类型：`Result<()>`

### `plugin::client::set_world_lines` {#fn.set_world_lines}

```rust
pub fn set_world_lines(set: u32, dimension: i32, lines: &[WorldLine]) -> Result<()>
```

在世界里画线，和世界里的其他东西一起画。

贴在屏幕上的图片比镜头慢一帧以上，也总在所有方块前面。这些线不管镜头转多快都待在原处，会被方块挡住。本地玩家在 `dimension` 这个维度时才显示，在所有菜单和 HUD 的下面。

每次调用替换本模组编号为 `set` 的那一组线，编号由模组自己定；给空切片就是去掉这一组。线会一直留着，直到被替换或者模组卸载，所以只在有变化时才需要调用。一组最多 16384 条。

# Errors
线太多、坐标或粗细超出范围，或者游戏里没有画线要用的那一步。只能在客户端线程调用。

- 参数：
    - set : `u32`
    - dimension : `i32`
    - lines : `&[WorldLine]`
- 返回值类型：`Result<()>`

## `Client` {#Client}

```rust
pub struct Client;
```

把客户端当作一个值，供下面的属性表使用：`Client.health()` 读取本地玩家的生命值，`Client.is_mouse_grabbed()` 向客户端实例询问。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`Default`、`PartialEq`、`Eq`

### `Client::pos_x` {#Client.pos_x}

```rust
pub fn pos_x(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::pos_y` {#Client.pos_y}

```rust
pub fn pos_y(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::pos_z` {#Client.pos_z}

```rust
pub fn pos_z(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::pitch` {#Client.pitch}

```rust
pub fn pitch(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::yaw` {#Client.yaw}

```rust
pub fn yaw(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::dimension` {#Client.dimension}

```rust
pub fn dimension(&self) -> Result<i32>
```

- 返回值类型：`Result<i32>`

### `Client::gui_scale` {#Client.gui_scale}

```rust
pub fn gui_scale(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::server_ping_ms` {#Client.server_ping_ms}

```rust
pub fn server_ping_ms(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::is_showing_menu` {#Client.is_showing_menu}

```rust
pub fn is_showing_menu(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_showing_pause_screen` {#Client.is_showing_pause_screen}

```rust
pub fn is_showing_pause_screen(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_playing` {#Client.is_playing}

```rust
pub fn is_playing(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_in_realm` {#Client.is_in_realm}

```rust
pub fn is_in_realm(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_game_input_enabled` {#Client.is_game_input_enabled}

```rust
pub fn is_game_input_enabled(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::health` {#Client.health}

```rust
pub fn health(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::max_health` {#Client.max_health}

```rust
pub fn max_health(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::is_on_ground` {#Client.is_on_ground}

```rust
pub fn is_on_ground(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_in_water` {#Client.is_in_water}

```rust
pub fn is_in_water(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_sneaking` {#Client.is_sneaking}

```rust
pub fn is_sneaking(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_sprinting` {#Client.is_sprinting}

```rust
pub fn is_sprinting(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_swimming` {#Client.is_swimming}

```rust
pub fn is_swimming(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_on_fire` {#Client.is_on_fire}

```rust
pub fn is_on_fire(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_flying` {#Client.is_flying}

```rust
pub fn is_flying(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::game_type` {#Client.game_type}

```rust
pub fn game_type(&self) -> Result<i32>
```

- 返回值类型：`Result<i32>`

### `Client::selected_slot` {#Client.selected_slot}

```rust
pub fn selected_slot(&self) -> Result<i32>
```

- 返回值类型：`Result<i32>`

### `Client::vel_x` {#Client.vel_x}

```rust
pub fn vel_x(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::vel_y` {#Client.vel_y}

```rust
pub fn vel_y(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::vel_z` {#Client.vel_z}

```rust
pub fn vel_z(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::xp_needed_next_level` {#Client.xp_needed_next_level}

```rust
pub fn xp_needed_next_level(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::is_leaving_game` {#Client.is_leaving_game}

```rust
pub fn is_leaving_game(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_exiting_level` {#Client.is_exiting_level}

```rust
pub fn is_exiting_level(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_in_bed_screen` {#Client.is_in_bed_screen}

```rust
pub fn is_in_bed_screen(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_in_death_screen` {#Client.is_in_death_screen}

```rust
pub fn is_in_death_screen(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_showing_loading_screen` {#Client.is_showing_loading_screen}

```rust
pub fn is_showing_loading_screen(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_showing_progress_screen` {#Client.is_showing_progress_screen}

```rust
pub fn is_showing_progress_screen(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_showing_world_progress_screen` {#Client.is_showing_world_progress_screen}

```rust
pub fn is_showing_world_progress_screen(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_showing_death_screen` {#Client.is_showing_death_screen}

```rust
pub fn is_showing_death_screen(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_showing_server_form` {#Client.is_showing_server_form}

```rust
pub fn is_showing_server_form(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_in_world_without_menu` {#Client.is_in_world_without_menu}

```rust
pub fn is_in_world_without_menu(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_world_active` {#Client.is_world_active}

```rust
pub fn is_world_active(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::has_level` {#Client.has_level}

```rust
pub fn has_level(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_pre_game` {#Client.is_pre_game}

```rust
pub fn is_pre_game(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_in_multiplayer_game` {#Client.is_in_multiplayer_game}

```rust
pub fn is_in_multiplayer_game(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_multiplayer_client` {#Client.is_multiplayer_client}

```rust
pub fn is_multiplayer_client(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_primary_level_multiplayer` {#Client.is_primary_level_multiplayer}

```rust
pub fn is_primary_level_multiplayer(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_primary_level_cross_platform` {#Client.is_primary_level_cross_platform}

```rust
pub fn is_primary_level_cross_platform(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_keyboard_enabled` {#Client.is_keyboard_enabled}

```rust
pub fn is_keyboard_enabled(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_using_controller` {#Client.is_using_controller}

```rust
pub fn is_using_controller(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_using_touchscreen` {#Client.is_using_touchscreen}

```rust
pub fn is_using_touchscreen(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_mouse_grabbed` {#Client.is_mouse_grabbed}

```rust
pub fn is_mouse_grabbed(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_mouse_and_keyboard` {#Client.is_mouse_and_keyboard}

```rust
pub fn is_mouse_and_keyboard(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::has_connected_controller` {#Client.has_connected_controller}

```rust
pub fn has_connected_controller(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::controller_id` {#Client.controller_id}

```rust
pub fn controller_id(&self) -> Result<i32>
```

- 返回值类型：`Result<i32>`

### `Client::is_touch_gameplay_allowed` {#Client.is_touch_gameplay_allowed}

```rust
pub fn is_touch_gameplay_allowed(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_split_screen_active` {#Client.is_split_screen_active}

```rust
pub fn is_split_screen_active(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::split_screen_count` {#Client.split_screen_count}

```rust
pub fn split_screen_count(&self) -> Result<i32>
```

- 返回值类型：`Result<i32>`

### `Client::gui_scale_offset` {#Client.gui_scale_offset}

```rust
pub fn gui_scale_offset(&self) -> Result<i32>
```

- 返回值类型：`Result<i32>`

### `Client::is_edu_mode` {#Client.is_edu_mode}

```rust
pub fn is_edu_mode(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_in_editor` {#Client.is_in_editor}

```rust
pub fn is_in_editor(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_ready_to_render` {#Client.is_ready_to_render}

```rust
pub fn is_ready_to_render(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::is_full_vanilla_pack_on_stack` {#Client.is_full_vanilla_pack_on_stack}

```rust
pub fn is_full_vanilla_pack_on_stack(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::server_connection_time` {#Client.server_connection_time}

```rust
pub fn server_connection_time(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::remote_server_time_ms` {#Client.remote_server_time_ms}

```rust
pub fn remote_server_time_ms(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::remote_server_network_time_ms` {#Client.remote_server_network_time_ms}

```rust
pub fn remote_server_network_time_ms(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::frame_alpha` {#Client.frame_alpha}

```rust
pub fn frame_alpha(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::game_update_seconds` {#Client.game_update_seconds}

```rust
pub fn game_update_seconds(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`

### `Client::is_primary_client` {#Client.is_primary_client}

```rust
pub fn is_primary_client(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::user_id` {#Client.user_id}

```rust
pub fn user_id(&self) -> Result<i32>
```

- 返回值类型：`Result<i32>`

### `Client::is_gameplay_tips_enabled` {#Client.is_gameplay_tips_enabled}

```rust
pub fn is_gameplay_tips_enabled(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::has_commands` {#Client.has_commands}

```rust
pub fn has_commands(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`

### `Client::screen_name` {#Client.screen_name}

```rust
pub fn screen_name(&self) -> Result<String>
```

- 返回值类型：`Result<String>`

### `Client::top_screen_name` {#Client.top_screen_name}

```rust
pub fn top_screen_name(&self) -> Result<String>
```

- 返回值类型：`Result<String>`

### `Client::platform_id` {#Client.platform_id}

```rust
pub fn platform_id(&self) -> Result<String>
```

- 返回值类型：`Result<String>`

### `Client::platform_online_id` {#Client.platform_online_id}

```rust
pub fn platform_online_id(&self) -> Result<String>
```

- 返回值类型：`Result<String>`

### `Client::local_xuid` {#Client.local_xuid}

```rust
pub fn local_xuid(&self) -> Result<String>
```

- 返回值类型：`Result<String>`

### `Client::local_uuid` {#Client.local_uuid}

```rust
pub fn local_uuid(&self) -> Result<String>
```

- 返回值类型：`Result<String>`

### `Client::local_name_tag` {#Client.local_name_tag}

```rust
pub fn local_name_tag(&self) -> Result<String>
```

- 返回值类型：`Result<String>`

### `Client::clipboard` {#Client.clipboard}

```rust
pub fn clipboard(&self) -> Result<String>
```

- 返回值类型：`Result<String>`

### `Client::selected_item_id` {#Client.selected_item_id}

```rust
pub fn selected_item_id(&self) -> Result<String>
```

- 返回值类型：`Result<String>`

### `Client::language` {#Client.language}

```rust
pub fn language(&self) -> Result<String>
```

游戏界面用的语言的代码，如 `zh_CN`。游戏还没选定语言时读不到，所以模组在界面打开时再读一次。

- 返回值类型：`Result<String>`

## `Surface` {#Surface}

```rust
pub struct Surface(/* private */);
```

归本模组所有的画面。克隆出的句柄共享同一张图片和同一个输入队列，最后一个句柄释放时移除画面。所有画面操作都可以跨线程调用。卸载模组前应停止并等待工作线程退出。

- 实现的 trait：`Debug`、`Clone`

### `Surface::new` {#Surface.new}

```rust
pub fn new(screen: &str, layout: SurfaceLayout) -> Result<Self>
```

在指定界面（例如 `start_screen` 或 `hud_screen`）上创建画面。在服务端或布局无效时返回错误。

- 参数：
    - screen : `&str`
    - layout : `SurfaceLayout`
- 返回值类型：`Result<Self>`

### `Surface::set_layout` {#Surface.set_layout}

```rust
pub fn set_layout(&self, layout: SurfaceLayout) -> Result<()>
```

更新位置、尺寸、层级、可见性和交互设置，无需重新上传像素。

- 参数：
    - layout : `SurfaceLayout`
- 返回值类型：`Result<()>`

### `Surface::present` {#Surface.present}

```rust
pub fn present(&self, image: SurfaceImage<'_>) -> Result<()>
```

提交一张完整图片。新帧可以替换尚未绘制的帧。

- 参数：
    - image : `SurfaceImage<'_>`
- 返回值类型：`Result<()>`

### `Surface::poll_event` {#Surface.poll_event}

```rust
pub fn poll_event(&self) -> Option<SurfaceEvent>
```

非阻塞地取出队首事件。队列为空时返回 `None`。

- 返回值类型：`Option<SurfaceEvent>`

### `Surface::metrics` {#Surface.metrics}

```rust
pub fn metrics(&self) -> Option<SurfaceMetrics>
```

返回界面的逻辑宽高和缩放比例。首次匹配到指定界面之前返回 `None`。

- 返回值类型：`Option<SurfaceMetrics>`

## `SurfaceLayout` {#SurfaceLayout}

```rust
pub struct SurfaceLayout {
    /// Left edge.
    pub x: f32,
    /// Top edge.
    pub y: f32,
    /// Display width, independent of the image resolution.
    pub width: f32,
    /// Display height, independent of the image resolution.
    pub height: f32,
    /// Higher layers draw later. At equal layers the newest surface is on top.
    pub layer: i32,
    /// Hidden surfaces keep their image but release pointer capture.
    pub visible: bool,
    /// Receive free-cursor input over the whole rectangle, even transparent pixels.
    pub interactive: bool,
}
```

以界面左上角为原点、用 GUI 逻辑单位表示的矩形。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`

### `SurfaceLayout::new` {#SurfaceLayout.new}

```rust
pub const fn new(x: f32, y: f32, width: f32, height: f32) -> Self
```

在第 0 层创建可见、默认不接收输入的矩形。

- 参数：
    - x : `f32`
    - y : `f32`
    - width : `f32`
    - height : `f32`
- 返回值类型：`Self`

### `SurfaceLayout::layer` {#SurfaceLayout.layer}

```rust
pub const fn layer(mut self, layer: i32) -> Self
```

设置绘制层级。层级更高的画面显示在上方。

- 参数：
    - layer : `i32`
- 返回值类型：`Self`

### `SurfaceLayout::visible` {#SurfaceLayout.visible}

```rust
pub const fn visible(mut self, visible: bool) -> Self
```

显示或隐藏画面，保留已有图片。

- 参数：
    - visible : `bool`
- 返回值类型：`Self`

### `SurfaceLayout::interactive` {#SurfaceLayout.interactive}

```rust
pub const fn interactive(mut self, enabled: bool) -> Self
```

设置该矩形是否接收并拦截鼠标按键和滚轮事件。

- 参数：
    - enabled : `bool`
- 返回值类型：`Self`

## `SurfaceImage` {#SurfaceImage}

```rust
pub struct SurfaceImage<'a> {
    /// Rows from top to bottom.
    pub pixels: &'a [u8],
    /// Image width in pixels, from 1 to 4096.
    pub width: u32,
    /// Image height in pixels, from 1 to 4096.
    pub height: u32,
    /// Distance between row starts in bytes, including optional padding.
    pub stride: usize,
    /// Channel order and alpha representation.
    pub format: PixelFormat,
    /// Application-defined ID echoed on input for the frame actually drawn.
    pub frame_id: u64,
}
```

借用像素缓冲区的一帧图片。宿主会在 `present` 返回前复制像素。

- 实现的 trait：`Debug`、`Clone`、`Copy`

### `SurfaceImage::new` {#SurfaceImage.new}

```rust
pub fn new(width: u32, height: u32, format: PixelFormat, pixels: &'a [u8]) -> Self
```

按指定像素格式借用行间没有填充的图片，不复制像素。

- 参数：
    - width : `u32`
    - height : `u32`
    - format : `PixelFormat`
    - pixels : `&'a [u8]`
- 返回值类型：`Self`

### `SurfaceImage::rgba8` {#SurfaceImage.rgba8}

```rust
pub fn rgba8(width: u32, height: u32, pixels: &'a [u8]) -> Self
```

创建行间没有填充的 RGBA 图片，帧编号默认为 0。

- 参数：
    - width : `u32`
    - height : `u32`
    - pixels : `&'a [u8]`
- 返回值类型：`Self`

### `SurfaceImage::with_stride` {#SurfaceImage.with_stride}

```rust
pub const fn with_stride(mut self, bytes: usize) -> Self
```

为行间有填充的缓冲区设置相邻两行起点之间的字节数。

- 参数：
    - bytes : `usize`
- 返回值类型：`Self`

### `SurfaceImage::with_frame_id` {#SurfaceImage.with_frame_id}

```rust
pub const fn with_frame_id(mut self, id: u64) -> Self
```

设置帧编号，便于把输入事件与模组绘制的某一帧对应起来。

- 参数：
    - id : `u64`
- 返回值类型：`Self`

## `KeyBinding` {#KeyBinding}

```rust
pub struct KeyBinding {
    // private fields
}
```

一个已注册的热键。丢弃它就会注销。

- 实现的 trait：`Debug`、`Drop`

### `KeyBinding::name` {#KeyBinding.name}

```rust
pub fn name(&self) -> &str
```

返回注册此快捷键时使用的名称。

- 返回值类型：`&str`

### `KeyBinding::key_codes` {#KeyBinding.key_codes}

```rust
pub fn key_codes(&self) -> Result<Vec<i32>>
```

当前绑定的按键码。玩家重新绑定以后，就和默认值不同了。

- 返回值类型：`Result<Vec<i32>>`

### `KeyBinding::forget` {#KeyBinding.forget}

```rust
pub fn forget(mut self)
```

让它一直存活到模组卸载，那时由宿主清掉。

## `KeyAction` {#KeyAction}

```rust
pub enum KeyAction {
        /// The key was released.
        Up,
        /// The key was pressed.
        Down,
        /// The host reported an action code this side does not recognize.
        Unknown(i32),
}
```

一个按键动作。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

### `KeyAction::from_i32` {#KeyAction.from_i32}

```rust
pub fn from_i32(v: i32) -> KeyAction
```

将宿主动作码转换为已知动作。未知值保存在 `KeyAction::Unknown` 中。

- 参数：
    - v : `i32`
- 返回值类型：`KeyAction`

### `KeyAction::is_down` {#KeyAction.is_down}

```rust
pub fn is_down(self) -> bool
```

仅当动作为 `KeyAction::Down` 时返回 `true`。

- 返回值类型：`bool`

## `WorldCamera` {#WorldCamera}

```rust
pub struct WorldCamera {
    /// Interpolated world camera origin.
    pub eye: [f64; 3],
    /// Camera axes in world coordinates, in right, up, forward order.
    pub axes: [[f64; 3]; 3],
    /// Horizontal and vertical perspective multipliers in normalized screen space.
    pub scale: [f64; 2],
}
```

用于将方块轮廓投影到客户端画布上的世界相机。

- 实现的 trait：`Clone`、`Copy`、`Debug`、`PartialEq`

## `WorldLine` {#WorldLine}

```rust
pub struct WorldLine {
    /// One end, in world coordinates.
    pub from: [f64; 3],
    /// The other end.
    pub to: [f64; 3],
    /// `0xRRGGBB`. Lines have no transparency.
    pub color: u32,
    /// Thickness of what is in sight, up to 16. It counts pixels of a screen 1080 pixels high
    /// and grows with taller ones.
    pub width: f32,
    /// Thickness of what blocks hide. 0 leaves it hidden, as with any other thing in the world;
    /// a thin one lets a box be followed through a wall.
    pub hidden_width: f32,
}
```

世界里的一条直线，给 [`set_world_lines`](client.md#fn.set_world_lines) 用。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`

## `PixelFormat` {#PixelFormat}

```rust
pub enum PixelFormat {
        /// Red, green, blue, alpha.
        Rgba8 = sys::PIER_SURFACE_RGBA8,
        /// Blue, green, red, alpha.
        Bgra8 = sys::PIER_SURFACE_BGRA8,
        /// Blue, green and red multiplied by alpha, followed by alpha.
        Bgra8Premultiplied = sys::PIER_SURFACE_BGRA8_PREMULTIPLIED,
}
```

从上到下排列的 sRGB 图片的通道顺序和透明度表示方式。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

## `MouseButton` {#MouseButton}

```rust
pub enum MouseButton {
        /// Left button.
        Left,
        /// Right button.
        Right,
        /// Middle button.
        Middle,
        /// Back side button.
        Back,
        /// Forward side button.
        Forward,
        /// A button code from a newer host.
        Other(i32),
}
```

画面事件中报告的鼠标按键。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`、`From`

## `SurfaceEventKind` {#SurfaceEventKind}

```rust
pub enum SurfaceEventKind {
        /// Pointer moved. Consecutive moves can coalesce.
        Move,
        /// A button was pressed and captured.
        Down(MouseButton),
        /// A captured button was released, possibly outside the image.
        Up(MouseButton),
        /// Signed wheel delta.
        Wheel(i32),
        /// The pointer left the rectangle.
        Leave,
        /// Clear all pressed state after losing capture or overflowing the queue.
        Cancel,
        /// An event code from a newer host.
        Unknown(u32),
}
```

画面上的指针事件类型。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

## `SurfaceEvent` {#SurfaceEvent}

```rust
pub struct SurfaceEvent {
    /// The frame that was on screen when this event occurred.
    pub frame_id: u64,
    /// Horizontal pixel coordinate, possibly outside the image during a drag.
    pub x: f32,
    /// Vertical pixel coordinate, possibly outside the image during a drag.
    pub y: f32,
    /// What happened at this position.
    pub kind: SurfaceEventKind,
}
```

输入位置使用上次实际绘制的图片的像素坐标，而不是屏幕坐标。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`From`

## `SurfaceMetrics` {#SurfaceMetrics}

```rust
pub struct SurfaceMetrics {
    /// View width in logical GUI units.
    pub width: f32,
    /// View height in logical GUI units.
    pub height: f32,
    /// Physical pixels per logical GUI unit.
    pub scale: f32,
}
```

最近一次匹配到的界面大小和缩放比例。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`

## 常量 {#constants}

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="EMPTY_SCREEN"></span>`EMPTY_SCREEN` | `"pier_screen"` | [`open_screen`](client.md#fn.open_screen) 打开的界面位于最上层时 [`screen_name`](client.md#fn.screen_name) 读到的名字，也是在它上面创建浮层时要用的名字。 |
