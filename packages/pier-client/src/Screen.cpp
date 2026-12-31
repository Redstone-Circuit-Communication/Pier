/** Screen.cpp: an empty game screen for the surfaces of a mod. The game gives
 * a screen of its own the free mouse and the keyboard, and takes both from a
 * surface over the HUD every frame. Client thread only.
 */
#ifdef PIER_BUILD_CLIENT
#include "client_shared.h"

#include <chrono>
#include <memory>
#include <string>
#include <utility>

#include "ll/api/event/EventBus.h"
#include "ll/api/event/render/UIRenderEvent.h"
#include "ll/api/memory/Hook.h"

#include "mc/client/game/IClientInstance.h"
#include "mc/client/gui/screens/SceneFactory.h"
#include "mc/client/gui/screens/ScreenView.h"
#include "mc/client/gui/screens/UIScene.h"
#include "mc/client/gui/screens/interfaces/ISceneStack.h"

#include "sdk/abi.h"

#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"

namespace pier::api_impl {
namespace {
using ll::memory::HookPriority;
using Clock = std::chrono::steady_clock;

std::shared_ptr<AbstractScene> scene;
/** Popped, but the stack may still be using it until the next frame. */
std::shared_ptr<AbstractScene> retired;
HostedMod *owner = nullptr; // Identity only
Clock::time_point opened;
bool seen = false;    // It has reached the stack
bool closing = false; // Nobody wants it any more
bool popping = false; // The stack has been asked to drop it
ScreenView const *drawing = nullptr;

/** The stack the scene factory pushes to. */
Bedrock::NotNullNonOwnerPtr<ISceneStack> stackOf(IClientInstance &ci) {
  return ci.getSceneFactory().mUseClientInstanceStack ? ci.getClientSceneStack()
                                                      : ci.getMainSceneStack();
}
bool onTop(IClientInstance &ci) {
  return scene && stackOf(ci)->getTopScene() == scene.get();
}
void forget() {
  retired = std::move(scene);
  scene.reset();
  owner = nullptr;
  seen = closing = popping = false;
}
/** Only the top screen can be dropped. One that is still on its way there, or
 * under another, is dropped when it gets there. */
void dropIfOnTop(IClientInstance &ci) {
  if (popping || !onTop(ci))
    return;
  popping = true;
  stackOf(ci)->schedulePopScreen(1);
}

// A scene carries no C++ type information, so it is told by its address inside
// its own calls.
LL_TYPE_INSTANCE_HOOK(EmptyRender, HookPriority::Normal, UIScene,
                      &UIScene::$render, void, ScreenContext &context,
                      FrameRenderObject const &object) {
  struct Restore {
    ScreenView const *previous = drawing;
    ~Restore() { drawing = previous; }
  } restore;
  drawing = scene && scene.get() == this ? mScreenView.get() : nullptr;
  origin(context, object);
}
LL_TYPE_INSTANCE_HOOK(EmptyBehind, HookPriority::Normal, UIScene,
                      &UIScene::$renderGameBehind, bool) {
  return (scene && scene.get() == this) || origin();
}
LL_TYPE_INSTANCE_HOOK(EmptyEnter, HookPriority::Normal, UIScene,
                      &UIScene::$onScreenEntrance, void, bool revisiting,
                      bool transitions) {
  origin(revisiting, transitions && !(scene && scene.get() == this));
}
LL_TYPE_INSTANCE_HOOK(EmptyExit, HookPriority::Normal, UIScene,
                      &UIScene::$onScreenExit, void, bool popping,
                      bool transitions, std::shared_ptr<AbstractScene> next) {
  // Nothing of the dialog is drawn, and waiting for its closing animation would
  // look like the game had stopped.
  bool const ours = scene && scene.get() == this;
  origin(popping, transitions && !ours, std::move(next));
  if (ours && popping && scene.get() == this)
    forget();
}

bool install() {
  static bool const ready = [] {
    return EmptyRender::hook() == 0 && EmptyBehind::hook() == 0 &&
           EmptyEnter::hook() == 0 && EmptyExit::hook() == 0 &&
           ll::event::EventBus::getInstance()
                   .emplaceListener<ll::event::BeforeUIRenderEvent>(
                       [](ll::event::BeforeUIRenderEvent &event) {
                         if (!drawing || drawing != &event.screenView())
                           return;
                         event.cancel();
                         paintEmptyScreen(event);
                       }) != nullptr;
  }();
  return ready;
}

bool api_client_screen_open(PierModHandle mod) {
  PIER_API_GUARD_BEGIN
  auto *who = asMod(mod);
  auto *ci = client();
  if (!who || !ci)
    return false;
  if (scene)
    return owner == who && !closing;
  if (!install())
    return false;
  // The plainest screen the factory makes: no form, no packet, no callback.
  scene = ci->getSceneFactory().createCommonDialogInfoScreen("Pier", "");
  if (!scene)
    return false;
  owner = who;
  opened = Clock::now();
  stackOf(*ci)->pushScreen(scene, false);
  return true;
  PIER_API_GUARD_END
}

bool api_client_screen_close(PierModHandle mod) {
  PIER_API_GUARD_BEGIN
  auto *ci = client();
  if (!ci || !scene || closing || owner != asMod(mod))
    return false;
  closing = true;
  dropIfOnTop(*ci);
  return true;
  PIER_API_GUARD_END
}

void teardown(HostedMod *mod) {
  auto *ci = client();
  if (!ci || !scene || owner != mod)
    return;
  closing = true;
  dropIfOnTop(*ci);
}

void fill(PierApi &api) {
  api.client_screen_open = &api_client_screen_open;
  api.client_screen_close = &api_client_screen_close;
}
[[maybe_unused]] spi::SlotPackReg reg{{"client-screen", &fill}};
[[maybe_unused]] spi::TeardownReg cleanup{{112, "client-screen", &teardown}};
} // namespace

std::string screenName(::IClientInstance &ci) {
  return onTop(ci) ? kEmptyScreen : ci.getScreenName();
}

void tendEmptyScreen(::IClientInstance &ci) {
  retired.reset();
  if (!scene)
    return;
  if (closing)
    dropIfOnTop(ci);
  // Which answer ends the walk is not in the headers, so it runs with each.
  bool there = false;
  for (bool answer : {true, false})
    stackOf(ci)->forEachScreen(
        [&](AbstractScene &each) {
          there |= &each == scene.get();
          return answer;
        },
        /*topDown*/ true);
  // A transition can swallow the push, and leaving a world can clear the stack,
  // both without a call to the scene. One not there yet gets a moment.
  if (there)
    seen = true;
  else if (seen || Clock::now() - opened > std::chrono::seconds(3))
    forget();
}
} // namespace pier::api_impl
#endif // PIER_BUILD_CLIENT
