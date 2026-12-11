#pragma once

class Player;

namespace pier {
// A checkpoint must use the native save-key resolver, but it is not a login.
// This scope bypasses only Pier's login bookkeeping/repair for this actor.
class PlayerSaveRead {
  static inline thread_local Player const *sPlayer = nullptr;
  Player const *mPrevious;

public:
  explicit PlayerSaveRead(Player const &player) noexcept : mPrevious(sPlayer) {
    sPlayer = &player;
  }
  ~PlayerSaveRead() { sPlayer = mPrevious; }
  PlayerSaveRead(PlayerSaveRead const &) = delete;
  PlayerSaveRead &operator=(PlayerSaveRead const &) = delete;

  static bool active(Player const &player) noexcept {
    return sPlayer == &player;
  }
};
} // namespace pier
