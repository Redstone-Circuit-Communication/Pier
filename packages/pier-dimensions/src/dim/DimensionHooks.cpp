/** dim/DimensionHooks.cpp: the engine hooks behind custom dimensions: resolving
 * an id or a name, loading a player saved in one, and building one on first
 * use. */
/** CustomDimensionManager.cpp owns custom dimension registration.
 * Registration uses the engine NameIdStore, installs the factory first, and
 * reads ids back from native registration so saved dimensions keep their ids.
 * Invalid config data or failed registration must not leave a saved id behind;
 * the engine's Undefined() sentinel remains reserved.
 */
#include "pier/dimensions/dim/custom_dimension_manager.h"

#include <algorithm>
#include <atomic>
#include <functional>
#include <limits>
#include <mutex>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>

#include "ll/api/command/CommandRegistrar.h"
#include "ll/api/event/EventBus.h"
#include "ll/api/event/server/ServerStoppingEvent.h"
#include "ll/api/memory/Hook.h"
#include "ll/api/memory/Memory.h"
#include "ll/api/service/Bedrock.h"
#include "pier/support/player_save_read.h"

#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/game_refs/WeakRef.h"
#include "mc/server/DedicatedServer.h"
#include "mc/server/PropertiesSettings.h"
#include "mc/util/BidirectionalUnorderedMap.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/level/ChangeDimensionRequest.h"
#include "mc/world/level/DimensionManager.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/biome/registry/BiomeRegistry.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/dimension/DimensionIdType.h"
#include "mc/world/level/dimension/DimensionRegistry.h"
#include "mc/world/level/dimension/DimensionType.h"
#include "mc/world/level/dimension/VanillaDimensions.h"
#include "mc/world/level/storage/LevelStorage.h"

#include "pier/dimensions/base/native_dimensions.h"
#include "pier/dimensions/dim/chunk_trace.h"
#include "pier/dimensions/dim/custom_dimension_config.h"
#include "pier/dimensions/dim/dimension_height.h"
#include "pier/dimensions/dim/dimension_rules.h"
#include "pier/dimensions/gen/supplied_generator.h"
#include "pier/dimensions/spawn/native_spawning.h"
#include "pier/dimensions/spec/dimension_spec.h"

#include "pier/support/i18n.h"
#include "pier/support/log.h"

#include "dimension_hooks.h"

namespace pier::dimensions {
namespace hook_list {
using ll::memory::HookPriority;

/**
 * Cross-dimension coordinate conversion. The engine computes the ratio between
 * the vanilla dimensions itself, overworld to nether being 1:8. As soon as one
 * end is a custom dimension the coordinate is carried over unchanged, because a
 * custom dimension has no ratio to the overworld and any conversion would be a
 * guess.
 */
LL_TYPE_STATIC_HOOK(VanillaDimensionsConvertPointHook, HookPriority::Normal,
                    VanillaDimensions,
                    VanillaDimensions::convertPointBetweenDimensions, bool,
                    Vec3 const &oldPos, Vec3 &toPos, DimensionType oldDim,
                    DimensionType toDim, DimensionConversionData const &data) {
  if (oldDim <= 2 && toDim <= 2)
    return origin(oldPos, toPos, oldDim, toDim, data);
  toPos = oldPos;
  return true;
};

/*
 * fromSerializedInt takes exactly one hook.
 * Upstream MoreDimensions hooks it twice, as ...Hook and ...HookI, because the
 * BDS generation it targets really does have two overloads with the same
 * mangled shape. The 26.20 SDK has one hookable overload,
 * `Bedrock::Result<DimensionType>(Bedrock::Result<int>&&)`. The other,
 * `DimensionType fromSerializedInt(int)`, is MCFOLD: the linker folded it into
 * a byte-identical function body elsewhere, so hooking it detours a pile of
 * unrelated functions.
 * Registering the hookable one twice makes the second detour trampoline into
 * the first, and `origin()` stops meaning what the code assumes.
 */
LL_TYPE_STATIC_HOOK(VanillaDimensionsFromSerializedIntHook,
                    HookPriority::Normal, VanillaDimensions,
                    VanillaDimensions::fromSerializedInt,
                    Bedrock::Result<DimensionType>,
                    Bedrock::Result<int> &&dim) {
  // *dim is never taken unconditionally: a Bedrock::Result may hold an error
  // and dereferencing it is undefined behavior, so one bad field in a save
  // would crash the server here. 0, 1 and 2 must go to origin, otherwise this
  // takes over deserialization of the vanilla dimensions too. The test is the
  // engine NameIdStore, of which this package's ledger is a mirror, while
  // DimensionMap serves only as the fallback mirror for fromString and
  // dimensionSelector.
  if (!dim)
    return origin(std::move(dim));

  int const value = *dim;
  if (value >= 0 && value <= 2)
    return origin(std::move(dim));

  if (!dimensionNameOf(value).empty())
    return DimensionType{value};
  if (VanillaDimensions::DimensionMap().mLeft.contains(DimensionType{value})) {
    return DimensionType{value};
  }
  return VanillaDimensions::Undefined();
};

/**
 * When the dimension a player last left from is not registered this time,
 * because the config was deleted or registration failed, the Y is pushed to the
 * sentinel so the engine finds a new landing spot instead of placing the player
 * in a dimension that does not exist.
 */
LL_TYPE_INSTANCE_HOOK(LevelStorageLoadServerPlayerDataHook,
                      HookPriority::Normal, LevelStorage,
                      &LevelStorage::loadServerPlayerData,
                      std::unique_ptr<class CompoundTag>, Player const &client,
                      bool isXboxLive) {
  if (PlayerSaveRead::active(client))
    return origin(client, isXboxLive);
  noteClientSession(client.getOrCreateUniqueID().rawID);

  auto result = origin(client, isXboxLive);
  if (!result)
    return result;

  if (!result->contains("DimensionId"))
    return result;
  if (!result->contains("Pos"))
    return result;

  int savedDim = 0;
  try {
    savedDim = static_cast<int>(result->at("DimensionId"));
  } catch (...) {
    // An unreadable dimension number is treated as a save that said nothing
    // about a dimension: returned unchanged so the engine follows its own
    // default flow. Assuming the overworld here is exactly the kind of
    // filled-in default contract §5.1 rejects.
    return result;
  }

  // The same test as fromSerializedInt: the engine ledger first, DimensionMap
  // only as a fallback, and the three vanilla dimensions pass straight
  // through.
  bool const known =
      (savedDim >= 0 && savedDim <= 2) || !dimensionNameOf(savedDim).empty() ||
      VanillaDimensions::DimensionMap().mLeft.contains(DimensionType{savedDim});
  if (!known) {
    hostLogger().warn("[dim] {}",
                      pier::trf("dim.custom_dimension_manager.1", savedDim));
    result->at("Pos")[1] = FloatTag{0x7fff};
  }
  return result;
}

/*
 * LL_AUTO_* installs itself during static initialization, which is what is
 * wanted here because the server loop starts long before any dimension
 * registration. It must therefore not also appear in the HookRegistrar below:
 * listing it in both places installs the detour twice and the reference count
 * never returns to zero on unhook.
 *
 * The detour used to sit on `initializeHttp`, which is inlined away in 26.32.
 * `runDedicatedServerLoop` takes the same PropertiesSettings and is the call
 * that every initialize step runs under, so the flag is cleared before anything
 * reads it, as before. It is entered once per process.
 */
LL_AUTO_TYPE_INSTANCE_HOOK(
    PropertiesSettingsClientSideGenHook, HookPriority::Normal, DedicatedServer,
    &DedicatedServer::runDedicatedServerLoop, ::ServerExitCode,
    ::Core::FilePathManager &filePathManager,
    ::PropertiesSettings const &properties, ::LevelSettings &settings,
    ::AllowListFile &userAllowList, ::EditorAllowList &userEditorAllowList,
    ::std::unique_ptr<::PermissionsFile> &permissionsFile,
    ::std::optional<::PacketGroupDefinition::PacketGroupBuilder>
        packetGroupBuilder,
    ::Bedrock::ActivationArguments const &args, ::TestConfig &testConfig) {
  const_cast<PropertiesSettings &>(properties).mClientSideGenerationEnabled =
      false;
  return origin(filePathManager, properties, settings, userAllowList,
                userEditorAllowList, permissionsFile,
                std::move(packetGroupBuilder), args, testConfig);
}

/*
 * Dimension resolution, the half of registration the engine cannot do for a
 * dimension that came from no resource pack.
 *
 * getOrCreateDimension maps an id to a name through mDimensionNameIdStore, a
 * table nothing exported writes since serverRegisterCustomDimension was inlined
 * away, so it is empty for every dimension this host registers. The plain
 * getDimension lookup does find them, because registration builds the instance
 * into DimensionRegistry directly, which is why block writes worked while
 * teleports did not: TeleportCommand::computeTarget attaches a
 * ChangeDimensionRequest only when it can resolve the destination, and without
 * one the player moves to the coordinates inside the dimension they are already
 * in.
 */
using GetOrCreateById =
    ::WeakRef<::Dimension> (DimensionManager::*)(::DimensionType);
using GetOrCreateByName =
    ::WeakRef<::Dimension> (DimensionManager::*)(::std::string_view);

/** Says once per id that this host answered a resolution the engine could not.
 *  Reached only after the engine's own call came back with nothing, so the line
 *  means what it says. Once, because the teleport path asks on every chunk
 * load, and the line is there to prove on a live server which side answered. */
void noteResolved(int id) {
  static std::mutex mtx;
  static std::unordered_set<int> said;
  {
    std::lock_guard lock{mtx};
    if (!said.insert(id).second)
      return;
  }
  // debug: this narrates a path that works, once per dimension per boot.
  hostLogger().debug("[dim] {}", pier::trf("dim.resolve.host_registry",
                                           dimensionNameOf(id), id));
}

/** Builds the instance for an id this host registered, and says whether one is
 *  there afterwards. Never calls getOrCreateDimension, so it is safe inside a
 *  detour on it.
 *
 *  The guard is for the one path that would still recurse: a dimension
 *  constructor that asks the engine to resolve its own id would come back
 *  through the detour, find nothing registered yet, and build again. Per thread
 *  and per id, because two threads building two different dimensions is not
 *  re-entry. */
bool bringUp(int id) {
  if (id <= 2)
    return false;
  auto const name = dimensionNameOf(id);
  if (name.empty())
    return false;

  thread_local std::unordered_set<int> building;
  if (!building.insert(id).second)
    return false;
  bool const ok = native::ensureBuilt(name, id) != nullptr;
  building.erase(id);
  return ok;
}

/*
 * The one door into DimensionRegistry, and where the two numbers a Dimension
 * carries are made to agree. mDimensions is keyed by the DimensionIdType that
 * comes out of the engine's name table; mId is the DimensionType everything
 * else speaks; the row tying them together went with
 * serverRegisterCustomDimension.
 *
 * registerDimension assigns, so a custom dimension whose registry id is 0 is
 * stored over the overworld and drops the OwnerPtr that was there. The next
 * custom dimension of the boot is then refused, and the server dies shortly
 * after anyone joins, in engine code that names neither this host nor the
 * dimension that was added. Hooked here because the engine also builds and
 * registers on paths this host does not see.
 */
/*
 * The id is taken as the unsigned short it is on the wire of this call, not as
 * DimensionIdType. The SDK declares NewType with a user-written copy
 * constructor, which makes it non-trivially copyable, so code compiled against
 * the SDK passes it through a pointer. The engine's NewType<ushort> is
 * trivially copyable and the engine passes the value itself in the register. A
 * detour declared with DimensionIdType read that value as an address and
 * faulted the first time the engine built the nether or the end, that is, the
 * first time anyone used a portal: address 0x1 for the nether, 0x2 for the end.
 * The detour is therefore installed by hand rather than through
 * LL_TYPE_INSTANCE_HOOK, whose detour has to have the SDK signature: here the
 * detour's own signature says what the engine passes.
 */
struct DimensionRegistryRegisterHook {
  using Target = ::WeakRef<::Dimension> (::DimensionRegistry::*)(
      ushort, ::OwnerPtr<::Dimension>);

  inline static std::atomic_uint _AutoHookCount{};
  inline static ::ll::memory::FuncPtr target{};
  inline static Target original{};

  // The detour is a member of a class that is a DimensionRegistry, so `this` is
  // the registry and calling `original` through it is a member call, the shape
  // the engine's function has. It is never constructed.
  struct Detour : ::DimensionRegistry {
    ::WeakRef<::Dimension> detour(ushort id,
                                  ::OwnerPtr<::Dimension> dimension) {
      if (auto *d = dimension.get()) {
        if (auto const key = native::claimRegistryKey(*d)) {
          auto const wanted = static_cast<ushort>(*key);
          if (id != wanted) {
            hostLogger().warn("[dim] {}",
                              pier::trf("dim.custom_dimension_manager.2",
                                        d->mName.get(), id, *key, *key));
            id = wanted;
          }
        }
      }
      return (this->*original)(id, std::move(dimension));
    }
  };

  static int hook(bool suspendThreads = true) {
    if (!target)
      target = ::ll::memory::toFuncPtr(&::DimensionRegistry::registerDimension);
    return ::ll::memory::hook(
        target, ::ll::memory::toFuncPtr(&Detour::detour),
        reinterpret_cast<::ll::memory::FuncPtr *>(&original),
        HookPriority::Normal, suspendThreads);
  }

  static bool unhook(bool suspendThreads = true) {
    return ::ll::memory::unhook(
        target, ::ll::memory::toFuncPtr(&Detour::detour), suspendThreads);
  }
};

/*
 * getDimension is a plain lookup and every part of the engine uses it. It
 * resolves through the engine name table, which has no row for a dimension
 * registered from outside, so it answers empty for one that is registered and
 * running: the caller gets nothing back and walks into it. That is the shape of
 * every crash in this series, on the tick and on the chunk workers alike, and
 * it is why a void dimension crashed exactly like a dimension with terrain.
 *
 * The host's own ledger is consulted after the engine, never before, and
 * directly rather than through instanceRef, which asks the engine first and
 * would call back into this hook.
 */
LL_TYPE_INSTANCE_HOOK(DimensionManagerGetDimensionHook, HookPriority::Normal,
                      DimensionManager, &DimensionManager::getDimension,
                      ::WeakRef<::Dimension>, ::DimensionType type) {
  if (auto ref = origin(type); ref.lock())
    return ref;
  if (type.mValue < native::firstCustomDimensionId)
    return {};
  return native::rememberedInstanceRef(type.mValue);
}

LL_TYPE_INSTANCE_HOOK(LevelGetDimensionHook, HookPriority::Normal, Level,
                      &Level::$getDimension, ::WeakRef<::Dimension>,
                      ::DimensionType id) {
  if (auto ref = origin(id); ref.lock())
    return ref;
  if (id.mValue < native::firstCustomDimensionId)
    return {};
  return native::rememberedInstanceRef(id.mValue);
}

LL_TYPE_INSTANCE_HOOK(
    DimensionManagerGetOrCreateByIdHook, HookPriority::Normal, DimensionManager,
    static_cast<GetOrCreateById>(&DimensionManager::getOrCreateDimension),
    ::WeakRef<::Dimension>, ::DimensionType type) {
  if (type.mValue <= 2 || dimensionNameOf(type.mValue).empty())
    return origin(type);
  // The engine first, always. It creates and registers a dimension through its
  // own machinery, which does more than put a pointer in a table, and the
  // evidence that it could not do so for these ids was collected while they
  // were numbered 3, the value of VanillaDimensions::Undefined(), where every
  // engine path refuses. Only when it comes back with nothing does this host
  // build one, and instanceRef is then what the caller gets: getDimension
  // resolves through the engine name table, which has no row for these ids, so
  // it answers empty even for a dimension that is registered and running.
  if (auto ref = origin(type); ref.lock())
    return ref;
  noteResolved(type.mValue);
  if (auto ref = native::instanceRef(type.mValue); ref.lock())
    return ref;
  if (bringUp(type.mValue))
    return native::instanceRef(type.mValue);
  // The build failed and said why.
  return {};
}

LL_TYPE_INSTANCE_HOOK(
    DimensionManagerGetOrCreateByNameHook, HookPriority::Normal,
    DimensionManager,
    static_cast<GetOrCreateByName>(&DimensionManager::getOrCreateDimension),
    ::WeakRef<::Dimension>, ::std::string_view name) {
  int const id = dimensionIdOf(name);
  if (id < 3)
    return origin(name);
  if (auto ref = origin(name); ref.lock())
    return ref;
  noteResolved(id);
  if (auto ref = native::instanceRef(id); ref.lock())
    return ref;
  if (bringUp(id))
    return native::instanceRef(id);
  return {};
}

/*
 * Level forwards to the manager, and whether that call survives as a call or is
 * inlined into Level's own body is a property of the build. Hooking both ends
 * costs one detour and removes the question.
 */
LL_TYPE_INSTANCE_HOOK(LevelGetOrCreateDimensionHook, HookPriority::Normal,
                      Level, &Level::$getOrCreateDimension,
                      ::WeakRef<::Dimension>, ::DimensionType type) {
  if (type.mValue <= 2 || dimensionNameOf(type.mValue).empty())
    return origin(type);
  if (auto ref = origin(type); ref.lock())
    return ref;
  noteResolved(type.mValue);
  if (auto ref = native::instanceRef(type.mValue); ref.lock())
    return ref;
  if (bringUp(type.mValue))
    return native::instanceRef(type.mValue);
  return {};
}

/*
 * A player cannot be sent into a dimension their game has never been told
 * about.
 *
 * The set of dimensions reaches a client once, in the data it is sent while
 * joining. A dimension registered after that arrives at no client that is
 * already on the server: the transfer runs on the server, the client has no
 * definition for the id, and the player is left standing where they were with
 * no explanation. The transfer is refused here instead, and the player is told
 * what to do about it.
 */
LL_TYPE_INSTANCE_HOOK(LevelRequestPlayerChangeDimensionHook,
                      HookPriority::Normal, Level,
                      &Level::$requestPlayerChangeDimension, void,
                      ::Player &player, ::ChangeDimensionRequest &&request) {
  int const to = static_cast<int>(request.mToDimensionId.get());
  if (to >= native::firstCustomDimensionId && !dimensionNameOf(to).empty() &&
      !clientKnowsDimension(player.getOrCreateUniqueID().rawID, to)) {
    player.sendMessage(
        "\u00a7eThis world was created after you joined, so your game does not "
        "know it "
        "yet. Leave the server and come back, then try again."
        "\n\u00a7e\u8fd9\u4e2a\u4e16\u754c\u662f\u4f60\u8fdb\u670d\u4e4b\u540e"
        "\u521b\u5efa\u7684\uff0c\u4f60\u7684\u5ba2\u6237\u7aef\u8fd8\u4e0d"
        "\u77e5\u9053\u5b83\u3002\u8bf7\u9000\u51fa\u670d\u52a1\u5668\u91cd"
        "\u65b0\u8fdb\u5165\u540e\u518d\u8bd5\u3002");
    hostLogger().info("[dim] {}",
                      pier::trf("dim.custom_dimension_manager.3",
                                player.getRealName(), dimensionNameOf(to), to));
    return;
  }
  origin(player, std::move(request));
}

/*
 * Active means the engine holds a usable dimension under this id. It answers
 * false for these ids for the same reason as above, and paths that gate on it
 * refuse before they ever reach the registry. The override is the registry
 * itself, so it states a fact rather than forcing a true: with no instance
 * registered the answer stays false.
 */
LL_TYPE_INSTANCE_HOOK(LevelIsDimensionTypeActiveHook, HookPriority::Normal,
                      Level, &Level::$isDimensionTypeActive, bool,
                      ::DimensionType type) {
  if (origin(type))
    return true;
  if (type.mValue <= 2 || dimensionNameOf(type.mValue).empty())
    return false;
  return native::hasInstance(type.mValue);
}

using HookReg = ll::memory::HookRegistrar<
    VanillaDimensionsConvertPointHook, VanillaDimensionsFromSerializedIntHook,
    LevelStorageLoadServerPlayerDataHook, LevelRequestPlayerChangeDimensionHook,
    DimensionRegistryRegisterHook, DimensionManagerGetDimensionHook,
    LevelGetDimensionHook, DimensionManagerGetOrCreateByIdHook,
    DimensionManagerGetOrCreateByNameHook, LevelGetOrCreateDimensionHook,
    LevelIsDimensionTypeActiveHook>;
} // namespace hook_list

void installDimensionHooks() { hook_list::HookReg::hook(); }

void uninstallDimensionHooks() { hook_list::HookReg::unhook(); }

} // namespace pier::dimensions
