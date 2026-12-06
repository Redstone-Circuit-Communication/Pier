//! Snapshots of live, loaded world data. Coordinates passed as chunk coordinates use 16-block units.

use super::{VillageInfo, World};
use crate::data::nbt::NbtValue;
use crate::data::types::{Bounds, PositionF64, PositionI32};
use crate::game::entity::Aabb;
use crate::rt::error::{Error, Result};
use crate::rt::ffi::{call_out_str, collect_strs, s};
use serde::{de::DeserializeOwned, Deserialize};

/// The two independent block queues maintained by each loaded chunk.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum TickQueue {
    /// Block updates explicitly scheduled for a later tick.
    Scheduled,
    /// Updates stored in the chunk's random tick queue.
    Random,
}

/// One pending entry, including entries marked for removal by the engine.
#[derive(Debug, Clone, PartialEq, Eq, Deserialize)]
pub struct BlockTick {
    /// World-space block position.
    pub pos: PositionI32,
    /// Namespaced block identifier.
    pub block: String,
    /// Absolute level tick at which this entry becomes eligible.
    pub due: u64,
    /// Engine ordering offset for entries due on the same tick.
    pub priority: i32,
    /// Whether this entry was marked for removal.
    pub removed: bool,
}

/// Structure metadata stored in a loaded chunk.
#[derive(Debug, Clone, PartialEq, Eq, Deserialize)]
pub struct ChunkStructures {
    /// Individual hardcoded structure spawning positions.
    pub spawn_positions: Vec<PositionI32>,
    /// Structure-piece boxes from this chunk's component registry, with inclusive endpoints.
    pub pieces: Vec<Bounds>,
}

/// An incoming link in the engine's redstone circuit graph.
#[derive(Debug, Clone, PartialEq, Eq, Deserialize)]
pub struct CircuitSource {
    /// Block position of the source component.
    pub pos: PositionI32,
    /// Strength lost along the link.
    pub dampening: i32,
    /// Whether the source powers the component directly.
    pub direct: bool,
    /// Current source strength, or `None` for a link awaiting removal.
    pub strength: Option<i32>,
}

/// Live circuit state at one position, including the graph used to propagate power.
#[derive(Debug, Clone, PartialEq, Eq, Deserialize)]
pub struct CircuitComponent {
    /// Current strength reported by this component.
    pub strength: i32,
    /// Engine facing code.
    pub direction: u8,
    /// Whether this component is secondarily powered.
    pub secondary: bool,
    /// Whether consumers can power this component.
    pub consumer: bool,
    /// Whether this component can interrupt power.
    pub stops_power: bool,
    /// Whether this is a half pulse.
    pub half_pulse: bool,
    /// Upstream components in engine order.
    pub sources: Vec<CircuitSource>,
    /// Positions in this component's downstream association list.
    pub associated: Vec<PositionI32>,
}

/// Summary of one loaded village, preserving the engine's fractional coordinates.
#[derive(Debug, Clone, PartialEq)]
pub struct VillageSummary {
    /// Persistent village UUID.
    pub uuid: String,
    /// Midpoint of the village bounds in blocks.
    pub center: PositionF64,
    /// Exact village bounds in world space.
    pub bounds: Aabb,
    /// Entries in the unclaimed POI stacks. Claimed links are available in [`VillageDetails`].
    pub unclaimed_poi_count: i32,
}

impl VillageSummary {
    fn decode(value: &NbtValue) -> Option<Self> {
        Some(Self {
            uuid: value.get_str("uuid").ok()?.to_owned(),
            center: value.get_vec3("center").ok()?,
            bounds: Aabb {
                min: value.get_vec3("bounds.min").ok()?,
                max: value.get_vec3("bounds.max").ok()?,
            },
            unclaimed_poi_count: value.get_i32("poi_count").ok()?,
        })
    }
}

impl From<VillageSummary> for VillageInfo {
    fn from(v: VillageSummary) -> Self {
        let floor = |(x, y, z): PositionF64| (x.floor() as i32, y.floor() as i32, z.floor() as i32);
        let ceil = |(x, y, z): PositionF64| (x.ceil() as i32, y.ceil() as i32, z.ceil() as i32);
        Self {
            uuid: v.uuid,
            center: floor(v.center),
            bounds: Bounds {
                min: floor(v.bounds.min),
                max: ceil(v.bounds.max),
            },
            poi_count: v.unclaimed_poi_count,
        }
    }
}

/// A resident in one of the four village role tables.
#[derive(Debug, Clone, PartialEq, Eq, Deserialize)]
pub struct Dweller {
    /// Actor unique ID, even when the actor is unloaded.
    pub actor: i64,
    /// Bedrock dweller role index.
    pub role: u8,
    /// Village manager's last saved block position.
    pub last_pos: PositionI32,
    /// Last tick recorded for the resident.
    pub last_tick: u64,
}

/// One claimed or unclaimed POI entry. A shared POI can appear under multiple actors.
#[derive(Debug, Clone, PartialEq, Deserialize)]
pub struct PointOfInterest {
    /// Location of the point of interest.
    pub pos: PositionI32,
    /// Bedrock POI type (0 bed, 1 meeting area, 2 job site).
    pub kind: i32,
    /// Registered POI name.
    pub name: String,
    /// Unique ID of the claiming actor, absent for an unclaimed entry.
    pub owner: Option<i64>,
    /// Index in the resident's binding array or the manager's unclaimed stacks.
    pub slot: u8,
    /// Number of owners recorded on the POI itself.
    pub owner_count: u64,
    /// Maximum number of owners.
    pub capacity: u64,
    /// Radius recorded by the village manager.
    pub radius: f32,
    /// Selection weight.
    pub weight: u64,
}

/// Details read from one village on demand.
#[derive(Debug, Clone, PartialEq, Deserialize)]
pub struct VillageDetails {
    /// Static raid bounds in world coordinates.
    pub raid_bounds: Aabb,
    /// Residents, grouped by their role field.
    pub dwellers: Vec<Dweller>,
    /// Live POI entries, omitting expired weak links.
    pub points_of_interest: Vec<PointOfInterest>,
}

/// One record maintained by the portal manager.
#[derive(Debug, Clone, PartialEq, Eq, Deserialize)]
pub struct PortalRecord {
    /// Dimension containing the portal.
    pub dimension: i32,
    /// Base block position.
    pub pos: PositionI32,
    /// Width recorded by the engine.
    pub span: i8,
    /// Direction increment on the x axis.
    pub x_step: i8,
    /// Direction increment on the z axis.
    pub z_step: i8,
}

pub(super) fn snapshot<T: DeserializeOwned>(
    what: &str,
    f: impl FnOnce(*mut core::ffi::c_void, crate::sys::PierStrSink) -> bool,
) -> Result<T> {
    let raw = call_out_str(f)
        .ok_or_else(|| Error(format!("{what} is unavailable for this world or chunk")))?;
    serde_json::from_str(&raw).map_err(|e| Error(format!("invalid {what} snapshot: {e}")))
}

impl World {
    /// Lists the live block entity positions the engine finds for the box, in engine order.
    /// The engine may include other positions in the same chunks. Filter the list for exact bounds.
    /// Returns an empty list for no matches, or an error for invalid bounds or an unloaded dimension.
    pub fn block_entities_in(&self, dim: i32, bounds: Aabb) -> Result<Vec<PositionI32>> {
        let fetch = crate::require_slot!(block_entities_in_box, "finding block entities");
        let (x1, y1, z1) = bounds.min;
        let (x2, y2, z2) = bounds.max;
        snapshot("block entities", |ctx, sink| unsafe {
            fetch(dim, x1, y1, z1, x2, y2, z2, ctx, sink)
        })
    }

    /// Reads the next-tick heap without advancing it. Sort by `(due, priority)` for display.
    pub fn chunk_ticks(
        &self,
        dim: i32,
        cx: i32,
        cz: i32,
        queue: TickQueue,
    ) -> Result<Vec<BlockTick>> {
        let f = crate::require_slot!(chunk_ticks, "reading pending block ticks");
        snapshot("block tick queue", |ctx, sink| unsafe {
            f(dim, cx, cz, queue == TickQueue::Random, ctx, sink)
        })
    }
    /// Reads hardcoded spawn positions and structure-piece boxes without loading the chunk.
    pub fn chunk_structures(&self, dim: i32, cx: i32, cz: i32) -> Result<ChunkStructures> {
        let f = crate::require_slot!(chunk_structures, "reading chunk structure data");
        snapshot("chunk structures", |ctx, sink| unsafe {
            f(dim, cx, cz, ctx, sink)
        })
    }
    /// Lists positions of active redstone components in a loaded chunk.
    pub fn chunk_circuits(&self, dim: i32, cx: i32, cz: i32) -> Result<Vec<PositionI32>> {
        let f = crate::require_slot!(chunk_circuits, "listing active redstone components");
        snapshot("chunk circuits", |ctx, sink| unsafe {
            f(dim, cx, cz, ctx, sink)
        })
    }
    /// Reads a component and its graph links. A loaded block without a component yields `Ok(None)`.
    pub fn circuit_component(
        &self,
        dim: i32,
        pos: PositionI32,
    ) -> Result<Option<CircuitComponent>> {
        let f = crate::require_slot!(circuit_component, "reading a redstone component");
        snapshot("redstone component", |ctx, sink| unsafe {
            f(dim, pos.0, pos.1, pos.2, ctx, sink)
        })
    }
    /// Reads village centers and bounds at engine precision, including on hosts with only the original village slot.
    pub fn village_summaries(&self, dim: i32) -> Result<Vec<VillageSummary>> {
        let f = crate::require_slot!(villages, "listing villages");
        Ok(super::parse_each(
            collect_strs(|ctx, sink| unsafe { f(dim, ctx, sink) }),
            "village",
            VillageSummary::decode,
        ))
    }
    /// Reads residents, POI bindings and raid bounds. A village that has disappeared yields `Ok(None)`.
    pub fn village_details(&self, dim: i32, uuid: &str) -> Result<Option<VillageDetails>> {
        let f = crate::require_slot!(village_details, "reading village bindings");
        snapshot("village details", |ctx, sink| unsafe {
            f(dim, s(uuid), ctx, sink)
        })
    }
    /// Lists the live portal manager records across all dimensions.
    pub fn portal_records(&self) -> Result<Vec<PortalRecord>> {
        let f = crate::require_slot!(portal_records, "listing portal records");
        snapshot("portal records", |ctx, sink| unsafe { f(ctx, sink) })
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn fractional_village_survives_exact_and_block_views() {
        let raw = r#"{"uuid":"v","center":[618.5,72.0,-231.5],"bounds":{"min":[557.0,60.0,-276.5],"max":[680.0,84.0,-186.5]},"poi_count":3}"#;
        let exact = VillageSummary::decode(&NbtValue::parse(raw).unwrap()).unwrap();
        assert_eq!(exact.center, (618.5, 72.0, -231.5));
        assert_eq!(exact.bounds.min.2, -276.5);
        let blocks = VillageInfo::from(exact);
        assert_eq!(blocks.center, (618, 72, -232));
        assert_eq!((blocks.bounds.min.2, blocks.bounds.max.2), (-277, -186));
        assert_eq!(blocks.poi_count, 3);
    }
}
