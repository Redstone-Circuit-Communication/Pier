/** client_shared.h: what the files of this package share: the client instance
 * and the empty screen of Screen.cpp. */
#pragma once

#ifdef PIER_BUILD_CLIENT
#include <string>

class IClientInstance;
namespace ll::event::inline render {
class UIRenderEvent;
}

namespace pier::api_impl {

/** The instance seen through its interface, so each call is a vtable call.
 * nullptr before the client has built one. */
::IClientInstance *client();

inline constexpr char const *kEmptyScreen = "pier_screen";
/** What the game calls the current screen, or kEmptyScreen while that one is
 * on top. The game knows it as an ordinary dialog. */
std::string screenName(::IClientInstance &ci);
/** Once a frame, before anything asks for the name. */
void tendEmptyScreen(::IClientInstance &ci);
/** Surface.cpp: draws the surfaces of the empty screen in place of its own
 * controls. */
void paintEmptyScreen(ll::event::UIRenderEvent &event);

} // namespace pier::api_impl
#endif // PIER_BUILD_CLIENT
