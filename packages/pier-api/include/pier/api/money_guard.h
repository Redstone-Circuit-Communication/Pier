/**
 * Optional LegacyMoney backend. Its DLL is delay-loaded so the host starts
 * without it. Before each call, check the enabled LL mod and required exports.
 * Missing or disabled is silent; an incompatible enabled backend warns once.
 * Unavailable calls return safe defaults; no exception crosses the C ABI.
 */
#pragma once

#include <string_view>

namespace pier::api_impl {
inline constexpr std::string_view kMoneyModName = "LegacyMoney";

/**
 * True when both checks above pass. Cheap after the first call, because the DLL
 * owning those symbols cannot be swapped mid-session, so the symbol probe is
 * memoized. The far cheaper mod table and state check runs every time, so
 * disabling LegacyMoney at runtime is reflected.
 *
 * A missing or disabled LegacyMoney is silent, because it is optional. An
 * enabled mod with incompatible exports warns at most once per process. Must be
 * called on the server thread, since it touches the mod registry. Never throws.
 */
bool moneyBackendReady() noexcept;
} // namespace pier::api_impl
