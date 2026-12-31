//! Rust bindings for LeviLamina mods. Import [`prelude`] and use [`register_mod!`] to expose a mod.
//!
//! [`game`] provides players, entities, items and worlds. [`plugin`] registers event listeners,
//! commands and interfaces. [`runtime`] provides lifecycle, host access, logging and scheduling.
//! [`integrations`] connects mods and optional backends. [`data`] contains value types and NBT.
//! The raw ABI is available through [`sys`].

#![deny(missing_docs)]

extern crate self as levilamina;

pub use levilamina_sys as sys;

pub mod data;
pub mod game;
pub mod integrations;
pub mod plugin;
pub mod runtime;

#[macro_use]
#[path = "runtime/internal/mod.rs"]
mod rt;

pub use data::nbt::{NbtError, NbtFormat, NbtPathPart, NbtResult, NbtValue};
pub use data::types::{
    Ability, AbilityValue, BlockUpdate, Bounds, Difficulty, EquipSlot, GameMode, InputGroup,
    LocalTime, MessageType, PlayerPermission, PositionF64, PositionI32, RayHit, TitleKind,
    TitleTimes, Weather,
};
pub use game::block::{Block, BlockInfo};
pub use game::container::{Container, ContainerKind};
pub use game::entity::{Aabb, ActorEntry, Effect, Entity};
pub use game::item::{Enchant, ItemStack};
pub use game::player::{Player, PlayerInfo};
pub use game::scoreboard::{DisplaySlot, Objective, Scoreboard};
pub use game::selector::PlayerSel;
pub use game::simulation::SimPlayer;
pub use game::world::{
    BlockCell, Box3D, ChunkHold, IndexedScan, PaletteEntry, Placed, Placement, RegionHold, Scan,
    World,
};
pub use integrations::kvdb::KvDb;
// Compatibility re-exports for mods written against Pier v2. The v3 API groups host
// integrations under their owning modules, while these names remain source-compatible.
pub use data::nbt;
pub use integrations::service::CallError;
pub use integrations::{lane, script, service};
#[cfg(feature = "macros")]
pub use plugin::command::{Command, CommandEnum, CommandValue, SoftEnum};
pub use plugin::command::{CommandOrigin, CommandPermission, Invocation, ParamType, SoftEnumOp};
pub use plugin::event::{
    Event, EventPriority, EventRef, Listener, PlayerIdentity, Priority, Wiring,
};
pub use plugin::gui::{CustomForm, FormResponse, FormValue, ModalForm, SimpleForm};
pub use plugin::packet::{
    ConnectionState, Direction, Directions, Packet, PacketHook, Packets, Verdict,
};
pub use plugin::{command, event, gui};
pub use runtime::context::ModContext;
pub use runtime::host::{GamingStatus, Host, LoadedMod, ModDir};
pub use runtime::server::Server;
pub use runtime::{__init_runtime, __lifecycle, __load, LeviMod, ModSlot};
pub use runtime::{Error, LogLevel, Logger, Result, TaskId};

/// The internal entry point macro expansion uses. It is not a stable API and mod code must not
/// touch it directly.
#[doc(hidden)]
pub mod __rt {
    pub use crate::rt::registration::mod_flags;
    pub use crate::rt::runtime::{api, host_abi};
}

pub mod prelude {
    //! One `use levilamina::prelude::*;` brings in what writing a mod needs most.
    pub use crate::integrations::service;
    #[cfg(feature = "macros")]
    pub use crate::plugin::command::{Command, CommandEnum, CommandValue, SoftEnum};
    pub use crate::plugin::event::names;
    pub use crate::{
        nbt, register_mod, Block, ConnectionState, Container, Direction, Directions, Entity, Error,
        Event, EventRef, GameMode, GamingStatus, Host, ItemStack, LeviMod, Listener, LogLevel,
        Logger, ModContext, NbtValue, Packet, PacketHook, Packets, Player, PlayerIdentity,
        PlayerSel, Priority, Result, Server, TaskId, Verdict, Wiring, World,
    };
}
