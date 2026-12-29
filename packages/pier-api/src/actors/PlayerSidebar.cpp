/** actors/PlayerSidebar.cpp: the sidebar of one player, sent as packets to that
 * player alone.
 */
#include <algorithm>
#include <atomic>
#include <cmath>
#include <functional>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

#include "mc/deps/core/math/Vec2.h"
#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/core/string/HashedString.h"
#include "mc/deps/ecs/gamerefs_entity/EntityContext.h"
#include "mc/deps/nbt/CompoundTag.h"
#ifndef PIER_BUILD_CLIENT
#include "mc/deps/nbt/ListTag.h"
#include "mc/deps/nbt/StringTag.h"
#include "mc/entity/components/PlayerChangeDimensionRequestComponent.h"
#include "mc/entity/components/PlayerDimensionTransferSaveSuspensionComponent.h"
#include "mc/entity/components/UserEntityIdentifierComponent.h"
#include "mc/world/PlayerUIContainer.h"
#include "mc/world/level/storage/LevelStorage.h"
#endif
#include "mc/deps/shared_types/legacy/LevelEvent.h"
#include "mc/entity/components/AttributesComponent.h"
#include "mc/network/MinecraftPacketIds.h"
#include "mc/network/MinecraftPackets.h"
#include "mc/network/NetworkPeer.h"
#include "mc/network/packet/ChangeEntityScore.h"
#include "mc/network/packet/ChangeFakePlayerScore.h"
#include "mc/network/packet/ChangePlayerScore.h"
#include "mc/network/packet/LevelEventPacket.h"
#include "mc/network/packet/RemoveObjectivePacket.h"
#include "mc/network/packet/RemoveScore.h"
#include "mc/network/packet/SetDisplayObjectivePacket.h"
#include "mc/network/packet/SetScorePacket.h"
#include "mc/network/packet/SetTitlePacket.h"
#include "mc/network/packet/SetTitlePacketPayload.h"
#include "mc/network/packet/TextPacket.h"
#include "mc/network/packet/TextPacketPayload.h"
#include "mc/network/packet/TextPacketType.h"
#include "mc/network/packet/UpdateAbilitiesPacket.h"
#include "mc/platform/UUID.h"
#include "mc/server/NetworkChunkPublisher.h"
#include "mc/server/commands/PlayerPermissionLevel.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/ActorFlags.h"
#include "mc/world/actor/ActorHurtResult.h"
#include "mc/world/actor/player/Abilities.h"
#include "mc/world/actor/player/AbilitiesIndex.h"
#include "mc/world/actor/player/Inventory.h"
#include "mc/world/actor/player/LayeredAbilities.h"
#include "mc/world/actor/player/Player.h"
#ifdef PIER_BUILD_CLIENT
#include "ll/api/service/TargetedBedrock.h"
#include "mc/client/game/ClientInstance.h"
#include "mc/client/player/LocalPlayer.h"
#include "mc/network/packet/InventoryTransactionPacket.h"
#include "mc/world/inventory/transaction/InventoryAction.h"
#include "mc/world/inventory/transaction/InventoryTransactionItemGroup.h"
#endif
#include "mc/world/attribute/Attribute.h"
#include "mc/world/attribute/AttributeInstance.h"
#include "mc/world/attribute/AttributeInstanceConstRef.h"
#include "mc/world/attribute/AttributeInstanceForwarder.h"
#include "mc/world/item/HandSlot.h"
#include "mc/world/item/Item.h"
// Complete types for BaseAttributeMap: its inline destructor destroys a vector
// of handles, and AttributesComponent.h only forward-declares
// AttributeInstanceHandle.
#include "mc/network/ConnectionRequest.h"
#include "mc/world/actor/ai/village/Village.h"
#include "mc/world/actor/ai/village/VillageManager.h"
#include "mc/world/attribute/AttributeInstanceHandle.h" // IWYU pragma: keep
#include "mc/world/attribute/BaseAttributeMap.h"
#include "mc/world/attribute/MutableAttributeWithContext.h"
#include "mc/world/attribute/SharedAttributes.h"
#include "mc/world/gamemode/InteractionResult.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/dimension/DimensionType.h"
#include "mc/world/scores/ObjectiveSortOrder.h"
#include "mc/world/scores/ScoreboardId.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/player_save_read.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"
#include "player_shared.h"

namespace pier::api_impl {
namespace {
/**
 * Objective name to an exclusive band of ScoreboardId slot numbers.
 *
 * Every sidebar row is a FakePlayer score entry keyed by ScoreboardId. A single
 * constant band for all objectives makes row N of two plugins the same entry,
 * so they overwrite each other and the screen shows interleaved content with
 * two sets of scores on the right.
 *
 * FNV-1a spreads the name over [0, 2^18) and the result is multiplied by a
 * stride of 4096 rows. The same name always lands in the same band, so setting
 * it repeatedly is idempotent and does not drift, and different names almost
 * always land in different bands.
 */
uint32_t objectiveSlotHash(std::string_view name) {
  uint32_t h = 2166136261u;
  for (char c : name) {
    h ^= static_cast<unsigned char>(c);
    h *= 16777619u;
  }
  // 2^18 bands times 4096 rows is 2^30, which exactly fills one quadrant
  // above 0x40000000.
  return h & 0x3FFFFu;
}

/// Splits on '\n'. Used by the two sidebar actions, whose entire payload is one
/// newline-joined string. One FFI string beats N calls, and a sidebar is
/// rebuilt as a whole anyway.
std::vector<std::string> splitLines(std::string_view text) {
  std::vector<std::string> out;
  while (true) {
    auto const nl = text.find('\n');
    if (nl == std::string_view::npos) {
      out.emplace_back(text);
      return out;
    }
    out.emplace_back(text.substr(0, nl));
    text.remove_prefix(nl + 1);
  }
}

/**
 * What each player's client currently shows per objective: the title and the
 * rows. Knowing it, an unchanged call sends nothing, a changed row sends one
 * SetScore for that row, and only a change in the row count rebuilds the
 * objective, so a per-second refresh costs neither three packets nor a visible
 * flicker. Keyed by unique id and objective name, server thread only. An entry
 * is dropped on clear and the table is bounded, since a departed player leaves
 * one behind.
 */
struct SidebarState {
  /** The Player object the rows were sent to. A rejoin creates a new object
   *  for the same unique id, and its client starts empty, so a state recorded
   *  for the old object must not count as already shown. */
  Player const *owner = nullptr;
  std::string title;
  std::vector<std::string> rows;
};

using SidebarKey = std::pair<int64_t, std::string>;

struct SidebarKeyHash {
  size_t operator()(SidebarKey const &k) const noexcept {
    return std::hash<int64_t>{}(k.first) ^
           (std::hash<std::string>{}(k.second) << 1);
  }
};

std::unordered_map<SidebarKey, SidebarState, SidebarKeyHash> gSidebars;

/** Drops every entry at once past a bound. Nothing tells this file that a
 * player left, so without it the table grows by one entry per visitor for the
 * lifetime of the process. Losing an entry costs one full rebuild of that
 * sidebar. */
void forgetOldSidebars() {
  if (gSidebars.size() > 4096)
    gSidebars.clear();
}

bool api_player_sidebar_set(PierPlayerSel sel, PierStr spec) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    // sarg is "objective\ntitle\nline1\nline2...", affecting only this
    // player's sidebar. The server Scoreboard is global, so a per-player
    // board can only be packets the client never ties to real scoreboard
    // state. They are built here rather than passed across the FFI as
    // bytes: SetDisplayObjective and RemoveObjective are PayloadPackets
    // with reflection serialization, and no mod can assemble that wire
    // shape by hand and keep it valid across versions.
    // api_player_send_title exists for the same reason.
    auto const lines = splitLines(sv(spec));
    if (lines.size() < 2) {
      hostLogger().error("[api] {}", pier::trf("api.players.4"));
      return false;
    }
    std::string const &objective = lines[0];
    if (objective.empty()) {
      hostLogger().error("[api] {}", pier::trf("api.players.5"));
      return false;
    }

    // The client keys rows by scoreboard id, so a row set of the same
    // size can be updated in place and only a changed size needs the
    // teardown, since stale ids are exactly where leftover rows come from.
    SidebarKey const skey{static_cast<int64_t>(p->getOrCreateUniqueID().rawID),
                          objective};
    auto known = gSidebars.find(skey);
    bool const sameShape = known != gSidebars.end() &&
                           known->second.owner == p &&
                           known->second.rows.size() == lines.size() - 2;
    if (sameShape && known->second.title == lines[1] &&
        std::equal(lines.begin() + 2, lines.end(),
                   known->second.rows.begin())) {
      return true; // Nothing changed since the last send
    }

    if (!sameShape) {
      if (auto gone = MinecraftPackets::createPacket(
              MinecraftPacketIds::RemoveObjective)) {
        static_cast<RemoveObjectivePacket *>(gone.get())->mObjectiveName =
            objective;
        p->sendNetworkPacket(*gone);
      } else {
        hostLogger().error("[api] {}", pier::trf("api.players.6"));
      }
    }

    if (!sameShape || known->second.title != lines[1]) {
      auto shown = MinecraftPackets::createPacket(
          MinecraftPacketIds::SetDisplayObjective);
      if (!shown) {
        hostLogger().error("[api] {}", pier::trf("api.players.7"));
        return false;
      }
      auto *d = static_cast<SetDisplayObjectivePacket *>(shown.get());
      d->mDisplaySlotName = std::string{"sidebar"};
      d->mObjectiveName = objective;
      d->mObjectiveDisplayName = lines[1];
      d->mCriteriaName = std::string{"dummy"};
      d->mSortOrder = ObjectiveSortOrder::Descending;
      p->sendNetworkPacket(*shown);
    }

    if (lines.size() == 2) {
      forgetOldSidebars();
      gSidebars[skey] = SidebarState{p, lines[1], {}};
      return true;
    }

    // ScoreboardId bands are separated by a hash of the objective name.
    // With one fixed base, row 1 of two plugins lands on the same entry
    // and the later sender overwrites the earlier, leaving interleaved
    // content and two sets of scores neither side can clear. The stride
    // of 4096 rows is far above the rows a sidebar can show, a
    // collision has probability 1/(2^30/4096) and affects only two
    // sidebars open at once. The high bits are fixed at 0x4 to avoid
    // the low id band the vanilla scoreboard uses.
    int64_t const kSidebarIdBase =
        INT64_C(0x40000000) +
        (static_cast<int64_t>(objectiveSlotHash(objective)) * INT64_C(4096));
    // From 26.40 the packet carries a variant per row instead of a
    // ScorePacketInfo with an identity type field: which alternative is
    // used is what says the row belongs to a fake player.
    using ScoreEntry =
        std::variant<::RemoveScore, ::ChangePlayerScore, ::ChangeEntityScore,
                     ::ChangeFakePlayerScore>;
    std::vector<ScoreEntry> infos;
    // A ChangeFakePlayerScore for an id the client already knows is a
    // score update, not a rename, so the row keeps its old text. The id
    // is released first, in its own packet ahead of the changes: nothing
    // here can verify a client applies one packet's entries in order,
    // and a remove applied after the re-add blanks the row.
    std::vector<ScoreEntry> stale;
    infos.reserve(lines.size() - 2);
    int score = static_cast<int>(lines.size()) - 2;
    for (size_t i = 2; i < lines.size(); ++i, --score) {
      // Same shape: only the rows whose text changed go out.
      bool const reused = sameShape;
      if (reused && known->second.rows[i - 2] == lines[i])
        continue;
      int64_t const rawId = kSidebarIdBase + static_cast<int64_t>(i - 1);
      if (reused) {
        // This id is already on the client carrying the old text.
        ::RemoveScore drop{};
        drop.mScoreboardId->mRawID = rawId;
        drop.mObjectiveName = objective;
        stale.emplace_back(std::move(drop));
      }
      ::ChangeFakePlayerScore info{};
      info.mScoreboardId->mRawID = rawId;
      info.mObjectiveName = objective;
      info.mScoreValue = score;
      info.mFakePlayerName = lines[i].empty() ? std::string{" "} : lines[i];
      infos.emplace_back(std::move(info));
    }

    auto const rows = infos.size();
    // Send order matters: release the ids, then re-add them.
    if (!stale.empty()) {
      auto drops = MinecraftPackets::createPacket(MinecraftPacketIds::SetScore);
      if (!drops) {
        hostLogger().error("[api] {}", pier::trf("api.players.8"));
        return false;
      }
      static_cast<SetScorePacket *>(drops.get())->mScoreInfo = std::move(stale);
      p->sendNetworkPacket(*drops);
    }
    if (!infos.empty()) {
      auto scores =
          MinecraftPackets::createPacket(MinecraftPacketIds::SetScore);
      if (!scores) {
        // The removes already went out, so the rows they covered are
        // gone from the client. The cached state must not be updated
        // below or the next call will see "same shape, same text" and
        // send nothing, leaving those rows blank until the row count
        // changes. Dropping the entry forces a full rebuild instead.
        hostLogger().error("[api] {}", pier::trf("api.players.9"));
        gSidebars.erase(skey);
        return false;
      }
      auto *sp = static_cast<SetScorePacket *>(scores.get());
      sp->mScoreInfo = std::move(infos);
      p->sendNetworkPacket(*scores);
    }
    forgetOldSidebars();
    gSidebars[skey] = SidebarState{
        p, lines[1], std::vector<std::string>(lines.begin() + 2, lines.end())};

    // Proof of delivery, logged once per objective rather than once
    // globally. When two sidebars overwrite each other, the only thing
    // worth knowing is whether each was sent and which id band it used.
    static std::set<std::string> announcedObjectives;
    if (announcedObjectives.insert(objective).second) {
      hostLogger().debug(
          "[api] sidebar '{}' sent {} row(s) as FakePlayer entries, id band "
          "0x{:x}..0x{:x}",
          objective, rows, static_cast<uint64_t>(kSidebarIdBase + 1),
          static_cast<uint64_t>(kSidebarIdBase + static_cast<int64_t>(rows)));
    }
    return true;
  }
  PIER_API_GUARD_END
}

bool api_player_sidebar_clear(PierPlayerSel sel, PierStr objective) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    if (objective.len == 0)
      return false;

    // The display slot is unbound before the objective is removed. The
    // reverse order clears nothing: the client drops the score entries
    // while the slot stays bound to that name, so the old content
    // remains and the slot stays occupied. Another plugin calling
    // SIDEBAR_SET then sends a RemoveObjective for its own name only,
    // cannot touch the stale binding, and its sidebar never appears. A
    // SetDisplayObjective with an empty mObjectiveName means the slot
    // displays nothing.
    if (auto blank = MinecraftPackets::createPacket(
            MinecraftPacketIds::SetDisplayObjective)) {
      auto *d = static_cast<SetDisplayObjectivePacket *>(blank.get());
      d->mDisplaySlotName = std::string{"sidebar"};
      d->mObjectiveName = std::string{};
      d->mObjectiveDisplayName = std::string{};
      d->mCriteriaName = std::string{"dummy"};
      d->mSortOrder = ObjectiveSortOrder::Descending;
      p->sendNetworkPacket(*d);
    }

    auto gone =
        MinecraftPackets::createPacket(MinecraftPacketIds::RemoveObjective);
    if (!gone)
      return false;
    static_cast<RemoveObjectivePacket *>(gone.get())->mObjectiveName =
        toString(objective);
    p->sendNetworkPacket(*gone);
    gSidebars.erase(
        SidebarKey{static_cast<int64_t>(p->getOrCreateUniqueID().rawID),
                   toString(objective)});

    hostLogger().debug(
        "[api] sidebar '{}' cleared, slot unbound and objective removed",
        sv(objective));
    return true;
  }
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.player_sidebar_set = &api_player_sidebar_set;
  api.player_sidebar_clear = &api_player_sidebar_clear;
}

[[maybe_unused]] spi::SlotPackReg reg{{"player-sidebar", &fill}};
} // namespace
} // namespace pier::api_impl
