/** actor_shared.h: the helpers Actors.cpp shares with ActorVerbs.cpp. */
#pragma once

#include <string>

#include "mc/deps/core/utility/optional_ref.h"
#include "mc/world/actor/ActorDataIDs.h"

#include "sdk/abi.h"

class Actor;
class DataItem;

namespace pier::api_impl {

DataItem *metadataItem(Actor const &actor, ActorDataIDs field);
optional_ref<std::string const> scoreTag(Actor const &actor);

} // namespace pier::api_impl
