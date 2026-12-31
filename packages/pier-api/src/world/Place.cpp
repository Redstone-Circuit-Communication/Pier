/** Place.cpp: puts a saved box of blocks down as it was saved and looks after
 * it until the world around it has settled. Server thread only.
 */
#include "Place.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstring>
#include <memory>
#include <string_view>
#include <utility>

#include "UpdateGuard.h"
#include "WorldSnapshot.h"
#include "ll/api/event/EventBus.h"
#include "ll/api/event/world/ServerLevelTickEvent.h"
#include "mc/dataloadhelper/DefaultDataLoadHelper.h"
#include "mc/deps/nbt/CompoundTagVariant.h"
#include "mc/util/Mirror.h"
#include "mc/util/Rotation.h"
#include "mc/world/level/BlockChangedEventTarget.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/ChunkBlockPos.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/BlockChangeContext.h"
#include "mc/world/level/block/BlockType.h"
#include "mc/world/level/block/actor/BlockActor.h"
#include "mc/world/level/block/actor/component/IVanillaMainBlockActorComponent.h"
#include "mc/world/level/block/states/VanillaBlockStateTransformUtils.h"
#include "mc/world/level/chunk/LevelChunk.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/redstone/circuit/CircuitSceneGraph.h"
#include "mc/world/redstone/circuit/CircuitSystem.h"
#include "pier/api/bridge.h"
#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "sdk/abi.h"

namespace pier::place {
namespace {
using namespace pier::updates;

/** Clients are told of a write, neighbors are not. */
constexpr int kNetwork = 2;
/** How many cells a held box has compared in one tick. All of them are again
 * before it is let go. */
constexpr size_t kCheckedPerTick = 32768;

struct Job : Request {
  WorldKey world{};
  uint64_t hold = 0, born = 0, until = 0;
  size_t next = 0;
  bool resent = false;

  /** A cell with data reaches the clients through sendCell, block and data
   * together. The engine sends the block in a batch and the data by itself,
   * and in between a client draws an extended piston retracted. */
  int flags(size_t cell) const {
    return data.contains(static_cast<int32_t>(cell)) ? 0 : kNetwork;
  }
};
std::vector<std::unique_ptr<Job>> jobs;
/** Set while the list is walked. What a block does when it is let go can run a
 * mod, and that mod must not change the list. */
bool walking = false;

Block const &blockAt(BlockSource &region, BlockPos const &pos, size_t layer) {
  return layer ? region.getExtraBlock(pos) : region.getBlock(pos);
}

/** Runs the block's own placing code, which makes its block entity and its
 * redstone component. That code may also write another state over it. */
void write(BlockSource &region, BlockPos const &pos, size_t layer,
           Block const &block, int flags) {
  if (layer)
    region.setExtraBlock(pos, block, flags);
  else
    region.setBlock(pos, block, flags, nullptr, bridge::blockEditContext());
}

/** Makes a cell hold exactly `block`. Between two states of one block this goes
 * below the placing code, which would run into the same change again. */
bool correct(BlockSource &region, BlockPos const &pos, size_t layer,
             Block const &block, int flags) {
  auto const *found = &blockAt(region, pos, layer);
  if (found == &block)
    return false;
  if (&found->getBlockType() != &block.getBlockType()) {
    write(region, pos, layer, block, flags);
    found = &blockAt(region, pos, layer);
    if (found == &block)
      return true;
  }
  auto const &type = block.getBlockType();
  bool const other = &found->getBlockType() != &type;
  if (layer) {
    region.setExtraBlockSimple(pos, block);
  } else {
    // One that will not stay, such as a wire on air, was saved like that. One
    // with a block entity cannot be forced: nothing would make the entity.
    auto *chunk = region.getChunkAt(pos);
    if (!chunk || (other && type.mBlockEntityType != BlockActorType::Undefined))
      return false;
    chunk->setBlockSimple(ChunkBlockPos{pos, region.getMinHeight()}, block);
    if (other && type.requiresLegacyRedstoneSetup())
      type.setupRedstoneComponent(region, pos);
  }
  region.fireBlockChanged(pos, static_cast<uint>(layer), block, *found, flags,
                          BlockChangedEventTarget::SelfBlock, nullptr, nullptr);
  return true;
}

/** Puts back what differs in a range of cells and returns how many did.
 * `names` counts them by the block that belongs there. */
size_t repair(BlockSource &region, Job const &job, size_t from, size_t to,
              Names *names = nullptr) {
  size_t fixed = 0;
  for (size_t cell = from; cell < to; ++cell) {
    auto const pos = posOf(job.box, cell);
    bool touched = false;
    for (size_t layer : {0, 1})
      if (auto const *block = job.want[cell * 2 + layer])
        touched |= correct(region, pos, layer, *block, job.flags(cell));
    if (!touched)
      continue;
    ++fixed;
    if (auto const *block = job.want[cell * 2]; names && block)
      ++(*names)[block->getTypeName()];
    if (auto it = job.data.find(static_cast<int32_t>(cell));
        it != job.data.end()) {
      fillEntity(region, pos, it->second);
      sendCell(region, pos);
    }
  }
  return fixed;
}

/** Nothing beside the box was told while it was written. This does it for the
 * pairs of blocks that meet at its faces, both ways. */
void tellNeighbors(BlockSource &region, Box const &box) {
  for (size_t axis = 0; axis < 3; ++axis) {
    size_t const u = (axis + 1) % 3, v = (axis + 2) % 3;
    for (int side : {-1, 1}) {
      std::array<int32_t, 3> in{};
      in[axis] = side < 0 ? box.lo[axis] : box.hi[axis];
      for (in[u] = box.lo[u]; in[u] <= box.hi[u]; ++in[u])
        for (in[v] = box.lo[v]; in[v] <= box.hi[v]; ++in[v]) {
          auto out = in;
          out[axis] += side;
          BlockPos const inner{in[0], in[1], in[2]};
          BlockPos const outer{out[0], out[1], out[2]};
          region.getBlock(outer).neighborChanged(region, outer, inner);
          region.getBlock(inner).neighborChanged(region, inner, outer);
        }
    }
  }
}

/** Components made since the last pass wait outside the graph until the next.
 * Taking them in is what lets their state be set before anything reads it. */
void takeIn(BlockSource &region) {
  if (auto const &system = region.getDimension().mCircuitSystem)
    system->mSceneGraph->update(&region);
}

circuits::Applied applyTo(BlockSource &region, Job const &job) {
  return circuits::apply(
      region, job.box, job.memory, &job.data,
      [](void const *data, int32_t cell) -> CompoundTag const * {
        auto const &all =
            *static_cast<std::unordered_map<int32_t, CompoundTag> const *>(
                data);
        auto it = all.find(cell);
        return it == all.end() ? nullptr : &it->second;
      });
}

/** The last look before a box is let go: everything as saved, once more. What
 * was worked out from the blocks is worked out again, now that the graph has
 * had time to link everything. */
void settle(BlockSource &region, Job const &job) {
  {
    OwnEdit own;
    repair(region, job, 0, job.want.size() / 2);
  }
  takeIn(region);
  applyTo(region, job);
}

/** Ends a job whatever happens. One that stayed in the list after an error
 * would hold its box for good. */
void finish(BlockSource &region, Job const &job) {
  PIER_API_GUARD_BEGIN
  if (holds.has(job.hold))
    settle(region, job);
  PIER_API_GUARD_END_VOID
  holds.remove(job.owner, job.hold);
}

/** False once the job is over. */
bool step(Job &job, Level &level, uint64_t now) {
  // The mod may have gone, or the world, whose successor can have its address.
  if (job.world.level != &level || !holds.has(job.hold))
    return false;
  auto *region = bridge::blockSourceOf(job.world.dimension, &level);
  if (!region || !loaded(*region, job.box)) {
    holds.remove(job.owner, job.hold);
    return false;
  }
  if (!job.resent && now > job.born) {
    // A client that was still loading the chunk took the first ones for
    // nothing.
    job.resent = true;
    for (auto const &[cell, tag] : job.data)
      sendCell(*region, posOf(job.box, static_cast<size_t>(cell)));
  }
  auto const cells = job.want.size() / 2;
  if (now < job.until) {
    OwnEdit own;
    auto const to = std::min(cells, job.next + kCheckedPerTick);
    repair(*region, job, job.next, to);
    job.next = to < cells ? to : 0;
    return true;
  }
  // Redstone runs every other tick. Letting go on the beat it was saved on
  // keeps it in step with the block ticks and pistons around it.
  if (now == job.until && job.memory.phase >= 0 &&
      region->getDimension().mCircuitSystemTickRate != job.memory.phase)
    return true;
  finish(*region, job);
  if (job.notify)
    tellNeighbors(*region, job.box);
  return false;
}

void onTick(ll::event::ServerLevelTickEvent &) {
  if (jobs.empty())
    return;
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level)
    return;
  auto const now = level->getCurrentServerTick().tickID;
  walking = true;
  struct Done {
    ~Done() { walking = false; }
  } done;
  std::erase_if(jobs, [&](auto const &job) {
    try {
      return !step(*job, *level, now);
    } catch (...) {
      ll::error_utils::printCurrentException(hostLogger());
      holds.remove(job->owner, job->hold);
      return true;
    }
  });
  PIER_API_GUARD_END_VOID
}

/** Ends every placement still held that a new one reaches into, or the older
 * would put its own blocks back over it. */
void finishOlder(BlockSource &region, WorldKey world, Box const &box) {
  std::erase_if(jobs, [&](auto const &job) {
    if (job->world != world || !job->box.meets(box))
      return false;
    finish(region, *job);
    return true;
  });
}

} // namespace

BlockPos posOf(Box const &box, size_t cell) {
  auto const h = box.hi[1] - box.lo[1] + 1, d = box.hi[2] - box.lo[2] + 1;
  auto const i = static_cast<int>(cell);
  return {box.lo[0] + i / d / h, box.lo[1] + i / d % h, box.lo[2] + i % d};
}

bool loaded(BlockSource &region, Box const &box) {
  bool all = true;
  box.eachChunk([&](Chunk c) {
    all = all &&
          api_impl::snapshot::loadedChunk(region, ChunkPos{c.x, c.z});
  });
  return all;
}

bool fillEntity(BlockSource &region, BlockPos const &pos,
                CompoundTag const &tag) {
  auto *entity = region.getBlockEntity(pos);
  auto *main = entity ? entity->_getMainComponent() : nullptr;
  if (!main)
    return false;
  DefaultDataLoadHelper helper{};
  entity->load(region.getLevel(), tag, helper);
  main->setChanged();
  main->onChanged(region);
  return true;
}

bool busy(BlockSource &region) {
  // A redstone pass walks the graph and holds pointers into it.
  auto const &system = region.getDimension().mCircuitSystem;
  return walking || (system && system->mLockGraph);
}

std::optional<Report> put(BlockSource &region, Level &level, Request request) {
  static bool const ticking =
      ll::event::EventBus::getInstance()
          .emplaceListener<ll::event::ServerLevelTickEvent>(&onTick) != nullptr;
  if (!ticking || !installHooks() || busy(region))
    return {};
  auto job = std::make_unique<Job>();
  static_cast<Request &>(*job) = std::move(request);
  job->world = worldOf(region);
  job->born = level.getCurrentServerTick().tickID;
  job->until = job->born + job->holdTicks;

  finishOlder(region, job->world, job->box);
  // Held from before the first write: what placing sets off beside it cannot
  // reach back in.
  job->hold = holds.add({job->owner, job->world,
                         region.getDimension().mCircuitSystem.get(), job->box,
                         HoldKind::Placement});
  struct Release {
    Job *job;
    ~Release() {
      if (job)
        holds.remove(job->owner, job->hold);
    }
  } release{job.get()};

  Report report;
  auto const cells = job->want.size() / 2;
  {
    OwnEdit own;
    std::vector<bool> changed(cells);
    // The other layer follows once every block is in: placing a block can move
    // or drop the water of its cell.
    for (size_t layer : {0, 1})
      for (size_t cell = 0; cell < cells; ++cell) {
        auto const *block = job->want[cell * 2 + layer];
        auto const pos = posOf(job->box, cell);
        if (block && &blockAt(region, pos, layer) != block) {
          write(region, pos, layer, *block, job->flags(cell));
          changed[cell] = true;
        }
      }
    report.written = static_cast<size_t>(std::ranges::count(changed, true));
    for (auto const &[cell, tag] : job->data)
      if (!fillEntity(region, posOf(job->box, static_cast<size_t>(cell)), tag))
        ++report.empty;
    report.corrected = repair(region, *job, 0, cells, &report.altered);
    for (size_t at = 0; at < job->want.size(); ++at)
      if (auto const *block = job->want[at];
          block && &blockAt(region, posOf(job->box, at / 2), at % 2) != block)
        ++report.wrong;
  }
  takeIn(region);
  report.redstone = applyTo(region, *job);
  circuits::applyWaits(region, job->box, job->memory);
  for (auto const &[cell, tag] : job->data)
    sendCell(region, posOf(job->box, static_cast<size_t>(cell)));

  if (!job->holdTicks) {
    if (job->notify) {
      release.job = nullptr;
      holds.remove(job->owner, job->hold);
      tellNeighbors(region, job->box);
    }
    return report;
  }
  report.hold = job->hold;
  release.job = nullptr;
  jobs.push_back(std::move(job));
  return report;
}

void forget(void const *owner) {
  std::erase_if(jobs, [=](auto const &job) { return job->owner == owner; });
}
} // namespace pier::place

namespace pier::api_impl {
namespace {
using updates::Box;
using snapshot::Json;

constexpr int64_t kMaxCells = int64_t{1} << 20;
constexpr uint32_t kMaxHold = 1200;

/** Turns a saved box about its lowest corner, clockwise seen from above. */
struct Turn {
  int quarters;
  int32_t x, y, z; // The size as saved

  std::array<int32_t, 3> size() const {
    return quarters % 2 ? std::array{z, y, x} : std::array{x, y, z};
  }
  /** The cell a saved one comes to. */
  size_t cell(size_t saved) const {
    auto const i = static_cast<int32_t>(saved);
    int32_t const cx = i / z / y, cy = i / z % y, cz = i % z;
    int32_t tx = cx, tz = cz;
    if (quarters == 1)
      tx = z - 1 - cz, tz = cx;
    else if (quarters == 2)
      tx = x - 1 - cx, tz = z - 1 - cz;
    else if (quarters == 3)
      tx = cz, tz = x - 1 - cx;
    return static_cast<size_t>((tx * y + cy) * size()[2] + tz);
  }
  Block const &block(Block const &saved) const {
    auto const *turned = VanillaBlockStateTransformUtils::transformBlock(
        saved, static_cast<Rotation>(quarters), Mirror::None);
    return turned ? *turned : saved;
  }
  void redstone(circuits::Memory &memory) const {
    auto to = [&](int32_t saved) {
      return static_cast<int32_t>(cell(static_cast<size_t>(saved)));
    };
    for (auto &row : memory.rows)
      row.cell = to(row.cell);
    for (auto &wait : memory.waits)
      wait.cell = to(wait.cell);
    decltype(memory.torches) torches;
    for (auto const &[saved, count] : memory.torches)
      torches.emplace(to(saved), count);
    memory.torches = std::move(torches);
  }
};

/** Reads what a mod asked for, or says why not. Nothing is written yet. */
std::optional<place::Request> read(HostedMod *owner, BlockSource &region,
                                   PierPlacement const &p, std::string &why) {
  auto refuse = [&](std::string text) {
    why = std::move(text);
    return std::nullopt;
  };
  auto fits = [](int32_t at, int32_t size) {
    return size >= 1 && size <= 4096 && at >= -30'000'000 &&
           at <= 30'000'000 - size;
  };
  if (!fits(p.x, p.size_x) || !fits(p.y, p.size_y) || !fits(p.z, p.size_z))
    return refuse(pier::trf("api.place.2"));
  auto const count = int64_t{p.size_x} * p.size_y * p.size_z;
  if (count > kMaxCells || p.cell_count != static_cast<size_t>(count) ||
      !p.cells || p.palette_count > 65536 || p.rotation > 3 ||
      (p.palette_count && !p.palette) ||
      (p.block_entity_count && !p.block_entities) ||
      p.block_entity_count > p.cell_count || (p.redstone_len && !p.redstone) ||
      p.hold_ticks > kMaxHold)
    return refuse(pier::trf("api.place.2"));
  if (p.y < region.getMinHeight() || p.y + p.size_y > region.getMaxHeight())
    return refuse(pier::trf("api.place.3", p.y, p.y + p.size_y - 1));
  place::Request out;
  out.owner = owner;
  Turn const turn{p.rotation, p.size_x, p.size_y, p.size_z};
  auto const size = turn.size();
  if (!fits(p.x, size[0]) || !fits(p.z, size[2]))
    return refuse(pier::trf("api.place.2"));
  out.box = {{p.x, p.y, p.z},
             {p.x + size[0] - 1, p.y + size[1] - 1, p.z + size[2] - 1}};
  out.holdTicks = p.hold_ticks;
  out.notify = p.notify;
  if (!place::loaded(region, out.box))
    return refuse(pier::trf("api.place.4"));

  std::vector<Block const *> palette(p.palette_count);
  for (uint32_t i = 0; i < p.palette_count; ++i) {
    palette[i] = bridge::blockFromSpec(sv(p.palette[i]));
    if (!palette[i])
      return refuse(pier::trf("api.place.5", sv(p.palette[i])));
    palette[i] = &turn.block(*palette[i]);
  }
  auto const *air = bridge::defaultBlockNamed("minecraft:air");
  out.want.resize(p.cell_count * 2);
  for (size_t saved = 0; saved < p.cell_count; ++saved) {
    auto const main = p.cells[saved * 2], extra = p.cells[saved * 2 + 1];
    auto const cell = turn.cell(saved);
    if (main < -1 || extra < -1 ||
        std::max(main, extra) >= static_cast<int64_t>(p.palette_count))
      return refuse(pier::trf("api.place.2"));
    if (main >= 0)
      out.want[cell * 2] = palette[static_cast<size_t>(main)];
    if (extra >= 0)
      out.want[cell * 2 + 1] = palette[static_cast<size_t>(extra)];
    else if (main >= 0)
      out.want[cell * 2 + 1] = air;
  }
  for (size_t i = 0; i < p.block_entity_count; ++i) {
    auto const &row = p.block_entities[i];
    if (row.cell >= p.cell_count)
      return refuse(pier::trf("api.place.2"));
    auto tag = CompoundTag::fromSnbt(sv(row.snbt));
    auto const cell = turn.cell(row.cell);
    auto const pos = place::posOf(out.box, cell);
    if (!tag)
      return refuse(pier::trf("api.place.6", pos.x, pos.y, pos.z));
    // Pistons, command blocks and some others look themselves up there.
    (*tag)["x"] = pos.x;
    (*tag)["y"] = pos.y;
    (*tag)["z"] = pos.z;
    // What a piston is pushing is a block inside the block entity.
    for (auto const *key : {"movingBlock", "movingBlockExtra"})
      if (tag->contains(key, Tag::Compound))
        if (auto const *block =
                bridge::blockFromTag(tag->at(key).get<CompoundTag>()))
          (*tag)[key] = CompoundTag{turn.block(*block).mSerializationId.get()};
    out.data.insert_or_assign(static_cast<int32_t>(cell), std::move(*tag));
  }
  return out;
}

bool api_edit_place(PierModHandle mod, PierPlacement const *what, void *ctx,
                    PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *owner = asMod(mod);
  auto *level = bridge::serverLevelReady();
  if (!owner || owner->unloading.load() || !level || !what)
    return false;
  auto refuse = [](std::string const &why) {
    hostLogger().error("[api] {}", pier::trf("api.place.1", why));
    return false;
  };
  constexpr size_t kShortest =
      offsetof(PierPlacement, rotation) + sizeof(PierPlacement::rotation);
  if (what->struct_size < kShortest)
    return refuse(pier::trf("api.place.2"));
  PierPlacement p{};
  std::memcpy(&p, what, std::min<size_t>(what->struct_size, sizeof p));
  auto *region = bridge::blockSourceOf(p.dimension, level);
  if (!region)
    return refuse(pier::trf("api.place.7", p.dimension));
  if (place::busy(*region))
    return refuse(pier::trf("api.place.8"));
  std::string why;
  auto request = read(owner, *region, p, why);
  if (!request)
    return refuse(why);
  char const *known = "none";
  if (p.redstone_len) {
    auto saved = circuits::decode(
        {reinterpret_cast<char const *>(p.redstone), p.redstone_len},
        static_cast<int64_t>(p.cell_count));
    known = !saved                ? "unreadable"
            : saved->rows.empty() ? "none"
                                  : "saved";
    if (saved) {
      Turn{p.rotation, p.size_x, p.size_y, p.size_z}.redstone(*saved);
      request->memory = std::move(*saved);
    }
  }
  auto const ticks = request->memory.waits.size();
  auto const entities = request->data.size();
  auto done = place::put(*region, *level, std::move(*request));
  if (!done)
    return refuse(pier::trf("api.place.9"));
  return snapshot::emit({{"written", done->written},
                         {"corrected", done->corrected},
                         {"altered", done->altered},
                         {"wrong", done->wrong},
                         {"components", done->redstone.restored},
                         {"derived", done->redstone.derived},
                         {"restless", done->redstone.restless},
                         {"unmatched", done->redstone.missing},
                         {"ticks", ticks},
                         {"block_entities", entities - done->empty},
                         {"without_entity", done->empty},
                         {"memory", known}},
                        ctx, sink);
  PIER_API_GUARD_END
}

bool api_redstone_snapshot(int32_t dim, int32_t minX, int32_t minY,
                           int32_t minZ, int32_t maxX, int32_t maxY,
                           int32_t maxZ, void *ctx, PierBytesSink sink) {
  PIER_API_GUARD_BEGIN
  Box const box{{minX, minY, minZ}, {maxX, maxY, maxZ}};
  for (size_t i = 0; i < 3; ++i)
    if (box.lo[i] > box.hi[i] || int64_t{box.hi[i]} - box.lo[i] >= 4096)
      return false;
  auto *region = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!region || circuits::volume(box) > kMaxCells ||
      !place::loaded(*region, box))
    return false;
  auto const bytes = circuits::encode(circuits::read(*region, box));
  sink(ctx, reinterpret_cast<uint8_t const *>(bytes.data()), bytes.size());
  return true;
  PIER_API_GUARD_END
}

void teardown(HostedMod *owner) { place::forget(owner); }

void fill(PierApi &api) {
  api.edit_place = &api_edit_place;
  api.redstone_snapshot = &api_redstone_snapshot;
}
[[maybe_unused]] spi::SlotPackReg reg{{"place", &fill}};
[[maybe_unused]] spi::TeardownReg cleanup{{36, "place", &teardown}};
} // namespace
} // namespace pier::api_impl
