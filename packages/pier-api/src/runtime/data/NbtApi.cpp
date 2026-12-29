/** Binary NBT codecs and chat display of live tags. */
#include <string>
#include <string_view>

#include "mc/deps/nbt/CompoundTagVariant.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/item/SaveContextFactory.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/actor/BlockActor.h"
#include "mc/world/level/dimension/Dimension.h"
#include "nlohmann/json.hpp"
#include "pier/api/bridge.h"

#include "sdk/abi.h"

#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
bool api_nbt_snbt_to_binary(PierStr snbt, int32_t fmt, void *ctx,
                            PierBytesSink sink) {
  PIER_API_GUARD_BEGIN
  auto tag = CompoundTag::fromSnbt(sv(snbt));
  if (!tag)
    return false;
  std::string bytes;
  if (fmt == 1) {
    bytes = tag->toNetworkNbt();
  } else {
    bytes = tag->toBinaryNbt(/*isLittleEndian*/ true);
  }
  sink(ctx, reinterpret_cast<uint8_t const *>(bytes.data()), bytes.size());
  return true;
  PIER_API_GUARD_END
}

bool api_nbt_binary_to_snbt(uint8_t const *data, size_t len, int32_t fmt,
                            void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  if (!sink || !data)
    return false;
  std::string_view view{reinterpret_cast<char const *>(data), len};
  if (fmt == 1) {
    auto tag = CompoundTag::fromNetworkNbt(std::string{view});
    if (!tag)
      return false;
    sink(ctx, ps(wireSnbt(*tag)));
    return true;
  }
  auto tag = CompoundTag::fromBinaryNbt(view, /*isLittleEndian*/ true);
  if (!tag)
    return false;
  sink(ctx, ps(wireSnbt(*tag)));
  return true;
  PIER_API_GUARD_END
}

bool displayTag(Tag const &root, nlohmann::json const &path, void *ctx,
                PierStrSink sink) {
  auto const *tag = &root;
  for (auto const &part : path) {
    if (part.is_string() && tag->getId() == Tag::Compound) {
      auto const &fields = tag->as<CompoundTag>().mTags;
      auto it = fields.find(part.get_ref<std::string const &>());
      if (it == fields.end())
        return false;
      tag = &it->second.get();
    } else if (part.is_number_unsigned() && tag->getId() == Tag::List) {
      auto const &list = tag->as<ListTag>();
      auto index = part.get<uint64_t>();
      if (index >= list.size() || !list[index])
        return false;
      tag = list[index].get();
    } else {
      return false;
    }
  }
  sink(ctx, ps(tag->toSnbt(SnbtFormat::PrettyChatPrint)));
  return true;
}

bool api_nbt_display(int32_t source, PierActorId id, int32_t dim, int32_t x,
                     int32_t y, int32_t z, PierStr route, void *ctx,
                     PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  if (!sink || !route.ptr || !route.len)
    return false;
  auto path = nlohmann::json::parse(sv(route), nullptr, false);
  auto *level = bridge::serverLevelReady();
  if (!path.is_array() || !level)
    return false;
  CompoundTag saved;
  if (source == 0 || source == 1) {
    auto dimension = bridge::loadedDimension(dim, level);
    if (!dimension)
      return false;
    auto &region = dimension->getBlockSourceFromMainChunkSource();
    BlockPos pos{x, y, z};
    if (!region.getChunkAt(pos))
      return false;
    if (source == 0)
      return displayTag(region.getBlock(pos).mSerializationId.get(), path, ctx,
                        sink);
    auto *entity = region.getBlockEntity(pos);
    if (!entity ||
        !entity->save(saved, *SaveContextFactory::createCloneSaveContext()))
      return false;
  } else {
    auto *actor = bridge::resolveActor(id, level);
    if (!actor)
      return false;
    if (source == 3 && actor->isPlayer()) {
      auto item = static_cast<Player *>(actor)->getSelectedItem().save(
          *SaveContextFactory::createCloneSaveContext());
      return item && displayTag(*item, path, ctx, sink);
    }
    if (source != 2 || !actor->save(saved))
      return false;
  }
  return displayTag(saved, path, ctx, sink);
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.nbt_display = &api_nbt_display;
  api.nbt_snbt_to_binary = &api_nbt_snbt_to_binary;
  api.nbt_binary_to_snbt = &api_nbt_binary_to_snbt;
}

[[maybe_unused]] spi::SlotPackReg reg{{"nbt", &fill}};
} // namespace
} // namespace pier::api_impl
