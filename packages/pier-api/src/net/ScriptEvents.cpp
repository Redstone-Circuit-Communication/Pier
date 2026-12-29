/** net/ScriptEvents.cpp: raises a script event as the server, for the scripts
 * of every behavior pack.
 *
 * /scriptevent is a wrapper around the same event and not used here: its
 * message argument expands selectors, so a text with `@e` in it arrives
 * changed, and it is refused while cheats are off.
 */
#include <algorithm>
#include <cstddef>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "mc/gameplayhandlers/CoordinatorResult.h"
#include "mc/gameplayhandlers/GameplayHandlerResult.h"
#include "mc/gameplayhandlers/HandlerResult.h"
#include "mc/gameplayhandlers/ScriptingEventHandler.h"
#include "mc/legacy/ActorUniqueID.h"
#include "mc/world/events/BlockObject.h"
#include "mc/world/events/EventResult.h"
#include "mc/world/events/ScriptCommandMessageEvent.h"
#include "mc/world/events/ScriptingEventCoordinator.h"
#include "mc/world/events/ScriptingEventListener.h"
#include "mc/world/events/ScriptingGameplayEvent.h"
#include "mc/world/events/ScriptingNotificationEvent.h"
#include "mc/world/events/details/ValueOrRef.h"
#include "mc/world/level/Level.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/str.h"

// The variants the engine is handed below can hold an event by value, and their
// destructor then ends it. Here they only refer to one, and the event's
// destructor is not exported: naming it would fail to link.
template <>
inline Details::ValueOrRef<ScriptCommandMessageEvent const>::~ValueOrRef() {}

namespace pier::api_impl {
namespace {
/** ScriptCommandMessageEvent, built here. The engine exports neither its
 * constructor nor its destructor, and its level is a reference, which only a
 * constructor can set. The members are the same in the same order, which the
 * asserts hold. */
struct ScriptMessage {
  std::string id;
  std::string value;
  Level const *level;
  std::optional<ActorUniqueID> source;
  std::optional<BlockObject> block;
  std::optional<ActorUniqueID> initiator;
};
static_assert(sizeof(ScriptMessage) == sizeof(ScriptCommandMessageEvent));
static_assert(offsetof(ScriptMessage, value) ==
              offsetof(ScriptCommandMessageEvent, mMessageValue));
static_assert(offsetof(ScriptMessage, source) ==
              offsetof(ScriptCommandMessageEvent, mSourceActor));
static_assert(offsetof(ScriptMessage, initiator) ==
              offsetof(ScriptCommandMessageEvent, mInitiator));

int32_t api_script_event_send(PierStr id, PierStr message) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  std::string_view const name = sv(id);
  auto const colon = name.find(':');
  if (!level || colon == 0 || colon == std::string_view::npos ||
      colon + 1 == name.size())
    return -1;

  // No source, block or initiator: the scripts are told that it is the server
  // speaking (ScriptEventSource.Server), as for /scriptevent from the console.
  ScriptMessage const raised{toString(id), toString(message), level,
                             std::nullopt, std::nullopt,      std::nullopt};
  auto const &event =
      reinterpret_cast<ScriptCommandMessageEvent const &>(raised);

  // In the engine's own order: the handler first, which may keep the event from
  // the listeners, and then each listener until one ends it.
  auto &coordinator = level->getScriptingEventCoordinator();
  if (auto *handler = coordinator.mScriptingEventHandler.get()) {
    ScriptingGameplayEvent<CoordinatorResult> const asked{std::cref(event)};
    auto const answer = handler->handleEvent(asked);
    if (answer.handler_result == HandlerResult::BypassListeners ||
        answer.return_value == CoordinatorResult::Cancel)
      return 0;
  }
  ScriptingNotificationEvent const told{{std::cref(event)}};
  // A copy, since a script may start or stop listening from inside the call.
  // One still waiting to be taken into the list is given the event too.
  std::vector<ScriptingEventListener *> listeners = coordinator.mListeners;
  for (auto *waiting : coordinator.mPendingRegistrations) {
    if (std::ranges::find(listeners, waiting) == listeners.end())
      listeners.push_back(waiting);
  }
  int32_t heard = 0;
  for (auto *listener : listeners) {
    if (!listener)
      continue;
    ++heard;
    if (listener->onEvent(told) == EventResult::StopProcessing)
      break;
  }
  return heard;
  PIER_API_GUARD_END_VAL(-1)
}

void fill(PierApi &api) { api.script_event_send = &api_script_event_send; }
[[maybe_unused]] spi::SlotPackReg reg{{"script-events", &fill}};
} // namespace
} // namespace pier::api_impl
