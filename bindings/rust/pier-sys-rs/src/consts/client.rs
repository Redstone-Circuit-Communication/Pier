//! The keys of the second client group: `client_get_num`, `client_get_str` and
//! `client_action`. Append-only, mirrored from `abi.h`; an unknown key makes a call return
//! false, which the safe layer reports as unsupported.

/// Surface layout flags.
pub const PIER_SURFACE_VISIBLE: u32 = 1;
pub const PIER_SURFACE_INTERACTIVE: u32 = 2;

/// Surface pixel formats.
pub const PIER_SURFACE_RGBA8: u32 = 0;
pub const PIER_SURFACE_BGRA8: u32 = 1;
pub const PIER_SURFACE_BGRA8_PREMULTIPLIED: u32 = 2;

/// Surface pointer events.
pub const PIER_SURFACE_MOVE: u32 = 1;
pub const PIER_SURFACE_DOWN: u32 = 2;
pub const PIER_SURFACE_UP: u32 = 3;
pub const PIER_SURFACE_WHEEL: u32 = 4;
pub const PIER_SURFACE_LEAVE: u32 = 5;
pub const PIER_SURFACE_CANCEL: u32 = 6;

/// `client_get_num` keys. Keys 0 to 5 read the local player.
pub const PIER_CPROP_POS_X: i32 = 0;
pub const PIER_CPROP_POS_Y: i32 = 1;
pub const PIER_CPROP_POS_Z: i32 = 2;
pub const PIER_CPROP_PITCH: i32 = 3;
pub const PIER_CPROP_YAW: i32 = 4;
pub const PIER_CPROP_DIMENSION: i32 = 5;
pub const PIER_CPROP_GUI_SCALE: i32 = 6;
pub const PIER_CPROP_SERVER_PING_MS: i32 = 7;
pub const PIER_CPROP_IS_SHOWING_MENU: i32 = 8;
pub const PIER_CPROP_IS_SHOWING_PAUSE_SCREEN: i32 = 9;
pub const PIER_CPROP_IS_PLAYING: i32 = 10;
pub const PIER_CPROP_IS_IN_REALM: i32 = 11;
pub const PIER_CPROP_IS_GAME_INPUT_ENABLED: i32 = 12;
pub const PIER_CPROP_HEALTH: i32 = 13;
pub const PIER_CPROP_MAX_HEALTH: i32 = 14;
pub const PIER_CPROP_IS_ON_GROUND: i32 = 15;
pub const PIER_CPROP_IS_IN_WATER: i32 = 16;
pub const PIER_CPROP_IS_SNEAKING: i32 = 17;
pub const PIER_CPROP_IS_SPRINTING: i32 = 18;
pub const PIER_CPROP_IS_SWIMMING: i32 = 19;
pub const PIER_CPROP_IS_ON_FIRE: i32 = 20;
pub const PIER_CPROP_IS_FLYING: i32 = 21;
pub const PIER_CPROP_GAME_TYPE: i32 = 22;
pub const PIER_CPROP_SELECTED_SLOT: i32 = 23;
pub const PIER_CPROP_VEL_X: i32 = 24;
pub const PIER_CPROP_VEL_Y: i32 = 25;
pub const PIER_CPROP_VEL_Z: i32 = 26;
pub const PIER_CPROP_XP_NEEDED_NEXT_LEVEL: i32 = 27;
pub const PIER_CPROP_IS_LEAVING_GAME: i32 = 28;
pub const PIER_CPROP_IS_EXITING_LEVEL: i32 = 29;
pub const PIER_CPROP_IS_IN_BED_SCREEN: i32 = 30;
pub const PIER_CPROP_IS_IN_DEATH_SCREEN: i32 = 31;
pub const PIER_CPROP_IS_SHOWING_LOADING_SCREEN: i32 = 32;
pub const PIER_CPROP_IS_SHOWING_PROGRESS_SCREEN: i32 = 33;
pub const PIER_CPROP_IS_SHOWING_WORLD_PROGRESS_SCREEN: i32 = 34;
pub const PIER_CPROP_IS_SHOWING_DEATH_SCREEN: i32 = 35;
pub const PIER_CPROP_IS_SHOWING_SERVER_FORM: i32 = 36;
pub const PIER_CPROP_IS_IN_WORLD_WITHOUT_MENU: i32 = 37;
pub const PIER_CPROP_IS_WORLD_ACTIVE: i32 = 38;
pub const PIER_CPROP_HAS_LEVEL: i32 = 39;
pub const PIER_CPROP_IS_PRE_GAME: i32 = 40;
pub const PIER_CPROP_IS_IN_MULTIPLAYER_GAME: i32 = 41;
pub const PIER_CPROP_IS_MULTIPLAYER_CLIENT: i32 = 42;
pub const PIER_CPROP_IS_PRIMARY_LEVEL_MULTIPLAYER: i32 = 43;
pub const PIER_CPROP_IS_PRIMARY_LEVEL_CROSS_PLATFORM: i32 = 44;
pub const PIER_CPROP_IS_KEYBOARD_ENABLED: i32 = 45;
pub const PIER_CPROP_IS_USING_CONTROLLER: i32 = 46;
pub const PIER_CPROP_IS_USING_TOUCHSCREEN: i32 = 47;
pub const PIER_CPROP_IS_MOUSE_GRABBED: i32 = 48;
pub const PIER_CPROP_IS_MOUSE_AND_KEYBOARD: i32 = 49;
pub const PIER_CPROP_HAS_CONNECTED_CONTROLLER: i32 = 50;
pub const PIER_CPROP_CONTROLLER_ID: i32 = 51;
pub const PIER_CPROP_IS_TOUCH_GAMEPLAY_ALLOWED: i32 = 52;
pub const PIER_CPROP_IS_SPLIT_SCREEN_ACTIVE: i32 = 53;
pub const PIER_CPROP_SPLIT_SCREEN_COUNT: i32 = 54;
pub const PIER_CPROP_GUI_SCALE_OFFSET: i32 = 55;
pub const PIER_CPROP_IS_EDU_MODE: i32 = 56;
pub const PIER_CPROP_IS_IN_EDITOR: i32 = 57;
pub const PIER_CPROP_IS_READY_TO_RENDER: i32 = 58;
pub const PIER_CPROP_IS_FULL_VANILLA_PACK_ON_STACK: i32 = 59;
pub const PIER_CPROP_SERVER_CONNECTION_TIME: i32 = 60;
pub const PIER_CPROP_REMOTE_SERVER_TIME_MS: i32 = 61;
pub const PIER_CPROP_REMOTE_SERVER_NETWORK_TIME_MS: i32 = 62;
pub const PIER_CPROP_FRAME_ALPHA: i32 = 63;
pub const PIER_CPROP_GAME_UPDATE_SECONDS: i32 = 64;
pub const PIER_CPROP_IS_PRIMARY_CLIENT: i32 = 65;
pub const PIER_CPROP_USER_ID: i32 = 66;
pub const PIER_CPROP_IS_GAMEPLAY_TIPS_ENABLED: i32 = 67;
pub const PIER_CPROP_HAS_COMMANDS: i32 = 68;

/// `client_get_str` keys.
pub const PIER_CSTR_SCREEN_NAME: i32 = 0;
pub const PIER_CSTR_TOP_SCREEN_NAME: i32 = 1;
pub const PIER_CSTR_PLATFORM_ID: i32 = 2;
pub const PIER_CSTR_PLATFORM_ONLINE_ID: i32 = 3;
pub const PIER_CSTR_LOCAL_XUID: i32 = 4;
pub const PIER_CSTR_LOCAL_UUID: i32 = 5;
pub const PIER_CSTR_LOCAL_NAME_TAG: i32 = 6;
pub const PIER_CSTR_CLIPBOARD: i32 = 7;
pub const PIER_CSTR_SELECTED_ITEM_ID: i32 = 8;
pub const PIER_CSTR_TARGET_BLOCK: i32 = 9;
pub const PIER_CSTR_WORLD_CAMERA: i32 = 10;
pub const PIER_CSTR_PLACEMENT_TARGET: i32 = 11;
pub const PIER_CSTR_LANGUAGE: i32 = 12;
