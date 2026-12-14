/** client_shared.h: the client instance the client slots in Client.cpp and
 * ClientVerbs.cpp both call through. */
#pragma once

#ifdef PIER_BUILD_CLIENT
class IClientInstance;

namespace pier::api_impl {

/** The instance seen through its interface, so each call is a vtable call.
 * nullptr before the client has built one. */
::IClientInstance *client();

} // namespace pier::api_impl
#endif // PIER_BUILD_CLIENT
