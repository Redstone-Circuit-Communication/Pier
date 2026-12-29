/** Objects.cpp: native_object and the four native slots that hand out one
 * engine object. */
#include <cstdint>

#include "ll/api/service/Bedrock.h"
#ifdef PIER_BUILD_CLIENT
#include "ll/api/service/TargetedBedrock.h"
#endif

#include "mc/world/actor/Actor.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/dimension/Dimension.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/api/native.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"

namespace pier::native {
namespace {
/** optional_ref is declared at global scope, next to the engine types, and not
 * in ll. */
template <class T> void *addressOf(optional_ref<T> ref) {
  return ref ? static_cast<void *>(ref.as_ptr()) : nullptr;
}

/** The tail every slot here shares: NOT_FOUND for a null object, else written.
 */
std::int32_t hand(void *found, void **out) {
  if (!found)
    return PIER_NATIVE_NOT_FOUND;
  *out = found;
  return PIER_NATIVE_OK;
}

/** The common shape of the getters below: the mod's gate, then the object
 * `find` finds, or NOT_FOUND when it finds none. */
template <class Find>
std::int32_t lookUp(PierModHandle mod, void **out, Find find) {
  *out = nullptr;
  if (auto const g = gate(mod); g != PIER_NATIVE_OK)
    return g;
  return hand(find(), out);
}

/** The object of one PIER_NATIVE_OBJ_* kind, nullptr when there is none now;
 * `known` is false for a kind this ABI does not name. The two client kinds stay
 * null on a server host, which answers NOT_FOUND as abi.h says, rather than
 * REFUSED for a kind this build does not know. */
void *objectOf(std::int32_t kind, bool &known) {
  known = true;
  switch (kind) {
  case PIER_NATIVE_OBJ_MINECRAFT:
    return addressOf(ll::service::getMinecraft());
  case PIER_NATIVE_OBJ_LEVEL:
    return addressOf(ll::service::getLevel());
  case PIER_NATIVE_OBJ_SERVER_NETWORK_HANDLER:
    return addressOf(ll::service::getServerNetworkHandler());
  case PIER_NATIVE_OBJ_SERVER_INSTANCE:
    return addressOf(ll::service::getServerInstance());
  case PIER_NATIVE_OBJ_COMMAND_REGISTRY:
    return addressOf(ll::service::getCommandRegistry());
  case PIER_NATIVE_OBJ_NETWORK_SYSTEM:
    return addressOf(ll::service::getNetworkSystem());
  case PIER_NATIVE_OBJ_DB_STORAGE:
    return addressOf(ll::service::getDBStorage());
  case PIER_NATIVE_OBJ_CLIENT_INSTANCE:
#ifdef PIER_BUILD_CLIENT
    return addressOf(ll::service::getClientInstance());
#else
    return nullptr;
#endif
  case PIER_NATIVE_OBJ_MULTIPLAYER_LEVEL:
#ifdef PIER_BUILD_CLIENT
    return addressOf(ll::service::getMultiPlayerLevel());
#else
    return nullptr;
#endif
  default:
    known = false;
    return nullptr;
  }
}

std::int32_t api_native_object(PierModHandle mod, std::int32_t kind,
                               void **out) {
  PIER_API_GUARD_BEGIN
  bool known = true;
  std::int32_t const got =
      lookUp(mod, out, [&] { return objectOf(kind, known); });
  return known ? got : PIER_NATIVE_REFUSED;
  PIER_API_GUARD_END_VAL(PIER_NATIVE_REFUSED)
}

std::int32_t api_native_player(PierModHandle mod, PierPlayerSel sel,
                               void **out) {
  PIER_API_GUARD_BEGIN
  return lookUp(mod, out, [&]() -> void * {
    return static_cast<void *>(bridge::resolvePlayer(sel));
  });
  PIER_API_GUARD_END_VAL(PIER_NATIVE_REFUSED)
}

std::int32_t api_native_actor(PierModHandle mod, PierActorId id, void **out) {
  PIER_API_GUARD_BEGIN
  return lookUp(mod, out, [&]() -> void * {
    return static_cast<void *>(bridge::resolveActor(id));
  });
  PIER_API_GUARD_END_VAL(PIER_NATIVE_REFUSED)
}

std::int32_t api_native_dimension(PierModHandle mod, std::int32_t dim,
                                  void **out) {
  PIER_API_GUARD_BEGIN
  return lookUp(mod, out, [&]() -> void * {
    auto *source = bridge::blockSourceOf(dim);
    return source ? static_cast<void *>(&source->getDimension()) : nullptr;
  });
  PIER_API_GUARD_END_VAL(PIER_NATIVE_REFUSED)
}

std::int32_t api_native_block_source(PierModHandle mod, std::int32_t dim,
                                     void **out) {
  PIER_API_GUARD_BEGIN
  return lookUp(mod, out, [&]() -> void * {
    return static_cast<void *>(bridge::blockSourceOf(dim));
  });
  PIER_API_GUARD_END_VAL(PIER_NATIVE_REFUSED)
}

void fill(PierApi &api) {
  api.native_object = &api_native_object;
  api.native_player = &api_native_player;
  api.native_actor = &api_native_actor;
  api.native_dimension = &api_native_dimension;
  api.native_block_source = &api_native_block_source;
}

[[maybe_unused]] spi::SlotPackReg regSlots{{"native-objects", &fill}};
} // namespace
} // namespace pier::native
