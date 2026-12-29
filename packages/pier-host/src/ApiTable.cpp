/** ApiTable.cpp: the PierApi table, and the tables of its ABI version it begins
 * with. */
#include "pier/host/api_table.h"

#include <iterator>

#include "TableCuts.gen.h"
#include "pier/host/spi.h"

namespace pier {
namespace {
// Value initialization, so every function pointer starts as NULL. This line
// carries the first half of the contract rule that an absent capability means
// a NULL slot (§2.1). The second half is that an absent package never
// registers a slot pack to overwrite it.
PierApi gApi{};

std::uint32_t api_table_layout(std::uint32_t tableSize) {
  return tableLayoutAt(tableSize);
}

void fill(PierApi &api) { api.table_layout = &api_table_layout; }
[[maybe_unused]] spi::SlotPackReg reg{{"table", &fill}};
} // namespace

PierApi &mutableApi() noexcept { return gApi; }
PierApi const *bridgeApi() noexcept { return &gApi; }

std::uint32_t tableLayoutAt(std::uint32_t size) noexcept {
  for (auto const &cut : kTableCuts) {
    if (cut.size == size)
      return cut.layout;
  }
  return 0;
}

std::optional<std::size_t> slotsBeyond(std::uint32_t layout) noexcept {
  for (std::size_t i = 0; i < std::size(kTableCuts); ++i) {
    if (kTableCuts[i].layout == layout)
      return std::size(kTableCuts) - 1 - i;
  }
  return std::nullopt;
}
} // namespace pier
