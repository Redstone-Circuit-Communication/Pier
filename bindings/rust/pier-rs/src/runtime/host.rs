//! The host and the system themselves: the capabilities that involve no game concept.
//!
//! What belongs here is decided by whether it speaks about the host or the world. Run
//! state, handing a task back to the server thread, executing a command and asking the
//! operating system its name all hold for another game as well; players, blocks and items
//! do not.

use core::ffi::c_void;

use crate::rt::error::{Error, Result};
use crate::rt::ffi::{call_out_str, cmd_sink, collect_strs, s, try_collect_strs, CmdOut};
use crate::rt::logger::Logger;
use crate::rt::runtime::{rt, TaskId};
use crate::rt::trace;
use crate::sys;

/// The run stage of the server, mirroring `ll::GamingStatus`.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum GamingStatus {
    /// The host has not entered a more specific gameplay state.
    Default,
    /// The world is starting.
    Starting,
    /// The world is running.
    Running,
    /// The world is stopping.
    Stopping,
    /// The host reported a value this side does not recognize. This is not an error, since
    /// the host may be newer than the mod (contract §2.2). `Unknown(i32)` is used rather than
    /// a panic or a silent collapse into Default, because unrecognized and Default are two
    /// different things (contract §5.2).
    Unknown(i32),
}

impl From<i32> for GamingStatus {
    fn from(v: i32) -> Self {
        match v {
            0 => GamingStatus::Default,
            1 => GamingStatus::Starting,
            2 => GamingStatus::Running,
            3 => GamingStatus::Stopping,
            other => GamingStatus::Unknown(other),
        }
    }
}

/// The host facade. Zero sized and freely `Copy`.
#[derive(Clone, Copy)]
pub struct Host(());

/// One of this mod's own directories, as LeviLamina keeps them for it.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum ModDir {
    /// Where the manifest and the dll are.
    Mod,
    /// What the mod writes and keeps.
    Data,
    /// What the operator edits.
    Config,
    /// The wording files.
    Lang,
}

impl ModDir {
    fn raw(self) -> i32 {
        match self {
            ModDir::Mod => sys::PIER_DIR_MOD,
            ModDir::Data => sys::PIER_DIR_DATA,
            ModDir::Config => sys::PIER_DIR_CONFIG,
            ModDir::Lang => sys::PIER_DIR_LANG,
        }
    }
}

/// Information about a loaded Pier mod.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct LoadedMod {
    /// The mod's name from its manifest.
    pub name: String,
    /// The mod's version string.
    pub version: String,
    /// The mod's installation directory (e.g., "C:\BDS\mods\mod_name").
    pub dir: String,
}

impl LoadedMod {
    fn from_snbt(snbt: &str) -> Result<Self> {
        let value = crate::data::nbt::NbtValue::parse(snbt)
            .map_err(|e| Error(format!("parsing a loaded mod SNBT value failed: {e}")))?;
        Ok(LoadedMod {
            name: value.get_str("name")?.to_owned(),
            version: value.get_str("version")?.to_owned(),
            dir: value.get_str("dir")?.to_owned(),
        })
    }
}
impl Host {
    /// Returns a handle to the current host.
    pub fn get() -> Host {
        Host(())
    }

    /// Which stage the server is in. The ABI marks it thread safe, so any thread may ask.
    pub fn gaming_status(&self) -> GamingStatus {
        GamingStatus::from(unsafe { crate::slot!(gaming_status)() })
    }

    /// Runs a closure on the host's default game thread, the client thread on a client host.
    /// The returned ticket can be canceled with [`Host::cancel`].
    pub fn schedule(&self, f: impl FnOnce() + Send + 'static) -> Result<TaskId> {
        let cb = crate::slot!(schedule_for);
        self.submit_task(cb, f)
    }

    /// Runs a closure on the current dedicated or integrated server thread. Use this in a
    /// client key handler to query the authoritative player and execute a command as that player.
    /// A remote-only client returns an error. A queued task belongs to the current server session.
    pub fn schedule_on_server(&self, f: impl FnOnce() + Send + 'static) -> Result<TaskId> {
        let cb = crate::slot!(schedule_on_server_for);
        self.submit_task(cb, f)
    }

    fn submit_task(
        &self,
        cb: unsafe extern "C" fn(
            sys::PierModHandle,
            sys::PierTaskCb,
            *mut c_void,
            sys::PierReleaseFn,
        ) -> u64,
        f: impl FnOnce() + Send + 'static,
    ) -> Result<TaskId> {
        let boxed: Box<Box<dyn FnOnce() + Send>> = Box::new(Box::new(named(f)));
        let user = Box::into_raw(boxed);
        let id = unsafe {
            cb(
                rt().handle(),
                task_trampoline,
                user.cast(),
                Some(task_release),
            )
        };
        if id == 0 {
            // The host refused. The closure was not handed over, so ownership comes back.
            drop(unsafe { Box::from_raw(user) });
            return Err(Error(
                "the host could not queue the task for this mod on the requested thread".to_owned(),
            ));
        }
        Ok(TaskId(id))
    }

    /// As above, but runs after `delay`. Thread safe.
    ///
    /// It takes a `Duration` rather than a bare millisecond count: whether the 5 in
    /// `schedule_after(5, ...)` means five milliseconds or five seconds is answered only by the
    /// parameter name, which is invisible at the call site. Putting the unit in the type makes
    /// the call site carry the answer.
    ///
    /// The ABI side is in milliseconds, so this converts once. A duration exceeding `u64`
    /// milliseconds is clamped to the maximum rather than wrapping to a small number, since
    /// wrapping would turn run in a year into run immediately.
    pub fn schedule_after(
        &self,
        delay: std::time::Duration,
        f: impl FnOnce() + Send + 'static,
    ) -> Result<TaskId> {
        let cb = crate::slot!(schedule_after_for);
        let delay_ms = u64::try_from(delay.as_millis()).unwrap_or(u64::MAX);
        let boxed: Box<Box<dyn FnOnce() + Send>> = Box::new(Box::new(named(f)));
        let user = Box::into_raw(boxed);
        let id = unsafe {
            cb(
                rt().handle(),
                task_trampoline,
                user.cast(),
                delay_ms,
                Some(task_release),
            )
        };
        if id == 0 {
            drop(unsafe { Box::from_raw(user) });
            return Err(Error(
                "the host refused the delayed task, because the mod is not yet adopted or the handle is invalid".to_owned(),
            ));
        }
        Ok(TaskId(id))
    }

    /// Cancels a task that has not run yet. A ticket that already ran, was already cancelled,
    /// or does not belong to this mod returns `false`.
    ///
    /// A cancelled closure is dropped without being called, before this returns.
    pub fn cancel(&self, task: TaskId) -> bool {
        if !task.is_valid() {
            return false;
        }
        {
            let f = crate::slot!(schedule_cancel);
            unsafe { f(rt().handle(), task.0) }
        }
    }

    /// How many tasks under this mod have not run. Suited to asserting 0 in `on_unload`: a
    /// host that cannot count returns `Err`, which the assertion receives in place of a 0.
    pub fn try_pending_tasks(&self) -> Result<u32> {
        let f = crate::slot!(schedule_pending_count);
        Ok(unsafe { f(rt().handle()) })
    }

    /// How many tasks under this mod have not run, and 0 when the host cannot count.
    #[deprecated(
        since = "26.51.2",
        note = "use try_pending_tasks: this answers 0 when the host cannot count, which passes the assertion it exists for"
    )]
    pub fn pending_tasks(&self) -> u32 {
        self.try_pending_tasks().unwrap_or(0)
    }

    /// Executes a command as the console and returns its output.
    ///
    /// The two `Err` cases stay apart: a missing slot, meaning the host is too old, and the
    /// command itself failing, where `success == false` and the output holds the error.
    pub fn execute_command(&self, cmd: &str) -> Result<String> {
        let f = crate::slot!(execute_command);
        let mut out = CmdOut {
            success: false,
            text: String::new(),
        };
        let ok = unsafe { f(s(cmd), (&mut out as *mut CmdOut).cast(), cmd_sink) };
        if !ok {
            return Err(Error(format!(
                "command `{cmd}` could not be executed; the host refused"
            )));
        }
        if !out.success {
            return Err(Error(format!("command `{cmd}` failed: {}", out.text)));
        }
        Ok(out.text)
    }

    /// Lists every event id the host can currently resolve.
    ///
    /// Printing this list when a subscription fails is far more useful than a bare subscribe
    /// failed (contract §5.3: a log line has to answer what to do about it).
    pub fn list_events(&self) -> Vec<String> {
        let f = crate::slot!(list_events);
        collect_strs(|ctx, sink| unsafe { f(ctx, sink) })
    }

    /// Information at the operating-system level. `prop` comes from `sys::PIER_SYS_*`.
    pub fn sys_info(&self, prop: i32) -> Result<String> {
        let f = crate::slot!(sys_info_str);
        call_out_str(|ctx, sink| unsafe { f(prop, ctx, sink) }).ok_or_else(|| {
            Error(format!(
                "the host could not read system information item {prop}"
            ))
        })
    }

    /// Information at the server level. `prop` comes from `sys::PIER_SRV_*`.
    pub fn server_info(&self, prop: i32) -> Result<String> {
        let f = crate::slot!(server_info_str);
        call_out_str(|ctx, sink| unsafe { f(prop, ctx, sink) }).ok_or_else(|| {
            Error(format!(
                "the host could not read server information item {prop}"
            ))
        })
    }

    /// Returns the mods root directory path where LeviLamina loads mods from.
    ///
    /// This is typically `"C:\BDS\mods"` on Windows or `/path/to/server/mods` on Linux.
    /// Mods can use this to construct paths to their own directories dynamically
    /// instead of hardcoding `"plugins/"` or `"mods/"`.
    pub fn mods_root(&self) -> Result<String> {
        let f = crate::slot!(get_mods_root);
        call_out_str(|ctx, sink| unsafe { f(ctx, sink) })
            .ok_or_else(|| Error("the host could not read mods root directory".into()))
    }

    /// One of this mod's own directories. The path comes from LeviLamina, which decides where
    /// a mod lives, so a mod never builds it from a folder name; the directory may not exist
    /// yet, and the mod creates what it writes into.
    pub fn dir(&self, which: ModDir) -> Result<std::path::PathBuf> {
        let f = crate::slot!(mod_dir);
        call_out_str(|ctx, sink| unsafe { f(rt().handle(), which.raw(), ctx, sink) })
            .map(std::path::PathBuf::from)
            .ok_or_else(|| {
                Error(format!(
                    "the host could not say where this mod's {which:?} directory is"
                ))
            })
    }

    /// Lists all currently loaded Pier mods with their name, version, and directory.
    ///
    /// Returns a vector of `LoadedMod` structs. This allows mods to discover other
    /// loaded mods and their locations at runtime.
    pub fn loaded_mods(&self) -> Result<Vec<LoadedMod>> {
        let f = crate::slot!(list_loaded_mods);
        let snbts = try_collect_strs(|ctx, sink| unsafe { f(ctx, sink) })
            .ok_or_else(|| Error("the host could not list loaded mods".into()))?;
        snbts
            .into_iter()
            .map(|s| LoadedMod::from_snbt(&s))
            .collect()
    }
    /// Returns the network protocol reported by the running loader, not the version
    /// stored in the save. See [`Self::level_protocol_version`] for the latter.
    pub fn protocol_version(&self) -> Result<u32> {
        let raw = self.server_info(sys::PIER_SRV_PROTOCOL_VERSION)?;
        raw.trim().parse::<u32>().map_err(|e| {
            Error(format!(
                "the protocol version {raw:?} the host reported does not parse as a number: {e}"
            ))
        })
    }

    /// The protocol the **level** was last written by (`LevelData::mNetworkVersion`).
    ///
    /// This says how old the save is. It is not what the server speaks, and using it as
    /// such is the bug this pair of accessors was split to prevent.
    pub fn level_protocol_version(&self) -> Result<u32> {
        let raw = self.server_info(sys::PIER_SRV_LEVEL_PROTOCOL_VERSION)?;
        raw.trim().parse::<u32>().map_err(|e| {
            Error(format!(
                "the level protocol version {raw:?} the host reported does not parse as a number: {e}"
            ))
        })
    }

    /// Returns `major.minor.patch` for the running game build.
    pub fn game_sem_version(&self) -> Result<String> {
        self.server_info(sys::PIER_SRV_GAME_SEM_VERSION)
    }

    /// The version of the LeviLamina this server runs.
    pub fn loader_version(&self) -> Result<String> {
        self.server_info(sys::PIER_SRV_LOADER_VERSION)
    }

    /// The id of the server process.
    pub fn process_id(&self) -> Result<u32> {
        let text = self.sys_info(sys::PIER_SYS_PROCESS_ID)?;
        text.trim()
            .parse::<u32>()
            .map_err(|_| crate::Error("the process id could not be read".to_owned()))
    }

    /// The name of the loaded world.
    pub fn level_name(&self) -> Result<String> {
        self.server_info(sys::PIER_SRV_LEVEL_NAME)
    }

    /// Reads the authoritative server tick ID used for player interactions and HUD updates.
    pub fn server_tick(&self) -> Result<u64> {
        self.server_info(sys::PIER_SRV_CURRENT_SERVER_TICK)?
            .parse()
            .map_err(|_| Error("invalid server tick ID".into()))
    }

    /// Returns whether the current world uses hardcore rules.
    pub fn is_hardcore(&self) -> Result<bool> {
        Ok(self.server_info(sys::PIER_SRV_IS_HARDCORE)? == "1")
    }

    /// How many times the world has been opened.
    pub fn world_start_count(&self) -> Result<u32> {
        let text = self.server_info(sys::PIER_SRV_WORLD_START_COUNT)?;
        text.trim()
            .parse::<u32>()
            .map_err(|_| crate::Error("the world start count could not be read".to_owned()))
    }

    /// Returns whether education edition features are enabled.
    pub fn education_features_enabled(&self) -> Result<bool> {
        Ok(self.server_info(sys::PIER_SRV_EDUCATION_FEATURES)? == "1")
    }

    /// The BDS version string, from `Common::getGameVersionString`.
    pub fn bds_version(&self) -> Result<String> {
        self.server_info(sys::PIER_SRV_BDS_VERSION)
    }

    /// Returns the packet hook registry for this host.
    pub fn packets(&self) -> crate::plugin::packet::Packets {
        crate::plugin::packet::Packets::get()
    }

    /// Returns the current server tick when the host can report it.
    pub fn current_tick(&self) -> Option<u64> {
        Some(unsafe { crate::slot!(get_current_tick)() })
    }

    /// Returns the online player count when the host can report it.
    pub fn player_count(&self) -> Option<i32> {
        Some(unsafe { crate::slot!(get_player_count)() })
    }

    /// Reads an environment variable.
    ///
    /// Failing to read and reading an empty string are the same empty string here: the failure
    /// bit of this slot on the ABI means only that the host could not perform the read, and an
    /// existing empty variable in a process environment is the same as an absent one.
    pub fn env(&self, name: &str) -> Result<String> {
        let f = crate::slot!(sys_get_env);
        Ok(call_out_str(|ctx, sink| unsafe { f(s(name), ctx, sink) }).unwrap_or_default())
    }

    /// Sets an environment variable. It affects this process only.
    pub fn set_env(&self, name: &str, value: &str) -> Result<()> {
        let f = crate::slot!(sys_set_env);
        if unsafe { f(s(name), s(value)) } {
            Ok(())
        } else {
            Err(Error(format!(
                "the environment variable {name} could not be set"
            )))
        }
    }

    /// Whether this host runs under Wine, and `Err` when the host cannot tell.
    ///
    /// Worth asking on its own: some Windows APIs behave differently under Wine than on real
    /// Windows, and the symptom usually appears far from the cause.
    pub fn try_is_wine(&self) -> Result<bool> {
        let f = crate::slot!(sys_is_wine);
        Ok(unsafe { f() })
    }

    /// Whether this host runs under Wine, and `false` when the host cannot tell.
    #[deprecated(
        since = "26.51.2",
        note = "use try_is_wine: this answers false when the host cannot tell"
    )]
    pub fn is_wine(&self) -> bool {
        self.try_is_wine().unwrap_or(false)
    }

    /// Returns the operating-system name reported by the host.
    pub fn os_name(&self) -> Result<String> {
        self.sys_info(sys::PIER_SYS_OS_NAME)
    }

    /// The operating system version string.
    pub fn os_version(&self) -> Result<String> {
        self.sys_info(sys::PIER_SYS_OS_VERSION)
    }

    /// Returns the server locale identifier, when available.
    pub fn locale(&self) -> Result<String> {
        self.sys_info(sys::PIER_SYS_LOCALE)
    }

    /// Returns the host local date and time.
    pub fn local_time(&self) -> Result<crate::data::types::LocalTime> {
        parse_local_time(&self.sys_info(sys::PIER_SYS_LOCAL_TIME)?)
    }

    /// The world facade.
    ///
    /// This accessor forms no cycle with `Host`: `world` really does need
    /// `Host::execute_command` for its deprecated ticking areas, but the entry point on each side
    /// is only the `get()` of a zero-sized facade and no state is shared. The layering check
    /// declares this edge explicitly.
    pub fn world(&self) -> crate::World {
        crate::World::get()
    }

    /// Server runtime control: freezing ticks, warping them, and performance sampling.
    pub fn server(&self) -> crate::Server {
        crate::Server::get()
    }
}

fn parse_local_time(text: &str) -> Result<crate::data::types::LocalTime> {
    let value = crate::data::nbt::NbtValue::parse(text)
        .map_err(|e| Error(format!("parsing the local time SNBT failed: {e}")))?;
    Ok(crate::data::types::LocalTime {
        year: value.get_i32("year")?,
        month: value.get_i32("month")?,
        day: value.get_i32("day")?,
        hour: value.get_i32("hour")?,
        minute: value.get_i32("minute")?,
        second: value.get_i32("second")?,
        ms: value.get_i32("ms")?,
    })
}

/// `f`, under the name of the function it was made from in the record of callbacks.
fn named<F: FnOnce() + Send + 'static>(f: F) -> impl FnOnce() + Send + 'static {
    move || {
        if trace::on() {
            let name = trace::innermost(core::any::type_name::<F>());
            trace::span(trace::Kind::Timer, &name, f);
        } else {
            f();
        }
    }
}

// The trampoline crossing extern "C".

/// # Safety
/// `user` must come from `Box<Box<dyn FnOnce() + Send>>::into_raw` and be called once.
/// The host's answer for a task that will not run: cancelled, muted while the mod is disabled,
/// or dropped at unload. The closure is dropped without being called.
///
/// # Safety
/// `user` must come from the `Box<Box<dyn FnOnce>>::into_raw` of a task submission, and the
/// host calls this or `task_trampoline` for it once.
unsafe extern "C" fn task_release(user: *mut c_void) {
    if !user.is_null() {
        drop(Box::<Box<dyn FnOnce() + Send>>::from_raw(user.cast()));
    }
}

unsafe extern "C" fn task_trampoline(user: *mut c_void) {
    if user.is_null() {
        return;
    }
    let f: Box<Box<dyn FnOnce() + Send>> = Box::from_raw(user.cast());
    // A panic crossing extern "C" is undefined behavior. Catching it here costs this one
    // task rather than aborting the whole process without a diagnostic.
    let result = std::panic::catch_unwind(std::panic::AssertUnwindSafe(move || (*f)()));
    if result.is_err() {
        Logger::get()
            .error("a scheduled task panicked. It was caught here and the task was discarded.");
    }
}

impl core::fmt::Debug for Host {
    fn fmt(&self, f: &mut core::fmt::Formatter<'_>) -> core::fmt::Result {
        f.write_str("Host")
    }
}

#[cfg(test)]
mod host_payload_tests {
    use super::LoadedMod;

    #[test]
    fn parses_escaped_loaded_mod_fields() {
        let value = r#"{"name":"a\"b\\c\n\u0001","version":"1.2.3","dir":"C:\\mods\\x"}"#;
        let parsed = LoadedMod::from_snbt(value).unwrap();
        assert_eq!(parsed.name, "a\"b\\c\n\u{1}");
        assert_eq!(parsed.version, "1.2.3");
        assert_eq!(parsed.dir, "C:\\mods\\x");
    }

    #[test]
    fn rejects_non_string_loaded_mod_fields() {
        let value = r#"{"name":1,"version":"1.2.3","dir":"mods/x"}"#;
        assert!(LoadedMod::from_snbt(value).is_err());
    }

    #[test]
    fn local_time_requires_every_integer_field() {
        let parsed =
            super::parse_local_time("{year:2026,month:12,day:4,hour:9,minute:30,second:15,ms:250}")
                .unwrap();
        assert_eq!(parsed.year, 2026);
        assert_eq!(parsed.ms, 250);
        assert!(super::parse_local_time("{year:2026,month:12}").is_err());
        assert!(super::parse_local_time(
            "{year:2026,month:12,day:4,hour:9,minute:30,second:15,ms:1.5}"
        )
        .is_err());
    }
}
