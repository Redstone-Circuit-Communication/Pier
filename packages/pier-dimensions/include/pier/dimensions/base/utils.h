#pragma once

#include <string>
#include <string_view>

class Dimension;

namespace pier::dimensions::utils {
std::string compress(std::string_view sv);
std::string decompress(std::string_view sv);
} // namespace pier::dimensions::utils

namespace pier::dimensions {
/** Verifies the vertical range shared by the server and client.
 * The client reads DimensionDefinition from DimensionDataPacket; the server
 * checks Dimension::mHeightRange. A mismatch makes subchunk requests return
 * IndexOutOfBounds, leaving chunks empty while block updates may still appear.
 * expectedMin and expectedMax must match the registered definition.
 */
void verifyHeightRange(::Dimension &dim, int expectedMin, int expectedMax,
                       char const *who);
} // namespace pier::dimensions
