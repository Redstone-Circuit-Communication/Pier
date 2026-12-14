/** shared.h: small helpers several slot implementations need, kept in one
 * place.
 *
 * Each of these had two copies in two files: the event priority mapping (events
 * and command events), the once-per-key warning (bus and services) and the
 * hosted module owning a callback (economy listeners and scheduled tasks). Two
 * copies drift apart, and nothing says which one is right.
 */
#pragma once

#include <cstdint>
#include <string>

namespace ll::event {
enum class EventPriority;
}

namespace pier::api_impl {

/** The LeviLamina priority of an ABI priority, 0 Highest to 4 Lowest; Normal
 * for any other. */
ll::event::EventPriority mapPriority(int32_t priority);

/** True the first time a key is seen under `channel`, false every time after.
 * Used to log a recurring fault once, where logging every hit would turn a bug
 * into an incident. */
bool firstTime(char const *channel, std::string const &key);

/** The base address of the hosted mod whose image holds `fn`, or nullptr when
 * no hosted mod does: a Pier mod's callback lies inside its own DLL. */
void const *hostedModuleOf(void const *fn);

} // namespace pier::api_impl
