/** api_table.h: the owner of the single PierApi table, and which earlier tables
 * it still serves. */
#pragma once
// Owner of the PierApi table. There is exactly one table and it lives in the
// host. Capability packages fill it through the SPI and mods receive a const
// pointer. Nothing may modify it after load().
#include <cstddef>
#include <cstdint>
#include <optional>

#include "sdk/abi.h"

namespace pier {
/** Writable reference. Only spi::buildApi may use it, from inside load().
 *  The table is frozen afterwards. */
[[nodiscard]] PierApi &mutableApi() noexcept;

/** The frozen table, passed to every pier_main_v3. */
[[nodiscard]] PierApi const *bridgeApi() noexcept;

/** The fingerprint of the table cut to its first `size` bytes; 0 when no table
 * of this ABI version ended there. */
[[nodiscard]] std::uint32_t tableLayoutAt(std::uint32_t size) noexcept;

/** How many slots this host has beyond the table with this fingerprint, the one
 * a mod states it was built against. nullopt when this host's table does not
 * begin with that one: it is longer, or other slots were added to it. */
[[nodiscard]] std::optional<std::size_t>
slotsBeyond(std::uint32_t layout) noexcept;
} // namespace pier
