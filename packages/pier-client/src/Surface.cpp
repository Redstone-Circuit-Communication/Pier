/** Surface.cpp: client overlays. Game objects stay on the client thread.
 * Producers submit pixels and consume pointer events without engine callbacks.
 */
#ifdef PIER_BUILD_CLIENT

#include "client_shared.h"
#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/str.h"
#include "surface_core.h"

#include "ll/api/event/EventBus.h"
#include "ll/api/event/input/MouseInputEvent.h"
#include "ll/api/event/render/UIRenderEvent.h"
#include "ll/api/mod/ModManagerRegistry.h"
#include "ll/api/mod/NativeMod.h"
#include "mc/client/game/IClientInstance.h"
#include "mc/client/game/IMinecraftGame.h"
#include "mc/client/gui/CaretMeasureData.h"
#include "mc/client/gui/Font.h"
#include "mc/client/gui/FontRepository.h"
#include "mc/client/gui/TextMeasureData.h"
#include "mc/client/renderer/TextureGroup.h"
#include "mc/deps/core/file/PathView.h"
#include "mc/deps/core/image/Image.h"
#include "mc/deps/core/math/Color.h"
#include "mc/deps/core/resource/ResourceLocation.h"
#include "mc/deps/core/string/HashedString.h"
#include "mc/deps/core_graphics/ImageBuffer.h"
#include "mc/deps/input/MouseAction.h"
#include "mc/deps/minecraft_renderer/renderer/BedrockTextureData.h"
#include "mc/deps/minecraft_renderer/renderer/TexturePtr.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace pier::api_impl {
namespace {
using namespace surface;
using Clock = std::chrono::steady_clock;

struct Surface {
  uint64_t id;
  HostedMod
      *owner; // Identity only. Use the weak reference before calling the mod.
  std::weak_ptr<HostedMod> mod;
  std::atomic_bool closed{false};
  std::string screen;
  PierSurfaceLayout layout;
  std::shared_ptr<Frame const> latest;
  Events events;
  std::optional<PierSurfaceLayout> pending;
  float viewWidth{}, viewHeight{}, scale{};

  // The following fields and all texture operations are client-thread only.
  std::optional<ResourceLocation> location;
  std::weak_ptr<mce::TextureGroup> group;
  std::weak_ptr<Frame const> uploaded;
  Display display;
  Clock::time_point drawn{};
  bool hover{};
  unsigned buttons{};

  Surface(uint64_t key, HostedMod *mod, PierStr name, PierSurfaceLayout rect)
      : id(key), owner(mod), mod(mod->weak_from_this()), screen(toString(name)),
        layout(rect) {}

  bool enabled() const {
    auto m = mod.lock();
    return !closed && m && m->acceptsCallbacks();
  }

  void release() {
    if (auto textures = group.lock())
      textures->unloadTexture(*location, false);
    uploaded.reset();
    group.reset();
  }

  bool draw(MinecraftUIRenderContext &ctx, IClientInstance &ci,
            std::shared_ptr<Frame const> const &frame) {
    auto textures = ci.getTextureGroup();
    if (!textures)
      return false;
    if (!location)
      location.emplace(Core::PathView("pier/surface/" + std::to_string(id)),
                       ResourceFileSystem::Raw);
    if (group.lock() != textures)
      release();
    if (uploaded.lock() != frame) {
      mce::Image image(frame->width, frame->height,
                       mce::ImageFormat::RGBA8Unorm, mce::ImageUsage::SRGB);
      image.mAlphaUsage = mce::AlphaUsage::Transparent;
      if (image.mImageBytes.size() != frame->rgba.size())
        image.resizeImageBytesToFitImageDescription();
      if (image.mImageBytes.size() != frame->rgba.size())
        return false;
      std::memcpy(image.mImageBytes.data(), frame->rgba.data(),
                  frame->rgba.size());
      if (display.width != frame->width || display.height != frame->height)
        release();
      cg::ImageBuffer buffer(std::move(image));
      if (group.expired()) {
        textures->uploadTexture(*location, std::move(buffer));
        group = textures;
      } else if (!textures->updateTextureInPlace(*location,
                                                 std::move(buffer))) {
        release();
        return false;
      }
      uploaded = frame;
    }
    auto texture = ctx.getTexture(*location, false);
    std::shared_ptr<BedrockTextureData const> const &data =
        texture.mClientTexture;
    if (!data || data->mIsMissingTexture == IsMissingTexture::Yes) {
      release();
      return false;
    }
    ctx.drawImage(*data->mClientTexture, {layout.x, layout.y},
                  {layout.width, layout.height}, {0, 0}, {1, 1}, false);
    static HashedString const material{"ui_textured_and_glcolor"};
    ctx.flushImages(mce::Color{1.f, 1.f, 1.f, 1.f}, 1.f, material);
    display = {layout, scale, frame->width, frame->height, frame->id};
    drawn = Clock::now();
    return true;
  }
};

// Workers change the live handles under the mutex. Only the client thread
// touches the draw list and releases its textures, including on the last drop.
struct Registry {
  std::mutex mutex;
  uint64_t next = 1;
  std::vector<std::shared_ptr<Surface>> items, active;
  std::atomic_bool changed{false};
  ll::event::ListenerPtr render, mouse;
  std::string version;
  Pointer pointer;

  Surface *find(PierModHandle mod, uint64_t id) {
    for (auto const &s : items)
      if (s->id == id && s->owner == asMod(mod))
        return s.get();
    return nullptr;
  }
  void sort() {
    std::sort(active.begin(), active.end(), [](auto const &a, auto const &b) {
      return a->layout.layer == b->layout.layer
                 ? a->id < b->id
                 : a->layout.layer < b->layout.layer;
    });
  }
};
Registry &registry() {
  static Registry r;
  return r;
}

void send(Surface &s, PierSurfaceEvent e) {
  std::lock_guard lock(registry().mutex);
  if (!s.events.push(e)) {
    s.buttons = 0;
    s.hover = false;
  }
}

void cancel(Surface &s) {
  if (s.buttons || s.hover)
    send(s, {s.display.frame, 0, 0, PIER_SURFACE_CANCEL, 0, 0});
  s.hover = false;
  s.buttons = 0;
  s.drawn = {};
}

void drawVersion(MinecraftUIRenderContext &ctx, IClientInstance &ci,
                 glm::vec2 size, std::string const &text) {
  auto repo = ci.getMinecraftGame_DEPRECATED().getFontRepository();
  std::shared_ptr<Font> const &font = repo->mFontHandle->mDefaultFont;
  if (!font || text.empty())
    return;
  // A render listener alone does not mean a mod draws a version. Read the
  // declared number of occupied rows only for enabled mods. A declaration of
  // zero opts out, including for legacy mods with a known default.
  static Clock::time_point nextCheck{};
  static unsigned occupied = 0;
  auto now = Clock::now();
  if (now >= nextCheck) {
    unsigned rows = 0;
    for (auto &mod : ll::mod::ModManagerRegistry::getInstance().mods()) {
      if (!mod.isEnabled() || mod.getName() == "Pier")
        continue;
      auto const &info = mod.getManifest().extraInfo;
      unsigned n = mod.getName() == "Lamium" ? 1u : 0u;
      if (info) {
        auto it = info->find("pier.menuVersionRows");
        if (it != info->end()) {
          auto const &v = it->second;
          if (v.size() == 1 && v[0] >= '0' && v[0] <= '8')
            n = unsigned(v[0] - '0');
        }
      }
      rows = std::min(16u, rows + n);
    }
    occupied = rows;
    nextCheck = now + std::chrono::seconds(1);
  }
  constexpr float lineHeight = 11.f;
  float bottom = size.y - (occupied + 1) * lineHeight;
  float left = size.x - ctx.getLineLength(*font, text, 1.f, false) - 2.f;
  if (left < 0 || bottom < lineHeight)
    return;
  ctx.fillRectangle({left - 1, size.x, bottom - lineHeight, bottom},
                    mce::Color{0.f, 0.f, 0.f, 1.f}, 0.5f);
  constexpr auto align = ui::TextAlignment::Right;
  ctx.drawText(*font, {left, size.x - 1, bottom - 10, bottom},
               std::string_view{text}, mce::Color{1.f, 1.f, 1.f, 1.f}, 1.f,
               align, TextMeasureData{1.f, 0.f, true, false, false, align},
               CaretMeasureData{-1, false});
  ctx.flushText(0.f, std::nullopt);
}

void mouse(ll::event::MouseInputEvent &event);

void syncSurfaces(Registry &r) {
  if (!r.changed)
    return;
  std::vector<std::shared_ptr<Surface>> previous;
  {
    std::lock_guard lock(r.mutex);
    previous = r.items;
    previous.swap(r.active);
    r.changed = false;
  }
  for (auto const &s : previous)
    if (s->closed)
      s->release();
  r.sort();
  auto &bus = ll::event::EventBus::getInstance();
  if (r.active.empty() && r.mouse)
    bus.removeListener(std::exchange(r.mouse, {}));
  else if (!r.active.empty() && !r.mouse) {
    r.mouse = bus.emplaceListener<ll::event::MouseInputEvent>(&mouse);
    if (!r.mouse)
      hostLogger().error(
          "[client] could not register the surface mouse listener");
  }
}

/** Draws the surfaces of screen `name`. `matching` says that this view is that
 * screen's own; the game renders others beside it. */
void paint(ll::event::UIRenderEvent &event, std::string const &name,
           bool matching) {
  auto &ctx = event.uiRenderContext();
  IClientInstance &ci = ctx.mClient;
  auto &r = registry();
  auto &view = event.screenView();
  auto const size = *view.mSize;
  auto const scale = ci.getGuiScale();
  matching = matching && scale > 0 && size.x > 0 && size.y > 0;
  if (matching)
    r.pointer.guess(view.mPointerLocationPrevious->x * scale,
                    view.mPointerLocationPrevious->y * scale);
  if (matching && name == "start_screen")
    drawVersion(ctx, ci, size, r.version);
  // The game also renders separate views for debug text and notifications.
  if (matching && !r.active.empty()) {
    std::lock_guard lock(r.mutex);
    bool reorder = false;
    for (auto const &s : r.active) {
      if (s->screen != name)
        continue;
      if (s->pending) {
        reorder |= s->layout.layer != s->pending->layer;
        s->layout = *s->pending;
        s->pending.reset();
      }
      s->viewWidth = size.x;
      s->viewHeight = size.y;
      s->scale = scale;
    }
    if (reorder)
      r.sort();
  }
  for (auto const &item : r.active) {
    auto &s = *item;
    if (s.screen != name || !s.enabled() ||
        !(s.layout.flags & PIER_SURFACE_VISIBLE)) {
      cancel(s);
      continue;
    }
    if (!matching)
      continue;
    std::shared_ptr<Frame const> frame;
    {
      std::lock_guard lock(r.mutex);
      frame = s.latest;
    }
    if (!frame || !s.draw(ctx, ci, frame) || ci.getMouseGrabbed() ||
        !(s.layout.flags & PIER_SURFACE_INTERACTIVE))
      cancel(s);
  }
}

void render(ll::event::AfterUIRenderEvent &event) {
  PIER_API_GUARD_BEGIN
  IClientInstance &ci = event.uiRenderContext().mClient;
  if (!ci.isPrimaryClient())
    return;
  auto &r = registry();
  // The game may put the cursor elsewhere when it frees it again.
  if (ci.getMouseGrabbed())
    r.pointer.moved = false;
  tendEmptyScreen(ci);
  syncSurfaces(r);
  auto const name = screenName(ci);
  if (r.active.empty() && name != "start_screen")
    return;
  paint(event, name, event.screenView().getScreenName() == name);
  PIER_API_GUARD_END_VOID
}

void mouse(ll::event::MouseInputEvent &event) {
  PIER_API_GUARD_BEGIN
  int action = event.actionButtonId();
  if (event.isCancelled() || action < 0 || action > MouseAction::ActionX2)
    return;
  auto *ci = client();
  bool freeCursor = ci && !ci->getMouseGrabbed();
  auto screen = freeCursor ? screenName(*ci) : std::string{};
  auto &r = registry();
  auto &items = r.active;
  if (!freeCursor)
    r.pointer.moved = false;
  else if (action == MouseAction::ActionMove)
    r.pointer.move(event.x(), event.y());
  else if (action != MouseAction::ActionWheel)
    r.pointer.guess(event.x(), event.y());
  auto where = [&](Surface const &s) {
    return s.display.map(r.pointer.x, r.pointer.y);
  };
  Surface *target = nullptr;
  auto now = Clock::now();
  for (auto it = items.rbegin(); it != items.rend(); ++it) {
    auto &s = **it;
    if (!freeCursor || s.screen != screen || !s.enabled() ||
        !(s.layout.flags & PIER_SURFACE_INTERACTIVE) ||
        s.drawn == Clock::time_point{} ||
        now - s.drawn > std::chrono::milliseconds(500)) {
      cancel(s);
      continue;
    }
    if (s.buttons || (!target && s.display.contains(where(s))))
      target = &s;
  }
  for (auto const &item : items) {
    auto &s = *item;
    if (s.hover && &s != target) {
      s.hover = false;
      auto leave = where(s);
      leave.kind = PIER_SURFACE_LEAVE;
      send(s, leave);
    }
  }
  if (!target)
    return;
  auto &s = *target;
  auto e = where(s);
  s.hover = true;
  if (action == MouseAction::ActionMove) {
    e.kind = PIER_SURFACE_MOVE;
    send(s, e);
    // The game's own controls are under the surface. To them the pointer has
    // left the window, or they would light up and the player model look at it.
    event.x() = event.y() = -1;
    event.dx() = event.dy() = 0;
    return;
  }
  if (action == MouseAction::ActionWheel) {
    e.kind = PIER_SURFACE_WHEEL;
    e.wheel = event.buttonData();
  } else {
    e.button = action > MouseAction::ActionWheel ? action - 1 : action;
    unsigned bit = 1u << e.button;
    if (event.buttonData() == MouseAction::DataDown) {
      e.kind = PIER_SURFACE_DOWN;
      s.buttons |= bit;
    } else {
      if (!(s.buttons & bit))
        return;
      e.kind = PIER_SURFACE_UP;
      s.buttons &= ~bit;
    }
  }
  send(s, e);
  if (!s.buttons && s.hover && !s.display.contains(e)) {
    s.hover = false;
    send(s, {e.frame_id, e.x, e.y, PIER_SURFACE_LEAVE, 0, 0});
  }
  event.cancel();
  PIER_API_GUARD_END_VOID
}

void start() {
  auto &r = registry();
  auto const &version = ll::mod::NativeMod::current()->getManifest().version;
  r.version = version ? "Pier " + version->to_string() : "Pier";
  r.render = ll::event::EventBus::getInstance()
                 .emplaceListener<ll::event::AfterUIRenderEvent>(&render);
  if (!r.render)
    hostLogger().error("[client] could not register the UI renderer");
}

uint64_t create(PierModHandle mod, PierStr screen,
                PierSurfaceLayout const *layout) {
  PIER_API_GUARD_BEGIN
  if (!mod || !layout || !valid(*layout) || !screen.ptr || !screen.len ||
      screen.len > 256 || sv(screen).find('\0') != std::string_view::npos)
    return 0;
  auto &r = registry();
  if (!r.render)
    return 0;
  std::lock_guard lock(r.mutex);
  auto id = r.next++;
  r.items.push_back(std::make_shared<Surface>(id, asMod(mod), screen, *layout));
  r.changed = true;
  return id;
  PIER_API_GUARD_END
}

bool setLayout(PierModHandle mod, uint64_t id,
               PierSurfaceLayout const *layout) {
  PIER_API_GUARD_BEGIN
  auto &r = registry();
  std::lock_guard lock(r.mutex);
  auto *s = r.find(mod, id);
  if (!s || !layout || !valid(*layout))
    return false;
  s->pending = *layout;
  return true;
  PIER_API_GUARD_END
}

bool present(PierModHandle mod, uint64_t id, PierSurfaceImage const *image) {
  PIER_API_GUARD_BEGIN
  auto &r = registry();
  {
    std::lock_guard lock(r.mutex);
    if (!image || !r.find(mod, id))
      return false;
  }
  auto frame = std::make_shared<Frame>();
  if (!frame->copy(*image))
    return false;
  // Recheck after copying: the owner might have destroyed this surface.
  // Release the displaced frame outside the lock.
  std::shared_ptr<Frame const> next = std::move(frame);
  std::lock_guard lock(r.mutex);
  auto *s = r.find(mod, id);
  if (!s)
    return false;
  s->latest.swap(next);
  return true;
  PIER_API_GUARD_END
}

bool poll(PierModHandle mod, uint64_t id, PierSurfaceEvent *out) {
  PIER_API_GUARD_BEGIN
  auto &r = registry();
  std::lock_guard lock(r.mutex);
  auto *s = r.find(mod, id);
  return s && out && s->events.pop(*out);
  PIER_API_GUARD_END
}

bool metrics(PierModHandle mod, uint64_t id, float *w, float *h, float *scale) {
  PIER_API_GUARD_BEGIN
  auto &r = registry();
  std::lock_guard lock(r.mutex);
  auto *s = r.find(mod, id);
  if (!s || !w || !h || !scale || !s->scale)
    return false;
  *w = s->viewWidth;
  *h = s->viewHeight;
  *scale = s->scale;
  return true;
  PIER_API_GUARD_END
}

bool destroy(PierModHandle mod, uint64_t id) {
  PIER_API_GUARD_BEGIN
  auto &r = registry();
  std::lock_guard lock(r.mutex);
  auto it = std::find_if(r.items.begin(), r.items.end(), [=](auto const &s) {
    return s->id == id && s->owner == asMod(mod);
  });
  if (it == r.items.end())
    return false;
  (*it)->closed = true;
  r.items.erase(it);
  r.changed = true;
  return true;
  PIER_API_GUARD_END
}

void teardown(HostedMod *mod) {
  auto &r = registry();
  std::lock_guard lock(r.mutex);
  std::erase_if(r.items, [&](auto const &s) {
    if (s->owner != mod)
      return false;
    s->closed = true;
    r.changed = true;
    return true;
  });
}

void fill(PierApi &api) {
  api.client_surface_create = &create;
  api.client_surface_set_layout = &setLayout;
  api.client_surface_present = &present;
  api.client_surface_poll_event = &poll;
  api.client_surface_get_metrics = &metrics;
  api.client_surface_destroy = &destroy;
}
[[maybe_unused]] spi::BootstrapReg regStart{{46, "client-ui", &start}};
[[maybe_unused]] spi::SlotPackReg regSlots{{"client-surface", &fill}};
[[maybe_unused]] spi::TeardownReg regDown{{111, "client-surface", &teardown}};
} // namespace

void paintEmptyScreen(ll::event::UIRenderEvent &event) {
  PIER_API_GUARD_BEGIN
  syncSurfaces(registry());
  paint(event, kEmptyScreen, true);
  PIER_API_GUARD_END_VOID
}
} // namespace pier::api_impl
#endif // PIER_BUILD_CLIENT
