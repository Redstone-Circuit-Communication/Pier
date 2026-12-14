/** net/ScoreboardApi.cpp: scoreboard operations.
 *
 * Reads and writes both go through the native Scoreboard from
 * Level::getScoreboard. A scoring identity uses a fake player name, in the same
 * namespace vanilla /scoreboard uses, so results line up with in-game state. */
#ifndef PIER_BUILD_CLIENT

#include <limits>
#include <string>

// cl rejects EventCoordinatorPimpl::_processEvent, an inline member template
// marked MCAPI (dllimport), with C2491; clang-cl, which the host builds with,
// accepts it. Emptying MCAPI for this one header keeps the file building under
// cl as well, and #pragma once stops Scoreboard.h from reading it again. A file
// that takes the address of _processEvent cannot do this: the address would be
// this local copy, not the engine's.
#include "mc/_HeaderOutputPredefine.h"
#include "mc/world/events/EventResult.h"
#pragma push_macro("MCAPI")
#undef MCAPI
#define MCAPI
#include "mc/world/events/EventCoordinatorPimpl.h"
#pragma pop_macro("MCAPI")

#include "mc/world/level/Level.h"
#include "mc/world/scores/Objective.h"
#include "mc/world/scores/ObjectiveCriteria.h"
#include "mc/world/scores/PlayerScoreSetFunction.h"
#include "mc/world/scores/ScoreInfo.h"
#include "mc/world/scores/Scoreboard.h"
#include "mc/world/scores/ScoreboardId.h"
#include "mc/world/scores/ScoreboardOperationResult.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
/** Gets or creates the ScoreboardId for a fake player name. */
ScoreboardId const &idFor(Scoreboard &board, std::string const &name) {
  auto const &existing = board.getScoreboardId(name);
  if (existing.mRawID != ScoreboardId::INVALID().mRawID)
    return existing;
  return board.createScoreboardId(name);
}

bool modifyScore(Scoreboard &board, std::string const &objName,
                 std::string const &who, int value, PlayerScoreSetFunction fn,
                 int *newValue) {
  auto *obj = board.getObjective(objName);
  if (!obj)
    return false;
  auto const &id = idFor(board, who);
  ScoreboardOperationResult result{};
  int v = board.modifyPlayerScore(result, id, *obj, value, fn);
  if (newValue)
    *newValue = v;
  return result == ScoreboardOperationResult::Success;
}

bool api_scoreboard_add_objective(PierStr objective, PierStr display) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  auto &board = level->getScoreboard();
  std::string sa = toString(objective);
  std::string sb = toString(display);
  {
    auto *criteria = board.getCriteria(Scoreboard::DEFAULT_CRITERIA());
    if (!criteria)
      return false;
    auto *obj = board.addObjective(sa, sb.empty() ? sa : sb, *criteria);
    return obj != nullptr;
  }
  PIER_API_GUARD_END
}

bool api_scoreboard_remove_objective(PierStr objective) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  auto &board = level->getScoreboard();
  std::string sa = toString(objective);
  {
    auto *obj = board.getObjective(sa);
    if (!obj)
      return false;
    return board.removeObjective(obj);
  }
  PIER_API_GUARD_END
}

bool api_scoreboard_list_objectives(void *ctx, PierStrSink out) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  auto &board = level->getScoreboard();
  {
    std::string list = "[";
    for (auto const *obj : board.getObjectives()) {
      if (!obj)
        continue;
      list += "{name:\"" + snbtEscape(obj->mName.get()) + "\",display:\"" +
              snbtEscape(obj->mDisplayName.get()) + "\"},";
    }
    if (list.back() == ',')
      list.pop_back();
    list += "]";
    out(ctx, ps(list));
    return true;
  }
  PIER_API_GUARD_END
}

bool api_scoreboard_get_score(PierStr objective, PierStr name, void *ctx,
                              PierStrSink out) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  auto &board = level->getScoreboard();
  std::string sa = toString(objective);
  std::string sb = toString(name);
  {
    auto *obj = board.getObjective(sa);
    if (!obj)
      return false;
    auto const &id = board.getScoreboardId(sb);
    // A missing participant and a participant without a score are both a valid
    // empty result, distinct from a missing objective. The safe Rust facade
    // exposes this as Ok(None), so the slot must still call its sink on that
    // path rather than collapse it into an operation failure.
    if (id.mRawID == ScoreboardId::INVALID().mRawID) {
      out(ctx, ps(std::string_view{}));
      return true;
    }
    auto info = obj->getPlayerScore(id);
    if (!info.mValid) {
      out(ctx, ps(std::string_view{}));
      return true;
    }
    out(ctx, ps(snbtNum(info.mValue)));
    return true;
  }
  PIER_API_GUARD_END
}

bool api_scoreboard_set_score(PierStr objective, PierStr name, int64_t value,
                              void *ctx, PierStrSink out) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  auto &board = level->getScoreboard();
  std::string sa = toString(objective);
  std::string sb = toString(name);
  // A score is an int, and silent truncation would turn 2^32 into 0.
  if (value < std::numeric_limits<int>::min() ||
      value > std::numeric_limits<int>::max())
    return false;
  {
    int nv = 0;
    if (!modifyScore(board, sa, sb, static_cast<int>(value),
                     PlayerScoreSetFunction::Set, &nv))
      return false;
    out(ctx, ps(snbtNum(nv)));
    return true;
  }
  PIER_API_GUARD_END
}

bool api_scoreboard_add_score(PierStr objective, PierStr name, int64_t value,
                              void *ctx, PierStrSink out) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  auto &board = level->getScoreboard();
  std::string sa = toString(objective);
  std::string sb = toString(name);
  // A score is an int, and silent truncation would turn 2^32 into 0.
  if (value < std::numeric_limits<int>::min() ||
      value > std::numeric_limits<int>::max())
    return false;
  {
    int nv = 0;
    if (!modifyScore(board, sa, sb, static_cast<int>(value),
                     PlayerScoreSetFunction::Add, &nv))
      return false;
    out(ctx, ps(snbtNum(nv)));
    return true;
  }
  PIER_API_GUARD_END
}

bool api_scoreboard_reduce_score(PierStr objective, PierStr name, int64_t value,
                                 void *ctx, PierStrSink out) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  auto &board = level->getScoreboard();
  std::string sa = toString(objective);
  std::string sb = toString(name);
  // A score is an int, and silent truncation would turn 2^32 into 0.
  if (value < std::numeric_limits<int>::min() ||
      value > std::numeric_limits<int>::max())
    return false;
  {
    int nv = 0;
    if (!modifyScore(board, sa, sb, static_cast<int>(value),
                     PlayerScoreSetFunction::Subtract, &nv))
      return false;
    out(ctx, ps(snbtNum(nv)));
    return true;
  }
  PIER_API_GUARD_END
}

bool api_scoreboard_reset_score(PierStr objective, PierStr name) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  auto &board = level->getScoreboard();
  std::string sa = toString(objective);
  std::string sb = toString(name);
  {
    auto *obj = board.getObjective(sa);
    if (!obj)
      return false;
    auto const &id = board.getScoreboardId(sb);
    if (id.mRawID == ScoreboardId::INVALID().mRawID)
      return false;
    return board.resetPlayerScore(id, *obj);
  }
  PIER_API_GUARD_END
}

bool api_scoreboard_set_display(PierStr slot, PierStr objective) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  auto &board = level->getScoreboard();
  std::string sa = toString(slot);
  std::string sb = toString(objective);
  {
    // Native. setDisplayObjective already takes an ObjectiveSortOrder,
    // and passing Ascending explicitly is the default the command
    // applies when no sortOrder is given, so routing through
    // /scoreboard would buy nothing and would lose the failure reason,
    // such as a missing objective or a misspelled slot name.
    //
    // sa is the slot name, one of "sidebar", "list" or "belowname",
    // and sb is the objective name.
    auto *obj = board.getObjective(sb);
    if (!obj)
      return false;
    return board.setDisplayObjective(sa, *obj, ObjectiveSortOrder::Ascending) !=
           nullptr;
  }
  PIER_API_GUARD_END
}

bool api_scoreboard_clear_display(PierStr slot) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  auto &board = level->getScoreboard();
  std::string sa = toString(slot);
  // Returns the objective that was cleared, or nullptr when no
  // objective was displayed, which also counts as success because
  // the operation is idempotent. The return value is not read.
  board.clearDisplayObjective(sa);
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.scoreboard_add_objective = &api_scoreboard_add_objective;
  api.scoreboard_remove_objective = &api_scoreboard_remove_objective;
  api.scoreboard_list_objectives = &api_scoreboard_list_objectives;
  api.scoreboard_get_score = &api_scoreboard_get_score;
  api.scoreboard_set_score = &api_scoreboard_set_score;
  api.scoreboard_add_score = &api_scoreboard_add_score;
  api.scoreboard_reduce_score = &api_scoreboard_reduce_score;
  api.scoreboard_reset_score = &api_scoreboard_reset_score;
  api.scoreboard_set_display = &api_scoreboard_set_display;
  api.scoreboard_clear_display = &api_scoreboard_clear_display;
}

spi::SlotPackReg reg{{"scoreboard", &fill}};
} // namespace
} // namespace pier::api_impl

#endif // !PIER_BUILD_CLIENT
