#include "pier/dimensions/dim/custom_dimension_config.h"

#include <stdexcept>
#include <utility>

#include "ll/api/Config.h"
#include "ll/api/io/FileUtils.h"
#include "ll/api/service/Bedrock.h"
#include "ll/api/utils/Base64Utils.h"
#include "ll/api/utils/ErrorUtils.h"
#include "ll/api/utils/StringUtils.h"

#include "mc/deps/nbt/CompoundTag.h"
#include "mc/server/PropertiesSettings.h"

#include "pier/dimensions/base/utils.h"
#include "pier/support/log.h"

namespace pier::dimensions::CustomDimensionConfig {
namespace {
std::filesystem::path gConfigPath{u8"./worlds"};
} // namespace

Config &getConfig() {
  static Config instance;
  return instance;
}

void setDimensionConfigPath() {
  if (!ll::service::getLevel()) {
    throw std::runtime_error(
        "Level is not open yet, the dimension config path cannot be resolved");
  }
  gConfigPath = std::filesystem::path(u8"./worlds") /
                ll::string_utils::str2u8str(
                    ll::service::getPropertiesSettings()->mLevelName) /
                u8"dimension_config.json";
}

bool loadConfigFile() {
  // Inspection runs before the first registration, including on a fresh
  // save. Missing is empty; unreadable is not. Neither case should write.
  try {
    std::error_code ec;
    if (!std::filesystem::exists(gConfigPath, ec))
      return !ec;
    auto contents = ll::file_utils::readFile(gConfigPath);
    if (!contents)
      return false;
    using Json = nlohmann::ordered_json;
    auto data = ll::config::ParseType<Json>{}(*contents);
    if (!data.contains("dimensionList") || !data["dimensionList"].is_object())
      return false;
    Config config;
    auto version = data.value("version", 0);
    if (version > config.version)
      return false;
    if (version < config.version) {
      // Keep the host's existing conversion of base64Nbt in memory. A write
      // still only occurs when the dimension manager changes the ledger.
      for (auto &item : data["dimensionList"]) {
        auto decompressed =
            utils::decompress(ll::base64_utils::decode(item["base64Nbt"]));
        auto nbtTag = CompoundTag::fromBinaryNbt(decompressed);
        if (!nbtTag)
          return false;
        item["sNbt"] = nbtTag->toSnbt(SnbtFormat::Minimize);
        item.erase("base64Nbt");
      }
      data.erase("version");
      auto patch = ll::reflection::serialize<Json>(config).value();
      patch.merge_patch(data);
      data = std::move(patch);
    }
    if (!data.contains("retiredIds"))
      data["retiredIds"] = Json::array();
    ll::reflection::deserialize(config, data).value();
    getConfig() = std::move(config);
    return true;
  } catch (...) {
    ll::error_utils::printCurrentException(pier::hostLogger());
    return false;
  }
}

bool saveConfigFile() {
  try {
    // Diagnostics go through the logger. Writing to stdout directly bypasses
    // the log system, carries no newline and no level, and in a console it
    // overwrites the start of the next log line.
    pier::hostLogger().debug("[dim] saving dimension config to {}",
                             gConfigPath.string());
    auto temp = gConfigPath;
    temp += u8".pier.tmp";
    if (!ll::config::saveConfig(getConfig(), temp))
      return false;
    // Publish the active list and retired IDs together, or leave the old
    // ledger in place. The temp file is in the same directory/volume.
    std::error_code ec;
    std::filesystem::rename(temp, gConfigPath, ec);
    if (ec) {
      hostLogger().error("[dim] cannot replace {}: {}", gConfigPath.string(),
                         ec.message());
      std::filesystem::remove(temp, ec);
      return false;
    }
    return true;
  } catch (...) {
    return false;
  }
}
} // namespace pier::dimensions::CustomDimensionConfig
