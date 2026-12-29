//! Player properties, string properties and action codes, value by value against `sdk/abi.h`.
//!
//! All are `pub const i32` and not a Rust `enum`. The reason: on the ABI they are integers, and the
//! host may be newer than the mod and hand back a value this side does not recognize. An `enum`
//! meeting an unlisted discriminant is undefined behavior, while a constant is only a number that
//! matched nothing, and the latter can be handled gracefully as the host reporting an unknown
//! property while the former is memory unsafety.
//!
//! The values are ABI too and may only be appended, never reordered (contract §2.2). The agreement
//! of names and values is guarded one by one by the `sys-mirrors-abi` check.
//!
//! Comment ownership has to be right as well: a trailing comment that wraps in `abi.h` belongs to
//! the item above it and not the one below. A converter moving them in place attaches every wrapped
//! trailing comment to the wrong constant, and the last one dangles into a compile error, `expected
//! item after doc comment`. That compile error is luck; the ones attached wrongly before it give no
//! hint at all.

// ── PierPlayerNumProp ──────────────────────────────────────────

/// (G) Player::getPlayerGameType; write via player_set_gamemode
pub const PIER_PPROP_GAME_TYPE: i32 = 0;
/// (S) attribute Player::LEVEL()
pub const PIER_PPROP_LEVEL: i32 = 1;
/// (S) attribute Player::EXPERIENCE() (progress 0..1)
pub const PIER_PPROP_EXPERIENCE: i32 = 2;
/// (S) attribute Player::HUNGER()
pub const PIER_PPROP_HUNGER: i32 = 3;
/// (S) attribute Player::SATURATION()
pub const PIER_PPROP_SATURATION: i32 = 4;
/// (S) attribute Player::EXHAUSTION()
pub const PIER_PPROP_EXHAUSTION: i32 = 5;
/// (G) Player::getXpNeededForNextLevel
pub const PIER_PPROP_XP_NEEDED_NEXT_LEVEL: i32 = 6;
/// (G) Player::getLuck
pub const PIER_PPROP_LUCK: i32 = 7;
/// (G) Player::getSelectedItemSlot; set via player_set_selected_slot
pub const PIER_PPROP_SELECTED_SLOT: i32 = 8;
/// (G) Player::isOperator
pub const PIER_PPROP_IS_OPERATOR: i32 = 9;
/// (G) Player::canUseOperatorBlocks
pub const PIER_PPROP_CAN_USE_OPERATOR_BLOCKS: i32 = 10;
/// (G) Player::isFlying
pub const PIER_PPROP_IS_FLYING: i32 = 11;
/// (G) Player::canJump
pub const PIER_PPROP_CAN_JUMP: i32 = 12;
/// (G) Player::isEmoting
pub const PIER_PPROP_IS_EMOTING: i32 = 13;
/// (G) Player feet inside the bounds of an ongoing raid
pub const PIER_PPROP_IS_IN_RAID: i32 = 14;
/// (G) Player::isHurt
pub const PIER_PPROP_IS_HURT: i32 = 15;
/// (G) Player::isScoping
pub const PIER_PPROP_IS_SCOPING: i32 = 16;
/// (G) Player::canSleep
pub const PIER_PPROP_CAN_SLEEP: i32 = 17;
/// (G) Player::hasRespawnPosition
pub const PIER_PPROP_HAS_RESPAWN_POSITION: i32 = 18;
/// (G) Player::getClientSubId
pub const PIER_PPROP_CLIENT_SUB_ID: i32 = 19;
pub const PIER_PPROP_CAN_USE_ABILITY: i32 = 20;
/// (G) Player::canUseAbility; ability index passed via player_action GET path — see
/// player_can_use_ability
/// Appended: player gap fill.
/// (G) Player::getDirection (0=S,1=W,2=N,3=E)
pub const PIER_PPROP_DIRECTION: i32 = 21;
/// (G) Player::getChunkRadius
pub const PIER_PPROP_CHUNK_RADIUS: i32 = 22;
/// (G) getNetworkStatus().mPing (ms)
pub const PIER_PPROP_NETWORK_RTT: i32 = 23;
/// (G) Player::getPlatform
pub const PIER_PPROP_PLATFORM: i32 = 24;
/// (G) Player::getEnchantmentSeed
pub const PIER_PPROP_ENCHANTMENT_SEED: i32 = 25;
/// (G) Player::isUsingItem
pub const PIER_PPROP_IS_USING_ITEM: i32 = 26;
/// (G) Player::isBlocking
pub const PIER_PPROP_IS_BLOCKING: i32 = 27;
/// (G) Player::isGliding
pub const PIER_PPROP_IS_GLIDING: i32 = 28;
/// (G) Player::isSwimming
pub const PIER_PPROP_IS_SWIMMING: i32 = 29;
/// (G) Player::getPlayerPermissionLevel
pub const PIER_PPROP_PERMISSION_LEVEL: i32 = 30;
/// (G) Player::getScore
pub const PIER_PPROP_SCORE: i32 = 31;
/// (G) Actor::getFallDistance
pub const PIER_PPROP_FALL_DISTANCE: i32 = 32;
/// (G) Actor::isDead
pub const PIER_PPROP_IS_DEAD: i32 = 33;
/// (G) Player::hasDiedBefore
pub const PIER_PPROP_HAS_DIED_BEFORE: i32 = 34;
/// (G) Actor::getDimensionId
pub const PIER_PPROP_DIMENSION: i32 = 35;
/// (G) Player::isPlayerInitialized; 1 for a simulated player
pub const PIER_PPROP_IS_INITIALIZED: i32 = 36;
pub const PIER_PPROP_IS_SLEEPING: i32 = 37;
pub const PIER_PPROP_IS_SIMULATED: i32 = 38;
pub const PIER_PPROP_ITEM_USE_DURATION: i32 = 39;
pub const PIER_PPROP_XP_EARNED_AT_LEVEL: i32 = 40;
pub const PIER_PPROP_CAN_FLY: i32 = 41;
/// (G) the `PIER_INPUT_*` categories the server has locked, bit n for category n; write via
/// `player_set_input_lock`.
pub const PIER_PPROP_INPUT_LOCKS: i32 = 42;

// The categories of player_set_input_lock.
pub const PIER_INPUT_CAMERA: i32 = 1;
/// 4 to 8 together.
pub const PIER_INPUT_MOVEMENT: i32 = 2;
pub const PIER_INPUT_LATERAL_MOVEMENT: i32 = 4;
/// Flying down as well.
pub const PIER_INPUT_SNEAK: i32 = 5;
/// Flying up as well.
pub const PIER_INPUT_JUMP: i32 = 6;
pub const PIER_INPUT_MOUNT: i32 = 7;
pub const PIER_INPUT_DISMOUNT: i32 = 8;
pub const PIER_INPUT_MOVE_FORWARD: i32 = 9;
pub const PIER_INPUT_MOVE_BACKWARD: i32 = 10;
pub const PIER_INPUT_MOVE_LEFT: i32 = 11;
pub const PIER_INPUT_MOVE_RIGHT: i32 = 12;

// ── PierPlayerStrProp ──────────────────────────────────────────

/// Player::getRealName
pub const PIER_PSTR_REAL_NAME: i32 = 0;
/// Player::getUuid().asString()
pub const PIER_PSTR_UUID: i32 = 1;
/// Player::getXuid
pub const PIER_PSTR_XUID: i32 = 2;
/// Player::getIPAndPort
pub const PIER_PSTR_IP_AND_PORT: i32 = 3;
/// Player::getLocaleCode
pub const PIER_PSTR_LOCALE_CODE: i32 = 4;
/// Actor::getNameTag (display name)
pub const PIER_PSTR_NAME_TAG: i32 = 5;
/// Appended.
/// SNBT {x,y,z} or "" if none
pub const PIER_PSTR_LAST_DEATH_POS: i32 = 6;
/// dimension id as string
pub const PIER_PSTR_LAST_DEATH_DIMENSION: i32 = 7;
/// SNBT {ping,avg_ping,packet_loss,max_ping}
pub const PIER_PSTR_NETWORK_STATUS: i32 = 8;
/// Player::getPlatformOnlineId
pub const PIER_PSTR_PLATFORM_ONLINE_ID: i32 = 9;
pub const PIER_PSTR_RESPAWN_POS: i32 = 10;
pub const PIER_PSTR_SELECTED_ITEM: i32 = 11;
pub const PIER_PSTR_DEVICE_MODEL: i32 = 12;
/// Raw personal spawn point as SNBT; an empty string means no personal point.
pub const PIER_PSTR_PERSONAL_SPAWN: i32 = 13;
