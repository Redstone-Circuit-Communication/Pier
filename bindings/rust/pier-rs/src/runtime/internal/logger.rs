//! A mod's own logging entry point.
//!
//! It goes through `PierApi::log` and the host attaches it to the LeviLamina logger under
//! this mod's name, so what appears in the console is `[the mod name] ...` and not
//! `[pier] ...`.
//!
//! `log` is one of the few slots the ABI marks thread safe (contract §4), so a `Logger` can
//! be `Copy`ed onto any thread freely.

use crate::rt::ffi::s;
use crate::rt::runtime::rt;

/// Mirrors `ll::io::LogLevel`. The values are part of the ABI.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum LogLevel {
    /// A fatal error that prevents normal operation.
    Fatal = 0,
    /// An error that prevented an operation from succeeding.
    Error = 1,
    /// A warning about an unexpected or recoverable condition.
    Warn = 2,
    /// An informational message about normal operation.
    Info = 3,
    /// A diagnostic message intended for development.
    Debug = 4,
    /// A detailed trace message for fine-grained diagnostics.
    Trace = 5,
}

#[derive(Clone, Copy)]
/// A lightweight handle to this mod's host logger.
pub struct Logger(());

impl Logger {
    /// Returns a logger handle for this mod.
    pub fn get() -> Logger {
        Logger(())
    }

    /// Sends `msg` to the host logger at `level`.
    pub fn log(&self, level: LogLevel, msg: &str) {
        let rt = rt();
        // `log` is a core slot every host has: it sits first after the header, any host that
        // passes the version gate covers it, and require_slot! is therefore not used here.
        // It is still checked for non-null: a host that left the table incomplete should not
        // turn logging into a crash, and logging is the one channel that can say something went
        // wrong.
        if let Some(f) = rt.api.log {
            unsafe { f(rt.handle(), level as i32, s(msg)) }
        }
    }

    /// Logs `msg` at [`LogLevel::Fatal`].
    pub fn fatal(&self, msg: &str) {
        self.log(LogLevel::Fatal, msg);
    }
    /// Logs `msg` at [`LogLevel::Error`].
    pub fn error(&self, msg: &str) {
        self.log(LogLevel::Error, msg);
    }
    /// Logs `msg` at [`LogLevel::Warn`].
    pub fn warn(&self, msg: &str) {
        self.log(LogLevel::Warn, msg);
    }
    /// Logs `msg` at [`LogLevel::Info`].
    pub fn info(&self, msg: &str) {
        self.log(LogLevel::Info, msg);
    }
    /// Logs `msg` at [`LogLevel::Debug`].
    pub fn debug(&self, msg: &str) {
        self.log(LogLevel::Debug, msg);
    }
    /// Logs `msg` at [`LogLevel::Trace`].
    pub fn trace(&self, msg: &str) {
        self.log(LogLevel::Trace, msg);
    }
}

impl core::fmt::Debug for Logger {
    fn fmt(&self, f: &mut core::fmt::Formatter<'_>) -> core::fmt::Result {
        f.write_str("Logger")
    }
}
