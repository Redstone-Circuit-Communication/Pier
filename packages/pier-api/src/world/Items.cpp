/** world/Items.cpp: items as value objects.
 *
 * An item crosses the boundary as the SNBT form of ItemStack::save. Every call
 * rebuilds a temporary ItemStack through ItemStack::fromTag, queries or
 * modifies it, and a transforming operation serializes it back the same way. No
 * ownership crosses the boundary. */
#include "WorldSnapshot.h"
#ifndef PIER_BUILD_CLIENT
#include <charconv>
#include "mc/world/item/enchanting/EnchantUtils.h"
#include "mc/world/item/enchanting/ItemEnchants.h"
#endif
#include <string>
#include <vector>

#include "mc/deps/core/math/Color.h"
#include "mc/deps/core/string/HashedString.h"
#include "mc/deps/nbt/CompoundTag.h"
#include "mc/safety/RedactableString.h"
#include "mc/world/item/Item.h"
#include "mc/world/item/ItemDescriptor.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/level/block/BlockType.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
bool api_item_get_num(PierStr itemSnbt, int32_t prop, double *out) {
  PIER_API_GUARD_BEGIN
  auto item = bridge::itemFromSnbt(sv(itemSnbt));
  if (!item || !out)
    return false;
  switch (prop) {
  case PIER_IPROP_COUNT:
    *out = static_cast<double>(item->mCount);
    return true;
  case PIER_IPROP_MAX_STACK_SIZE:
    *out = static_cast<double>(item->getMaxStackSize());
    return true;
  case PIER_IPROP_AUX_VALUE:
    *out = static_cast<double>(item->getAuxValue());
    return true;
  case PIER_IPROP_ID:
    *out = static_cast<double>(item->getId());
    return true;
  case PIER_IPROP_DAMAGE:
    *out = static_cast<double>(item->getDamageValue());
    return true;
  case PIER_IPROP_IS_NULL:
    *out = item->isNull() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_IS_BLOCK:
    // isBlock asked whether the stack resolved to a block, which is the
    // pointer it kept.
    *out = item->mBlock != nullptr ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_IS_ENCHANTED:
    *out = item->isEnchanted() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_IS_ARMOR:
    *out = item->isArmorItem() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_IS_DAMAGEABLE:
    *out = item->isDamageableItem() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_IS_DAMAGED:
    *out = item->isDamaged() ? 1.0 : 0.0;
    return true;
  /*  Appended: item gap fills  */
  case PIER_IPROP_MAX_DAMAGE:
    // The accessors below moved off ItemStackBase and are on Item, which
    // mItem points at. A stack whose item is gone answers nothing rather
    // than a zero that reads like a real durability.
    if (!item->mItem)
      return false;
    *out = static_cast<double>(item->mItem->getMaxDamage());
    return true;
  case PIER_IPROP_IS_UNBREAKABLE:
    *out = item->mUserData && item->mUserData->contains("Unbreakable", Tag::Byte) &&
           static_cast<bool>(item->mUserData->at("Unbreakable"));
    return true;
  case PIER_IPROP_HAS_DURABILITY:
    *out = item->mItem && item->mItem->getMaxDamage() > 0;
    return true;
  case PIER_IPROP_IS_POTION:
    *out = item->isPotionItem() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_IS_THROWABLE:
    *out = item->mItem && item->mItem->isThrowable();
    return true;
  case PIER_IPROP_IS_FIRE_RESISTANT:
    *out = item->mItem && item->mItem->mFireResistant;
    return true;
  case PIER_IPROP_ATTACK_DAMAGE:
    if (!item->mItem)
      return false;
    *out = static_cast<double>(item->mItem->getAttackDamage());
    return true;
  case PIER_IPROP_REPAIR_COST:
    *out = static_cast<double>(item->getBaseRepairCost());
    return true;
  case PIER_IPROP_ENCHANT_VALUE:
    if (!item->mItem)
      return false;
    *out = static_cast<double>(item->mItem->getEnchantValue());
    return true;
  case PIER_IPROP_IS_STACKABLE:
    *out = item->isStackable() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_IS_MUSIC_DISC:
    *out = item->mItem && item->mItem->isMusicDisk();
    return true;
  case PIER_IPROP_IS_OFFHAND:
    *out = item->mItem && item->mItem->mAllowOffhand == Item::OffhandAllowed::Yes;
    return true;
  case PIER_IPROP_USE_DURATION:
    if (!item->mItem)
      return false;
    *out = static_cast<double>(item->mItem->getMaxUseDuration(nullptr));
    return true;
  case PIER_IPROP_IS_GLINT:
    if (!item->mItem)
      return false;
    *out = item->mItem->isGlint(*item) ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_IS_BUNDLE: {
    static HashedString const component{"minecraft:bundle_interaction"};
    *out = item->mItem && item->mItem->getComponent(component) != nullptr;
    return true;
  }
  case PIER_IPROP_HAS_USER_DATA:
    // hasUserData read exactly this pointer.
    *out = item->mUserData ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_IS_FOOD:
    if (!item->mItem)
      return false;
    *out = item->mItem->isFood() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_IS_DYEABLE:
    if (!item->mItem)
      return false;
    *out = item->mItem->isDyeable() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_IS_HAND_EQUIPPED:
    if (!item->mItem)
      return false;
    *out = item->mItem->isHandEquipped() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_IS_LIQUID_CLIP:
    if (!item->mItem)
      return false;
    *out = item->mItem->isLiquidClipItem() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_IS_STACKED_BY_DATA:
    if (!item->mItem)
      return false;
    *out = item->mItem->isStackedByData() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_COOLDOWN_DURATION:
    if (!item->mItem)
      return false;
    *out = static_cast<double>(item->mItem->getCooldownDuration());
    return true;
  case PIER_IPROP_IS_COMPONENT_BASED:
    if (!item->mItem)
      return false;
    *out = item->mItem->isComponentBased() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_IS_HUMANOID_ARMOR:
    if (!item->mItem)
      return false;
    *out = item->mItem->isHumanoidArmor() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_ARMOR_VALUE:
    if (!item->mItem)
      return false;
    *out = static_cast<double>(item->mItem->getArmorValue());
    return true;
  case PIER_IPROP_CAN_BE_DEPLETED:
    if (!item->mItem)
      return false;
    *out = item->mItem->canBeDepleted() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_IS_USEABLE:
    if (!item->mItem)
      return false;
    *out = item->mItem->isUseable() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_CAN_DESTROY_IN_CREATIVE:
    if (!item->mItem)
      return false;
    *out = item->mItem->canDestroyInCreative() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_SHOWS_DURABILITY_IN_CREATIVE:
    if (!item->mItem)
      return false;
    *out = item->mItem->showsDurabilityInCreative() ? 1.0 : 0.0;
    return true;
  case PIER_IPROP_HAS_CUSTOM_NAME:
    if (!item->mItem)
      return false;
    *out = item->mItem->hasCustomHoverName(*item) ? 1.0 : 0.0;
    return true;
  default:
    return false;
  }
  PIER_API_GUARD_END
}

bool api_item_get_str(PierStr itemSnbt, int32_t prop, void *ctx,
                      PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto item = bridge::itemFromSnbt(sv(itemSnbt));
  if (!item || !sink)
    return false;
  switch (prop) {
  case PIER_ISTR_TYPE_NAME:
    sink(ctx, ps(item->getTypeName()));
    return true;
  case PIER_ISTR_NAME:
    sink(ctx, ps(item->getName()));
    return true;
  case PIER_ISTR_CUSTOM_NAME:
    sink(ctx, ps(item->getCustomName()));
    return true;
  case PIER_ISTR_RAW_NAME_ID:
    sink(ctx, ps(item->getRawNameId()));
    return true;
  /*  Appended  */
  case PIER_ISTR_LORE: {
    auto const &lore = item->getCustomLore();
    std::string out = "[";
    for (size_t i = 0; i < lore.size(); ++i) {
      if (i > 0)
        out += ",";
      out += "\"" + snbtEscape(lore[i]) + "\"";
    }
    out += "]";
    sink(ctx, ps(out));
    return true;
  }
  case PIER_ISTR_CAN_DESTROY:
  case PIER_ISTR_CAN_PLACE_ON: {
    auto const &list = prop == PIER_ISTR_CAN_DESTROY ? item->mCanDestroy : item->mCanPlaceOn;
    std::string out = "[";
    for (auto const *block : list) {
      if (!block)
        continue;
      if (out.size() > 1)
        out += ',';
      out += "\"" + snbtEscape(block->mNameInfo->mFullName->getString()) + "\"";
    }
    out += ']';
    sink(ctx, ps(out));
    return true;
  }
  case PIER_ISTR_USER_DATA: {
    // getUserData is inlined away; mUserData is the pointer it handed back.
    auto *ud = item->mUserData.get();
    if (!ud) {
      sink(ctx, ps(std::string_view{"{}"}));
      return true;
    }
    sink(ctx, ps(wireSnbt(*ud)));
    return true;
  }
  case PIER_ISTR_HOVER_NAME:
    // getHoverName() sits behind #ifdef LL_PLAT_C, so getName() is
    // used. On the server it returns the same display string, since a
    // custom name takes precedence inside getName().
    sink(ctx, ps(item->getName()));
    return true;
  case PIER_ISTR_EFFECT_NAME:
    if (!item->mItem)
      return false;
    sink(ctx, ps(item->mItem->buildEffectDescriptionName(*item, false)));
    return true;
  case PIER_ISTR_COLOR: {
    // ItemStackBase::getColor is inlined away. The Item override survives
    // and takes the two things the stack version passed it.
    if (!item->mItem)
      return false;
    auto const desc = item->getDescriptor();
    auto color = item->mItem->getColor(item->mUserData.get(), desc);
    std::string snbt = "{r:" + snbtDouble(color.r);
    snbt += ",g:" + snbtDouble(color.g);
    snbt += ",b:" + snbtDouble(color.b) + "}";
    sink(ctx, ps(snbt));
    return true;
  }
  default:
    return false;
  }
  PIER_API_GUARD_END
}

#ifndef PIER_BUILD_CLIENT
Enchant const *enchantById(int64_t id) {
  auto const &registry = Enchant::mEnchants();
  return id >= 0 && static_cast<size_t>(id) < registry.size()
             ? registry[id].get()
             : nullptr;
}

Enchant const *resolveEnchant(std::string_view name) {
  if (name.empty())
    return nullptr;
  int id;
  auto [end, ec] = std::from_chars(name.data(), name.data() + name.size(), id);
  if (ec == std::errc{} && end == name.data() + name.size())
    return enchantById(id);
  if (name.starts_with("minecraft:"))
    name.remove_prefix(sizeof("minecraft:") - 1);
  return Enchant::getEnchantFromName(HashedString{name});
}

bool applyEnchant(ItemStack &item, Enchant const &enchant, int64_t level) {
  if (level < 1 || level > enchant.getMaxLevel())
    return false;
  EnchantmentInstance instance{};
  instance.mEnchantType = enchant.mEnchantType;
  instance.mLevel = static_cast<int>(level);
  return EnchantUtils::applyEnchant(item, instance, false);
}

bool editEnchant(ItemStack &item, std::string_view spec) {
  auto colon = spec.rfind(':');
  if (colon == spec.npos)
    return false;
  int level;
  auto [end, ec] = std::from_chars(spec.data() + colon + 1,
                                   spec.data() + spec.size(), level);
  auto *enchant = resolveEnchant(spec.substr(0, colon));
  if (ec != std::errc{} || end != spec.data() + spec.size() || !enchant)
    return false;
  if (level != 0)
    return applyEnchant(item, *enchant, level);

  auto current = item.constructItemEnchantsFromUserData();
  auto slots = current.getEnchantInstances();
  bool any = false;
  for (auto &slot : slots) {
    std::erase_if(slot, [&](auto const &e) {
      return e.mEnchantType == enchant->mEnchantType;
    });
    any |= !slot.empty();
  }
  if (any) {
    current.setEnchantInstances(std::move(slots));
    item.saveEnchantsToUserData(current);
  } else {
    (void)item.removeEnchants();
  }
  return true;
}

bool api_item_set_enchants(PierStr itemSnbt, PierStr enchantsSnbt, void *ctx,
                           PierStrSink out) {
  PIER_API_GUARD_BEGIN
  auto item = bridge::itemFromSnbt(sv(itemSnbt));
  if (!out || !item || item->isNull())
    return false;
  size_t used = 0;
  auto list = CompoundTagVariant::parse(sv(enchantsSnbt), used);
  if (!list || used != enchantsSnbt.len || !list->is_array())
    return false;
  (void)item->removeEnchants();
  for (auto const &entry : list->get<ListTag>()) {
    if (!entry.is_object())
      return false;
    auto const &fields = entry.get<CompoundTag>();
    if (!fields.contains("id") || !fields.contains("level"))
      return false;
    auto const &id = fields.at("id");
    auto const &level = fields.at("level");
    Enchant const *enchant = nullptr;
    if (id.is_string())
      enchant = resolveEnchant(id.get<StringTag>());
    else if (id.is_number_integer())
      enchant = enchantById(id.get<int64_t>());
    if (!enchant || !level.is_number_integer() ||
        EnchantUtils::hasEnchant(enchant->mEnchantType, *item) ||
        !applyEnchant(*item, *enchant, level.get<int64_t>()))
      return false;
  }
  out(ctx, ps(bridge::itemToSnbt(*item)));
  return true;
  PIER_API_GUARD_END
}
#endif

bool api_item_transform(PierStr itemSnbt, int32_t op, PierStr sarg, double narg,
                        void *ctx, PierStrSink out) {
  PIER_API_GUARD_BEGIN
  auto item = bridge::itemFromSnbt(sv(itemSnbt));
  if (!item || !out)
    return false;
  switch (op) {
  case PIER_IOP_SET_CUSTOM_NAME:
    item->setCustomName(
        // The two-argument constructor is inlined away. The one that
        // survives takes the unredacted string, which is what a null
        // redacted string meant.
        ::Bedrock::Safety::RedactableString{toString(sarg)});
    break;
  case PIER_IOP_SET_DAMAGE:
    item->setDamageValue(static_cast<short>(narg));
    break;
  case PIER_IOP_SET_COUNT: {
    int count = static_cast<int>(narg);
    if (count < 0 || count > 255)
      return false;
    item->mCount = static_cast<unsigned char>(count);
    break;
  }
  case PIER_IOP_SET_LORE: {
    // The ABI accepts the caller's SNBT list directly. CompoundTag::fromSnbt
    // needs a compound root, so wrap the list under a temporary key before
    // reading its string elements.
    std::string wrapped = "{lore:" + toString(sarg) + "}";
    auto tag = CompoundTag::fromSnbt(wrapped);
    if (!tag || !tag->contains("lore") || !tag->at("lore").is_array())
      return false;
    std::vector<std::string> lore;
    for (auto const &p : tag->at("lore").get<ListTag>()) {
      if (!p || p->getId() != Tag::Type::String)
        continue;
      lore.emplace_back(
          static_cast<std::string const &>(static_cast<StringTag const &>(*p)));
    }
    item->setCustomLore(lore);
    break;
  }
  /*  Appended  */
  case PIER_IOP_SET_UNBREAKABLE:
    item->setUnbreakable(narg != 0.0);
    break;
  case PIER_IOP_HURT_AND_BREAK:
    item->hurtAndBreak(static_cast<int>(narg), nullptr);
    break;
  case PIER_IOP_SET_REPAIR_COST:
    item->setRepairCost(static_cast<int>(narg));
    break;
  case PIER_IOP_ADD_ENCHANT:
#ifndef PIER_BUILD_CLIENT
    if (!editEnchant(*item, sv(sarg)))
      return false;
    break;
#else
    return false;
#endif
  case PIER_IOP_REMOVE_ENCHANTS:
    (void)item->removeEnchants();
    break;
  case PIER_IOP_CLEAR_LORE:
    item->setCustomLore({});
    break;
  case PIER_IOP_RESET_NAME:
    item->resetHoverName();
    break;
  case PIER_IOP_SET_CAN_DESTROY:
  case PIER_IOP_SET_CAN_PLACE_ON: {
#ifndef PIER_BUILD_CLIENT
    size_t used = 0;
    auto names = CompoundTagVariant::parse(sv(sarg), used);
    if (!names || used != sarg.len || !names->is_array())
      return false;
    auto &blocks =
        op == PIER_IOP_SET_CAN_DESTROY ? item->mCanDestroy : item->mCanPlaceOn;
    blocks.clear();
    // Vanilla can expand one legacy name into several block types. Only a
    // snapshot is serialized here; a live stack reconstructs its hashes when
    // the snapshot loads.
    for (auto const &name : names->get<ListTag>()) {
      if (!name.is_string() ||
          !ItemStackBase::_loadBlocksForCanPlaceOnCanDestroy(
              blocks, name.get<StringTag>()))
        return false;
    }
    break;
#else
    return false;
#endif
  }
  default:
    return false;
  }
  out(ctx, ps(bridge::itemToSnbt(*item)));
  return true;
  PIER_API_GUARD_END
}

bool api_item_mining_speed(PierStr tool,PierStr context,int32_t dim,int32_t x,int32_t y,int32_t z,float *speed) {
  PIER_API_GUARD_BEGIN
  auto *region=bridge::blockSourceOf(dim, bridge::serverLevelReady()); BlockPos pos{x,y,z};
  if(!speed||!region||!snapshot::loadedChunk(*region,ChunkPos(pos))) return false;
  auto item=bridge::itemFromSnbt(sv(tool)); auto stack=bridge::itemFromSnbt(sv(context));
  if(!item||!item->mItem.get()||!stack) return false;
  *speed=item->mItem.get()->getDestroySpeed(*stack,region->getBlock(pos));return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.item_get_num = &api_item_get_num;
  api.item_get_str = &api_item_get_str;
  api.item_transform = &api_item_transform;
  api.item_mining_speed = &api_item_mining_speed;
#ifndef PIER_BUILD_CLIENT
  api.item_set_enchants = &api_item_set_enchants;
#endif
}

spi::SlotPackReg reg{{"items", &fill}};
} // namespace
} // namespace pier::api_impl
