/** RegionHold.h: boxes of blocks in which nothing may change. Engine pointers
 * are identity tokens only. */
#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <unordered_set>
#include <vector>

namespace pier::updates {
struct WorldKey {
  void const *level;
  std::int32_t dimension;
  bool operator==(WorldKey const &) const = default;
};
struct Chunk {
  std::int32_t x, z;
  bool operator==(Chunk const &) const = default;
};
struct ChunkHash {
  std::size_t operator()(Chunk const &c) const noexcept {
    return std::size_t{static_cast<std::uint32_t>(c.x)} * 1000003 +
           static_cast<std::uint32_t>(c.z);
  }
};

/** Both corners belong to the box. */
struct Box {
  std::array<std::int32_t, 3> lo, hi;

  bool contains(std::int32_t x, std::int32_t y, std::int32_t z) const {
    return x >= lo[0] && x <= hi[0] && y >= lo[1] && y <= hi[1] && z >= lo[2] &&
           z <= hi[2];
  }
  bool meets(Box const &o) const {
    for (std::size_t i = 0; i < 3; ++i)
      if (o.hi[i] < lo[i] || o.lo[i] > hi[i])
        return false;
    return true;
  }
  bool meets(Chunk c) const {
    return c.x >= lo[0] >> 4 && c.x <= hi[0] >> 4 && c.z >= lo[2] >> 4 &&
           c.z <= hi[2] >> 4;
  }
  template <class F> void eachChunk(F visit) const {
    for (std::int32_t x = lo[0] >> 4; x <= hi[0] >> 4; ++x)
      for (std::int32_t z = lo[2] >> 4; z <= hi[2] >> 4; ++z)
        visit(Chunk{x, z});
  }
};

/** A placement refuses every change but the host's own. A freeze also takes
 * what players, commands and scripts do on purpose. */
enum class HoldKind : std::uint8_t { Placement, Freeze };

struct Hold {
  void const *owner;
  WorldKey world;
  void const *circuit;
  Box box;
  HoldKind kind;
  /** The dimension's countdown to its next circuit pass when the hold began.
   * Redstone runs every other tick, so a hold that ends on the other beat puts
   * it out of step with the block ticks and pistons beside it. */
  std::int32_t phase = -1;
  std::uint64_t id = 0;
  bool ending = false, late = false;
};

/** Read from every thread that ticks a world: a client host runs its own level
 * beside the integrated server's, and both pass through the same hooks. */
class Holds {
  mutable std::shared_mutex mutex;
  std::vector<Hold> list;
  std::atomic<bool> any{};
  std::uint64_t last = 0;

  template <class F> std::optional<HoldKind> strictest(F match) const {
    if (!active())
      return {};
    std::shared_lock lock{mutex};
    std::optional<HoldKind> found;
    for (auto const &h : list) {
      if (!match(h))
        continue;
      if (h.kind == HoldKind::Placement)
        return h.kind;
      found = h.kind;
    }
    return found;
  }
  template <class F> bool drop(F match) {
    std::unique_lock lock{mutex};
    auto const gone = std::erase_if(list, match);
    any.store(!list.empty(), std::memory_order_release);
    return gone != 0;
  }

public:
  bool active() const { return any.load(std::memory_order_acquire); }

  std::uint64_t add(Hold hold) {
    std::unique_lock lock{mutex};
    hold.id = ++last;
    list.push_back(hold);
    any.store(true, std::memory_order_release);
    return hold.id;
  }
  bool remove(void const *owner, std::uint64_t id) {
    return drop([=](Hold const &h) { return h.id == id && h.owner == owner; });
  }
  /** Asks for the end of a hold, which comes with a tick. */
  bool end(void const *owner, std::uint64_t id) {
    std::unique_lock lock{mutex};
    for (auto &h : list)
      if (h.id == id && h.owner == owner && !h.ending)
        return h.ending = true;
    return false;
  }
  /** Lets go the holds that were asked to end and are on their beat. One that
   * is not waits for the next tick, which is. */
  template <class F> void letGo(F onBeat) {
    if (!active())
      return;
    std::unique_lock lock{mutex};
    for (auto &h : list)
      if (h.ending && !h.late && !onBeat(h))
        h.late = true;
      else if (h.ending)
        h.id = 0;
    std::erase_if(list, [](Hold const &h) { return h.id == 0; });
    any.store(!list.empty(), std::memory_order_release);
  }
  void release(void const *owner) {
    drop([=](Hold const &h) { return h.owner == owner; });
  }
  void clear() {
    drop([](Hold const &) { return true; });
  }
  bool has(std::uint64_t id) const {
    return strictest([=](Hold const &h) { return h.id == id; }).has_value();
  }

  std::optional<HoldKind> at(WorldKey world, std::int32_t x, std::int32_t y,
                             std::int32_t z) const {
    return strictest([=](Hold const &h) {
      return h.world == world && h.box.contains(x, y, z);
    });
  }
  bool covers(WorldKey world, std::int32_t x, std::int32_t y,
              std::int32_t z) const {
    return at(world, x, y, z).has_value();
  }
  bool inChunk(WorldKey world, Chunk chunk) const {
    return strictest([=](Hold const &h) {
             return h.world == world && h.box.meets(chunk);
           })
        .has_value();
  }
  bool meets(WorldKey world, Box const &box) const {
    return strictest([&](Hold const &h) {
             return h.world == world && h.box.meets(box);
           })
        .has_value();
  }
  /** The same for a cell of a circuit system, which knows its dimension but
   * not its level. */
  std::optional<HoldKind> circuit(void const *system, std::int32_t x,
                                  std::int32_t y, std::int32_t z) const {
    return strictest([=](Hold const &h) {
      return system && h.circuit == system && h.box.contains(x, y, z);
    });
  }
  /** Each chunk once, however many holds reach into it. */
  std::unordered_set<Chunk, ChunkHash> circuitChunks(void const *system) const {
    std::unordered_set<Chunk, ChunkHash> out;
    if (!active())
      return out;
    std::shared_lock lock{mutex};
    for (auto const &h : list)
      if (system && h.circuit == system)
        h.box.eachChunk([&](Chunk c) { out.insert(c); });
    return out;
  }
};
} // namespace pier::updates
