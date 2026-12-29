//! A record of what the host calls into this mod, for a build that is being diagnosed.
//!
//! Nothing is kept until [`install`] says where to write, and until then a callback costs one
//! atomic load more. From then on each command, form answer and lifecycle call is a line. Events,
//! timers, services and bus topics come by the hundred, so they are counted ([`take_counts`]) and
//! only a slow one has a line. A panic is written with its message, its place, the callback it
//! happened in and the stack, none of which the `catch_unwind` around a callback can say.

use std::backtrace::Backtrace;
use std::cell::RefCell;
use std::collections::BTreeMap;
use std::panic::PanicHookInfo;
use std::sync::{Mutex, OnceLock, PoisonError};
use std::time::{Duration, Instant};

/// Takes one line, on whichever thread it comes from. It must not write to [`crate::Logger`],
/// whose lines come here as well.
pub type Sink = fn(&str);

/// From here on a callback has a line of its own. A tick is 50 ms for the whole server.
const SLOW: Duration = Duration::from_millis(15);

/// How often one callback may have a line for being slow. The counts have the rest.
const SELDOM: Duration = Duration::from_secs(10);

struct Installed {
    sink: Sink,
    enabled: fn(),
}

static INSTALLED: OnceLock<Installed> = OnceLock::new();
static COUNTS: Mutex<BTreeMap<Kind, BTreeMap<String, Tally>>> = Mutex::new(BTreeMap::new());

thread_local! {
    /// The callbacks running on this thread, the outermost first.
    static RUNNING: RefCell<Vec<String>> = const { RefCell::new(Vec::new()) };
}

/// What the host called.
#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord)]
pub(crate) enum Kind {
    Lifecycle,
    Command,
    Form,
    Event,
    Timer,
    Service,
    Topic,
}

impl Kind {
    fn word(self) -> &'static str {
        match self {
            Kind::Lifecycle => "lifecycle",
            Kind::Command => "command",
            Kind::Form => "form",
            Kind::Event => "event",
            Kind::Timer => "timer",
            Kind::Service => "service",
            Kind::Topic => "topic",
        }
    }

    /// Whether each call has a line, and not only the slow ones.
    fn each(self) -> bool {
        matches!(self, Kind::Lifecycle | Kind::Command | Kind::Form)
    }
}

#[derive(Default)]
struct Tally {
    calls: u64,
    slow: u64,
    total: Duration,
    worst: Duration,
    said: Option<Instant>,
}

/// How often one callback ran since the counts were last taken, and how long it took.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Count {
    /// `event`, `timer`, `service`, `topic`, `command`, `form` or `lifecycle`.
    pub kind: &'static str,
    /// The event id, the command, the title of the form, or the function a timer runs.
    pub name: String,
    /// How many times it ran.
    pub calls: u64,
    /// How many of those were slow enough to be written down.
    pub slow: u64,
    /// The time all of them took.
    pub total: Duration,
    /// The time the longest took.
    pub worst: Duration,
}

/// The memory this process holds.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct Memory {
    /// Bytes that belong to this process alone, in memory or in the page file.
    pub private: u64,
    /// Bytes in physical memory now.
    pub working_set: u64,
    /// Open handles.
    pub handles: u32,
}

/// Starts the record. `enabled` is called after each enable of the mod that went well, on the
/// thread the host enables mods on. Only the first call counts.
pub fn install(sink: Sink, enabled: fn()) {
    if INSTALLED.set(Installed { sink, enabled }).is_err() {
        return;
    }
    let before = std::panic::take_hook();
    std::panic::set_hook(Box::new(move |info| {
        write_panic(info);
        before(info);
    }));
}

/// Writes one line, put together only where there is a record.
pub fn line(text: impl FnOnce() -> String) {
    if let Some(to) = INSTALLED.get() {
        (to.sink)(&text());
    }
}

/// The counts since the last call, the most time taken first.
pub fn take_counts() -> Vec<Count> {
    let taken = std::mem::take(&mut *COUNTS.lock().unwrap_or_else(PoisonError::into_inner));
    let mut out: Vec<Count> = taken
        .into_iter()
        .flat_map(|(kind, names)| names.into_iter().map(move |(name, t)| (kind, name, t)))
        .map(|(kind, name, t)| Count {
            kind: kind.word(),
            name,
            calls: t.calls,
            slow: t.slow,
            total: t.total,
            worst: t.worst,
        })
        .collect();
    out.sort_by(|a, b| b.total.cmp(&a.total).then_with(|| a.name.cmp(&b.name)));
    out
}

pub(crate) fn on() -> bool {
    INSTALLED.get().is_some()
}

pub(crate) fn enabled() {
    if let Some(to) = INSTALLED.get() {
        (to.enabled)();
    }
}

/// Runs a callback under its name.
pub(crate) fn span<R>(kind: Kind, name: &str, f: impl FnOnce() -> R) -> R {
    if !on() {
        return f();
    }
    let running = Running::enter(kind, name);
    let started = Instant::now();
    let out = f();
    let took = started.elapsed();
    drop(running);
    let say = tally(kind, name, took);
    if say {
        let slow = if took >= SLOW { " SLOW" } else { "" };
        let ms = took.as_secs_f64() * 1000.0;
        line(|| format!("{} {name}: {ms:.1} ms{slow}", kind.word()));
    }
    out
}

/// Counts one call and answers whether it has a line.
fn tally(kind: Kind, name: &str, took: Duration) -> bool {
    let mut counts = COUNTS.lock().unwrap_or_else(PoisonError::into_inner);
    let names = counts.entry(kind).or_default();
    if !names.contains_key(name) {
        names.insert(name.to_owned(), Tally::default());
    }
    let Some(t) = names.get_mut(name) else {
        return false;
    };
    t.calls += 1;
    t.total += took;
    t.worst = t.worst.max(took);
    if took >= SLOW {
        t.slow += 1;
    }
    if kind.each() {
        return true;
    }
    let due = took >= SLOW && t.said.is_none_or(|at| at.elapsed() >= SELDOM);
    if due {
        t.said = Some(Instant::now());
    }
    due
}

/// The function a task was made from. The helpers a task goes through wrap it one in another, and
/// the name of the outer closure has the inner ones between `<` and `>`. A method of a trait is
/// `<Type as Trait>::method`, of which the type and the method are kept.
pub(crate) fn innermost(name: &str) -> String {
    let from = name.rfind('<').map_or(0, |at| at + 1);
    let mut parts = name[from..].split(['>', ',']);
    let inner = parts.next().unwrap_or(name);
    if let Some((of, _)) = inner.split_once(" as ") {
        return format!("{of}{}", parts.next().unwrap_or_default());
    }
    let whole = if inner.contains("::") { inner } else { name };
    whole.to_owned()
}

/// Keeps a callback in `RUNNING` until it returns or unwinds.
struct Running;

impl Running {
    fn enter(kind: Kind, name: &str) -> Running {
        let label = format!("{} {name}", kind.word());
        // A thread that is ending has no list any more, and nothing to say.
        let _ = RUNNING.try_with(|r| {
            if let Ok(mut r) = r.try_borrow_mut() {
                r.push(label);
            }
        });
        Running
    }
}

impl Drop for Running {
    fn drop(&mut self) {
        let _ = RUNNING.try_with(|r| {
            if let Ok(mut r) = r.try_borrow_mut() {
                r.pop();
            }
        });
    }
}

fn write_panic(info: &PanicHookInfo<'_>) {
    let payload = info.payload();
    let message = payload
        .downcast_ref::<&str>()
        .copied()
        .or_else(|| payload.downcast_ref::<String>().map(String::as_str))
        .unwrap_or("no message");
    let place = info
        .location()
        .map_or_else(|| "an unknown place".to_owned(), ToString::to_string);
    let running = RUNNING
        .try_with(|r| r.try_borrow().map(|r| r.join(" > ")).unwrap_or_default())
        .unwrap_or_default();
    let stack = Backtrace::force_capture();
    line(|| format!("PANIC at {place} in [{running}]: {message}\n{stack}"));
}

/// The memory of this process, where the system says it.
#[cfg(windows)]
pub fn memory() -> Option<Memory> {
    use core::ffi::c_void;

    /// `PROCESS_MEMORY_COUNTERS_EX` of `psapi.h`.
    #[repr(C)]
    #[derive(Default)]
    struct Counters {
        size: u32,
        page_faults: u32,
        peak_working_set: usize,
        working_set: usize,
        peak_paged_pool: usize,
        paged_pool: usize,
        peak_nonpaged_pool: usize,
        nonpaged_pool: usize,
        pagefile: usize,
        peak_pagefile: usize,
        private: usize,
    }

    #[link(name = "kernel32")]
    extern "system" {
        fn GetCurrentProcess() -> *mut c_void;
        fn GetProcessHandleCount(process: *mut c_void, count: *mut u32) -> i32;
        fn K32GetProcessMemoryInfo(process: *mut c_void, out: *mut Counters, size: u32) -> i32;
    }

    let size = core::mem::size_of::<Counters>() as u32;
    let mut c = Counters {
        size,
        ..Counters::default()
    };
    let mut handles = 0;
    // SAFETY: the handle of the current process needs no closing, both pointers are to locals
    // that outlive the calls, and `size` is the size of the structure behind `out`.
    let read = unsafe {
        let me = GetCurrentProcess();
        // A count that cannot be read stays 0.
        GetProcessHandleCount(me, &mut handles);
        K32GetProcessMemoryInfo(me, &mut c, size)
    };
    (read != 0).then_some(Memory {
        // The two are one number, and a system that leaves one out fills in the other.
        private: c.private.max(c.pagefile) as u64,
        working_set: c.working_set as u64,
        handles,
    })
}

/// The memory of this process, where the system says it.
#[cfg(not(windows))]
pub fn memory() -> Option<Memory> {
    None
}

#[cfg(test)]
mod tests {
    use super::*;

    static LINES: Mutex<Vec<String>> = Mutex::new(Vec::new());

    fn keep(text: &str) {
        LINES
            .lock()
            .unwrap_or_else(PoisonError::into_inner)
            .push(text.to_owned());
    }

    fn lines_with(part: &str) -> Vec<String> {
        let lines = LINES.lock().unwrap_or_else(PoisonError::into_inner);
        lines.iter().filter(|l| l.contains(part)).cloned().collect()
    }

    #[test]
    fn the_name_of_a_task_is_the_function_it_was_made_from() {
        for (whole, inner) in [
            ("sky::tick::tick", "sky::tick::tick"),
            (
                "kit::Kit::keep<sky::after<sky::tick::next::{{closure}}>::{{closure}}>::{{closure}}",
                "sky::tick::next::{{closure}}",
            ),
            (
                "kit::Kit::after<<qol::Qol as pier::LeviMod>::on_enable::{{closure}}>::{{closure}}",
                "qol::Qol::on_enable::{{closure}}",
            ),
            ("alloc::boxed::Box<()>", "alloc::boxed::Box<()>"),
        ] {
            assert_eq!(innermost(whole), inner);
        }
    }

    #[test]
    fn a_record_has_each_command_only_slow_events_and_where_a_panic_was() {
        install(keep, || keep("enabled"));
        install(|_| panic!("a second sink is not taken"), || {});
        enabled();
        assert_eq!(lines_with("enabled").len(), 1);

        assert_eq!(span(Kind::Command, "probe-home", || 7), 7);
        assert_eq!(lines_with("command probe-home:").len(), 1);

        for _ in 0..3 {
            span(Kind::Event, "probe-quick", || ());
        }
        assert!(lines_with("probe-quick").is_empty(), "a quick event");
        for _ in 0..2 {
            span(Kind::Event, "probe-slow", || std::thread::sleep(SLOW));
        }
        assert_eq!(lines_with("event probe-slow").len(), 1, "once in a while");

        let caught = std::panic::catch_unwind(|| {
            span(Kind::Timer, "probe-outer", || {
                span(Kind::Event, "probe-inner", || panic!("probe-message"))
            })
        });
        assert!(caught.is_err());
        let said = lines_with("probe-message");
        assert_eq!(said.len(), 1);
        for part in [
            "trace.rs",
            "[timer probe-outer > event probe-inner]",
            "probe-message",
        ] {
            assert!(said[0].contains(part), "{part} in {}", said[0]);
        }
        let left = RUNNING.with(|r| r.borrow().len());
        assert_eq!(left, 0, "a panic leaves nothing running");

        let counts = take_counts();
        let of = |name: &str| counts.iter().find(|c| c.name == name).cloned();
        assert_eq!(of("probe-quick").map(|c| (c.calls, c.slow)), Some((3, 0)));
        assert_eq!(of("probe-slow").map(|c| (c.calls, c.slow)), Some((2, 2)));
        assert!(!take_counts().iter().any(|c| c.name == "probe-slow"));
    }
}
