/** Parks queue nodes while their publisher exists and restores them on release.
 */
#include "EngineAccess.h"
#include "ll/api/base/ScopedValue.h"
#include "mc/server/ChunkPositionAndDimension.h"
#include "mc/server/NetworkChunkPublisher.h"
#include "mc/server/ServerPlayer.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/Tick.h"
#include "mc/world/level/chunk/ChunkViewSource.h"
#include "mc/world/level/chunk/LevelChunk.h"
#include "mc/world/level/chunk/LevelChunkEventManager.h"
#include "pier/hooks/hook_events.h"
#include "pier/support/log.h"
#include <array>
#include <map>
#include <set>

inline bool operator==(ChunkPositionAndDimension const &a,
                       ChunkPositionAndDimension const &b) {
  return a.mPos->x == b.mPos->x && a.mPos->z == b.mPos->z &&
         a.mType->mValue == b.mType->mValue &&
         a.mIsBiomeOverride == b.mIsBiomeOverride;
}
template <> struct std::hash<ChunkPositionAndDimension> {
  size_t operator()(ChunkPositionAndDimension const &k) const noexcept {
    size_t h = 0;
    for (size_t field :
         {std::hash<int>{}(k.mPos->x), std::hash<int>{}(k.mPos->z),
          std::hash<int>{}(k.mType->mValue),
          std::hash<bool>{}(k.mIsBiomeOverride)})
      h ^= field + 0x9e3779b9u + (h << 6) + (h >> 2);
    return h;
  }
};
namespace pier::hooks::engine {
namespace {
using Queue =
    std::unordered_map<ChunkPositionAndDimension, std::weak_ptr<LevelChunk>>;
using Key = std::array<int, 4>;
Key keyOf(ChunkPositionAndDimension const &k) {
  return {k.mPos->x, k.mPos->z, k.mType->mValue, k.mIsBiomeOverride};
}
struct Parked {
  std::weak_ptr<NetworkChunkPublisher> publisher;
  std::weak_ptr<ChunkViewSource> source;
  std::map<Key, Queue::node_type> nodes;
  std::set<Key> sendable;
  uint64_t cursor{};
};
struct Loads {
  std::mutex mutex;
  std::array<ChunkPos, 8192> positions;
  uint64_t next{};
};
struct Publication {
  uint64_t id{};
  size_t checked{};
  bool mismatch{};
  Level *level{};
  std::shared_ptr<Loads> loads;
  std::unique_ptr<Bedrock::PubSub::Subscription> events;
  std::map<int64_t, Parked> players;
};
Publication state;
bool editing{}, releasePending{};
void restore(Queue &queue, Queue::node_type &node) {
  auto live = queue.find(node.key());
  if (live == queue.end())
    queue.insert(std::move(node));
  else if (!node.mapped().expired())
    live->second = node.mapped();
}
void restoreAll(Parked &parked) {
  if (auto publisher = parked.publisher.lock()) {
    auto &queue = publisher->mQueuedChunks.get();
    for (auto &[key, node] : parked.nodes)
      restore(queue, node);
  }
  parked.nodes.clear();
  parked.sendable.clear();
}
void clear() {
  for (auto &[id, player] : state.players)
    restoreAll(player);
  state = {};
}
void observe(Level &level) {
  auto log = std::make_shared<Loads>();
  auto &connector =
      level.getLevelChunkEventManager()->getOnChunkLoadedConnector();
  // Not make_unique: that moves what `connect` returns, and here it is built in
  // place.
  state.events.reset(new Bedrock::PubSub::Subscription(connector.connect(
      [log](ChunkSource &, LevelChunk &chunk, int) {
        std::lock_guard lock(log->mutex);
        log->positions[log->next++ % log->positions.size()] =
            chunk.mPosition.get();
      },
      Bedrock::PubSub::ConnectPosition::AtBack, nullptr)));
  state.loads = std::move(log);
}
bool park(Subscription const &binding, PierPublishedChunk &view, Key const &key,
          ChunkViewSource &source, bool parked) {
  view.position = {key[0], key[1]};
  view.chunk_dimension = key[2];
  view.biome_override = key[3] != 0;
  view.parked = parked;
  auto chunk = source.getExistingChunk({key[0], key[1]});
  view.state =
      !chunk ? 0 : (chunk->mLoadState->load() == ChunkState::Loaded ? 2 : 1);
  bool hold = false;
  return notify(binding, &view, &hold) && hold;
}
LL_TYPE_INSTANCE_HOOK(PublishChunks, ll::memory::HookPriority::Normal,
                      ServerPlayer, &ServerPlayer::$_updateChunkPublisherView,
                      void, Vec3 const &position, float distance) {
  auto binding = listener(PIER_ENGINE_PUBLISHER);
  auto pub = mChunkPublisherView;
  if (!binding || !pub)
    return origin(position, distance);
  auto previous = ChunkPos(pub->mLastChunkUpdatePosition.get());
  auto radius = pub->mLastChunkUpdateRadius;
  origin(position, distance);
  if (pub != mChunkPublisherView || !pub->mSource.get() ||
      listener(PIER_ENGINE_PUBLISHER) != binding)
    return;
  if (editing)
    return;
  ll::ScopedValue edit(editing, true);
  struct Finish {
    ~Finish() {
      if (std::exchange(releasePending, false))
        clear();
    }
  } finish;
  auto &level = getLevel();
  if (state.id != binding->id || state.level != &level) {
    clear();
    state.id = binding->id;
    state.level = &level;
  }
  if (state.mismatch)
    return;
  auto &queue = pub->mQueuedChunks.get();
  if (!state.events) {
    if (queue.size() < 64)
      return;
    for (auto it = queue.begin(); it != queue.end(); ++it)
      if (queue.find(it->first) != it) {
        state.mismatch = true;
        hostLogger().error("[engine] chunk queue keys do not match this host; "
                           "native publication remains active");
        return;
      }
    state.checked += queue.size();
    if (state.checked < 256)
      return;
    observe(level);
  }
  auto id = getOrCreateUniqueID().rawID;
  auto &p = state.players[id];
  auto source = pub->mSource;
  if (p.publisher.lock() != pub || p.source.lock() != source || !radius) {
    restoreAll(p);
    p.publisher = pub;
    p.source = source;
  }
  auto center = ChunkPos(pub->mLastChunkUpdatePosition.get());
  bool moved = !radius || previous.x != center.x || previous.z != center.z ||
               radius != pub->mLastChunkUpdateRadius;
  bool all =
      moved ||
      (level.getCurrentServerTick().tickID + static_cast<uint64_t>(id)) % 100 ==
          0;
  if (moved)
    p.sendable.clear();
  std::vector<ChunkPos> recent;
  {
    auto &log = *state.loads;
    std::lock_guard lock(log.mutex);
    if (log.next - p.cursor > log.positions.size())
      all = true;
    if (!all)
      for (auto i = p.cursor; i < log.next; ++i)
        recent.push_back(log.positions[i % log.positions.size()]);
    p.cursor = log.next;
  }
  PierPublishedChunk view{id,
                          {center.x, center.z},
                          {},
                          getDimensionId(),
                          0,
                          0,
                          pub->mLastChunkUpdateRadius,
                          false,
                          moved,
                          false};
  bool released = false;
  auto recheck = [&](auto it) {
    auto &node = it->second;
    if (node.mapped().expired())
      return p.nodes.erase(it);
    if (queue.contains(node.key()) ||
        !park(binding, view, it->first, *source, true)) {
      if (listener(PIER_ENGINE_PUBLISHER) != binding) {
        released = true;
        return it;
      }
      restore(queue, node);
      return p.nodes.erase(it);
    }
    return std::next(it);
  };
  if (all) {
    for (auto it = p.nodes.begin(); it != p.nodes.end() && !released;)
      it = recheck(it);
  } else
    for (auto pos : recent)
      for (int biome = 0; biome < 2 && !released; ++biome) {
        auto it = p.nodes.find({pos.x, pos.z, view.dimension, biome});
        if (it != p.nodes.end())
          recheck(it);
      }
  if (released)
    return;
  std::set<Key> sendable;
  for (auto it = queue.begin(); it != queue.end();) {
    auto cur = it++;
    auto key = keyOf(cur->first);
    if (key[2] != view.dimension || cur->second.expired())
      continue;
    if (p.sendable.contains(key)) {
      sendable.insert(key);
      continue;
    }
    bool hold = park(binding, view, key, *source, false);
    if (listener(PIER_ENGINE_PUBLISHER) != binding)
      return;
    if (hold) {
      auto &slot = p.nodes[key];
      slot = queue.extract(cur);
    } else if (view.state == 2)
      sendable.insert(key);
  }
  p.sendable.swap(sendable);
  std::erase_if(state.players,
                [](auto const &e) { return e.second.publisher.expired(); });
}
LL_TYPE_INSTANCE_HOOK(PublisherWorldEnd, ll::memory::HookPriority::Normal,
                      Level, &Level::$dtor, void) {
  if (state.level == this)
    clear();
  origin();
}
} // namespace
void releasePublisher(uint64_t id) {
  if (state.id == id) {
    if (editing)
      releasePending = true;
    else
      clear();
  }
}
bool installPublisher() {
  return installHookSet<PublishChunks, PublisherWorldEnd>();
}
} // namespace pier::hooks::engine
