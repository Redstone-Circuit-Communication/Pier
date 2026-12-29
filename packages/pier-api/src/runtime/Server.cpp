/** runtime/Server.cpp: clock, weather, difficulty, seed and server info.
 *
 * Compiled into both targets. On the client each slot degrades on its own null
 * level check.
 */
#include <limits>
#include <string>
#include <string_view>

#include "mc/common/Common.h"
#include "mc/common/SharedConstants.h"
// SharedConstants.h only forward-declares SemVersionConstant, so
// CurrentGameSemVersion() returns a reference to an incomplete type and no
// field on it can be read. The definition, and SemVersionBase underneath it
// that actually carries mMajor / mMinor / mPatch / mPreRelease, come from here.
#include "ll/api/Versions.h"
#include "mc/common/StringConstants.h"
#include "mc/deps/core/sem_ver/SemVersionConstant.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/LevelSeed64.h"
#include "mc/world/level/Tick.h"
#include "mc/world/level/storage/LevelData.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
bool api_get_time(int64_t *out) {
  PIER_API_GUARD_BEGIN
  if (!out)
    return false;
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  *out = static_cast<int64_t>(level->getTime());
  return true;
  PIER_API_GUARD_END
}

bool api_set_time(int64_t t) {
  PIER_API_GUARD_BEGIN
  // Native. The read side is level->getTime() already, and routing the
  // write through a command would give one property two paths that fail
  // in different ways.
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  level->setTime(static_cast<int>(t));
  return true;
  PIER_API_GUARD_END
}

bool api_set_weather(int32_t weather) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  // updateWeather(rain level, rain time, lightning level, lightning
  // time). A duration of 0 lets the engine extend it by its own default
  // rule, which matches /weather without a seconds argument.
  switch (weather) {
  case 1:
    level->updateWeather(1.0f, 0, 0.0f, 0);
    return true;
  case 2:
    level->updateWeather(1.0f, 0, 1.0f, 0);
    return true;
  case 0:
    level->updateWeather(0.0f, 0, 0.0f, 0);
    return true;
  default:
    return false;
  }
  PIER_API_GUARD_END
}

bool api_get_difficulty(int32_t *out) {
  PIER_API_GUARD_BEGIN
  if (!out)
    return false;
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  *out = static_cast<int32_t>(level->getDifficulty());
  return true;
  PIER_API_GUARD_END
}

bool api_set_difficulty(int32_t d) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  if (d < 0 || d > 3)
    return false;
  level->setDifficulty(static_cast<::SharedTypes::Legacy::Difficulty>(d));
  return true;
  PIER_API_GUARD_END
}

bool api_get_seed(int64_t *out) {
  PIER_API_GUARD_BEGIN
  if (!out)
    return false;
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  *out = static_cast<int64_t>(level->getLevelSeed64().mValue);
  return true;
  PIER_API_GUARD_END
}

bool api_server_info_str(int32_t prop, void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  switch (prop) {
  case PIER_SRV_CURRENT_SERVER_TICK: {
    auto *level = bridge::serverLevelReady();
    if (!level)
      return false;
    sink(ctx, ps(std::to_string(level->getCurrentServerTick().tickID)));
    return true;
  }
  case PIER_SRV_BDS_VERSION: {
    // 26.51 dropped Common::getGameVersionString; its string lives in
    // StringConstants.
    static std::string const version =
        *Common::_buildStringConstants().mGameVersionString;
    sink(ctx, ps(version));
    return true;
  }
  case PIER_SRV_PROTOCOL_VERSION:
    sink(ctx, ps(snbtNum(ll::getNetworkProtocolVersion())));
    return true;
  case PIER_SRV_LEVEL_PROTOCOL_VERSION: {
    // LevelData::mNetworkVersion, under the name it actually deserves.
    // Kept because it answers a real question — how old is this save —
    // which is exactly what it was accidentally answering before.
    auto *level = bridge::levelReady();
    if (!level)
      return false;
    sink(ctx, ps(snbtNum(level->getLevelData().mNetworkVersion)));
    return true;
  }
  case PIER_SRV_LOADER_VERSION:
    sink(ctx, ps(ll::getLoaderVersion().to_string()));
    return true;
  case PIER_SRV_LEVEL_NAME:
  case PIER_SRV_IS_HARDCORE:
  case PIER_SRV_WORLD_START_COUNT:
  case PIER_SRV_EDUCATION_FEATURES: {
    auto *level = bridge::levelReady();
    if (!level)
      return false;
    auto &data = level->getLevelData();
    std::string value;
    if (prop == PIER_SRV_LEVEL_NAME)
      value = static_cast<std::string const &>(data.mLevelName);
    else if (prop == PIER_SRV_IS_HARDCORE)
      value = static_cast<bool>(data.mIsHardcore) ? "1" : "0";
    else if (prop == PIER_SRV_WORLD_START_COUNT)
      // Bedrock counts down from UINT32_MAX; the first open stores UINT32_MAX
      // - 1.
      value = std::to_string(std::numeric_limits<uint32_t>::max() -
                             data.mWorldStartCount);
    else
      value = static_cast<bool>(data.mEducationFeaturesEnabled) ? "1" : "0";
    sink(ctx, ps(value));
    return true;
  }
  case PIER_SRV_GAME_SEM_VERSION: {
    auto const &sem = SharedConstants::CurrentGameSemVersion();
    if (!sem.mValidVersion)
      return false;
    // The temporary string lives to the end of this full expression, so
    // the view ps() takes is still valid while sink runs.
    sink(ctx, ps(std::to_string(static_cast<int>(sem.mMajor)) + "." +
                 std::to_string(static_cast<int>(sem.mMinor)) + "." +
                 std::to_string(static_cast<int>(sem.mPatch))));
    return true;
  }
  default:
    return false;
  }
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.get_time = &api_get_time;
  api.set_time = &api_set_time;
  api.set_weather = &api_set_weather;
  api.get_difficulty = &api_get_difficulty;
  api.set_difficulty = &api_set_difficulty;
  api.get_seed = &api_get_seed;
  api.server_info_str = &api_server_info_str;
}

[[maybe_unused]] spi::SlotPackReg reg{{"server", &fill}};
} // namespace
} // namespace pier::api_impl
