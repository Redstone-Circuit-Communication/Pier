/** runtime/SysInfo.cpp: system information and environment variables. Plain OS
 * calls, compiled into both targets. */
#include <filesystem>
#include <process.h>
#include <string>

#include "ll/api/mod/Mod.h"
#include "pier/host/hosted_mod.h"
#include "pier/host/mod_host.h"

#include "ll/api/utils/SystemUtils.h"

#include "sdk/abi.h"

#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
bool api_sys_info_str(int32_t prop, void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  switch (prop) {
  case PIER_SYS_OS_NAME:
    sink(ctx, ps(ll::sys_utils::getSystemName()));
    return true;
  case PIER_SYS_OS_VERSION:
    sink(ctx, ps(ll::sys_utils::getSystemVersion().to_string()));
    return true;
  case PIER_SYS_LOCALE:
    sink(ctx, ps(ll::sys_utils::getSystemLocaleCode()));
    return true;
  case PIER_SYS_PROCESS_ID:
    sink(ctx, ps(std::to_string(_getpid())));
    return true;
  case PIER_SYS_LOCAL_TIME: {
    auto t = ll::sys_utils::getLocalTime();
    // std::tm fields plus milliseconds, normalized to human values.
    std::string out =
        "{year:" + snbtNum(t.tm_year + 1900) +
        ",month:" + snbtNum(t.tm_mon + 1) + ",day:" + snbtNum(t.tm_mday) +
        ",hour:" + snbtNum(t.tm_hour) + ",minute:" + snbtNum(t.tm_min) +
        ",second:" + snbtNum(t.tm_sec) + ",ms:" + snbtNum(t.ms) + "}";
    sink(ctx, ps(out));
    return true;
  }
  default:
    return false;
  }
  PIER_API_GUARD_END
}

bool api_sys_get_env(PierStr name, void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto value = ll::sys_utils::getEnvironmentVariable(sv(name));
  sink(ctx, ps(value));
  return true;
  PIER_API_GUARD_END
}

bool api_sys_set_env(PierStr name, PierStr value) {
  PIER_API_GUARD_BEGIN
  return ll::sys_utils::setEnvironmentVariable(sv(name), sv(value));
  PIER_API_GUARD_END
}

bool api_sys_is_wine() {
  PIER_API_GUARD_BEGIN
  return ll::sys_utils::isWine();
  PIER_API_GUARD_END
}

bool api_get_mods_root(void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto root = ll::mod::getModsRoot();
  sink(ctx, ps(ll::string_utils::u8str2str(root.u8string())));
  return true;
  PIER_API_GUARD_END
}

bool api_list_loaded_mods(void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *mgr = pier::ModHost::instance();
  if (!mgr)
    return false;

  auto mods = mgr->hostedMods();
  for (auto const &mod : mods) {
    // The directory LeviLamina keeps for the mod, not one built from its name.
    auto const &modDir = mod->getModDir();
    // Keep this valid SNBT while using its JSON-compatible subset so language
    // bindings can parse it with their standard JSON libraries. LL's StringTag
    // serializer handles quotes, slashes, and control characters consistently.
    std::string snbt =
        "{\"name\":" + snbtStr(mod->getName()) + ",\"version\":" +
        snbtStr(mod->getManifest()
                    .version.value_or(ll::data::Version{})
                    .to_string()) +
        ",\"dir\":" + snbtStr(ll::string_utils::u8str2str(modDir.u8string())) +
        "}";
    sink(ctx, ps(snbt));
  }
  return true;
  PIER_API_GUARD_END
}

bool api_mod_dir(PierModHandle modHandle, int32_t which, void *ctx,
                 PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *mod = asMod(modHandle);
  if (!mod)
    return false;
  std::filesystem::path const *dir = nullptr;
  switch (which) {
  case PIER_DIR_MOD:
    dir = &mod->getModDir();
    break;
  case PIER_DIR_DATA:
    dir = &mod->getDataDir();
    break;
  case PIER_DIR_CONFIG:
    dir = &mod->getConfigDir();
    break;
  case PIER_DIR_LANG:
    dir = &mod->getLangDir();
    break;
  default:
    return false;
  }
  sink(ctx, ps(ll::string_utils::u8str2str(dir->u8string())));
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.sys_info_str = &api_sys_info_str;
  api.sys_get_env = &api_sys_get_env;
  api.sys_set_env = &api_sys_set_env;
  api.sys_is_wine = &api_sys_is_wine;
  api.get_mods_root = &api_get_mods_root;
  api.list_loaded_mods = &api_list_loaded_mods;
  api.mod_dir = &api_mod_dir;
}

[[maybe_unused]] spi::SlotPackReg reg{{"sys-info", &fill}};
} // namespace
} // namespace pier::api_impl
