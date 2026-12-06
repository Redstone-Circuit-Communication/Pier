use super::*;
use std::time::Duration;

/// The two entry limits used by the dedicated server's chunk caches.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct ChunkCacheLimits {
    /// Maximum number of chunk blending entries.
    pub blending: u32,
    /// Maximum number of chunk existence entries.
    pub existence: u32,
}
/// Reads both entry limits from this engine build.
pub fn chunk_cache_limits() -> Result<ChunkCacheLimits> {
    let f = crate::require_slot!(chunk_cache_limits, "reading chunk cache limits");
    let (mut blending, mut existence) = (0, 0);
    if unsafe { f(&mut blending, &mut existence) } {
        Ok(ChunkCacheLimits {
            blending,
            existence,
        })
    } else {
        Err(Error(
            "cache limits are unavailable on this engine build".into(),
        ))
    }
}
/// Reads the async worker pool's current backlog threshold.
pub fn worker_backlog() -> Result<Duration> {
    let f = crate::require_slot!(worker_backlog, "reading worker backlog");
    let mut seconds = 0.0;
    if unsafe { f(&mut seconds) } {
        Duration::try_from_secs_f32(seconds).map_err(|e| Error(e.to_string()))
    } else {
        Err(Error("async worker pool is unavailable".into()))
    }
}
#[derive(Clone, Copy)]
enum Setting {
    Cache,
    Worker,
}
/// Holds one exclusive engine setting and restores its previous value when released.
#[must_use = "dropping the override restores the prior setting"]
pub struct SettingOverride {
    setting: Option<Setting>,
}
impl SettingOverride {
    /// Restores the owned setting. Fails if another writer changed it or the pool disappeared.
    pub fn restore(mut self) -> Result<()> {
        self.release()
    }
    fn release(&mut self) -> Result<()> {
        let Some(setting) = self.setting.take() else {
            return Ok(());
        };
        let ok = match setting {
            Setting::Cache => {
                let f = crate::require_slot!(chunk_cache_override, "restoring chunk cache limits");
                unsafe { f(rt().handle(), 0, 0, true) }
            }
            Setting::Worker => {
                let f = crate::require_slot!(worker_backlog_override, "restoring worker backlog");
                unsafe { f(rt().handle(), 0., true) }
            }
        };
        if ok {
            Ok(())
        } else {
            Err(Error(
                "engine setting changed outside its owner or became unavailable".into(),
            ))
        }
    }
}
impl Drop for SettingOverride {
    fn drop(&mut self) {
        if let Err(e) = self.release() {
            crate::rt::logger::Logger::get().warn(&e.to_string());
        }
    }
}
/// Applies positive entry limits to both chunk caches until the guard is released.
pub fn override_chunk_cache_limits(limits: ChunkCacheLimits) -> Result<SettingOverride> {
    let f = crate::require_slot!(chunk_cache_override, "overriding chunk cache limits");
    if !unsafe { f(rt().handle(), limits.blending, limits.existence, false) } {
        return Err(Error(
            "invalid, unavailable or already owned chunk cache limits".into(),
        ));
    }
    Ok(SettingOverride {
        setting: Some(Setting::Cache),
    })
}
/// Sets the async worker backlog threshold until the guard is released. Zero is valid.
pub fn override_worker_backlog(wait: Duration) -> Result<SettingOverride> {
    let f = crate::require_slot!(worker_backlog_override, "overriding worker backlog");
    if !unsafe { f(rt().handle(), wait.as_secs_f32(), false) } {
        return Err(Error(
            "async worker pool is unavailable or already has an override".into(),
        ));
    }
    Ok(SettingOverride {
        setting: Some(Setting::Worker),
    })
}
/// One saved map and its tracked actor.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct MapTracker {
    /// Saved map ID.
    pub map: i64,
    /// Actor ID in the map tracker.
    pub actor: i64,
}
/// Lists entity trackers across saved maps; an empty world returns an empty list.
pub fn map_trackers() -> Result<Vec<MapTracker>> {
    let f = crate::require_slot!(map_entity_trackers, "reading saved map trackers");
    let text = crate::rt::ffi::try_collect_strs(|ctx, sink| unsafe { f(ctx, sink) })
        .and_then(|mut items| items.pop())
        .ok_or_else(|| Error("saved map data unavailable".into()))?;
    let pairs: Vec<(i64, i64)> = serde_json::from_str(&text).map_err(|e| Error(e.to_string()))?;
    Ok(pairs
        .into_iter()
        .map(|(map, actor)| MapTracker { map, actor })
        .collect())
}
/// Removes this actor's trackers from one map, or from all maps when map is None.
pub fn remove_map_trackers(actor: i64, map: Option<i64>) -> Result<u64> {
    let f = crate::require_slot!(map_remove_entity_trackers, "removing saved map trackers");
    let count = unsafe { f(actor, map.is_some(), map.unwrap_or_default()) };
    u64::try_from(count).map_err(|_| Error("saved map data unavailable".into()))
}
