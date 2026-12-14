/** Shared.cpp: the helpers of pier/api/shared.h. */

#include "pier/api/shared.h"

#include <mutex>
#include <string>
#include <unordered_set>

#include "ll/api/event/ListenerBase.h"
#include "pier/host/hosted_mod.h"
#include "pier/host/mod_host.h"
#include "pier/support/module.h"

namespace pier::api_impl {

ll::event::EventPriority mapPriority(int32_t priority) {
  // The ABI states 0..4, Highest through Lowest, while LeviLamina uses 0,
  // 100, 200, 300 and 400.
  switch (priority) {
  case 0:
    return ll::event::EventPriority::Highest;
  case 1:
    return ll::event::EventPriority::High;
  case 3:
    return ll::event::EventPriority::Low;
  case 4:
    return ll::event::EventPriority::Lowest;
  case 2:
  default:
    return ll::event::EventPriority::Normal;
  }
}

bool firstTime(char const *channel, std::string const &key) {
  static std::mutex mu;
  static std::unordered_set<std::string> seen;
  std::lock_guard lock(mu);
  return seen.insert(std::string{channel} + '\n' + key).second;
}

void const *hostedModuleOf(void const *fn) {
  auto *host = ModHost::instance();
  if (!host)
    return nullptr;
  // One loader-lock acquisition for the owning module, then a comparison
  // against the table: a loop of addressOwnedBy over hostedMods() would take
  // that lock once per mod.
  void const *owner = moduleContaining(fn);
  if (!owner)
    return nullptr;
  for (auto const &hosted : host->hostedMods()) {
    if (hosted->lib.handle() == owner)
      return owner;
  }
  return nullptr;
}

} // namespace pier::api_impl
