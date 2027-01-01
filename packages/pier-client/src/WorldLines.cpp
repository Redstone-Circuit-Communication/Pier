/** WorldLines.cpp: lines mods put into the world, drawn in the game's own
 * picture of it, after the effects of entities. The camera is the one the frame
 * is drawn with, and the depth of the terrain is already there.
 */
#ifdef PIER_BUILD_CLIENT
#include "world_lines_core.h"

#include <array>
#include <cmath>
#include <map>
#include <mutex>
#include <span>
#include <utility>
#include <vector>

#include "ll/api/memory/Hook.h"

#include "mc/client/game/IClientInstance.h"
#include "mc/client/gui/screens/ScreenContext.h"
#include "mc/client/player/LocalPlayer.h"
#include "mc/client/renderer/BaseActorRenderContext.h"
#include "mc/client/renderer/RenderMaterialGroup.h"
#include "mc/client/renderer/SupplementaryFieldAutoGenerationMode.h"
#include "mc/client/renderer/Tessellator.h"
#include "mc/client/renderer/game/LevelRendererPlayer.h"
#include "mc/deps/core/math/Color.h"
#include "mc/deps/core/string/HashedString.h"
#include "mc/deps/core_graphics/enums/PrimitiveMode.h"
#include "mc/deps/minecraft_renderer/renderer/MaterialPtr.h"
#include "mc/deps/minecraft_renderer/renderer/Mesh.h"
#include "mc/deps/minecraft_renderer/renderer/TexturePtr.h"
#include "mc/deps/minecraft_renderer/resources/ClientTexture.h"
#include "mc/deps/minecraft_renderer/resources/OffscreenCaptureDescription.h"
#include "mc/deps/minecraft_renderer/resources/ServerTexture.h"
#include "mc/deps/renderer/Camera.h"
#include "mc/deps/renderer/MatrixStack.h"
#include "mc/deps/renderer/ShaderColor.h"
#include "mc/deps/renderer/ViewportInfo.h"
#include "mc/world/level/dimension/DimensionType.h"

#include "sdk/abi.h"

#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"

namespace pier::api_impl {
namespace {
using namespace lines;

constexpr uint32_t kMostLines = 16384;
constexpr float kWidest = 16;

struct Set {
  int32_t dimension;
  std::vector<PierWorldLine> lines;
};
std::mutex mutex;
/** By owner, for its identity only, and the number the mod gave. */
std::map<std::pair<HostedMod *, uint32_t>, Set> sets;
/** Drawing threw once. Nothing is drawn any more, and the slot says so. */
bool broken = false;

/** The camera of this frame. GLM matrices are column-major. */
std::optional<View> viewOf(ScreenContext &screen) {
  auto &camera = static_cast<mce::Camera &>(screen.camera);
  if (camera.viewMatrixStack->stack->empty() ||
      camera.projectionMatrixStack->stack->empty())
    return std::nullopt;
  auto const &v = *camera.viewMatrixStack->top()._m;
  auto const p = camera.getProjectionMatrix();
  auto const &port = static_cast<mce::ViewportInfo const &>(screen.viewport);
  float const height = port.size->y;
  if (!(std::abs(p[2][3]) > .5f) || !(std::abs(p[0][0]) > 1e-4f) ||
      !(std::abs(p[1][1]) > 1e-4f) || !(height >= 1))
    return std::nullopt;
  float const sign = std::copysign(1.f, p[2][3]);
  View out{{v[0][0], v[1][0], v[2][0]},
           {v[0][1], v[1][1], v[2][1]},
           Point{v[0][2], v[1][2], v[2][2]} * sign,
           1 / std::abs(p[0][0]),
           1 / std::abs(p[1][1]),
           height};
  float const whole = length(out.right) + length(out.up) + length(out.forward);
  if (!(std::abs(whole - 3) < .1f))
    return std::nullopt;
  return out;
}

/** The material of the game's own outline around a block. It takes its color
 * from the shader and not from the vertices, in every graphics mode. */
mce::MaterialPtr outlineMaterial() {
  for (auto const *name : {"selection_box", "debug"}) {
    mce::MaterialPtr found(mce::RenderMaterialGroup::common(),
                           HashedString{name});
    if (found.mRenderMaterialInfoPtr)
      return found;
  }
  return mce::MaterialPtr(mce::RenderMaterialGroup::common(),
                          HashedString{"debug"});
}

/** The shader color, given back when the draw is over. */
struct Tint {
  ShaderColor &shader;
  mce::Color const before;
  Tint(ScreenContext &screen, mce::Color const &color)
      : shader(static_cast<ShaderColor &>(screen.currentShaderColor)),
        before(shader.color) {
    set(color);
  }
  ~Tint() { set(before); }
  Tint(Tint const &) = delete;
  Tint &operator=(Tint const &) = delete;

private:
  void set(mce::Color const &color) {
    shader.color = color;
    shader.dirty = true;
  }
};

void submit(ScreenContext &screen, mce::MaterialPtr const &material,
            mce::Color const &color, mce::PrimitiveMode mode,
            std::span<Point const> points) {
  // Whole lines and strips, and few enough for 16-bit indices
  constexpr size_t kMost = 32768;
  Tint const tint(screen, color);
  for (; !points.empty();
       points = points.subspan(std::min(kMost, points.size()))) {
    auto const part = points.first(std::min(kMost, points.size()));
    // One of its own: the shared one may hold a half-made mesh of the game's
    Tessellator mesher(screen.tessellator.mBufferResourceService);
    mesher.begin({}, mode, static_cast<int>(part.size()), false);
    mesher.color(color.r, color.g, color.b, 1.f);
    for (auto const &p : part)
      mesher.vertex(p.x, p.y, p.z);
    mce::Mesh const mesh =
        mesher.end(Tessellator::UploadMode::Buffered, "Pier world lines",
                   SupplementaryFieldAutoGenerationMode{});
    mesh.renderMesh(screen, material, gsl::span<mce::ClientTexture const *>{},
                    0, static_cast<uint>(part.size()),
                    OffscreenCaptureDescription{}, nullptr);
  }
}

void draw(BaseActorRenderContext &context) {
  std::lock_guard lock(mutex);
  if (sets.empty() || broken || !context.mImpl)
    return;
  auto *player =
      static_cast<IClientInstance &>(context.mClientInstance).getLocalPlayer();
  if (!player)
    return;
  int32_t const dimension = static_cast<int>(player->getDimensionId());
  auto &screen = static_cast<ScreenContext &>(context.mScreenContext);
  auto const view = viewOf(screen);
  if (!view)
    return;
  Vec3 const eye = context.mImpl->mCameraPosition;

  std::map<uint32_t, Vertices> colors;
  for (auto const &[key, set] : sets) {
    if (set.dimension != dimension)
      continue;
    for (auto const &line : set.lines) {
      Point const a{static_cast<float>(line.x1 - eye.x),
                    static_cast<float>(line.y1 - eye.y),
                    static_cast<float>(line.z1 - eye.z)};
      Point const b{static_cast<float>(line.x2 - eye.x),
                    static_cast<float>(line.y2 - eye.y),
                    static_cast<float>(line.z2 - eye.z)};
      auto const seen = cut(*view, a, b);
      if (!seen)
        continue;
      auto &out = colors[line.color];
      if (line.hidden_width > 0)
        out.add(*view, seen->first, seen->second, line.hidden_width,
                &throughBlocks);
      if (line.width > 0)
        out.add(*view, seen->first, seen->second, line.width, &inSight);
    }
  }
  if (colors.empty())
    return;
  auto const material = outlineMaterial();
  if (!material.mRenderMaterialInfoPtr)
    return;
  for (auto const &[rgb, vertices] : colors) {
    mce::Color const color{static_cast<float>(rgb >> 16 & 255) / 255,
                           static_cast<float>(rgb >> 8 & 255) / 255,
                           static_cast<float>(rgb & 255) / 255, 1.f};
    submit(screen, material, color, mce::PrimitiveMode::QuadList,
           vertices.wide);
    submit(screen, material, color, mce::PrimitiveMode::LineList,
           vertices.thin);
  }
}

LL_TYPE_INSTANCE_HOOK(WorldLinesHook, ll::memory::HookPriority::Normal,
                      LevelRendererPlayer,
                      &LevelRendererPlayer::$renderEntityEffects, void,
                      BaseActorRenderContext &context) {
  origin(context);
  try {
    draw(context);
  } catch (std::exception const &e) {
    broken = true;
    hostLogger().error("[client] {}",
                       pier::trf("client.world_lines.1", e.what()));
  } catch (...) {
    broken = true;
    hostLogger().error("[client] {}", pier::trf("client.world_lines.1", "?"));
  }
}

bool usable(PierWorldLine const &line) {
  for (double v : {line.x1, line.y1, line.z1, line.x2, line.y2, line.z2})
    if (!(std::abs(v) < 1e8)) // NaN too
      return false;
  auto width = [](float v) { return v >= 0 && v <= kWidest; };
  return width(line.width) && width(line.hidden_width) && !line.reserved;
}

bool api_client_world_lines(PierModHandle mod, uint32_t set, int32_t dimension,
                            PierWorldLine const *lines, uint32_t count) {
  PIER_API_GUARD_BEGIN
  auto *who = asMod(mod);
  if (!who || count > kMostLines || (count && !lines))
    return false;
  std::span const given(lines, count);
  for (auto const &line : given)
    if (!usable(line))
      return false;
  std::lock_guard lock(mutex);
  if (!count) {
    sets.erase({who, set});
    return true;
  }
  static bool const hooked = WorldLinesHook::hook() == 0;
  if (!hooked || broken)
    return false;
  sets[{who, set}] = {dimension, {given.begin(), given.end()}};
  return true;
  PIER_API_GUARD_END
}

void teardown(HostedMod *mod) {
  std::lock_guard lock(mutex);
  std::erase_if(sets, [&](auto const &each) { return each.first.first == mod; });
}

void fill(PierApi &api) { api.client_world_lines = &api_client_world_lines; }
[[maybe_unused]] spi::SlotPackReg reg{{"client-world-lines", &fill}};
[[maybe_unused]] spi::TeardownReg down{{113, "client-world-lines", &teardown}};
} // namespace
} // namespace pier::api_impl
#endif // PIER_BUILD_CLIENT
