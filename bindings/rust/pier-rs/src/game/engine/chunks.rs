use super::*;

/// A horizontal chunk position in the source dimension.
#[derive(Clone, Copy, Debug, PartialEq, Eq, Hash)]
pub struct ChunkPosition {
    /// East-west coordinate in chunks.
    pub x: i32,
    /// North-south coordinate in chunks.
    pub z: i32,
}
impl From<sys::PierChunkPos> for ChunkPosition {
    fn from(p: sys::PierChunkPos) -> Self {
        Self { x: p.x, z: p.z }
    }
}
/// What the engine should return from its random chunk lookup.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum ChunkSelection {
    /// Execute the native lookup.
    Native,
    /// Return no chunk.
    Empty,
    /// Resolve this position against the live source and require a loaded chunk.
    Loaded(ChunkPosition),
}
/// A chunk source and its random generator, borrowed for one lookup.
pub struct ChunkChoice<'a>(&'a sys::PierChunkChoice);
impl ChunkChoice<'_> {
    /// Source identity. Discard cached identities when the level closes.
    pub fn source(&self) -> u64 {
        self.0.source
    }
    /// Number of keys in the live map.
    pub fn len(&self) -> usize {
        self.0.count as usize
    }
    /// Whether the source contains no keys.
    pub fn is_empty(&self) -> bool {
        self.len() == 0
    }
    /// Draws an index from the engine's random generator; an empty map consumes nothing.
    pub fn random_index(&self) -> Option<usize> {
        (!self.is_empty()).then(|| unsafe { (self.0.next_index)(self.0.context) as usize })
    }
    /// Copies the live key set, without retaining native chunk references.
    pub fn positions(&self) -> Vec<ChunkPosition> {
        let mut keys = vec![sys::PierChunkPos { x: 0, z: 0 }; self.len()];
        let n = unsafe { (self.0.copy_keys)(self.0.context, keys.as_mut_ptr(), keys.len()) };
        keys.truncate(n);
        keys.into_iter().map(Into::into).collect()
    }
}
/// Selects a position, an empty result or native behavior at the engine lookup site.
pub fn select_random_chunk(
    f: impl Fn(ChunkChoice<'_>) -> ChunkSelection + Send + Sync + 'static,
) -> Result<EngineHook> {
    listen(sys::PIER_ENGINE_CHUNK_CHOICE, move |p, o| unsafe {
        let choice = f(ChunkChoice(&*p.cast()));
        let out = &mut *o.cast::<sys::PierChunkSelection>();
        match choice {
            ChunkSelection::Native => out.action = 0,
            ChunkSelection::Empty => out.action = 1,
            ChunkSelection::Loaded(k) => {
                out.action = 2;
                out.position = sys::PierChunkPos { x: k.x, z: k.z };
            }
        }
    })
}
/// The random tick loop's seed, vertical extent, and prefetch operation for one chunk.
pub struct RandomTickAccess<'a>(&'a sys::PierRandomTickAccess);
impl RandomTickAccess<'_> {
    /// Current seed. Reading it does not advance the engine generator.
    pub fn seed(&self) -> u32 {
        self.0.seed
    }
    /// Number of subchunks through the highest nonempty layer.
    pub fn layers(&self) -> u32 {
        self.0.layers
    }
    /// Current positive random tick speed.
    pub fn speed(&self) -> u32 {
        self.0.speed
    }
    /// Prefetches up to 256 (subchunk, local index) pairs; invalid indices are skipped.
    pub fn prefetch(&self, positions: &[(u32, u16)]) {
        let mut items = [sys::PierTickLocation {
            subchunk: 0,
            index: 0,
        }; 256];
        let n = positions.len().min(items.len());
        for (dst, &(subchunk, index)) in items.iter_mut().zip(positions) {
            *dst = sys::PierTickLocation { subchunk, index };
        }
        unsafe {
            (self.0.prefetch)(self.0.context, items.as_ptr(), n);
        }
    }
}
/// Borrows the chunk's storage after spawning and before its random tick reads.
pub fn on_random_ticks(
    f: impl Fn(RandomTickAccess<'_>) + Send + Sync + 'static,
) -> Result<EngineHook> {
    listen(sys::PIER_ENGINE_RANDOM_TICKS, move |p, _| {
        f(RandomTickAccess(unsafe { &*p.cast() }))
    })
}
/// Current availability of a published chunk in the player's view source.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum ChunkReadiness {
    /// Not in the current view source.
    Outside,
    /// Present but still loading.
    Loading,
    /// Ready to send.
    Ready,
}
/// One publisher queue entry considered for parking or restoration.
#[derive(Clone, Copy, Debug)]
pub struct PublishedChunk {
    /// Player whose publisher owns the entry.
    pub player: i64,
    /// Current view center.
    pub center: ChunkPosition,
    /// Queued chunk position.
    pub position: ChunkPosition,
    /// Player dimension.
    pub dimension: i32,
    /// Queue entry dimension.
    pub chunk_dimension: i32,
    /// Current view radius in chunks.
    pub radius: u32,
    /// Availability in the live view source.
    pub state: ChunkReadiness,
    /// Whether the queue node is already parked.
    pub parked: bool,
    /// Whether the publisher center or radius changed.
    pub view_changed: bool,
    /// Whether this entry overrides biome data.
    pub biome_override: bool,
}
/// Parks matching queue entries and rechecks them on chunk loads and view changes.
/// Releasing the hook restores parked entries to surviving publishers.
pub fn park_chunks(
    f: impl Fn(PublishedChunk) -> bool + Send + Sync + 'static,
) -> Result<EngineHook> {
    listen(sys::PIER_ENGINE_PUBLISHER, move |p, o| unsafe {
        let q = &*p.cast::<sys::PierPublishedChunk>();
        let state = match q.state {
            0 => ChunkReadiness::Outside,
            1 => ChunkReadiness::Loading,
            2 => ChunkReadiness::Ready,
            _ => return,
        };
        *o.cast::<bool>() = f(PublishedChunk {
            player: q.player,
            center: q.center.into(),
            position: q.position.into(),
            dimension: q.dimension,
            chunk_dimension: q.chunk_dimension,
            radius: q.radius,
            state,
            parked: q.parked,
            view_changed: q.view_changed,
            biome_override: q.biome_override,
        });
    })
}
