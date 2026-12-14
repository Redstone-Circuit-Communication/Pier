/** Payload.cpp: pieces several event payloads share: a stack read inside a
 * detour, and the head of a payload about a player. */

#include <string>

#include "mc/world/actor/Actor.h"
#include "mc/world/item/ItemStack.h"
#include "pier/hooks/hook_events.h"
#include "pier/support/snbt.h"

namespace pier::hooks {

void readStack(::ItemStack const &stack, std::string &name, int &count,
               bool &readFailed) {
  try {
    if (!stack.isNull()) {
      name = stack.getTypeName();
      count = stack.mCount;
    }
  } catch (...) {
    name.clear();
    count = 0;
    readFailed = true;
  }
}

std::string eventHead(char const *eventId, ::Actor const &p) {
  auto const &pos = p.getPosition();
  return std::string{"{\"eventId\":\""} + eventId +
         "\",\"x\":" + snbtNum(static_cast<int>(pos.x)) +
         ",\"y\":" + snbtNum(static_cast<int>(pos.y)) +
         ",\"z\":" + snbtNum(static_cast<int>(pos.z)) +
         ",\"dim\":" + snbtNum(static_cast<int>(p.getDimensionId()));
}

} // namespace pier::hooks
