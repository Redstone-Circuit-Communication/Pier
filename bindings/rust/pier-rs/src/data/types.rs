//! The value types every domain shares.
//!
//! Only things without behavior belong here: coordinates, enums and bit flags. They touch
//! no `PierApi`, so domain modules can share them without depending on one another.
//!
//! # Enums carry `from_i32` and return an `Option`
//!
//! The host may be newer than the mod and report a value this side does not recognize
//! (contract §2.2). A `None` from `from_i32` means the host reported an unrecognized
//! value and stays apart from the value being 0 (§5.2). The other direction uses `as_i32`,
//! where no unknown value can arise.

/// A block-cell coordinate as `(x, y, z)`, in world space.
pub type PositionI32 = (i32, i32, i32);
/// An exact world-space coordinate as `(x, y, z)`, measured in blocks.
pub type PositionF64 = (f64, f64, f64);

/// A closed box, with both corners included.
#[derive(serde::Deserialize, Debug, Clone, Copy, PartialEq, Eq)]
pub struct Bounds {
    /// Lowest block coordinate on each axis; this corner is included.
    pub min: PositionI32,
    /// Highest block coordinate on each axis; this corner is included.
    pub max: PositionI32,
}

impl Bounds {
    /// Builds a box from any two corners, taking the smaller and larger per axis, so a caller
    /// need not sort them first.
    pub fn new(a: PositionI32, b: PositionI32) -> Bounds {
        Bounds {
            min: (a.0.min(b.0), a.1.min(b.1), a.2.min(b.2)),
            max: (a.0.max(b.0), a.1.max(b.1), a.2.max(b.2)),
        }
    }

    /// The cell count per axis. The interval is closed, so it is max - min + 1.
    pub fn size(&self) -> (u64, u64, u64) {
        let d = |lo: i32, hi: i32| (hi as i64 - lo as i64 + 1).max(0) as u64;
        (
            d(self.min.0, self.max.0),
            d(self.min.1, self.max.1),
            d(self.min.2, self.max.2),
        )
    }

    /// The total cell count. A `u64` is used because a selection spanning a dimension easily
    /// overflows a `u32`.
    pub fn volume(&self) -> u64 {
        let (x, y, z) = self.size();
        x.saturating_mul(y).saturating_mul(z)
    }

    /// Returns whether the closed box contains the given block coordinate.
    pub fn contains(&self, p: PositionI32) -> bool {
        p.0 >= self.min.0
            && p.0 <= self.max.0
            && p.1 >= self.min.1
            && p.1 <= self.max.1
            && p.2 >= self.min.2
            && p.2 <= self.max.2
    }
}

/// The game mode. The values are part of the ABI, through `player_set_gamemode`.
///
/// Note that `Spectator` is 6 and not 3: the values in between mean other things in the
/// engine, and guessing one from the order sets the player to a different mode without an
/// error.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum GameMode {
    /// Standard survival play with health and hunger rules.
    Survival = 0,
    /// Creative play with the engine's creative-mode rules.
    Creative = 1,
    /// Adventure play, where block interaction follows item restrictions.
    Adventure = 2,
    /// Spectator play; the host ABI value is `6`, not the next enum index.
    Spectator = 6,
}

impl GameMode {
    /// Converts a host ABI value to a known game mode.
    ///
    /// Returns `None` when the value is not recognized.
    pub fn from_i32(v: i32) -> Option<GameMode> {
        Some(match v {
            0 => GameMode::Survival,
            1 => GameMode::Creative,
            2 => GameMode::Adventure,
            6 => GameMode::Spectator,
            _ => return None,
        })
    }

    /// Returns the numeric value expected by the host ABI.
    pub fn as_i32(self) -> i32 {
        self as i32
    }
}

/// The player permission level, through `PIER_PACT_SET_PERMISSION_LEVEL` and
/// `PIER_PPROP_PERMISSION_LEVEL`.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum PlayerPermission {
    /// A visitor with the most limited player permissions.
    Visitor = 0,
    /// A regular member of the world.
    Member = 1,
    /// An operator with elevated permissions.
    Operator = 2,
    /// In the engine this means customized per item and is not a level above Operator.
    Custom = 3,
}

impl PlayerPermission {
    /// Converts a host ABI value to a known permission level.
    ///
    /// Returns `None` when the value is not recognized.
    pub fn from_i32(v: i32) -> Option<PlayerPermission> {
        Some(match v {
            0 => PlayerPermission::Visitor,
            1 => PlayerPermission::Member,
            2 => PlayerPermission::Operator,
            3 => PlayerPermission::Custom,
            _ => return None,
        })
    }

    /// Returns the numeric value expected by the host ABI.
    pub fn as_i32(self) -> i32 {
        self as i32
    }
}

/// The weather. The three states of `set_weather`.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Weather {
    /// Clear weather.
    Clear = 0,
    /// Rain without a thunderstorm.
    Rain = 1,
    /// A thunderstorm with rain and lightning.
    Thunder = 2,
}

impl Weather {
    /// Converts a host ABI value to a known weather state.
    ///
    /// Returns `None` when the value is not recognized.
    pub fn from_i32(v: i32) -> Option<Weather> {
        Some(match v {
            0 => Weather::Clear,
            1 => Weather::Rain,
            2 => Weather::Thunder,
            _ => return None,
        })
    }

    /// Returns the numeric value expected by the host ABI.
    pub fn as_i32(self) -> i32 {
        self as i32
    }
}

/// The difficulty.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Difficulty {
    /// Peaceful difficulty.
    Peaceful = 0,
    /// Easy difficulty.
    Easy = 1,
    /// Normal difficulty.
    Normal = 2,
    /// Hard difficulty.
    Hard = 3,
}

impl Difficulty {
    /// Converts a host ABI value to a known difficulty.
    ///
    /// Returns `None` when the value is not recognized.
    pub fn from_i32(v: i32) -> Option<Difficulty> {
        Some(match v {
            0 => Difficulty::Peaceful,
            1 => Difficulty::Easy,
            2 => Difficulty::Normal,
            3 => Difficulty::Hard,
            _ => return None,
        })
    }

    /// Returns the numeric value expected by the host ABI.
    pub fn as_i32(self) -> i32 {
        self as i32
    }
}

/// The `TextPacketType` of `player_send_message_typed`.
///
/// The host falls back to `Raw` on an out-of-range value, so no fallback branch is needed
/// here. The variants carrying an author or parameters, Chat, Whisper and Translate, take
/// a single body string on the ABI, and the author field reaches the client empty.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum MessageType {
    /// A plain message without chat formatting.
    Raw = 0,
    /// A player chat message.
    Chat = 1,
    /// A message interpreted by the client as a translation key.
    Translate = 2,
    /// A short popup message.
    Popup = 3,
    /// A popup displayed in the jukebox notification area.
    JukeboxPopup = 4,
    /// A small tip message displayed on screen.
    Tip = 5,
    /// A system-generated message.
    SystemMessage = 6,
    /// A whisper-style chat message.
    Whisper = 7,
    /// An announcement-style chat message.
    Announcement = 8,
    /// A whisper whose body is represented by a text object.
    TextObjectWhisper = 9,
    /// A message whose body is represented by a text object.
    TextObject = 10,
    /// An announcement whose body is represented by a text object.
    TextObjectAnnouncement = 11,
}

impl MessageType {
    /// Returns the numeric value expected by the host ABI.
    pub fn as_i32(self) -> i32 {
        self as i32
    }
}

/// The `SetTitlePacketPayload::TitleType` of `player_send_title`.
///
/// The three TextObject variants at 6 through 8 need a `ResolvedTextObject`, which the
/// host refuses explicitly, so they are not offered here at all.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum TitleKind {
    /// Clears the currently displayed title and subtitle.
    Clear = 0,
    /// Resets title display state to the client defaults.
    Reset = 1,
    /// Displays the main title.
    Title = 2,
    /// Displays a subtitle below the main title.
    Subtitle = 3,
    /// Displays text in the action bar.
    Actionbar = 4,
    /// Updates title timing without displaying text.
    Times = 5,
}

impl TitleKind {
    /// Returns the numeric value expected by the host ABI.
    pub fn as_i32(self) -> i32 {
        self as i32
    }

    /// The host does not read the `text` argument of Clear, Reset and Times.
    /// Returns whether this title kind uses the supplied text argument.
    pub fn uses_text(self) -> bool {
        matches!(
            self,
            TitleKind::Title | TitleKind::Subtitle | TitleKind::Actionbar
        )
    }
}

/// The three title durations, in ticks.
///
/// All three are given together or not at all: the host refuses a half-specified
/// combination rather than guessing the rest for the caller, since half a set of durations
/// has no sensible default.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct TitleTimes {
    /// Ticks the title takes to fade in.
    pub fade_in: i32,
    /// Ticks the title remains fully visible.
    pub stay: i32,
    /// Ticks the title takes to fade out.
    pub fade_out: i32,
}

impl TitleTimes {
    /// Creates a complete set of title timings, measured in game ticks.
    pub const fn new(fade_in: i32, stay: i32, fade_out: i32) -> TitleTimes {
        TitleTimes {
            fade_in,
            stay,
            fade_out,
        }
    }
}

impl Default for TitleTimes {
    /// Matching the vanilla `/title` defaults: half a second in, three seconds held, half a
    /// second out.
    fn default() -> TitleTimes {
        TitleTimes::new(10, 60, 10)
    }
}

/// Tells the engine which follow-up work a block write needs.
///
/// `NONE` is fastest and leaves the client unaware that the block changed, so a bulk fill
/// has to resynchronize afterwards, otherwise the player keeps seeing the old world until
/// that chunk is resent.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct BlockUpdate(pub i32);

impl BlockUpdate {
    /// Notify the neighbors, meaning redstone, liquid flow and block updates.
    pub const NEIGHBORS: BlockUpdate = BlockUpdate(1);
    /// Synchronize to the client.
    pub const NETWORK: BlockUpdate = BlockUpdate(2);
    /// Both, equivalent to `/setblock`.
    pub const DEFAULT: BlockUpdate = BlockUpdate(3);
    /// Neither. For a bulk fill, resynchronizing afterwards.
    pub const NONE: BlockUpdate = BlockUpdate(0);

    /// Returns the raw update flags passed to the host.
    pub fn bits(self) -> i32 {
        self.0
    }
}

impl Default for BlockUpdate {
    fn default() -> BlockUpdate {
        BlockUpdate::DEFAULT
    }
}

/// An equipment slot. The numbering `actor_get_equipped_item` and `player_get_equipment`
/// use.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum EquipSlot {
    /// The item held in the main hand.
    MainHand = 0,
    /// The item held in the off hand.
    OffHand = 1,
    /// The helmet armor slot.
    Helmet = 2,
    /// The chestplate armor slot.
    Chestplate = 3,
    /// The leggings armor slot.
    Leggings = 4,
    /// The boots armor slot.
    Boots = 5,
}

impl EquipSlot {
    /// Converts a host ABI value to an equipment slot.
    ///
    /// Returns `None` when the value is not recognized.
    pub fn from_i32(v: i32) -> Option<EquipSlot> {
        Some(match v {
            0 => EquipSlot::MainHand,
            1 => EquipSlot::OffHand,
            2 => EquipSlot::Helmet,
            3 => EquipSlot::Chestplate,
            4 => EquipSlot::Leggings,
            5 => EquipSlot::Boots,
            _ => return None,
        })
    }

    /// Returns the numeric value expected by the host ABI.
    pub fn as_i32(self) -> i32 {
        self as i32
    }
}

/// A group of a player's own inputs, which the server can lock: see
/// [`crate::game::player::Player::set_input_lock`]. The engine's `ClientInputLockCategory`.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum InputGroup {
    /// Turning the camera.
    Camera = 1,
    /// Every movement: lateral movement, sneaking, jumping, mounting and dismounting.
    Movement = 2,
    /// Walking in any direction, and the joystick.
    LateralMovement = 4,
    /// Sneaking, and flying down.
    Sneak = 5,
    /// Jumping, and flying up.
    Jump = 6,
    /// Getting onto an entity.
    Mount = 7,
    /// Getting off an entity.
    Dismount = 8,
    /// Walking forward.
    MoveForward = 9,
    /// Walking backward.
    MoveBackward = 10,
    /// Walking left.
    MoveLeft = 11,
    /// Walking right.
    MoveRight = 12,
}

impl InputGroup {
    /// Returns the numeric value expected by the host ABI.
    pub fn as_i32(self) -> i32 {
        self as i32
    }
}

/// A player ability bit. The index of `PIER_PACT_SET_ABILITY` and
/// `PIER_PACT_CAN_USE_ABILITY`.
///
/// The three carrying `Speed` are floating-point abilities and the rest are boolean.
/// Passing the wrong type raises no error and only has the value interpreted differently,
/// which is why [`Ability::is_float`] exists and
/// [`crate::game::player::Player::set_ability`] checks against it.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Ability {
    /// May place blocks.
    Build = 0,
    /// May break blocks.
    Mine = 1,
    /// May use doors, switches, and similar controls.
    DoorsAndSwitches = 2,
    /// May open containers.
    OpenContainers = 3,
    /// May attack other players.
    AttackPlayers = 4,
    /// May attack non-player actors.
    AttackMobs = 5,
    /// Has operator-level privileges.
    Operator = 6,
    /// May use teleportation.
    Teleport = 7,
    /// Does not take damage.
    Invulnerable = 8,
    /// Is currently flying.
    Flying = 9,
    /// Is allowed to start flying.
    MayFly = 10,
    /// May use instant building behavior.
    Instabuild = 11,
    /// May summon lightning.
    Lightning = 12,
    /// The flying speed multiplier; this is a floating-point ability.
    FlySpeed = 13,
    /// The walking speed multiplier; this is a floating-point ability.
    WalkSpeed = 14,
    /// Cannot send chat messages.
    Muted = 15,
    /// Has world-builder privileges.
    WorldBuilder = 16,
    /// May move through blocks.
    NoClip = 17,
    /// Has privileged-builder capabilities.
    PrivilegedBuilder = 18,
    /// The vertical flying speed multiplier; this is a floating-point ability.
    VerticalFlySpeed = 19,
}

impl Ability {
    /// Returns whether this ability stores a floating-point value instead of a boolean.
    pub fn is_float(self) -> bool {
        matches!(
            self,
            Ability::FlySpeed | Ability::WalkSpeed | Ability::VerticalFlySpeed
        )
    }

    /// Returns the numeric value expected by the host ABI.
    pub fn as_i32(self) -> i32 {
        self as i32
    }
}

/// The value an ability bit can take. There is a boolean family and a floating-point
/// family, and [`Ability::is_float`] decides which applies.
pub trait AbilityValue: Copy {
    /// Whether the value is boolean rather than a numeric speed.
    const IS_BOOL: bool;

    /// Converts the value to the floating-point representation passed through the ABI.
    fn as_f64(self) -> f64;
}

impl AbilityValue for bool {
    const IS_BOOL: bool = true;
    fn as_f64(self) -> f64 {
        if self {
            1.0
        } else {
            0.0
        }
    }
}

macro_rules! impl_numeric_ability_value {
    ($($t:ty),* $(,)?) => {$(
        impl AbilityValue for $t {
            const IS_BOOL: bool = false;
            fn as_f64(self) -> f64 {
                self as f64
            }
        }
    )*};
}

impl_numeric_ability_value!(f32, f64, i8, i16, i32, i64, u8, u16, u32, u64);

/// A block, actor, or miss reported by an engine ray trace.
#[derive(Debug, Clone, PartialEq)]
pub enum RayHit {
    /// It hit an actor.
    Entity {
        /// Persistent actor unique ID, suitable for `Entity::from_id`.
        id: i64,
        /// Exact hit position in world coordinates.
        pos: PositionF64,
    },
    /// It hit a block. `facing` is the face hit and `block` is the block cell coordinate.
    Block {
        /// Block-cell coordinate of the hit.
        block: PositionI32,
        /// Engine face index of the side that was hit.
        facing: i32,
        /// Runtime block name, such as `minecraft:stone`.
        name: String,
        /// Exact hit position in world coordinates.
        pos: PositionF64,
    },
    /// Nothing was within range. This is not an error and stays apart from the question being
    /// unanswerable (contract §5.2).
    None,
}

impl RayHit {
    /// Returns the hit block coordinate, or `None` for an entity hit or a miss.
    pub fn block_pos(&self) -> Option<PositionI32> {
        match self {
            RayHit::Block { block, .. } => Some(*block),
            _ => None,
        }
    }

    /// Returns the hit actor identifier, or `None` for a block hit or a miss.
    pub fn entity_id(&self) -> Option<i64> {
        match self {
            RayHit::Entity { id, .. } => Some(*id),
            _ => None,
        }
    }

    /// Returns whether the ray completed without hitting an actor or block.
    pub fn is_none(&self) -> bool {
        matches!(self, RayHit::None)
    }
}

/// The local time, from `PIER_SYS_LOCAL_TIME`.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub struct LocalTime {
    /// Calendar year in local time.
    pub year: i32,
    /// Month of the year, as reported by the host.
    pub month: i32,
    /// Day of the month, as reported by the host.
    pub day: i32,
    /// Hour of the day in local time.
    pub hour: i32,
    /// Minute within the hour.
    pub minute: i32,
    /// Second within the minute.
    pub second: i32,
    /// Millisecond within the second.
    pub ms: i32,
}

/// One attribute of an entity as `Entity::attribute_info` reads it.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct AttributeValue {
    /// Current value of the attribute.
    pub current: f64,
    /// Lowest allowed value.
    pub min: f64,
    /// Highest allowed value.
    pub max: f64,
    /// Default value used when the attribute is reset.
    pub default: f64,
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn an_input_group_is_the_category_the_abi_numbers() {
        use crate::sys;
        for (group, number) in [
            (InputGroup::Camera, sys::PIER_INPUT_CAMERA),
            (InputGroup::Movement, sys::PIER_INPUT_MOVEMENT),
            (
                InputGroup::LateralMovement,
                sys::PIER_INPUT_LATERAL_MOVEMENT,
            ),
            (InputGroup::Sneak, sys::PIER_INPUT_SNEAK),
            (InputGroup::Jump, sys::PIER_INPUT_JUMP),
            (InputGroup::Mount, sys::PIER_INPUT_MOUNT),
            (InputGroup::Dismount, sys::PIER_INPUT_DISMOUNT),
            (InputGroup::MoveForward, sys::PIER_INPUT_MOVE_FORWARD),
            (InputGroup::MoveBackward, sys::PIER_INPUT_MOVE_BACKWARD),
            (InputGroup::MoveLeft, sys::PIER_INPUT_MOVE_LEFT),
            (InputGroup::MoveRight, sys::PIER_INPUT_MOVE_RIGHT),
        ] {
            assert_eq!(group.as_i32(), number, "{group:?}");
        }
    }

    #[test]
    fn game_mode_numbers_are_the_engines_and_not_the_order() {
        assert_eq!(GameMode::from_i32(6), Some(GameMode::Spectator));
        assert_eq!(GameMode::from_i32(3), None);
        for mode in [
            GameMode::Survival,
            GameMode::Creative,
            GameMode::Adventure,
            GameMode::Spectator,
        ] {
            assert_eq!(GameMode::from_i32(mode.as_i32()), Some(mode));
        }
    }

    #[test]
    fn an_enum_rejects_a_number_it_does_not_list() {
        assert_eq!(Weather::from_i32(3), None);
        assert_eq!(Difficulty::from_i32(4), None);
        assert_eq!(EquipSlot::from_i32(6), None);
        assert_eq!(PlayerPermission::from_i32(4), None);
        assert_eq!(Weather::from_i32(2), Some(Weather::Thunder));
    }

    #[test]
    fn a_box_is_closed_on_both_ends_and_takes_its_corners_in_either_order() {
        let b = Bounds::new((5, 10, -3), (1, 12, -1));
        assert_eq!(b.min, (1, 10, -3));
        assert_eq!(b.max, (5, 12, -1));
        assert_eq!(b.size(), (5, 3, 3));
        assert_eq!(b.volume(), 45);
        assert!(b.contains((1, 10, -3)));
        assert!(b.contains((5, 12, -1)));
        assert!(!b.contains((6, 10, -3)));
    }

    #[test]
    fn only_a_title_a_subtitle_and_an_action_bar_carry_text() {
        assert!(TitleKind::Title.uses_text());
        assert!(TitleKind::Subtitle.uses_text());
        assert!(TitleKind::Actionbar.uses_text());
        assert!(!TitleKind::Clear.uses_text());
        assert!(!TitleKind::Times.uses_text());
    }

    #[test]
    fn the_default_title_times_are_the_vanilla_ones() {
        let t = TitleTimes::default();
        assert_eq!((t.fade_in, t.stay, t.fade_out), (10, 60, 10));
    }

    #[test]
    fn only_the_three_speed_abilities_are_floating_point() {
        let floats = [
            Ability::FlySpeed,
            Ability::WalkSpeed,
            Ability::VerticalFlySpeed,
        ];
        for ability in floats {
            assert!(ability.is_float());
        }
        for ability in [
            Ability::Build,
            Ability::Flying,
            Ability::NoClip,
            Ability::Muted,
        ] {
            assert!(!ability.is_float());
        }
    }

    #[test]
    fn a_block_write_updates_both_neighbors_and_clients_by_default() {
        assert_eq!(BlockUpdate::default().bits(), 3);
        assert_eq!(BlockUpdate::NONE.bits(), 0);
        assert_eq!(
            BlockUpdate::NEIGHBORS.bits() | BlockUpdate::NETWORK.bits(),
            3
        );
    }
}
