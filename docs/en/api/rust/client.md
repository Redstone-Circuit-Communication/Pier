# levilamina::plugin::client

Client-only capabilities.

**Check the host target at run time**

The same table layout is used on both targets. Server builds fill client slots with
stubs. The host rejects a mod built for the wrong target during the handshake.

Decide with [`is_available`](client.md#fn.is_available) and not with a `cfg`.

**A callback runs on the client thread**

Not the server thread. A hotkey callback must not touch server state. It implements
`Fn + Send + Sync`; use interior mutability for captured state.

## Functions {#functions}

### `plugin::client::is_available` {#fn.is_available}

```rust
pub fn is_available() -> bool
```

Whether this host was built for the client target, meaning whether the `client_*` slots
reach a client rather than the stubs of a server.

- Return type: `bool`

### `plugin::client::is_in_level` {#fn.is_in_level}

```rust
pub fn is_in_level() -> Result<bool>
```

Whether the client is currently in a world.

- Return type: `Result<bool>`

### `plugin::client::local_player_name` {#fn.local_player_name}

```rust
pub fn local_player_name() -> Result<String>
```

The name of the local player. Not being in a world is an `Err`.

- Return type: `Result<String>`

### `plugin::client::screen_name` {#fn.screen_name}

```rust
pub fn screen_name() -> Result<String>
```

The current screen name, such as `"hud_screen"` or `"pause_screen"`.

- Return type: `Result<String>`

### `plugin::client::open_screen` {#fn.open_screen}

```rust
pub fn open_screen() -> Result<()>
```

Opens an empty game screen over the current one, for the surfaces a mod creates on
[`EMPTY_SCREEN`](client.md#EMPTY_SCREEN).

The game frees the mouse, stops the player's input and draws the world behind, as it does for
screens of its own. It is on top a frame or two later. Escape closes it unless the mod cancels
the key, and so does leaving the world.

**Errors**
Another mod has it open, or the client has no screen yet. Client thread only.

- Return type: `Result<()>`

### `plugin::client::close_screen` {#fn.close_screen}

```rust
pub fn close_screen() -> bool
```

Closes the screen of [`open_screen`](client.md#fn.open_screen). Returns whether it was open. Client thread only.

- Return type: `bool`

### `plugin::client::register_key` {#fn.register_key}

```rust
pub fn register_key(
    name: &str,
    key_codes: &[i32],
    allow_remap: bool,
    handler: impl Fn(KeyAction, i32) + Send + Sync + 'static,
) -> Result<KeyBinding>
```

Registers a hotkey.

`key_codes` is the default binding and `allow_remap` decides whether the player may
change it in the settings.
The callback receives (action, focus impact) and both run on the client thread.

- Parameters:
    - name : `&str`
    - key_codes : `&[i32]`
    - allow_remap : `bool`
    - handler : `impl Fn(KeyAction, i32) + Send + Sync + 'static`
- Return type: `Result<KeyBinding>`

### `plugin::client::property` {#fn.property}

```rust
pub fn property(prop: i32) -> Result<f64>
```

One numeric client property by its `PIER_CPROP_*` key.

An `Err` covers a host without the slot, a key this host does not know, and a key about
the local player read while the client is not in a world.

- Parameters:
    - prop : `i32`
- Return type: `Result<f64>`

### `plugin::client::local_position` {#fn.local_position}

```rust
pub fn local_position() -> Result<[f64; 3]>
```

The local player's feet position as `[x, y, z]`, the point `get_player_position` reports.

- Return type: `Result<[f64; 3]>`

### `plugin::client::local_rotation` {#fn.local_rotation}

```rust
pub fn local_rotation() -> Result<(f32, f32)>
```

The local player's `(pitch, yaw)` in degrees; a negative pitch looks up.

- Return type: `Result<(f32, f32)>`

### `plugin::client::local_dimension` {#fn.local_dimension}

```rust
pub fn local_dimension() -> Result<i32>
```

The id of the dimension the local player is in.

- Return type: `Result<i32>`

### `plugin::client::gui_scale` {#fn.gui_scale}

```rust
pub fn gui_scale() -> Result<f32>
```

The GUI scale this client draws with.

- Return type: `Result<f32>`

### `plugin::client::server_ping_ms` {#fn.server_ping_ms}

```rust
pub fn server_ping_ms() -> Result<u64>
```

The round trip to the server in milliseconds, as this client measures it.

- Return type: `Result<u64>`

### `plugin::client::is_showing_menu` {#fn.is_showing_menu}

```rust
pub fn is_showing_menu() -> Result<bool>
```

Whether a menu screen is showing.

- Return type: `Result<bool>`

### `plugin::client::is_showing_pause_screen` {#fn.is_showing_pause_screen}

```rust
pub fn is_showing_pause_screen() -> Result<bool>
```

Whether the pause screen is showing.

- Return type: `Result<bool>`

### `plugin::client::is_playing` {#fn.is_playing}

```rust
pub fn is_playing() -> Result<bool>
```

Whether the client is playing a world.

- Return type: `Result<bool>`

### `plugin::client::is_in_realm` {#fn.is_in_realm}

```rust
pub fn is_in_realm() -> Result<bool>
```

Whether the world is a Realm.

- Return type: `Result<bool>`

### `plugin::client::is_game_input_enabled` {#fn.is_game_input_enabled}

```rust
pub fn is_game_input_enabled() -> Result<bool>
```

Whether game input reaches the world, which a screen on top takes away.

- Return type: `Result<bool>`

### `plugin::client::top_screen_name` {#fn.top_screen_name}

```rust
pub fn top_screen_name() -> Result<String>
```

The topmost screen of the client's screen stack.

- Return type: `Result<String>`

### `plugin::client::send_command` {#fn.send_command}

```rust
pub fn send_command(command: &str) -> Result<()>
```

Sends a command as the local player. Success means sent; the server checks permissions and reports the result.

- Parameters:
    - command : `&str`
- Return type: `Result<()>`

### `plugin::client::show_message` {#fn.show_message}

```rust
pub fn show_message(text: &str) -> Result<()>
```

Shows `text` in this client's chat. Nothing is sent to a server.

- Parameters:
    - text : `&str`
- Return type: `Result<()>`

### `plugin::client::set_action_bar` {#fn.set_action_bar}

```rust
pub fn set_action_bar(text: &str) -> Result<()>
```

Shows `text` above the hotbar on this client.

- Parameters:
    - text : `&str`
- Return type: `Result<()>`

### `plugin::client::play_ui_sound` {#fn.play_ui_sound}

```rust
pub fn play_ui_sound(name: &str, volume: f32, pitch: f32) -> Result<()>
```

Plays a UI sound by name on this client, such as `"random.click"`.

- Parameters:
    - name : `&str`
    - volume : `f32`
    - pitch : `f32`
- Return type: `Result<()>`

### `plugin::client::grab_mouse` {#fn.grab_mouse}

```rust
pub fn grab_mouse() -> Result<()>
```

Captures the mouse for the game, as a click into the world does.

- Return type: `Result<()>`

### `plugin::client::release_mouse` {#fn.release_mouse}

```rust
pub fn release_mouse() -> Result<()>
```

Releases the mouse to the screen.

- Return type: `Result<()>`

### `plugin::client::set_input_disabled` {#fn.set_input_disabled}

```rust
pub fn set_input_disabled(disabled: bool) -> Result<()>
```

Disables or enables game input.

- Parameters:
    - disabled : `bool`
- Return type: `Result<()>`

### `plugin::client::leave_level` {#fn.leave_level}

```rust
pub fn leave_level() -> Result<()>
```

Leaves the current world for the menus. The engine does it asynchronously.

- Return type: `Result<()>`

### `plugin::client::registered_keys` {#fn.registered_keys}

```rust
pub fn registered_keys() -> Result<Vec<String>>
```

Every key binding name the key registry holds, whichever mod registered it.

- Return type: `Result<Vec<String>>`

### `plugin::client::has_key` {#fn.has_key}

```rust
pub fn has_key(name: &str) -> Result<bool>
```

Whether a key binding of this name is registered.

- Parameters:
    - name : `&str`
- Return type: `Result<bool>`

### `plugin::client::target_block` {#fn.target_block}

```rust
pub fn target_block() -> Result<Option<[i32; 3]>>
```

The block under the crosshair, or `None` on a miss or entity hit.
Reads the client's last hit, not a server-side ray cast.

- Return type: `Result<Option<[i32; 3]>>`

### `plugin::client::placement_target` {#fn.placement_target}

```rust
pub fn placement_target() -> Result<Option<[i32; 3]>>
```

The cell next to the face under the crosshair, or `None` on a miss or entity hit.

- Return type: `Result<Option<[i32; 3]>>`

### `plugin::client::world_camera` {#fn.world_camera}

```rust
pub fn world_camera() -> Result<WorldCamera>
```

Reads the last perspective camera during world rendering. Returns an error outside a world view.

- Return type: `Result<WorldCamera>`

### `plugin::client::set_suspend_input` {#fn.set_suspend_input}

```rust
pub fn set_suspend_input(suspended: bool) -> Result<()>
```

Suspends or resumes all input.

- Parameters:
    - suspended : `bool`
- Return type: `Result<()>`

### `plugin::client::set_suspend_directional_input` {#fn.set_suspend_directional_input}

```rust
pub fn set_suspend_directional_input(suspended: bool) -> Result<()>
```

Suspends or resumes movement input.

- Parameters:
    - suspended : `bool`
- Return type: `Result<()>`

### `plugin::client::set_game_input_enabled` {#fn.set_game_input_enabled}

```rust
pub fn set_game_input_enabled(enabled: bool) -> Result<()>
```

Enables or disables game input.

- Parameters:
    - enabled : `bool`
- Return type: `Result<()>`

### `plugin::client::refocus_mouse` {#fn.refocus_mouse}

```rust
pub fn refocus_mouse(lost: bool) -> Result<()>
```

Gives the mouse back to the game; `lost` tells the engine the focus was lost.

- Parameters:
    - lost : `bool`
- Return type: `Result<()>`

### `plugin::client::mute_audio` {#fn.mute_audio}

```rust
pub fn mute_audio() -> Result<()>
```

Mutes the client's audio.

- Return type: `Result<()>`

### `plugin::client::unmute_audio` {#fn.unmute_audio}

```rust
pub fn unmute_audio() -> Result<()>
```

Unmutes the client's audio.

- Return type: `Result<()>`

### `plugin::client::fade_out_music` {#fn.fade_out_music}

```rust
pub fn fade_out_music() -> Result<()>
```

Fades out the music that is playing.

- Return type: `Result<()>`

### `plugin::client::set_gui_scale_offset` {#fn.set_gui_scale_offset}

```rust
pub fn set_gui_scale_offset(offset: i32) -> Result<()>
```

Sets the GUI scale offset.

- Parameters:
    - offset : `i32`
- Return type: `Result<()>`

### `plugin::client::reset_player_movement` {#fn.reset_player_movement}

```rust
pub fn reset_player_movement() -> Result<()>
```

Resets the local player's movement input.

- Return type: `Result<()>`

### `plugin::client::push_leave_game_screen` {#fn.push_leave_game_screen}

```rust
pub fn push_leave_game_screen() -> Result<()>
```

Opens the screen that asks whether to leave the world.

- Return type: `Result<()>`

### `plugin::client::open_content_log_history` {#fn.open_content_log_history}

```rust
pub fn open_content_log_history() -> Result<()>
```

Opens the content log history.

- Return type: `Result<()>`

### `plugin::client::set_clipboard` {#fn.set_clipboard}

```rust
pub fn set_clipboard(text: &str) -> Result<()>
```

Writes `text` to the system clipboard.

- Parameters:
    - text : `&str`
- Return type: `Result<()>`

### `plugin::client::navigate_how_to_play` {#fn.navigate_how_to_play}

```rust
pub fn navigate_how_to_play(topic: &str) -> Result<()>
```

Opens the How to Play screen at `topic`, or at its start for an empty topic.

- Parameters:
    - topic : `&str`
- Return type: `Result<()>`

### `plugin::client::options` {#fn.options}

```rust
pub fn options() -> Result<Vec<(String, String)>>
```

Every client option as `(key, value)` pairs, in the text form `options.txt` stores.

- Return type: `Result<Vec<(String, String)>>`

### `plugin::client::option` {#fn.option}

```rust
pub fn option(key: &str) -> Result<String>
```

One client option by its `options.txt` key, such as `"gfx_field_of_view"`.

- Parameters:
    - key : `&str`
- Return type: `Result<String>`

### `plugin::client::set_option` {#fn.set_option}

```rust
pub fn set_option(key: &str, value: &str) -> Result<()>
```

Writes one client option from its `options.txt` text form. The engine keeps what it can
parse and reports nothing, so a caller that needs to know reads the key back.

- Parameters:
    - key : `&str`
    - value : `&str`
- Return type: `Result<()>`

### `plugin::client::set_world_lines` {#fn.set_world_lines}

```rust
pub fn set_world_lines(set: u32, dimension: i32, lines: &[WorldLine]) -> Result<()>
```

Draws lines in the world, along with everything else in it.

An image over the screen is a frame or more behind the camera and in front of every block.
These lines stay where they are however fast the view turns, and blocks hide them. They show
while the local player is in `dimension`, below every menu and the HUD.

Each call replaces the set `set` of this mod, a number the mod picks, and an empty slice
removes it. The lines stay until then or until the mod unloads, so a call is needed only when
they change. At most 16384 lines in a set.

**Errors**
Too many lines, a coordinate or width out of range, or a game without the step they are drawn
in. Client thread only.

- Parameters:
    - set : `u32`
    - dimension : `i32`
    - lines : `&[WorldLine]`
- Return type: `Result<()>`

## `Client` {#Client}

```rust
pub struct Client;
```

The client as a value, for the property table below: `Client.health()` reads the local
player's health and `Client.is_mouse_grabbed()` asks the client instance.

- Implements: `Debug`, `Clone`, `Copy`, `Default`, `PartialEq`, `Eq`

### `Client::pos_x` {#Client.pos_x}

```rust
pub fn pos_x(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::pos_y` {#Client.pos_y}

```rust
pub fn pos_y(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::pos_z` {#Client.pos_z}

```rust
pub fn pos_z(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::pitch` {#Client.pitch}

```rust
pub fn pitch(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::yaw` {#Client.yaw}

```rust
pub fn yaw(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::dimension` {#Client.dimension}

```rust
pub fn dimension(&self) -> Result<i32>
```

- Return type: `Result<i32>`

### `Client::gui_scale` {#Client.gui_scale}

```rust
pub fn gui_scale(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::server_ping_ms` {#Client.server_ping_ms}

```rust
pub fn server_ping_ms(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::is_showing_menu` {#Client.is_showing_menu}

```rust
pub fn is_showing_menu(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_showing_pause_screen` {#Client.is_showing_pause_screen}

```rust
pub fn is_showing_pause_screen(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_playing` {#Client.is_playing}

```rust
pub fn is_playing(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_in_realm` {#Client.is_in_realm}

```rust
pub fn is_in_realm(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_game_input_enabled` {#Client.is_game_input_enabled}

```rust
pub fn is_game_input_enabled(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::health` {#Client.health}

```rust
pub fn health(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::max_health` {#Client.max_health}

```rust
pub fn max_health(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::is_on_ground` {#Client.is_on_ground}

```rust
pub fn is_on_ground(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_in_water` {#Client.is_in_water}

```rust
pub fn is_in_water(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_sneaking` {#Client.is_sneaking}

```rust
pub fn is_sneaking(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_sprinting` {#Client.is_sprinting}

```rust
pub fn is_sprinting(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_swimming` {#Client.is_swimming}

```rust
pub fn is_swimming(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_on_fire` {#Client.is_on_fire}

```rust
pub fn is_on_fire(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_flying` {#Client.is_flying}

```rust
pub fn is_flying(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::game_type` {#Client.game_type}

```rust
pub fn game_type(&self) -> Result<i32>
```

- Return type: `Result<i32>`

### `Client::selected_slot` {#Client.selected_slot}

```rust
pub fn selected_slot(&self) -> Result<i32>
```

- Return type: `Result<i32>`

### `Client::vel_x` {#Client.vel_x}

```rust
pub fn vel_x(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::vel_y` {#Client.vel_y}

```rust
pub fn vel_y(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::vel_z` {#Client.vel_z}

```rust
pub fn vel_z(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::xp_needed_next_level` {#Client.xp_needed_next_level}

```rust
pub fn xp_needed_next_level(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::is_leaving_game` {#Client.is_leaving_game}

```rust
pub fn is_leaving_game(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_exiting_level` {#Client.is_exiting_level}

```rust
pub fn is_exiting_level(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_in_bed_screen` {#Client.is_in_bed_screen}

```rust
pub fn is_in_bed_screen(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_in_death_screen` {#Client.is_in_death_screen}

```rust
pub fn is_in_death_screen(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_showing_loading_screen` {#Client.is_showing_loading_screen}

```rust
pub fn is_showing_loading_screen(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_showing_progress_screen` {#Client.is_showing_progress_screen}

```rust
pub fn is_showing_progress_screen(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_showing_world_progress_screen` {#Client.is_showing_world_progress_screen}

```rust
pub fn is_showing_world_progress_screen(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_showing_death_screen` {#Client.is_showing_death_screen}

```rust
pub fn is_showing_death_screen(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_showing_server_form` {#Client.is_showing_server_form}

```rust
pub fn is_showing_server_form(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_in_world_without_menu` {#Client.is_in_world_without_menu}

```rust
pub fn is_in_world_without_menu(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_world_active` {#Client.is_world_active}

```rust
pub fn is_world_active(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::has_level` {#Client.has_level}

```rust
pub fn has_level(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_pre_game` {#Client.is_pre_game}

```rust
pub fn is_pre_game(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_in_multiplayer_game` {#Client.is_in_multiplayer_game}

```rust
pub fn is_in_multiplayer_game(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_multiplayer_client` {#Client.is_multiplayer_client}

```rust
pub fn is_multiplayer_client(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_primary_level_multiplayer` {#Client.is_primary_level_multiplayer}

```rust
pub fn is_primary_level_multiplayer(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_primary_level_cross_platform` {#Client.is_primary_level_cross_platform}

```rust
pub fn is_primary_level_cross_platform(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_keyboard_enabled` {#Client.is_keyboard_enabled}

```rust
pub fn is_keyboard_enabled(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_using_controller` {#Client.is_using_controller}

```rust
pub fn is_using_controller(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_using_touchscreen` {#Client.is_using_touchscreen}

```rust
pub fn is_using_touchscreen(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_mouse_grabbed` {#Client.is_mouse_grabbed}

```rust
pub fn is_mouse_grabbed(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_mouse_and_keyboard` {#Client.is_mouse_and_keyboard}

```rust
pub fn is_mouse_and_keyboard(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::has_connected_controller` {#Client.has_connected_controller}

```rust
pub fn has_connected_controller(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::controller_id` {#Client.controller_id}

```rust
pub fn controller_id(&self) -> Result<i32>
```

- Return type: `Result<i32>`

### `Client::is_touch_gameplay_allowed` {#Client.is_touch_gameplay_allowed}

```rust
pub fn is_touch_gameplay_allowed(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_split_screen_active` {#Client.is_split_screen_active}

```rust
pub fn is_split_screen_active(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::split_screen_count` {#Client.split_screen_count}

```rust
pub fn split_screen_count(&self) -> Result<i32>
```

- Return type: `Result<i32>`

### `Client::gui_scale_offset` {#Client.gui_scale_offset}

```rust
pub fn gui_scale_offset(&self) -> Result<i32>
```

- Return type: `Result<i32>`

### `Client::is_edu_mode` {#Client.is_edu_mode}

```rust
pub fn is_edu_mode(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_in_editor` {#Client.is_in_editor}

```rust
pub fn is_in_editor(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_ready_to_render` {#Client.is_ready_to_render}

```rust
pub fn is_ready_to_render(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::is_full_vanilla_pack_on_stack` {#Client.is_full_vanilla_pack_on_stack}

```rust
pub fn is_full_vanilla_pack_on_stack(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::server_connection_time` {#Client.server_connection_time}

```rust
pub fn server_connection_time(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::remote_server_time_ms` {#Client.remote_server_time_ms}

```rust
pub fn remote_server_time_ms(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::remote_server_network_time_ms` {#Client.remote_server_network_time_ms}

```rust
pub fn remote_server_network_time_ms(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::frame_alpha` {#Client.frame_alpha}

```rust
pub fn frame_alpha(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::game_update_seconds` {#Client.game_update_seconds}

```rust
pub fn game_update_seconds(&self) -> Result<f64>
```

- Return type: `Result<f64>`

### `Client::is_primary_client` {#Client.is_primary_client}

```rust
pub fn is_primary_client(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::user_id` {#Client.user_id}

```rust
pub fn user_id(&self) -> Result<i32>
```

- Return type: `Result<i32>`

### `Client::is_gameplay_tips_enabled` {#Client.is_gameplay_tips_enabled}

```rust
pub fn is_gameplay_tips_enabled(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::has_commands` {#Client.has_commands}

```rust
pub fn has_commands(&self) -> Result<bool>
```

- Return type: `Result<bool>`

### `Client::screen_name` {#Client.screen_name}

```rust
pub fn screen_name(&self) -> Result<String>
```

- Return type: `Result<String>`

### `Client::top_screen_name` {#Client.top_screen_name}

```rust
pub fn top_screen_name(&self) -> Result<String>
```

- Return type: `Result<String>`

### `Client::platform_id` {#Client.platform_id}

```rust
pub fn platform_id(&self) -> Result<String>
```

- Return type: `Result<String>`

### `Client::platform_online_id` {#Client.platform_online_id}

```rust
pub fn platform_online_id(&self) -> Result<String>
```

- Return type: `Result<String>`

### `Client::local_xuid` {#Client.local_xuid}

```rust
pub fn local_xuid(&self) -> Result<String>
```

- Return type: `Result<String>`

### `Client::local_uuid` {#Client.local_uuid}

```rust
pub fn local_uuid(&self) -> Result<String>
```

- Return type: `Result<String>`

### `Client::local_name_tag` {#Client.local_name_tag}

```rust
pub fn local_name_tag(&self) -> Result<String>
```

- Return type: `Result<String>`

### `Client::clipboard` {#Client.clipboard}

```rust
pub fn clipboard(&self) -> Result<String>
```

- Return type: `Result<String>`

### `Client::selected_item_id` {#Client.selected_item_id}

```rust
pub fn selected_item_id(&self) -> Result<String>
```

- Return type: `Result<String>`

### `Client::language` {#Client.language}

```rust
pub fn language(&self) -> Result<String>
```

The code of the language the game is shown in, such as `zh_CN`. It fails before the
game has chosen one, so a mod reads it again when a screen opens.

- Return type: `Result<String>`

## `Surface` {#Surface}

```rust
pub struct Surface(/* private */);
```

A mod-owned overlay. Clones share one image and input queue. Dropping the last clone
removes it. All surface operations are thread-safe. Stop and join worker threads before
unloading the mod.

- Implements: `Debug`, `Clone`

### `Surface::new` {#Surface.new}

```rust
pub fn new(screen: &str, layout: SurfaceLayout) -> Result<Self>
```

Creates an overlay on a named screen such as `start_screen` or `hud_screen`.
A server host or an invalid layout returns an error.

- Parameters:
    - screen : `&str`
    - layout : `SurfaceLayout`
- Return type: `Result<Self>`

### `Surface::set_layout` {#Surface.set_layout}

```rust
pub fn set_layout(&self, layout: SurfaceLayout) -> Result<()>
```

Updates geometry, visibility and input flags without re-uploading pixels.

- Parameters:
    - layout : `SurfaceLayout`
- Return type: `Result<()>`

### `Surface::present` {#Surface.present}

```rust
pub fn present(&self, image: SurfaceImage<'_>) -> Result<()>
```

Submits one complete image. A newer frame can replace one not yet drawn.

- Parameters:
    - image : `SurfaceImage<'_>`
- Return type: `Result<()>`

### `Surface::poll_event` {#Surface.poll_event}

```rust
pub fn poll_event(&self) -> Option<SurfaceEvent>
```

Pops the oldest event without blocking. Returns `None` when the queue is empty.

- Return type: `Option<SurfaceEvent>`

### `Surface::metrics` {#Surface.metrics}

```rust
pub fn metrics(&self) -> Option<SurfaceMetrics>
```

Returns the logical view size and GUI scale, or `None` before the first matching view.

- Return type: `Option<SurfaceMetrics>`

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

A screen rectangle in logical GUI units, measured from the upper left.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`

### `SurfaceLayout::new` {#SurfaceLayout.new}

```rust
pub const fn new(x: f32, y: f32, width: f32, height: f32) -> Self
```

Creates a visible, non-interactive rectangle at layer zero.

- Parameters:
    - x : `f32`
    - y : `f32`
    - width : `f32`
    - height : `f32`
- Return type: `Self`

### `SurfaceLayout::layer` {#SurfaceLayout.layer}

```rust
pub const fn layer(mut self, layer: i32) -> Self
```

Sets the draw order. Higher values appear on top.

- Parameters:
    - layer : `i32`
- Return type: `Self`

### `SurfaceLayout::visible` {#SurfaceLayout.visible}

```rust
pub const fn visible(mut self, visible: bool) -> Self
```

Shows or hides the overlay without discarding its image.

- Parameters:
    - visible : `bool`
- Return type: `Self`

### `SurfaceLayout::interactive` {#SurfaceLayout.interactive}

```rust
pub const fn interactive(mut self, enabled: bool) -> Self
```

Chooses whether this rectangle consumes mouse buttons and scrolling.

- Parameters:
    - enabled : `bool`
- Return type: `Self`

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

A borrowed frame. The host copies its pixels before `present` returns.

- Implements: `Debug`, `Clone`, `Copy`

### `SurfaceImage::new` {#SurfaceImage.new}

```rust
pub fn new(width: u32, height: u32, format: PixelFormat, pixels: &'a [u8]) -> Self
```

Wraps a tightly packed frame in the given pixel format without copying it.

- Parameters:
    - width : `u32`
    - height : `u32`
    - format : `PixelFormat`
    - pixels : `&'a [u8]`
- Return type: `Self`

### `SurfaceImage::rgba8` {#SurfaceImage.rgba8}

```rust
pub fn rgba8(width: u32, height: u32, pixels: &'a [u8]) -> Self
```

A tightly packed RGBA image with frame ID zero.

- Parameters:
    - width : `u32`
    - height : `u32`
    - pixels : `&'a [u8]`
- Return type: `Self`

### `SurfaceImage::with_stride` {#SurfaceImage.with_stride}

```rust
pub const fn with_stride(mut self, bytes: usize) -> Self
```

Sets the byte distance between row starts for a padded pixel buffer.

- Parameters:
    - bytes : `usize`
- Return type: `Self`

### `SurfaceImage::with_frame_id` {#SurfaceImage.with_frame_id}

```rust
pub const fn with_frame_id(mut self, id: u64) -> Self
```

Associates input with a particular frame of the mod's UI.

- Parameters:
    - id : `u64`
- Return type: `Self`

## `KeyBinding` {#KeyBinding}

```rust
pub struct KeyBinding {
    // private fields
}
```

One registered hotkey. Dropping it deregisters.

- Implements: `Debug`, `Drop`

### `KeyBinding::name` {#KeyBinding.name}

```rust
pub fn name(&self) -> &str
```

Returns the name used to register this hotkey.

- Return type: `&str`

### `KeyBinding::key_codes` {#KeyBinding.key_codes}

```rust
pub fn key_codes(&self) -> Result<Vec<i32>>
```

The key codes currently bound. They differ from the defaults once the player has
rebound them.

- Return type: `Result<Vec<i32>>`

### `KeyBinding::forget` {#KeyBinding.forget}

```rust
pub fn forget(mut self)
```

Keeps it alive until the mod unloads, when the host clears it.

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

A key action.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

### `KeyAction::from_i32` {#KeyAction.from_i32}

```rust
pub fn from_i32(v: i32) -> KeyAction
```

Converts a host action code into a known action or `KeyAction::Unknown`.

- Parameters:
    - v : `i32`
- Return type: `KeyAction`

### `KeyAction::is_down` {#KeyAction.is_down}

```rust
pub fn is_down(self) -> bool
```

Returns `true` only for `KeyAction::Down`.

- Return type: `bool`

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

The world camera for projecting block outlines onto client surfaces.

- Implements: `Clone`, `Copy`, `Debug`, `PartialEq`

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

One straight line in the world, for [`set_world_lines`](client.md#fn.set_world_lines).

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`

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

Byte order and alpha representation of a top-down sRGB image.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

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

A mouse button reported by a surface.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`, `From`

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

An input transition on a surface.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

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

Input in the last drawn image's pixel coordinates, not screen coordinates.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `From`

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

Size and scale of the last matching client view.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`

## Constants {#constants}

| Name | Value | Description |
|---|---|---|
| <span id="EMPTY_SCREEN"></span>`EMPTY_SCREEN` | `"pier_screen"` | What [`screen_name`](client.md#fn.screen_name) reads while the screen of [`open_screen`](client.md#fn.open_screen) is on top, and the name to create its surfaces on. |
