/** runtime/GameRules.cpp: reads and writes the game rules of the level.
 *
 * The engine's setter is not exported, so a write does here what it does: the
 * rule judges the value and keeps it, everything that subscribed to rule
 * changes is told, and the clients get the rules in a packet.
 */
#include <cctype>
#include <charconv>
#include <cstddef>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

#include "mc/deps/core/utility/pub_sub/Publisher.h"
#include "mc/deps/core/utility/pub_sub/detail/SubscriptionBody.h"
#include "mc/deps/core/utility/pub_sub/detail/SubscriptionBodyBase.h"
#include "mc/network/packet/GameRulesChangedPacket.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/storage/GameRule.h"
#include "mc/world/level/storage/GameRuleId.h"
#include "mc/world/level/storage/GameRules.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
/**
 * Whether two rule names are the same one, ignoring case. GameRule::mName is
 * spelled the way GameRulesIndex is, `showCoordinates`, while /gamerule and
 * most callers write lower case. Rule names are ASCII, so no locale enters into
 * it.
 */
bool sameRuleName(std::string_view a, std::string_view b) {
  if (a.size() != b.size())
    return false;
  for (size_t i = 0; i < a.size(); ++i) {
    auto const l = static_cast<unsigned char>(a[i]);
    auto const r = static_cast<unsigned char>(b[i]);
    if (std::tolower(l) != std::tolower(r))
      return false;
  }
  return true;
}

/** The place of the rule of that name, which is also its GameRuleId. nullopt
 * for an unknown name. GameRules has no lookup by name. */
std::optional<size_t> findGameRule(GameRules const &rules,
                                   std::string_view name) {
  auto const &all = rules.mGameRules.get();
  for (size_t i = 0; i < all.size(); ++i) {
    if (sameRuleName(all[i].mName.get(), name))
      return i;
  }
  return std::nullopt;
}

bool api_game_rule_get(PierStr name, void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return false;
  auto const &rules = level->getGameRules();
  auto const at = findGameRule(rules, sv(name));
  if (!at)
    return false;

  // The value is read out of the public variant for every type. The
  // getBool and getInt accessors are compiled only on the client
  // platform, and this TU is built for both.
  auto const &rule = rules.mGameRules.get()[*at];
  auto const &var = rule.mValue.get();
  std::string out;
  switch (rule.mType) {
  case GameRule::Type::Bool:
    if (!std::holds_alternative<bool>(var))
      return false;
    out = std::string{"{type:\"bool\",value:"} +
          (std::get<bool>(var) ? "1b" : "0b") + "}";
    break;
  case GameRule::Type::Int:
    if (!std::holds_alternative<int>(var))
      return false;
    out = "{type:\"int\",value:" + snbtNum(std::get<int>(var)) + "}";
    break;
  case GameRule::Type::Float:
    if (!std::holds_alternative<float>(var))
      return false;
    out = "{type:\"float\",value:" + snbtNum(std::get<float>(var)) + "f}";
    break;
  default:
    return false;
  }
  sink(ctx, ps(out));
  return true;
  PIER_API_GUARD_END
}

/** `text` read as a number that takes up all of it. */
template <typename Number>
std::optional<Number> numberIn(std::string_view text) {
  Number value{};
  auto const *end = text.data() + text.size();
  auto const [stop, error] = std::from_chars(text.data(), end, value);
  if (error != std::errc{} || stop != end)
    return std::nullopt;
  return value;
}

/** What `text` says for a rule of this kind: true or false, a number, or one of
 * the words the rule itself has for its numbers, as playerWaypoints has `off`
 * and `everyone`. nullopt when it is none of them. */
std::optional<GameRule::Value> valueFor(GameRule const &rule,
                                        std::string_view text) {
  switch (rule.mType) {
  case GameRule::Type::Bool:
    if (text == "true" || text == "false")
      return GameRule::Value{text == "true"};
    return std::nullopt;
  case GameRule::Type::Int: {
    auto const &words = rule.mCommandEnumNames.get();
    if (auto const word = words.find(std::string{text}); word != words.end())
      return GameRule::Value{word->second};
    if (auto const number = numberIn<int>(text))
      return GameRule::Value{*number};
    return std::nullopt;
  }
  case GameRule::Type::Float:
    if (auto const number = numberIn<float>(text))
      return GameRule::Value{*number};
    return std::nullopt;
  default:
    return std::nullopt;
  }
}

using RuleChange = void(GameRules const &, GameRuleId const &);
using Subscriber = Bedrock::PubSub::Detail::SubscriptionBodyBase;

/** A subscription to rule changes with its function in reach, which its class
 * keeps to itself and its descendants. */
struct RuleSubscription
    : Bedrock::PubSub::Detail::SubscriptionBody<
          RuleChange, Bedrock::PubSub::ReturnPolicyTraits<0>::value> {
  using SubscriptionBody::function_;
};

/** Tells whatever subscribed that the rule changed: the engine's own publish is
 * a template of which no copy is exported. The subscribers are collected under
 * the publisher's lock and called without it, since one may end its
 * subscription, or another's, from inside the call. */
void publishChange(GameRules &rules, GameRuleId const &id) {
  auto &publisher = rules.mGameRuleChangePublisher.get();
  std::vector<std::shared_ptr<Subscriber>> subscribers;
  {
    std::lock_guard const lock{publisher.mMutex.get()};
    for (auto &one : publisher.mSubscriptions.get())
      subscribers.push_back(one.mStrongSelf);
  }
  for (auto const &one : subscribers) {
    // One that has been disconnected in between has no publisher any more.
    if (one && one->mDisconnector)
      static_cast<RuleSubscription &>(*one).function_(rules, id);
  }
}

bool api_game_rule_set(PierStr name, PierStr value) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level)
    return false;
  auto &rules = level->getGameRules();
  auto at = findGameRule(rules, sv(name));
  if (!at)
    return false;
  auto &all = rules.mGameRules.get();
  auto wanted = valueFor(all[*at], sv(value));
  if (!wanted)
    return false;
  // A rule that was replaced hands its value on, as it does in /gamerule.
  if (auto const heir = all[*at].mCommandValueRedirectTarget.get();
      heir && *heir >= 0 && static_cast<size_t>(*heir) < all.size()) {
    if (auto const &convert = all[*at].mCommandValueRedirectConverter.get())
      wanted = convert(*wanted);
    at = static_cast<size_t>(*heir);
  }

  auto &rule = all[*at];
  GameRule::ValidationError error{};
  if (auto const &accepts = rule.mValidateValueCallback.get();
      accepts && !accepts(*wanted, &error))
    return false;
  if (rule.mValue.get() == *wanted)
    return true;
  rule.mValue = *wanted;
  publishChange(rules, GameRuleId{static_cast<int>(*at)});
  if (auto const packet = rules.createAllGameRulesPacket())
    packet->sendToClients();
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.game_rule_get = &api_game_rule_get;
  api.game_rule_set = &api_game_rule_set;
}
[[maybe_unused]] spi::SlotPackReg reg{{"game-rules", &fill}};
} // namespace
} // namespace pier::api_impl
