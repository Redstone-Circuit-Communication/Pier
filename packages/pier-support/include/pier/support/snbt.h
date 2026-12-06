/** snbt.h: assembling SNBT text for event and slot payloads. */
#pragma once
// Minimal helpers for assembling SNBT. Every composite payload that crosses a
// boundary, such as event data and player summaries, is SNBT text. There is
// exactly one set of helpers, because two escaping rules that disagree are an
// injection point.
#include <string>
#include <string_view>
#include <type_traits>

class Tag;

namespace pier {
/** Quotes string tags in transit so a literal such as "true" stays a string when read back. */
[[nodiscard]] std::string wireSnbt(Tag const &tag);

/** Escapes the content of an SNBT string literal through LL's StringTag
 * serializer. Invalid UTF-8 is replaced before serialization so a malformed
 * name cannot make the payload parser discard later fields. */
[[nodiscard]] std::string snbtEscape(std::string_view s);

namespace detail {
/** Floating-point serialization shared by the numeric helpers. */
[[nodiscard]] std::string snbtFloating(double value, bool withSuffix);
} // namespace detail

/** Number to SNBT text. Integral values use std::to_string; floating-point
 * values use LL's DoubleTag serializer without its type suffix. */
template <class T> [[nodiscard]] std::string snbtNum(T v) {
  if constexpr (std::is_floating_point_v<T>) {
    return detail::snbtFloating(static_cast<double>(v), false);
  } else {
    static_assert(std::is_integral_v<T>, "snbtNum takes numbers only");
    return std::to_string(v);
  }
}

/** Always emits LL's SNBT double representation, including the `d` suffix.
 * Non-finite values are normalized to zero because SNBT has no NaN or
 * infinity value. */
template <class T> [[nodiscard]] std::string snbtDouble(T v) {
  static_assert(std::is_arithmetic_v<T>, "snbtDouble takes numbers only");
  return detail::snbtFloating(static_cast<double>(v), true);
}

[[nodiscard]] std::string snbtStr(std::string_view s);
} // namespace pier
