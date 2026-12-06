/** Snbt.cpp: SNBT string and floating-point serialization through LL. */
#include "pier/support/snbt.h"

#include <cmath>

#include "ll/api/utils/StringUtils.h"
#include "mc/deps/nbt/DoubleTag.h"
#include "mc/deps/nbt/StringTag.h"

namespace pier {
std::string wireSnbt(Tag const &tag) {
  return tag.toSnbt(SnbtFormat::Minimize | SnbtFormat::ForceQuote);
}

namespace {
/** Length of the valid UTF-8 sequence starting at `i`, from 1 to 4.
 *  Returns 0 when the sequence is invalid. */
std::size_t utf8SeqLen(std::string_view s, std::size_t i) {
  auto const b0 = static_cast<unsigned char>(s[i]);
  std::size_t need = 0;
  if (b0 < 0x80)
    return 1;
  if (b0 >= 0xC2 && b0 <= 0xDF)
    need = 1;
  else if (b0 >= 0xE0 && b0 <= 0xEF)
    need = 2;
  else if (b0 >= 0xF0 && b0 <= 0xF4)
    need = 3;
  else
    return 0;
  for (std::size_t k = 1; k <= need; ++k) {
    if (i + k >= s.size())
      return 0;
    auto const bk = static_cast<unsigned char>(s[i + k]);
    if ((bk & 0xC0) != 0x80)
      return 0;
  }
  auto const b1 = static_cast<unsigned char>(s[i + 1]);
  if ((b0 == 0xE0 && b1 < 0xA0) || (b0 == 0xED && b1 >= 0xA0) ||
      (b0 == 0xF0 && b1 < 0x90) || (b0 == 0xF4 && b1 >= 0x90))
    return 0;
  return need + 1;
}

std::string validUtf8(std::string_view s) {
  if (ll::string_utils::isu8str(s))
    return std::string{s};

  std::string out;
  out.reserve(s.size());
  for (std::size_t i = 0; i < s.size();) {
    auto const byte = static_cast<unsigned char>(s[i]);
    if (byte < 0x80) {
      out.push_back(s[i++]);
      continue;
    }
    auto const count = utf8SeqLen(s, i);
    if (count == 0) {
      out += "\xEF\xBF\xBD";
      ++i;
    } else {
      out.append(s.data() + i, count);
      i += count;
    }
  }
  return out;
}

std::string quoted(std::string_view s) {
  StringTag tag{validUtf8(s)};
  return wireSnbt(tag);
}
} // namespace

namespace detail {
std::string snbtFloating(double value, bool withSuffix) {
  if (!std::isfinite(value))
    value = 0.0;
  auto out = DoubleTag{value}.toSnbt(SnbtFormat::Minimize);
  if (!withSuffix && !out.empty() && out.back() == 'd')
    out.pop_back();
  return out;
}
} // namespace detail

std::string snbtEscape(std::string_view s) {
  auto value = quoted(s);
  return value.substr(1, value.size() - 2);
}

std::string snbtStr(std::string_view s) { return quoted(s); }
} // namespace pier
