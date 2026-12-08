#include "pier/dimensions/gen/structure_loot.h"

#include "ll/api/utils/HashUtils.h"
#include "mc/deps/nbt/CompoundTagVariant.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/BlockType.h"
#include "mc/world/level/block/actor/ChestBlockActor.h"
#include "mc/world/level/storage/loot/LootTable.h"
#include "mc/world/level/storage/loot/LootTables.h"

#include <charconv>
#include <stdexcept>

namespace pier::dimensions {
namespace {
using ll::hash_utils::doHash;
using ll::hash_utils::HashCombiner;

constexpr uint64_t withName(uint64_t seed, std::string_view name) {
  return HashCombiner{seed}.add(doHash(name));
}

constexpr int positionSeed(uint64_t salt, int x, int y, int z) {
  auto bits = HashCombiner{salt}
                  .add(uint32_t(x))
                  .add(uint32_t(y))
                  .add(uint32_t(z))
                  .hash();
  auto seed = static_cast<int>((bits ^ (bits >> 32)) & 0x7fffffff);
  // Zero asks Bedrock to choose its own seed.
  return seed ? seed : 1;
}
// Pin the seed format across SDK updates, including negative positions and high
// world-seed bits.
static_assert(positionSeed(withName(withName(0, "test:a"),
                                    "loot_tables/test/box.json"),
                           -104, 57, 8) == 1485908696);
static_assert(positionSeed(withName(withName(1ULL << 40, "test:a"),
                                    "loot_tables/test/box.json"),
                           24, 57, 8) == 607961226);
} // namespace

StructureLootReader::StructureLootReader(Level &level, int64_t seed,
                                         std::string_view dimension)
    : level(level),
      dimensionSalt(withName(static_cast<uint64_t>(seed), dimension)) {}

std::vector<StructureChest> StructureLootReader::extract(CompoundTag &model,
                                                         BlockPos size) {
  std::vector<StructureChest> chests;
  auto &body = model.at("structure").get<CompoundTag>();
  auto &palette =
      body.at("palette").get<CompoundTag>().at("default").get<CompoundTag>();
  if (!palette.contains("block_position_data"))
    return chests;
  auto const &blocks =
      body.at("block_indices").get<ListTag>()[0].get<ListTag>();
  auto const &states = palette.at("block_palette").get<ListTag>();
  for (auto &[key, entry] :
       palette.at("block_position_data").get<CompoundTag>()) {
    if (!entry.contains("block_entity_data", Tag::Compound))
      continue;
    auto &actor =
        entry.get<CompoundTag>().at("block_entity_data").get<CompoundTag>();
    if (!actor.contains("LootTable") || !actor.contains("id", Tag::String) ||
        static_cast<std::string_view>(actor.at("id")) != "Chest")
      continue;
    if (actor.contains("LootTableSeed")) {
      if (!actor.contains("LootTableSeed", Tag::Int))
        throw std::invalid_argument("chest LootTableSeed must be an int");
      continue;
    }
    if (!actor.contains("LootTable", Tag::String) ||
        (actor.contains("Items") &&
         (!actor.contains("Items", Tag::List) ||
          !actor.at("Items").get<ListTag>().empty())))
      throw std::invalid_argument(
          "seeded chest needs a LootTable string and no preset items");
    int i;
    auto [end, ec] = std::from_chars(key.data(), key.data() + key.size(), i);
    if (ec != std::errc{} || end != key.data() + key.size() || i < 0 ||
        size_t(i) >= blocks.size() || key != std::to_string(i))
      throw std::invalid_argument("invalid seeded chest palette position: " +
                                  key);
    int state = static_cast<int>(blocks[i]);
    auto block =
        state >= 0 ? Block::tryGetFromRegistry(states[state].get<CompoundTag>())
                   : nullptr;
    if (!block ||
        block->getBlockType().mBlockEntityType != BlockActorType::Chest)
      throw std::invalid_argument("seeded loot at palette position " + key +
                                  " is not on a chest");
    std::string table{static_cast<std::string_view>(actor.at("LootTable"))};
    if (resolved.insert(table).second) {
      auto *packs = level.getServerResourcePackManager();
      auto *native = packs && !table.empty()
                         ? level.getLootTables().lookupByName(table, *packs)
                         : nullptr;
      if (!native || native->mPools->empty())
        throw std::invalid_argument("no loaded loot table with pools: " +
                                    table);
    }
    auto salt = withName(dimensionSalt, table);
    chests.push_back({{i / size.z / size.y, (i / size.z) % size.y, i % size.z},
                      std::move(table),
                      salt});
    actor.erase("LootTable");
  }
  return chests;
}

bool StructureChest::bind(BlockSource &region, BlockPos tileOrigin) const {
  auto pos = tileOrigin + offset;
  auto *actor = region.getBlockEntity(pos);
  if (!actor || actor->getType() != BlockActorType::Chest)
    return false;
  auto &chest = static_cast<ChestBlockActor &>(*actor);
  chest.setLootTable(table, positionSeed(salt, pos.x, pos.y, pos.z));
  chest.setChanged();
  return true;
}
} // namespace pier::dimensions
