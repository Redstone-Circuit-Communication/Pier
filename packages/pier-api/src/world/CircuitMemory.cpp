/** CircuitMemory.cpp: reads the inner state of a box's redstone components and
 * pending ticks, and puts it back into a copy of the box.
 */
#include "CircuitMemory.h"

#include <algorithm>
#include <array>
#include <string>
#include <type_traits>
#include <unordered_set>
#include <utility>

#include "mc/deps/nbt/CompoundTag.h"
#include "mc/deps/nbt/CompoundTagVariant.h"
#include "mc/deps/nbt/IntArrayTag.h"
#include "mc/world/level/BlockPos.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/BlockTickingQueue.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/BlockType.h"
#include "mc/world/level/chunk/LevelChunk.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/redstone/circuit/CircuitSceneGraph.h"
#include "mc/world/redstone/circuit/CircuitSystem.h"
#include "mc/world/redstone/circuit/components/BaseCircuitComponent.h"
#include "mc/world/redstone/circuit/components/ComparatorCapacitor.h"
#include "mc/world/redstone/circuit/components/ConsumerComponent.h"
#include "mc/world/redstone/circuit/components/PoweredBlockComponent.h"
#include "mc/world/redstone/circuit/components/ProducerComponent.h"
#include "mc/world/redstone/circuit/components/PulseCapacitor.h"
#include "mc/world/redstone/circuit/components/RedstoneTorchCapacitor.h"
#include "mc/world/redstone/circuit/components/RepeaterCapacitor.h"
#include "mc/world/redstone/circuit/components/TransporterComponent.h"

namespace pier::circuits {
namespace {
using updates::Box;

/** The numbers a save carries. The engine renumbers its own types freely. */
enum Kind : std::int32_t {
  Producer = 1,
  Transporter = 2,
  Powered = 3,
  Consumer = 4,
  Piston = 5,
  Torch = 6,
  Repeater = 7,
  Comparator = 8,
  Pulse = 9,
  Rail = 10,
};
/** Version 1 had no pending strength for torches, repeaters, comparators and
 * observers. */
constexpr std::int32_t kVersion = 2;
constexpr std::size_t kRowInts = 8;
constexpr std::size_t kWaitInts = 4;

std::int32_t kindOf(BaseCircuitComponent const &c) {
  switch (c.getCircuitComponentType()) {
  case CircuitComponentType::ProducerComponent:
    return Producer;
  case CircuitComponentType::TransporterComponent:
    return Transporter;
  case CircuitComponentType::PoweredBlockComponent:
    return Powered;
  case CircuitComponentType::ConsumerComponent:
    return Consumer;
  case CircuitComponentType::PistonConsumer:
    return Piston;
  case CircuitComponentType::RedstoneTorchCapacitor:
    return Torch;
  case CircuitComponentType::RepeaterCapacitor:
    return Repeater;
  case CircuitComponentType::ComparatorCapacitor:
    return Comparator;
  case CircuitComponentType::PulseCapacitor:
    return Pulse;
  case CircuitComponentType::BaseRailTransporter:
    return Rail;
  default:
    return 0;
  }
}

/** Two archives over one row: `fields` names each member once, so what is
 * written and what is read back cannot drift apart. A save can come from
 * anyone and the engine indexes with some of these numbers, so the way back
 * keeps each within the range the engine gives it. */
struct Range {
  std::int32_t lo, hi;
  template <class T> T fit(std::int32_t v) const {
    return static_cast<T>(std::clamp(v, lo, hi));
  }
};
constexpr Range kStrength{-1, 15};
struct Saver {
  Row &row;
  void flag(int bit, bool const &v) { row.flags |= std::int32_t{v} << bit; }
  template <class T> void num(std::int32_t &slot, T const &v, Range) {
    slot = static_cast<std::int32_t>(v);
  }
  /** `bits` of `slot` from `shift` on, signed. */
  template <class T>
  void part(std::int32_t &slot, int shift, int bits, T const &v, Range) {
    auto const mask = (std::uint32_t{1} << bits) - 1;
    slot |= static_cast<std::int32_t>(
        (static_cast<std::uint32_t>(static_cast<std::int32_t>(v)) & mask)
        << shift);
  }
};
struct Loader {
  Row &row;
  void flag(int bit, bool &v) { v = (row.flags >> bit & 1) != 0; }
  template <class T> void num(std::int32_t &slot, T &v, Range range) {
    v = range.fit<T>(slot);
  }
  template <class T>
  void part(std::int32_t &slot, int shift, int bits, T &v, Range range) {
    auto const up = static_cast<std::uint32_t>(slot) << (32 - bits - shift);
    v = range.fit<T>(static_cast<std::int32_t>(up) >> (32 - bits));
  }
};

/** Left out are links to other components and what follows from the block and
 * its surroundings, such as the delay of a repeater, which the engine works
 * out when it makes the component. */
template <class Archive>
void fields(Archive ar, BaseCircuitComponent &base, std::int32_t kind) {
  Row &r = ar.row;
  ar.num(r.strength, base.mStrength, kStrength);
  ar.num(r.oldStrength, base.mOldStrength, kStrength);
  ar.flag(0, base.mNeedsUpdate);
  ar.flag(1, base.mIsFirstTime);
  ar.flag(2, base.mIgnoreFirstUpdate);
  ar.flag(3, base.mShouldEvaluate);
  switch (kind) {
  case Producer: {
    auto &c = static_cast<ProducerComponent &>(base);
    ar.num(r.a, c.mNextStrength, kStrength);
    ar.flag(8, c.mStopPower);
    break;
  }
  case Transporter:
    ar.num(r.a, static_cast<TransporterComponent &>(base).mNextStrength,
           kStrength);
    break;
  case Powered: {
    auto &c = static_cast<PoweredBlockComponent &>(base);
    ar.flag(8, c.mPromotedToProducer);
    ar.flag(9, c.mAllowAsPowerSource);
    break;
  }
  case Consumer:
  case Piston: {
    auto &c = static_cast<ConsumerComponent &>(base);
    ar.flag(8, c.mSecondaryPowered);
    ar.flag(9, c.mPromotedToProducer);
    ar.flag(10, c.mUpdatedByOtherConsumer);
    break;
  }
  case Torch: {
    auto &c = static_cast<RedstoneTorchCapacitor &>(base);
    ar.num(r.a, c.mSelfPowerCount, {0, 33});
    int bit = 8;
    for (auto &state : c.mState) {
      ar.flag(bit++, state->mOn);
      ar.flag(bit++, state->mHalfFrame);
      ar.flag(bit++, state->mChanged);
    }
    ar.flag(bit, c.mCanReigniteFromBurnout);
    ar.num(r.c, c.mNextStrength, kStrength);
    break;
  }
  case Repeater: {
    auto &c = static_cast<RepeaterCapacitor &>(base);
    ar.num(r.a, c.mPulseCount, {0, 255});
    int shift = 0;
    for (auto &state : c.mOnStates) {
      ar.part(r.b, shift, 4, state, {0, 3});
      shift += 4;
    }
    ar.flag(8, c.mPowered);
    ar.flag(9, c.mNextPower);
    ar.flag(10, c.mLocked);
    ar.flag(11, c.mPulse);
    ar.flag(12, c.mNextPulse);
    ar.num(r.c, c.mNextStrength, kStrength);
    break;
  }
  case Comparator: {
    auto &c = static_cast<ComparatorCapacitor &>(base);
    ar.part(r.a, 0, 16, c.mRearStrength, kStrength);
    ar.part(r.a, 16, 16, c.mSideStrengths, kStrength);
    ar.part(r.b, 0, 8, c.mRearAnalogStrength, kStrength);
    ar.part(r.b, 8, 8, c.mSideAnalogStrengthRight, kStrength);
    ar.part(r.b, 16, 8, c.mSideAnalogStrengthLeft, kStrength);
    ar.flag(8, c.mHasAnalogBeenSet);
    ar.num(r.c, c.mNextStrength, kStrength);
    break;
  }
  case Pulse: {
    auto &c = static_cast<PulseCapacitor &>(base);
    ar.flag(8, c.mPowered);
    ar.flag(9, c.mNewPowered);
    ar.num(r.a, c.mNextStrength, kStrength);
    break;
  }
  default:
    break;
  }
}

BlockPos posOf(Box const &box, std::int32_t cell) {
  auto const h = box.hi[1] - box.lo[1] + 1, d = box.hi[2] - box.lo[2] + 1;
  return {box.lo[0] + cell / d / h, box.lo[1] + cell / d % h,
          box.lo[2] + cell % d};
}
bool inside(Box const &box, BlockPos const &p) {
  return box.contains(p.x, p.y, p.z);
}
CircuitSceneGraph *graphOf(BlockSource &region) {
  auto const &system = region.getDimension().mCircuitSystem.get();
  return system ? &system->mSceneGraph.get() : nullptr;
}

/** The graph holds a whole dimension and a box can be larger than that, so
 * this walks whichever is smaller. */
template <class F>
void eachComponent(BlockSource &region, Box const &box, F visit) {
  auto *graph = graphOf(region);
  if (!graph)
    return;
  auto &all = graph->mAllComponents;
  if (static_cast<std::uint64_t>(volume(box)) < all.size()) {
    for (auto x = box.lo[0]; x <= box.hi[0]; ++x)
      for (auto y = box.lo[1]; y <= box.hi[1]; ++y)
        for (auto z = box.lo[2]; z <= box.hi[2]; ++z)
          if (auto it = all.find(BlockPos{x, y, z});
              it != all.end() && it->second)
            visit(it->first, *it->second);
    return;
  }
  for (auto &[pos, component] : all)
    if (component && inside(box, pos))
      visit(pos, *component);
}

/** A block state by name, or `missing` for a block without it. */
int stateOf(Block const &block, std::string_view name, int missing = 0) {
  auto const &tag = block.mSerializationId.get();
  if (!tag.contains("states", Tag::Compound))
    return missing;
  auto const &states = tag.at("states").get<CompoundTag>();
  if (states.contains(name, Tag::Int))
    return states.at(name).get<IntTag>().data;
  if (states.contains(name, Tag::Byte))
    return states.at(name).get<ByteTag>().data;
  return missing;
}

/** A component of the box and what its block shows of it. */
struct Member {
  BlockPos pos;
  BaseCircuitComponent *component;
  std::int32_t kind;
  std::int32_t shown = -1; // A strength, or -1 for one that shows none
};

int taken(CircuitComponentList const &sources, bool directOnly, int depth = 0);

/** What a component gives to those it feeds. */
int given(BaseCircuitComponent const &c, int depth = 0) {
  constexpr int kFull = 15;
  switch (kindOf(c)) {
  case Torch:
    return static_cast<RedstoneTorchCapacitor const &>(c).mState[0]->mOn ? kFull
                                                                         : 0;
  case Repeater:
    return static_cast<RepeaterCapacitor const &>(c).mPowered ? kFull : 0;
  case Pulse:
    return static_cast<PulseCapacitor const &>(c).mPowered ? kFull : 0;
  case Powered:
  case Consumer:
  case Piston:
    // A block keeps no strength of its own. It passes on what goes into it,
    // and not what merely stands beside it.
    return depth < 4 ? taken(*c.mSources, true, depth + 1) : 0;
  default:
    return c.mStrength;
  }
}
/** The strongest of what feeds a component. The graph links it straight to
 * whatever makes the power, with the loss of the wire in between. */
int taken(CircuitComponentList const &sources, bool directOnly, int depth) {
  int most = 0;
  for (auto const &link : sources.mComponents)
    if (link.mComponent && (link.mDirectlyPowered || !directOnly))
      most = std::max(most, given(*link.mComponent, depth) - link.mDampening);
  return most;
}

/** Whether a torch turns itself off with nothing in between that takes time.
 * Only those burn out. One behind a repeater keeps running as a clock, and is
 * dark half of the time without being burnt. */
bool feedsItself(RedstoneTorchCapacitor const &torch) {
  std::vector<BaseCircuitComponent const *> open{&torch};
  std::unordered_set<BaseCircuitComponent const *> seen;
  while (!open.empty()) {
    auto const *c = open.back();
    open.pop_back();
    for (auto const &link : c->mSources->mComponents) {
      auto const *source = link.mComponent;
      if (source == &torch)
        return true;
      if (!source || !seen.insert(source).second)
        continue;
      if (auto const kind = kindOf(*source);
          kind == Transporter || kind == Powered || kind == Consumer ||
          kind == Piston)
        open.push_back(source);
    }
  }
  return false;
}

/** What the block of a component shows. */
int shownBy(Block const &block, std::int32_t kind, CompoundTag const *entity) {
  auto const &name = block.getTypeName();
  auto on = [](bool yes) { return yes ? 15 : 0; };
  switch (kind) {
  case Transporter:
    return stateOf(block, "redstone_signal");
  case Torch:
    return on(name == "minecraft:redstone_torch");
  case Repeater:
    return on(name == "minecraft:powered_repeater");
  case Comparator:
    if (entity && entity->contains("OutputSignal", Tag::Int))
      return std::clamp(entity->at("OutputSignal").get<IntTag>().data, 0, 15);
    return on(name == "minecraft:powered_comparator");
  case Pulse:
    return on(stateOf(block, "powered_bit") != 0);
  case Producer:
    for (auto const *key : {"powered_bit", "open_bit", "button_pressed_bit",
                            "rail_data_bit"})
      if (auto const state = stateOf(block, key, -1); state >= 0)
        return on(state != 0);
    return stateOf(block, "redstone_signal", -1);
  default:
    return -1;
  }
}

/** Those that make power, or pass it on, as their blocks show them. */
void setGiver(Member const &m) {
  auto &base = *m.component;
  bool const on = m.shown > 0;
  auto const strength = static_cast<short>(m.shown);
  switch (m.kind) {
  case Producer:
    // The placing code of a lectern or a lightning rod turns it off, and the
    // component with it. The block was put right since.
    if (on != (base.mStrength > 0)) {
      static_cast<ProducerComponent &>(base).mNextStrength = m.shown;
      base.mStrength = strength;
    }
    break;
  case Transporter:
    static_cast<TransporterComponent &>(base).mNextStrength = m.shown;
    base.mStrength = base.mOldStrength = strength;
    break;
  case Torch: {
    auto &c = static_cast<RedstoneTorchCapacitor &>(base);
    for (auto &state : c.mState) {
      state->mOn = on;
      state->mHalfFrame = false;
      state->mChanged = false;
    }
    c.mStrength = 0;
    c.mNextStrength = 0;
    c.mOldStrength = strength;
    break;
  }
  case Repeater: {
    // The part of the delay line in use holds what has come out already.
    using States = RepeaterCapacitor::States;
    auto &c = static_cast<RepeaterCapacitor &>(base);
    for (int i = 0; i < 4; ++i)
      c.mOnStates[i] = i <= c.mInsertAt
                           ? (on ? States::OnLocked : States::OffLocked)
                           : (on ? States::On : States::Off);
    c.mOnStates[4] = States::Off;
    c.mPowered = c.mNextPower = c.mPulse = c.mNextPulse = on;
    c.mPulseCount = 0;
    c.mStrength = 0;
    c.mNextStrength = 0;
    c.mOldStrength = strength;
    break;
  }
  case Comparator:
    static_cast<ComparatorCapacitor &>(base).mNextStrength = m.shown;
    base.mStrength = base.mOldStrength = strength;
    break;
  case Pulse: {
    // A pulse lasts one pass, so what comes next is always off.
    auto &c = static_cast<PulseCapacitor &>(base);
    c.mPowered = on;
    c.mNewPowered = false;
    c.mNextStrength = 0;
    c.mStrength = c.mOldStrength = strength;
    break;
  }
  default:
    break;
  }
}

/** The rest, which follows from the givers. True for a component that the next
 * pass would change: it was running when it was saved, or gets power from
 * outside the box. `count` is the burnout counter of a torch if known. */
bool setTaker(Member const &m, std::int32_t const *count) {
  auto &base = *m.component;
  auto const input = taken(*base.mSources, false);
  switch (m.kind) {
  case Transporter:
    return input != m.shown;
  case Torch: {
    auto &c = static_cast<RedstoneTorchCapacitor &>(base);
    // Dark without a signal that put it out: it has burnt out. Bedrock 26.60
    // leaves the count at 33 then, with the switch for a later input set.
    bool const dark = !m.shown && !input;
    c.mSelfPowerCount = m.shown ? 0
                        : count ? *count
                        : dark && feedsItself(c) ? 33
                                                 : 0;
    c.mCanReigniteFromBurnout = c.mSelfPowerCount == 33;
    return m.shown ? input > 0 : dark && !c.mSelfPowerCount;
  }
  case Repeater: {
    auto &c = static_cast<RepeaterCapacitor &>(base);
    c.mLocked = taken(*c.mSideComponents, false) > 0;
    return !c.mLocked && (input > 0) != (m.shown > 0);
  }
  case Comparator: {
    auto &c = static_cast<ComparatorCapacitor &>(base);
    auto const side = taken(*c.mSideComponents, false);
    bool const subtracts = c.mMode == ComparatorCapacitor::Mode::SubtractMode;
    auto const out = subtracts       ? std::max(input - side, 0)
                     : input >= side ? input
                                     : 0;
    c.mRearStrength = input;
    c.mSideStrengths = side;
    // What the wires do not explain comes from a container. The block entity
    // reads it again within a tick, but the pass before that has to know.
    c.mRearAnalogStrength =
        out == m.shown ? -1 : m.shown + (subtracts ? side : 0);
    c.mSideAnalogStrengthRight = c.mSideAnalogStrengthLeft = -1;
    c.mHasAnalogBeenSet = true;
    return false;
  }
  case Consumer:
  case Piston:
    base.mStrength = base.mOldStrength = static_cast<short>(input);
    return false;
  case Rail: {
    // Along a rail the distance counts, and the link carries what is left.
    int left = 0;
    for (auto const &link : base.mSources->mComponents)
      if (link.mComponent && given(*link.mComponent) > 0)
        left = std::max(left, link.mData);
    base.mStrength = base.mOldStrength = static_cast<short>(left);
    return false;
  }
  default:
    return false;
  }
}

/** Sets the box to the resting state its blocks show. A component at rest is
 * no riddle: its strength is that of its strongest source less the way there,
 * and the rest of it follows. */
void derive(BlockSource &region, Box const &box, Memory const &memory,
            void const *ctx, EntityOf entity, Applied &done) {
  std::vector<Member> members;
  eachComponent(region, box, [&](BlockPos const &pos, auto &component) {
    auto const cell = cellOf(box, pos.x, pos.y, pos.z);
    auto const kind = kindOf(component);
    members.push_back({pos, &component, kind,
                       shownBy(region.getBlock(pos), kind,
                               entity ? entity(ctx, cell) : nullptr)});
  });
  for (auto const &m : members)
    if (m.shown >= 0)
      setGiver(m);
  for (auto const &m : members) {
    auto const count =
        memory.torches.find(cellOf(box, m.pos.x, m.pos.y, m.pos.z));
    if (setTaker(m, count == memory.torches.end() ? nullptr : &count->second))
      ++done.restless[region.getBlock(m.pos).getTypeName()];
    // Nothing is news to its block. The engine itself never marks a plain
    // source as told, and some blocks skip their first update for a reason.
    m.component->mNeedsUpdate = false;
    if (m.kind != Producer)
      m.component->mIsFirstTime = false;
  }
  done.derived = members.size();
}

constexpr std::int32_t Row::*kRow[kRowInts]{
    &Row::cell,  &Row::kind, &Row::strength, &Row::oldStrength,
    &Row::flags, &Row::a,    &Row::b,        &Row::c};
constexpr std::int32_t Wait::*kWait[kWaitInts]{&Wait::cell, &Wait::delay,
                                               &Wait::priority, &Wait::layer};

template <class T, std::size_t N>
IntArrayTag pack(std::vector<T> const &rows,
                 std::int32_t T::*const (&columns)[N]) {
  IntArrayTag out;
  out.reserve(rows.size() * N);
  for (auto const &row : rows)
    for (auto column : columns)
      out.push_back(row.*column);
  return out;
}
/** False unless the array is whole rows of cells below `cells`, ascending. */
template <class T, std::size_t N>
bool unpack(CompoundTag const &root, std::string_view key, std::int64_t cells,
            std::int32_t T::*const (&columns)[N], std::vector<T> &rows) {
  if (!root.contains(key))
    return true;
  if (!root.contains(key, Tag::IntArray))
    return false;
  auto const &ints = root.at(key).get<IntArrayTag>();
  if (ints.size() % N != 0)
    return false;
  rows.reserve(ints.size() / N);
  for (std::size_t at = 0; at < ints.size(); at += N) {
    T row{};
    for (std::size_t i = 0; i < N; ++i)
      row.*columns[i] = ints[at + i];
    if (row.cell < 0 || row.cell >= cells)
      return false;
    rows.push_back(row);
  }
  return true;
}
} // namespace

std::int64_t volume(Box const &box) {
  std::int64_t n = 1;
  for (std::size_t i = 0; i < 3; ++i)
    n *= std::int64_t{box.hi[i]} - box.lo[i] + 1;
  return n;
}
std::int32_t cellOf(Box const &box, std::int32_t x, std::int32_t y,
                    std::int32_t z) {
  auto const h = box.hi[1] - box.lo[1] + 1, d = box.hi[2] - box.lo[2] + 1;
  return ((x - box.lo[0]) * h + (y - box.lo[1])) * d + (z - box.lo[2]);
}

Memory read(BlockSource &region, Box const &box) {
  Memory out;
  out.phase = region.getDimension().mCircuitSystemTickRate;
  eachComponent(region, box, [&](BlockPos const &pos, auto &component) {
    auto const kind = kindOf(component);
    if (!kind)
      return;
    Row row{cellOf(box, pos.x, pos.y, pos.z), kind};
    fields(Saver{row}, component, kind);
    out.rows.push_back(row);
  });
  std::ranges::sort(out.rows, {}, &Row::cell);
  box.eachChunk([&](updates::Chunk at) {
    auto *chunk = region.getChunk(at.x, at.z);
    if (!chunk || !chunk->mTickQueue.get())
      return;
    // The order ticks due together run in depends on how they lie in the
    // queue. Taking them out of a copy one by one is the way to learn it.
    auto queue = chunk->getTickQueue().mNextTickQueue.get();
    auto const now = chunk->getTickQueue().mCurrentTick->tickID;
    while (!queue.empty()) {
      auto const tick = queue.pop();
      auto const &entry = tick.mData;
      if (tick.mIsRemoved || !entry.mBlock || !inside(box, entry.pos))
        continue;
      // A tick whose block has gone runs into nothing. It is not worth saving.
      auto const *type = &entry.mBlock->getBlockType();
      std::int32_t layer = 0;
      if (&region.getBlock(entry.pos).getBlockType() != type) {
        if (&region.getExtraBlock(entry.pos).getBlockType() != type)
          continue;
        layer = 1;
      }
      auto const due = entry.tick.tickID;
      auto const delay = due > now ? std::min<std::uint64_t>(due - now, 1 << 24)
                                   : std::uint64_t{1};
      out.waits.push_back({cellOf(box, entry.pos.x, entry.pos.y, entry.pos.z),
                           static_cast<std::int32_t>(delay),
                           entry.priorityOffset, layer});
    }
  });
  return out;
}

std::string encode(Memory const &memory) {
  CompoundTag root;
  root["version"] = kVersion;
  root["phase"] = memory.phase;
  root["components"] = pack(memory.rows, kRow);
  root["ticks"] = pack(memory.waits, kWait);
  return root.toBinaryNbt(/*isLittleEndian*/ true);
}

std::optional<Memory> decode(std::string_view bytes, std::int64_t cells) {
  auto root = CompoundTag::fromBinaryNbt(bytes, /*isLittleEndian*/ true);
  if (!root || !root->contains("version", Tag::Int))
    return {};
  auto const version = root->at("version").get<IntTag>().data;
  if (version < 1 || version > kVersion)
    return {};
  Memory out;
  if (root->contains("phase", Tag::Int))
    out.phase = root->at("phase").get<IntTag>().data;
  if (!unpack(*root, "components", cells, kRow, out.rows) ||
      !unpack(*root, "ticks", cells, kWait, out.waits) ||
      std::cmp_greater(out.rows.size(), cells) ||
      std::cmp_greater(out.waits.size(), cells * 4))
    return {};
  if (version == 1)
    for (auto &row : out.rows)
      if (row.kind == Pulse)
        row.a = row.strength;
      else if (row.kind == Torch || row.kind == Repeater ||
               row.kind == Comparator)
        row.c = row.strength;
  if (root->contains("torches", Tag::IntArray))
    for (auto packed : root->at("torches").get<IntArrayTag>()) {
      auto const cell = static_cast<std::int32_t>(
          static_cast<std::uint32_t>(packed) >> 6);
      auto const count = static_cast<std::uint32_t>(packed) & 63;
      // 0 is an ordinary unlit torch, 17 to 33 one that burnt out.
      if (cell >= cells || (count && (count < 17 || count > 33)))
        return {};
      out.torches.emplace(cell, static_cast<std::int32_t>(count));
    }
  return out;
}

Applied apply(BlockSource &region, Box const &box, Memory const &memory,
              void const *ctx, EntityOf entity) {
  Applied done;
  auto *graph = graphOf(region);
  if (!graph)
    return done;
  if (!memory.rows.empty()) {
    for (Row row : memory.rows) {
      auto it = graph->mAllComponents.find(posOf(box, row.cell));
      if (it == graph->mAllComponents.end() || !it->second ||
          kindOf(*it->second) != row.kind) {
        ++done.missing;
        continue;
      }
      fields(Loader{row}, *it->second, row.kind);
      ++done.restored;
    }
    return done;
  }
  derive(region, box, memory, ctx, entity, done);
  return done;
}

void applyWaits(BlockSource &region, Box const &box, Memory const &memory) {
  box.eachChunk([&](updates::Chunk at) {
    auto *chunk = region.getChunk(at.x, at.z);
    if (!chunk || !chunk->mTickQueue.get())
      return;
    auto &queue = chunk->getTickQueue().mNextTickQueue.get();
    if (std::erase_if(queue.mC, [&](auto const &tick) {
          return inside(box, tick.mData.pos);
        }))
      queue.resort();
  });
  // Among ticks due together the queue goes by priority and then by chance. A
  // step in priority keeps them in the order they were saved in.
  std::map<std::array<std::int32_t, 3>, std::int32_t> last;
  for (auto const &wait : memory.waits) {
    auto const pos = posOf(box, wait.cell);
    auto const &block =
        wait.layer ? region.getExtraBlock(pos) : region.getBlock(pos);
    if (block.getTypeName() == "minecraft:air")
      continue;
    auto const delay = std::max(wait.delay, 1);
    auto [it, first] = last.try_emplace({pos.x >> 4, pos.z >> 4, delay},
                                        wait.priority);
    if (!first)
      it->second = std::max(it->second + 1, wait.priority);
    region.addToTickingQueue(pos, block, delay, it->second);
  }
}
} // namespace pier::circuits
