/** runtime/CommandEnums.cpp: the enums and soft enums of command parameters,
 * registered once per definition.
 */
#include <algorithm>
#include <array>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#include "ll/api/command/CommandHandle.h"
#include "ll/api/command/CommandRegistrar.h"
#include "ll/api/command/runtime/ParamKind.h"
#include "ll/api/command/runtime/RuntimeCommand.h"
#include "ll/api/command/runtime/RuntimeOverload.h"
#include "ll/api/service/Bedrock.h"
#include "ll/api/utils/ErrorUtils.h"

#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/json/Value.h"
#include "mc/deps/nbt/CompoundTag.h"
#include "mc/platform/UUID.h"
#include "mc/server/ServerLevel.h"
#include "mc/server/commands/CommandFilePath.h"
#include "mc/server/commands/CommandItem.h"
#include "mc/server/commands/CommandMessage.h"
#include "mc/server/commands/CommandOrigin.h"
#include "mc/server/commands/CommandOutput.h"
#include "mc/server/commands/CommandOutputMessage.h"
#include "mc/server/commands/CommandPermissionLevel.h"
#include "mc/server/commands/CommandPosition.h"
#include "mc/server/commands/CommandPositionFloat.h"
#include "mc/server/commands/CommandRawText.h"
#include "mc/server/commands/CommandSelector.h"
#include "mc/server/commands/CommandSelectorResults.h"
#include "mc/server/commands/GenerateMessageResult.h"
#include "mc/server/commands/PlayerCommandOrigin.h"
#include "mc/server/commands/RelativeFloat.h"
#include "mc/server/commands/ServerCommandOrigin.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/ActorDefinitionIdentifier.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/effect/MobEffect.h"
#include "mc/world/item/Item.h"
#include "mc/world/item/registry/ItemRegistryManager.h"
#include "mc/world/item/registry/ItemRegistryRef.h"
#include "mc/world/level/BlockPos.h"
#include "mc/world/level/Level.h"

#include "sdk/abi.h"

#include "command_registry.h"
#include "pier/api/bridge.h"
#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
/** Enums registered through Pier survive mod reloads along with the Bedrock
 * registry, so Pier remembers what it registered, per target, and reuses an
 * enum only when it registered the exact same definition itself. */
using RuntimeEnumValues = std::vector<std::pair<std::string, uint64_t>>;
using SoftEnumValues = std::vector<std::string>;

template <class Values>
using EnumRecord = std::array<std::unordered_map<std::string, Values>, 2>;

template <class Values, class Has, class Register>
bool registerOnce(std::mutex &mu, EnumRecord<Values> &record, bool client,
                  std::string const &name, Values values, Has has,
                  Register add) {
  std::lock_guard lock(mu);
  auto &registry = record[client];
  if (auto it = registry.find(name); it != registry.end()) {
    if (it->second != values)
      return false;
    if (has(name))
      return true;
    registry.erase(it);
  }
  if (!add(name, values))
    return false;
  registry.emplace(name, std::move(values));
  return true;
}

std::mutex gPierEnumMutex;
EnumRecord<RuntimeEnumValues> gPierRuntimeEnums;
std::mutex gPierSoftEnumMutex;
EnumRecord<SoftEnumValues> gPierSoftEnums;

bool registerPierRuntimeEnum(bool client, std::string const &name,
                             RuntimeEnumValues values) {
  auto &registrar = ll::command::CommandRegistrar::getInstance(client);
  return registerOnce(
      gPierEnumMutex, gPierRuntimeEnums, client, name, std::move(values),
      [&](std::string const &n) { return registrar.hasEnum(n); },
      [&](std::string const &n, RuntimeEnumValues const &v) {
        return registrar.tryRegisterRuntimeEnum(n, v);
      });
}

bool registerPierSoftEnum(bool client, std::string const &name,
                          SoftEnumValues values) {
  auto &registrar = ll::command::CommandRegistrar::getInstance(client);
  return registerOnce(
      gPierSoftEnumMutex, gPierSoftEnums, client, name, std::move(values),
      [&](std::string const &n) { return registrar.hasSoftEnum(n); },
      // A soft enum another mod registered is not claimed: Pier can only reuse
      // a definition whose original values it kept itself.
      [&](std::string const &n, SoftEnumValues const &v) {
        return !registrar.hasSoftEnum(n) && registrar.tryRegisterSoftEnum(n, v);
      });
}

/** Decodes {values:[...]} where every element is a string. */
std::optional<std::vector<std::string>> decodeStringValues(PierStr snbt) {
  auto tag = CompoundTag::fromSnbt(sv(snbt));
  if (!tag || !tag->contains("values") || !tag->at("values").is_array())
    return std::nullopt;
  std::vector<std::string> out;
  for (auto const &p : tag->at("values").get<ListTag>()) {
    if (!p || p->getId() != Tag::Type::String)
      continue;
    out.emplace_back(
        static_cast<std::string const &>(static_cast<StringTag const &>(*p)));
  }
  return out;
}

template <bool Client>
bool api_register_command_enum(PierStr name, PierStr valuesSnbt) {
  PIER_API_GUARD_BEGIN
  if (!commandRegistryReady(Client, "registering the command enum", sv(name)))
    return false;
  // {values:[["name",1L],...]} is a list of (display name, ordinal) pairs.
  auto tag = CompoundTag::fromSnbt(sv(valuesSnbt));
  if (!tag || !tag->contains("values") || !tag->at("values").is_array())
    return false;
  std::vector<std::pair<std::string, uint64_t>> values;
  for (auto const &p : tag->at("values").get<ListTag>()) {
    if (!p || p->getId() != Tag::Type::List)
      continue;
    auto const &pair = static_cast<ListTag const &>(*p);
    if (pair.empty())
      continue;
    auto const &namePtr = pair[0];
    if (!namePtr || namePtr->getId() != Tag::Type::String)
      continue;
    uint64_t idx = values.size();
    if (pair.size() >= 2 && pair[1] && pair[1]->getId() == Tag::Type::Int64) {
      idx = static_cast<uint64_t>(static_cast<Int64Tag const &>(*pair[1]).data);
    }
    values.emplace_back(std::string{static_cast<std::string const &>(
                            static_cast<StringTag const &>(*namePtr))},
                        idx);
  }
  if (values.empty())
    return false;
  try {
    return registerPierRuntimeEnum(Client, toString(name), std::move(values));
  } catch (...) {
    // The caller only sees false; the reason goes to the log.
    ll::error_utils::printCurrentException(hostLogger());
    return false;
  }
  PIER_API_GUARD_END
}

template <bool Client>
bool api_register_command_soft_enum(PierStr name, PierStr valuesSnbt) {
  PIER_API_GUARD_BEGIN
  if (!commandRegistryReady(Client, "registering the soft enum", sv(name)))
    return false;
  auto values = decodeStringValues(valuesSnbt);
  if (!values)
    return false;
  try {
    return registerPierSoftEnum(Client, toString(name), std::move(*values));
  } catch (...) {
    // The caller only sees false; the reason goes to the log.
    ll::error_utils::printCurrentException(hostLogger());
    return false;
  }
  PIER_API_GUARD_END
}

template <bool Client>
bool api_update_command_soft_enum(PierStr name, int32_t op,
                                  PierStr valuesSnbt) {
  PIER_API_GUARD_BEGIN
  if (!commandRegistryReady(Client, "updating the soft enum", sv(name)))
    return false;
  auto values = decodeStringValues(valuesSnbt);
  if (!values)
    return false;
  try {
    auto &reg = ll::command::CommandRegistrar::getInstance(Client);
    switch (op) {
    case 0:
      return reg.setSoftEnumValues(toString(name), std::move(*values));
    case 1:
      return reg.addSoftEnumValues(toString(name), std::move(*values));
    case 2:
      return reg.removeSoftEnumValues(toString(name), std::move(*values));
    default:
      return false;
    }
  } catch (...) {
    // Logged like the other two entry points of this family. Swallowing
    // it silently would leave one of the three without any trace.
    ll::error_utils::printCurrentException(hostLogger());
    return false;
  }
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.register_command_enum = &api_register_command_enum<false>;
  api.register_command_soft_enum = &api_register_command_soft_enum<false>;
  api.update_command_soft_enum = &api_update_command_soft_enum<false>;
#ifdef PIER_BUILD_CLIENT
  api.client_register_command_enum = &api_register_command_enum<true>;
  api.client_register_command_soft_enum = &api_register_command_soft_enum<true>;
  api.client_update_command_soft_enum = &api_update_command_soft_enum<true>;
#endif
}

[[maybe_unused]] spi::SlotPackReg reg{{"command-enums", &fill}};
} // namespace
} // namespace pier::api_impl
