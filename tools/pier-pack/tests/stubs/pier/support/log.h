#pragma once

// Test-only no-op logger so the volume equivalence driver does not depend on
// LeviLamina's logging headers or runtime.
namespace pier {
struct TestLogger {
  template <typename... Args>
  void warn(char const *, Args const &...) const noexcept {}
};

inline TestLogger &hostLogger() {
  static TestLogger logger;
  return logger;
}
} // namespace pier
