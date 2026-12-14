/** dim/DimensionLedger.cpp: which dimension name has which id, and whether a
 * player's client was told about a dimension when it joined. */
#include "pier/dimensions/base/native_dimensions.h"

#include <algorithm> // std::max in highestKnownDimensionId
#include <cstdlib>
#include <functional>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#include "ll/api/service/Bedrock.h"

#include "mc/deps/game_refs/OwnerPtr.h"
#include "mc/platform/UUID.h"
#include "mc/world/level/DimensionManager.h"
#include "mc/world/level/IDimensionFactory.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/dimension/DimensionDefinitionGroup.h"
#include "mc/world/level/dimension/DimensionIdType.h"
#include "mc/world/level/dimension/DimensionRegistry.h"
#include "mc/world/level/dimension/DimensionType.h"
#include "mc/world/level/dimension/VanillaDimensions.h"

#include "pier/support/i18n.h"
#include "pier/support/log.h"

namespace pier::dimensions {
namespace {
/** A counter that moves one step every time a dimension becomes available.
 *
 *  A client is told which dimensions exist once, in the dimension data it gets
 *  while joining, and it has no way to be told again during a session.
 * Comparing the counter a dimension was registered at against the one a player
 * joined at is therefore the same question as whether that player's game knows
 * it. */
std::mutex &sessionMutex() {
  static std::mutex m;
  return m;
}

unsigned long long &availabilityEpoch() {
  static unsigned long long epoch = 0;
  return epoch;
}

std::map<int, unsigned long long> &dimensionEpoch() {
  static std::map<int, unsigned long long> m;
  return m;
}

std::map<long long, unsigned long long> &sessionEpoch() {
  static std::map<long long, unsigned long long> m;
  return m;
}

std::mutex &ledgerMutex() {
  static std::mutex m;
  return m;
}

std::map<std::string, int> &ledgerByName() {
  static std::map<std::string, int> m;
  return m;
}

std::map<int, std::string> &ledgerById() {
  static std::map<int, std::string> m;
  return m;
}
} // namespace

//  The ledger

void rememberDimension(std::string const &name, int id) {
  std::lock_guard lock{ledgerMutex()};

  // The same name under a new id. It should not happen, but if it does the old
  // reverse entry must be cleared, otherwise dimensionNameOf(old id) keeps
  // pointing at a dimension that no longer exists.
  if (auto it = ledgerByName().find(name);
      it != ledgerByName().end() && it->second != id) {
    ledgerById().erase(it->second);
  }
  ledgerByName()[name] = id;
  ledgerById()[id] = name;
}

void forgetDimension(std::string const &name) {
  std::lock_guard lock{ledgerMutex()};
  auto it = ledgerByName().find(name);
  if (it == ledgerByName().end())
    return;
  ledgerById().erase(it->second);
  ledgerByName().erase(it);
}

std::string dimensionNameOf(int id) {
  std::lock_guard lock{ledgerMutex()};
  auto it = ledgerById().find(id);
  return it == ledgerById().end() ? std::string{} : it->second;
}

int dimensionIdOf(std::string_view name) {
  std::lock_guard lock{ledgerMutex()};
  auto it = ledgerByName().find(std::string{name});
  if (it != ledgerByName().end())
    return it->second;
  // The engine calls by the qualified name, native::engineNameOf, while the
  // ledger is keyed by the one the caller chose. A detour that answers only to
  // the second hands the engine's own call straight back to the engine.
  auto const sep = name.find(':');
  if (sep == std::string_view::npos)
    return -1;
  it = ledgerByName().find(std::string{name.substr(sep + 1)});
  return it == ledgerByName().end() ? -1 : it->second;
}

void noteDimensionAvailable(int id) {
  std::lock_guard lock{sessionMutex()};
  dimensionEpoch()[id] = ++availabilityEpoch();
}

void noteClientSession(long long playerId) {
  std::lock_guard lock{sessionMutex()};
  sessionEpoch()[playerId] = availabilityEpoch();
}

bool clientKnowsDimension(long long playerId, int id) {
  std::lock_guard lock{sessionMutex()};
  auto const dim = dimensionEpoch().find(id);
  if (dim == dimensionEpoch().end())
    return true;
  auto const session = sessionEpoch().find(playerId);
  // An unrecorded player is answered yes. Refusing a teleport on a session this
  // host never saw start would break a working server to guard against a screen
  // that reads wrong.
  if (session == sessionEpoch().end())
    return true;
  return dim->second <= session->second;
}

void forEachRegisteredDimension(
    std::function<void(std::string const &, int)> const &fn) {
  std::lock_guard lock{ledgerMutex()};
  for (auto const &[name, id] : ledgerByName())
    fn(name, id);
}

std::string describeRegisteredDimensions() {
  std::string out;
  forEachRegisteredDimension([&](std::string const &name, int id) {
    if (!out.empty())
      out += ", ";
    out += name + "=" + std::to_string(id);
  });
  return out.empty() ? std::string{"(none)"} : out;
}

} // namespace pier::dimensions
