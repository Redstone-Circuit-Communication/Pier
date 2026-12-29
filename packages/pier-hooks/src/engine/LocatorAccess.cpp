/** Borrows locator pair actions and applies change-only waypoint updates. */
#include "EngineAccess.h"
#include "ll/api/base/ScopedValue.h"
#include "mc/deps/ecs/WeakEntityRef.h"
#include "mc/entity/components/UserEntityIdentifierComponent.h"
#include "mc/world/ServerWaypoint.h"
#include "mc/world/ServerWaypointGroup.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/actor/player/PlayerListEntry.h"
#include "mc/world/actor/player/VanillaWaypointManager.h"
#include "mc/world/level/GameplayUserManager.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/PlayerListManager.h"
#include "mc/world/level/PlayerLocationSender.h"
#include "pier/hooks/hook_events.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace pier::hooks::engine {
namespace {
using ll::memory::HookPriority;
LL_TYPE_INSTANCE_HOOK(WaypointManager, HookPriority::Normal,
                      VanillaWaypointManager, &VanillaWaypointManager::update,
                      void, Player &viewer, ServerLocatorBar &bar,
                      bool enabled) {
  // The engine passes what the rule says, the same for everyone. It takes the
  // other players off a bar when this turns false and puts them back when it
  // turns true, so it can be answered for each viewer.
  if (auto const gate = listener(PIER_ENGINE_LOCATOR_BAR)) {
    PierLocatorBar const asked{viewer.getOrCreateUniqueID().rawID,
                               viewer.getDimensionId()};
    bool shown = enabled;
    if (notify(gate, &asked, &shown))
      enabled = shown;
  }
  auto binding = listener(PIER_ENGINE_WAYPOINT_GROUP);
  if (!binding)
    return origin(viewer, bar, enabled);
  auto id = viewer.getOrCreateUniqueID().rawID;
  auto &group = mWaypointGroup->mWaypointGroup;
  PierWaypointGroup view{id, group && mIsLocatorBarEnabled == enabled, false};
  if (view.unchanged) {
    std::vector<int64_t> known;
    for (auto const &[key, wp] : *group->mWaypoints)
      if (wp)
        if (auto who = wp->tryGetActorID())
          known.push_back(who->rawID);
    std::sort(known.begin(), known.end());
    auto &level = viewer.getLevel();
    for (auto const &[uuid, entry] : level.getPlayerList()) {
      auto other = entry.mId->rawID;
      if (other != id &&
          !std::binary_search(known.begin(), known.end(), other) &&
          level.fetchEntity(*entry.mId, false)) {
        view.missing_player = true;
        break;
      }
    }
  }
  bool run = true;
  if (!notify(binding, &view, &run) || run)
    origin(viewer, bar, enabled);
}
LL_TYPE_INSTANCE_HOOK(Waypoint, HookPriority::Normal, ServerWaypoint,
                      &ServerWaypoint::$update, void, Player const &viewer) {
  auto binding = listener(PIER_ENGINE_WAYPOINT_STYLE);
  if (!binding)
    return origin(viewer);
  auto const &textures = mTextureSelector->mTextures.get();
  std::vector<PierWaypointTexture> bands;
  bands.reserve(textures.size());
  for (auto const &t : textures)
    bands.push_back({t.mLowerBound, t.mUpperBound->value_or(0),
                     t.mUpperBound->has_value(), t.mIconSize->x,
                     t.mIconSize->y});
  PierWaypointView view{
      viewer.getOrCreateUniqueID().rawID,
      static_cast<float>((*mWorldPos->mPos - viewer.getPosition()).length()),
      calculateIsVisible(viewer), bands.data(), bands.size()};
  PierWaypointStyle style{0, 0, view.visible};
  if (!notify(binding, &view, &style))
    return origin(viewer);
  if (style.action == 1) {
    if (*mTexturePath)
      setTexturePath(std::nullopt);
  } else if (style.action == 2 && style.index < textures.size()) {
    auto const &t = textures[style.index];
    if (*mTexturePath != *t.mTexturePath)
      setTexturePath(*t.mTexturePath);
    auto const &size = *t.mIconSize;
    constexpr float epsilon = std::numeric_limits<float>::epsilon();
    if (!(std::abs(size.x - mIconSize->x) <= epsilon &&
          std::abs(size.y - mIconSize->y) <= epsilon)) {
      mUpdateFlags |= static_cast<uint32_t>(UpdateFlags::IconSize);
      *mIconSize = size;
    }
  } else
    return origin(viewer);
  if (mIsVisible != style.visible) {
    mUpdateFlags |= static_cast<uint32_t>(UpdateFlags::Visibility);
    mIsVisible = style.visible;
  }
}
using Action = std::function<void(UserEntityIdentifierComponent const &,
                                  Player const &, Player const &)>;
using Data = PlayerLocationSender::PlayerLocationData;
struct Pair {
  PlayerLocationSender &sender;
  Action &action;
  UserEntityIdentifierComponent const &user;
  Player const &viewer, &observed;
  Data const *data = nullptr;
  bool ran{};
};
std::optional<Vec3> previous(PierSentLocation const &value) {
  auto v = value.position;
  return value.kind == 2 ? std::optional<Vec3>({v.x, v.y, v.z}) : std::nullopt;
}
bool shouldSend(void *ctx, PierSentLocation const *value) {
  auto &p = *static_cast<Pair *>(ctx);
  return !p.data || !value || p.sender._shouldSendPositionPacket(
                        p.viewer.getPosition(), p.viewer.getDimensionId(),
                        false, previous(*value), *p.data);
}
bool run(void *ctx, PierSentLocation const *value, PierSentLocation *out) {
  auto &p = *static_cast<Pair *>(ctx);
  if (p.ran || !value || !out)
    return false;
  auto key = std::pair{p.viewer.getOrCreateUniqueID(),
                       p.observed.getOrCreateUniqueID()};
  auto &map = *p.sender.mSentPlayerData;
  using Map = std::remove_reference_t<decltype(map)>;
  auto &keys = const_cast<Map::key_container_type &>(map.keys());
  auto &values = const_cast<Map::mapped_container_type &>(map.values());
  Map::key_container_type oneKey;
  Map::mapped_container_type oneValue;
  if (value->kind == 2) {
    oneKey.push_back(key);
    oneValue.push_back(previous(*value));
  }
  ll::ScopedValue keyScope(keys, std::move(oneKey));
  ll::ScopedValue valueScope(values, std::move(oneValue));
  p.ran = true;
  p.action(p.user, p.viewer, p.observed);
  *out = {};
  for (size_t i = 0; i < keys.size(); ++i)
    if (keys[i] == key) {
      out->kind = values[i] ? 2 : 1;
      if (values[i]) {
        auto v = *values[i];
        out->position = {v.x, v.y, v.z};
      }
      break;
    }
  return true;
}
struct Removal {
  Level *level{};
  uint64_t id{};
  uint64_t sender{};
  std::unique_ptr<Bedrock::PubSub::Subscription> sub;
};
Removal removal;
void observeRemoval(Level &level, uint64_t id, uint64_t senderId) {
  if (removal.level == &level && removal.id == id && removal.sender == senderId)
    return;
  auto cb = [&level, id](EntityContext &entity) {
    auto binding = listener(PIER_ENGINE_LOCATOR);
    if (!binding || binding->id != id)
      return;
    auto user = entity.tryGetComponent<UserEntityIdentifierComponent>();
    auto *sender = level.getPlayerListManager()->mPlayerLocationSender->get();
    if (!user || !sender)
      return;
    auto found = level.getPlayerList().find(*user->mClientUUID);
    if (found == level.getPlayerList().end())
      return;
    PierLocatorPair end{3, 0, 0, reinterpret_cast<uintptr_t>(sender),
                        found->second.mId->rawID};
    bool skip = false;
    notify(binding, &end, &skip);
  };
  // Not make_unique: that moves what `connect` returns, and here it is built in
  // place.
  auto sub = std::unique_ptr<
      Bedrock::PubSub::Subscription>(new Bedrock::PubSub::Subscription(
      level.getGameplayUserManager()->getGameplayUserRemovedConnector().connect(
          cb, Bedrock::PubSub::ConnectPosition::AtFront, nullptr)));
  removal = {&level, id, senderId, std::move(sub)};
}
LL_TYPE_INSTANCE_HOOK(Locations, HookPriority::Normal, PlayerLocationSender,
                      &PlayerLocationSender::_forEachClientPlayerPair, void,
                      std::vector<WeakEntityRef> const &users, Action action) {
  auto binding = listener(PIER_ENGINE_LOCATOR);
  if (!binding)
    return origin(users, std::move(action));
  std::string_view kind = action.target_type().raw_name();
  bool hide = kind.find("sendPacketsHidingAllPlayers") != kind.npos;
  if (!hide && kind.find("checkPlayerPairsAndMaybeSendPackets") == kind.npos)
    return origin(users, std::move(action));
  uint64_t owner{};
  origin(users,
         [&](auto const &user, Player const &viewer, Player const &observed) {
           auto manager = viewer.getLevel().getPlayerListManager();
           auto *sender = manager->mPlayerLocationSender->get();
           if (!sender) {
             action(user, viewer, observed);
             return;
           }
           owner = reinterpret_cast<uintptr_t>(sender);
           observeRemoval(viewer.getLevel(), binding->id, owner);
           auto observedId = observed.getOrCreateUniqueID();
           auto const &entries = *sender->mCurrentPlayerLocationData;
           auto const &keys = entries.keys();
           auto at = std::lower_bound(
               keys.begin(), keys.end(), observedId.rawID,
               [](auto const &k, int64_t key) { return k.rawID < key; });
           auto *data = at != keys.end() && *at == observedId
                            ? &entries.values()[at - keys.begin()]
                            : nullptr;
           Pair pair{*sender, action, user, viewer, observed, data};
           PierLocatorPair input{hide ? 1 : 0,
                                 viewer.getDimensionId(),
                                 data ? data->mDimension->mValue : 0,
                                 owner,
                                 viewer.getOrCreateUniqueID().rawID,
                                 observedId.rawID,
                                 bool(data),
                                 data && data->mIsSpectator,
                                 data && data->mPosition->has_value(),
                                 &pair,
                                 shouldSend,
                                 run};
           bool skip = false;
           bool called = notify(binding, &input, &skip);
           if (!pair.ran && (!called || !skip))
             action(user, viewer, observed);
         });
  if (hide && owner) {
    PierLocatorPair end{2, 0, 0, owner};
    bool skip = false;
    notify(binding, &end, &skip);
  }
}
LL_TYPE_INSTANCE_HOOK(LocatorWorldEnd, HookPriority::Normal, Level,
                      &Level::$dtor, void) {
  if (removal.level == this) {
    auto binding = listener(PIER_ENGINE_LOCATOR);
    auto sender = removal.sender;
    auto id = removal.id;
    removal = {};
    if (binding && binding->id == id) {
      PierLocatorPair end{2, 0, 0, sender};
      bool skip = false;
      notify(binding, &end, &skip);
    }
  }
  origin();
}
} // namespace
void releaseLocator(uint64_t id) {
  if (removal.id == id)
    removal = {};
}
bool installLocator(int32_t point) {
  switch (point) {
  case PIER_ENGINE_WAYPOINT_GROUP:
  case PIER_ENGINE_LOCATOR_BAR:
    return installHookSet<WaypointManager>();
  case PIER_ENGINE_WAYPOINT_STYLE:
    return installHookSet<Waypoint>();
  case PIER_ENGINE_LOCATOR:
    return installHookSet<Locations, LocatorWorldEnd>();
  default:
    return false;
  }
}
} // namespace pier::hooks::engine
