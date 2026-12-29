use super::*;

/// One candidate subclient for an entity packet broadcast. The excluded player is never offered.
#[derive(Clone, Copy, Debug)]
pub struct PacketRecipient {
    /// Entity being broadcast.
    pub actor: i64,
    /// Candidate player.
    pub player: i64,
    /// Dimension of the broadcast.
    pub dimension: i32,
    /// Engine packet ID.
    pub packet_id: i32,
    /// Subclient index on this connection.
    pub subclient: u32,
    /// Whether the recipient is the broadcast entity.
    pub is_actor: bool,
    /// Whether the player tracks the entity as nearby.
    pub tracking: bool,
}
/// Sends the original packet once to the selected subclients. Unclassifiable players use native routing.
pub fn select_packet_recipients(
    f: impl Fn(PacketRecipient) -> bool + Send + Sync + 'static,
) -> Result<EngineHook> {
    listen(sys::PIER_ENGINE_RECIPIENTS, move |p, o| unsafe {
        let q = &*p.cast::<sys::PierPacketRecipient>();
        *o.cast::<bool>() = f(PacketRecipient {
            actor: q.actor,
            player: q.player,
            dimension: q.dimension,
            packet_id: q.packet_id,
            subclient: q.subclient,
            is_actor: q.is_actor,
            tracking: q.tracking,
        });
    })
}
/// A request from the engine to count active players or visit players in one dimension.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum PlayerIteration {
    /// Count active players across dimensions.
    Count,
    /// Visit players belonging to this dimension.
    Dimension(i32),
}
/// Selects validated weak-player snapshots for engine callers when the callback returns true.
pub fn use_player_snapshots(
    f: impl Fn(PlayerIteration) -> bool + Send + Sync + 'static,
) -> Result<EngineHook> {
    listen(sys::PIER_ENGINE_PLAYERS, move |p, o| unsafe {
        let q = &*p.cast::<sys::PierPlayerIteration>();
        *o.cast::<bool>() = f(if q.counting {
            PlayerIteration::Count
        } else {
            PlayerIteration::Dimension(q.dimension)
        });
    })
}
/// A check of the vanilla locator bar's player waypoint group.
#[derive(Clone, Copy, Debug)]
pub struct WaypointGroup {
    /// Player viewing the group.
    pub viewer: i64,
    /// Whether a group exists and the bar's enabled state is unchanged.
    pub unchanged: bool,
    /// Whether that unchanged group is missing a live player.
    pub missing_player: bool,
}
/// Return false to skip an unnecessary native waypoint group update.
pub fn filter_waypoint_groups(
    f: impl Fn(WaypointGroup) -> bool + Send + Sync + 'static,
) -> Result<EngineHook> {
    listen(sys::PIER_ENGINE_WAYPOINT_GROUP, move |p, o| unsafe {
        let q = &*p.cast::<sys::PierWaypointGroup>();
        *o.cast::<bool>() = f(WaypointGroup {
            viewer: q.viewer,
            unchanged: q.unchanged,
            missing_player: q.missing_player,
        });
    })
}
/// One player's locator bar, before the engine puts the other players on it.
#[derive(Clone, Copy, Debug)]
pub struct LocatorBar {
    /// Player whose bar it is.
    pub viewer: i64,
    /// Dimension that player is in.
    pub dimension: i32,
    /// Whether the rule `playerWaypoints` puts the other players on it.
    pub shown: bool,
}
/// Answers for each player whether the others are on their locator bar.
///
/// The rule `playerWaypoints` is one for the whole server. Returning `false` here takes the
/// other players off this one bar, and `true` puts them on it. Waypoints a script added stay.
pub fn show_locator_bar(
    f: impl Fn(LocatorBar) -> bool + Send + Sync + 'static,
) -> Result<EngineHook> {
    listen(sys::PIER_ENGINE_LOCATOR_BAR, move |p, o| unsafe {
        let q = &*p.cast::<sys::PierLocatorBar>();
        let shown = &mut *o.cast::<bool>();
        *shown = f(LocatorBar {
            viewer: q.viewer,
            dimension: q.dimension,
            shown: *shown,
        });
    })
}
/// A waypoint texture band; the upper distance is exclusive.
#[derive(Clone, Copy, Debug)]
pub struct TextureBand {
    /// Inclusive lower distance.
    pub lower: i32,
    /// Exclusive upper distance, if bounded.
    pub upper: Option<i32>,
    /// Texture's icon width and height.
    pub size: [f32; 2],
}
/// A waypoint and its engine texture bands, borrowed during the style callback.
pub struct WaypointView<'a>(&'a sys::PierWaypointView);
impl WaypointView<'_> {
    /// ID of the viewing player.
    pub fn viewer(&self) -> i64 {
        self.0.viewer
    }
    /// Distance from the viewer to the waypoint.
    pub fn distance(&self) -> f32 {
        self.0.distance
    }
    /// Engine-calculated visibility for this viewer.
    pub fn visible(&self) -> bool {
        self.0.visible
    }
    /// Iterates bands in native selection order.
    pub fn textures(&self) -> impl ExactSizeIterator<Item = TextureBand> + '_ {
        let bands = if self.0.count == 0 {
            &[][..]
        } else {
            unsafe { std::slice::from_raw_parts(self.0.textures, self.0.count) }
        };
        bands.iter().map(|t| TextureBand {
            lower: t.lower,
            upper: t.bounded.then_some(t.upper),
            size: [t.width, t.height],
        })
    }
}
/// A texture choice and visibility override. The host dirties changed fields only.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum WaypointStyle {
    /// Use the original update.
    Native,
    /// Clear the current texture and apply this visibility.
    Clear(bool),
    /// Select a texture by index and apply this visibility.
    Select(usize, bool),
}
/// Selects the texture and visibility of each updated waypoint.
pub fn style_waypoints(
    f: impl Fn(WaypointView<'_>) -> WaypointStyle + Send + Sync + 'static,
) -> Result<EngineHook> {
    listen(sys::PIER_ENGINE_WAYPOINT_STYLE, move |p, o| unsafe {
        let choice = f(WaypointView(&*p.cast()));
        let out = &mut *o.cast::<sys::PierWaypointStyle>();
        match choice {
            WaypointStyle::Native => out.action = 0,
            WaypointStyle::Clear(v) => {
                out.action = 1;
                out.visible = v;
            }
            WaypointStyle::Select(i, v) => {
                out.action = 2;
                out.index = i;
                out.visible = v;
            }
        }
    })
}
/// Previous position recorded for a particular viewer and observed player.
#[derive(Clone, Copy, Debug, PartialEq)]
pub enum SentLocation {
    /// No record exists.
    Absent,
    /// A record without a position exists.
    Hidden,
    /// The last position sent.
    Position([f32; 3]),
}
impl SentLocation {
    fn raw(self) -> sys::PierSentLocation {
        let (kind, [x, y, z]) = match self {
            Self::Absent => (0, [0.; 3]),
            Self::Hidden => (1, [0.; 3]),
            Self::Position(v) => (2, v),
        };
        sys::PierSentLocation {
            kind,
            position: sys::PierEngineVec3 { x, y, z },
        }
    }
    fn read(v: sys::PierSentLocation) -> Option<Self> {
        match v.kind {
            0 => Some(Self::Absent),
            1 => Some(Self::Hidden),
            2 => Some(Self::Position(vec3(v.position))),
            _ => None,
        }
    }
}
/// A native pair action with an optional isolated sent-position entry.
pub struct LocatorPair<'a>(&'a sys::PierLocatorPair);
impl LocatorPair<'_> {
    /// Identity of the sender that owns these cached pairs.
    pub fn sender(&self) -> u64 {
        self.0.sender
    }
    /// Viewer and observed actor IDs, in that order.
    pub fn players(&self) -> (i64, i64) {
        (self.0.viewer, self.0.observed)
    }
    /// Viewer and observed dimensions. The second is absent without observed data.
    pub fn dimensions(&self) -> (i32, Option<i32>) {
        (
            self.0.viewer_dimension,
            self.0.has_data.then_some(self.0.observed_dimension),
        )
    }
    /// Whether the observed player is a spectator, if its record exists.
    pub fn spectator(&self) -> Option<bool> {
        self.0.has_data.then_some(self.0.spectator)
    }
    /// Whether the observed record contains a current position.
    pub fn has_position(&self) -> bool {
        self.0.has_position
    }
    /// Whether the engine would send a position for the supplied previous entry.
    pub fn should_send(&self, previous: SentLocation) -> bool {
        unsafe {
            (self.0.should_send.expect("pair check callback"))(self.0.context, &previous.raw())
        }
    }
    /// Runs the native action once and returns its updated isolated record.
    pub fn run(self, previous: SentLocation) -> Option<SentLocation> {
        let mut out = SentLocation::Absent.raw();
        unsafe { (self.0.run?)(self.0.context, &previous.raw(), &mut out) }
            .then(|| SentLocation::read(out))
            .flatten()
    }
}
/// The pair and lifecycle notifications of a locator sender.
pub enum LocatorEvent<'a> {
    /// Checks movement and may send a new position.
    Check(LocatorPair<'a>),
    /// Hides a single observed player.
    Hide(LocatorPair<'a>),
    /// All hide actions finished; discard this sender's cache.
    Reset(u64),
    /// A gameplay user left this sender: (sender, actor ID).
    Removed(u64, i64),
}
/// Return true to suppress a native pair action. An explicitly run action is never run twice.
pub fn on_locator(
    f: impl Fn(LocatorEvent<'_>) -> bool + Send + Sync + 'static,
) -> Result<EngineHook> {
    listen(sys::PIER_ENGINE_LOCATOR, move |p, o| unsafe {
        let q = &*p.cast::<sys::PierLocatorPair>();
        let event = match q.phase {
            0 => LocatorEvent::Check(LocatorPair(q)),
            1 => LocatorEvent::Hide(LocatorPair(q)),
            2 => LocatorEvent::Reset(q.sender),
            3 => LocatorEvent::Removed(q.sender, q.viewer),
            _ => return,
        };
        *o.cast::<bool>() = f(event);
    })
}
