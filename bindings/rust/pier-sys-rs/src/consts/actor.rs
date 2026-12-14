//! Actor properties, string properties and action codes, value by value against `sdk/abi.h`.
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

// ── PierActorNumProp ──────────────────────────────────────────

/// (G) Actor::getPosition().x (feet: getFeetPos for players; POS_* uses getPosition)
pub const PIER_APROP_POS_X: i32 = 0;
/// (G)
pub const PIER_APROP_POS_Y: i32 = 1;
/// (G)
pub const PIER_APROP_POS_Z: i32 = 2;
/// (G) Actor::getRotation().x
pub const PIER_APROP_ROT_PITCH: i32 = 3;
/// (G) Actor::getRotation().y
pub const PIER_APROP_ROT_YAW: i32 = 4;
/// (G) Actor::getDimensionId
pub const PIER_APROP_DIMENSION: i32 = 5;
/// (G) Actor::getHealth; heal/hurt via actions
pub const PIER_APROP_HEALTH: i32 = 6;
/// (G) Actor::getMaxHealth
pub const PIER_APROP_MAX_HEALTH: i32 = 7;
/// (G) Actor::isAlive
pub const PIER_APROP_IS_ALIVE: i32 = 8;
/// (G) Actor::isOnGround
pub const PIER_APROP_IS_ON_GROUND: i32 = 9;
/// (G) Actor::isInWater
pub const PIER_APROP_IS_IN_WATER: i32 = 10;
/// (G) Actor::isInLava
pub const PIER_APROP_IS_IN_LAVA: i32 = 11;
/// (G) Actor::isOnFire
pub const PIER_APROP_IS_ON_FIRE: i32 = 12;
/// (G) Actor::isInvisible
pub const PIER_APROP_IS_INVISIBLE: i32 = 13;
/// (G) Actor::isSneaking
pub const PIER_APROP_IS_SNEAKING: i32 = 14;
/// (G) Actor::isBaby
pub const PIER_APROP_IS_BABY: i32 = 15;
/// (G) Actor::isRiding
pub const PIER_APROP_IS_RIDING: i32 = 16;
/// (G) Actor::isTame
pub const PIER_APROP_IS_TAME: i32 = 17;
/// (G) Actor::getSpeedInMetersPerSecond
pub const PIER_APROP_SPEED: i32 = 18;
/// Appended: actor gap fill.
/// (G) Actor::getViewVector().x
pub const PIER_APROP_VIEW_X: i32 = 19;
/// (G) Actor::getViewVector().y
pub const PIER_APROP_VIEW_Y: i32 = 20;
/// (G) Actor::getViewVector().z
pub const PIER_APROP_VIEW_Z: i32 = 21;
/// (G) Actor::getVelocity().x
pub const PIER_APROP_VEL_X: i32 = 22;
/// (G) Actor::getVelocity().y
pub const PIER_APROP_VEL_Y: i32 = 23;
/// (G) Actor::getVelocity().z
pub const PIER_APROP_VEL_Z: i32 = 24;
/// (G) Actor::getHeadPos().x
pub const PIER_APROP_HEAD_X: i32 = 25;
/// (G) Actor::getHeadPos().y
pub const PIER_APROP_HEAD_Y: i32 = 26;
/// (G) Actor::getHeadPos().z
pub const PIER_APROP_HEAD_Z: i32 = 27;
/// (G) Actor::getFeetPos().x
pub const PIER_APROP_FEET_X: i32 = 28;
/// (G) Actor::getFeetPos().y
pub const PIER_APROP_FEET_Y: i32 = 29;
/// (G) Actor::getFeetPos().z
pub const PIER_APROP_FEET_Z: i32 = 30;
/// (G) Actor::getFallDistance
pub const PIER_APROP_FALL_DISTANCE: i32 = 31;
/// (G) Actor::isPersistent
pub const PIER_APROP_IS_PERSISTENT: i32 = 32;
/// (G) Actor::isLeashed
pub const PIER_APROP_IS_LEASHED: i32 = 33;
/// (G) Actor::isInvulnerable
pub const PIER_APROP_IS_INVULNERABLE: i32 = 34;
/// (G) Actor::getVariant
pub const PIER_APROP_VARIANT: i32 = 35;
/// (G) Actor::getMarkVariant
pub const PIER_APROP_MARK_VARIANT: i32 = 36;
/// (G) Actor::getScaleFactor
pub const PIER_APROP_SCALE: i32 = 37;
/// (G) Actor::getBrightness
pub const PIER_APROP_BRIGHTNESS: i32 = 38;
/// (G) Actor::getRadius
pub const PIER_APROP_RADIUS: i32 = 39;
/// (G) Actor::hasTotemEquipped
pub const PIER_APROP_HAS_TOTEM: i32 = 40;
/// (G) Actor::isInRain
pub const PIER_APROP_IS_IN_RAIN: i32 = 41;
/// (G) Actor::isInSnow
pub const PIER_APROP_IS_IN_SNOW: i32 = 42;
/// (G) Actor::isInThunderstorm
pub const PIER_APROP_IS_IN_THUNDERSTORM: i32 = 43;
/// (G) Actor::isFrozen
pub const PIER_APROP_IS_FROZEN: i32 = 44;
/// (G) unsupported since BDS 1.26.40: Actor::isInLove is gone, so the host always fails it
pub const PIER_APROP_IS_IN_LOVE: i32 = 45;
/// (G) Actor::getDeathTime
pub const PIER_APROP_DEATH_TIME: i32 = 46;
/// (G) Actor::hasPassenger
pub const PIER_APROP_HAS_PASSENGER: i32 = 47;
pub const PIER_APROP_IS_SPRINTING: i32 = 48;
pub const PIER_APROP_IS_SWIMMING: i32 = 49;
pub const PIER_APROP_IS_SLEEPING: i32 = 50;
pub const PIER_APROP_IS_SITTING: i32 = 51;
pub const PIER_APROP_IS_ANGRY: i32 = 52;
pub const PIER_APROP_STRENGTH: i32 = 53;
pub const PIER_APROP_IS_PLAYER: i32 = 54;
pub const PIER_APROP_IS_SIMULATED_PLAYER: i32 = 55;
pub const PIER_APROP_ENTITY_TYPE: i32 = 56;
pub const PIER_APROP_CAN_FLY: i32 = 57;
pub const PIER_APROP_IS_SURFACE_MOB: i32 = 58;

// ── PierActorStrProp ──────────────────────────────────────────

/// Actor::getTypeName
pub const PIER_ASTR_TYPE_NAME: i32 = 0;
/// Actor::getNameTag
pub const PIER_ASTR_NAME_TAG: i32 = 1;
/// Appended.
/// Actor::getScoreTag
pub const PIER_ASTR_SCORE_TAG: i32 = 2;
/// Actor::getFilteredNameTag
pub const PIER_ASTR_FILTERED_NAME: i32 = 3;
pub const PIER_ASTR_TAGS: i32 = 4;
pub const PIER_ASTR_OWNER_ID: i32 = 5;
