/** core/GameStats.cpp: read-only game state slots for gaming_status, tick,
 * player count and pause. */
#include <cmath>

#include "ll/api/service/Bedrock.h"
#include "ll/api/service/GamingStatus.h"
#include "mc/util/Timer.h"
#include "mc/world/Minecraft.h"

#include "mc/world/level/Level.h"
#include "mc/world/level/Tick.h"
#include "mc/world/level/TickDeltaTimeManager.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"

namespace pier::api_impl {
namespace {
int32_t api_gaming_status() {
  PIER_API_GUARD_BEGIN
  return static_cast<int32_t>(ll::getGamingStatus());
  PIER_API_GUARD_END
}

uint64_t api_get_current_tick() {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return 0;
  return level->getCurrentTick().tickID;
  PIER_API_GUARD_END
}

double api_get_tick_delta_time() {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return -1.0;
  return level->getTickDeltaTimeManager()->mTickDeltaTime;
  PIER_API_GUARD_END_VAL(-1.0)
}

int32_t api_get_player_count() {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return 0;
  return static_cast<int32_t>(level->getActivePlayerCount());
  PIER_API_GUARD_END
}

bool api_get_sim_paused() {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return true; // Safe default: unknown counts as paused
  return level->getSimPaused();
  PIER_API_GUARD_END
}

bool api_simulation_clock(float *scale, float *stepping) {
  PIER_API_GUARD_BEGIN
  auto mc = ll::service::getMinecraft();
  if (!mc || !scale || !stepping) return false;
  auto &timer = mc->mSimTimer;
  *scale = timer.mTimeScale;
  *stepping = timer.mSteppingTick;
  return true;
  PIER_API_GUARD_END
}

bool api_simulation_set_scale(float scale) {
  PIER_API_GUARD_BEGIN
  auto mc = ll::service::getMinecraft();
  if (!mc || !std::isfinite(scale) || scale < 0) return false;
  mc->setSimTimeScale(scale);
  return true;
  PIER_API_GUARD_END
}

bool api_simulation_set_paused(bool paused) {
  PIER_API_GUARD_BEGIN
  auto mc = ll::service::getMinecraft();
  if (!mc) return false;
  mc->setSimTimePause(paused);
  return true;
  PIER_API_GUARD_END
}

bool api_simulation_step(int32_t ticks) {
  PIER_API_GUARD_BEGIN
  auto mc = ll::service::getMinecraft();
  if (!mc || ticks <= 0) return false;
  mc->mSimTimer.mSteppingTick = static_cast<float>(ticks);
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.simulation_clock = &api_simulation_clock;
  api.simulation_set_scale = &api_simulation_set_scale;
  api.simulation_set_paused = &api_simulation_set_paused;
  api.simulation_step = &api_simulation_step;
  api.gaming_status = &api_gaming_status;
  api.get_current_tick = &api_get_current_tick;
  api.get_tick_delta_time = &api_get_tick_delta_time;
  api.get_player_count = &api_get_player_count;
  api.get_sim_paused = &api_get_sim_paused;
}

[[maybe_unused]] spi::SlotPackReg reg{{"game-stats", &fill}};
} // namespace
} // namespace pier::api_impl
