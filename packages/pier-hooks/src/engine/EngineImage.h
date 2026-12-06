/** Resolves a fixed engine instruction within the executable's native code
 * section. */
#pragma once
#include "ll/api/memory/Signature.h"
#include "ll/api/utils/SystemUtils.h"
#include <cstring>
#include <span>
#include <windows.h>

namespace pier::hooks::engine {
inline std::span<std::byte> imageSection(char const *name) {
  auto image = ll::sys_utils::getImageRange();
  if (image.empty())
    return {};
  auto *dos = reinterpret_cast<IMAGE_DOS_HEADER const *>(image.data());
  auto *nt =
      reinterpret_cast<IMAGE_NT_HEADERS const *>(image.data() + dos->e_lfanew);
  auto *sections = IMAGE_FIRST_SECTION(nt);
  for (size_t i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
    auto const &s = sections[i];
    if (std::strncmp(reinterpret_cast<char const *>(s.Name), name,
                     IMAGE_SIZEOF_SHORT_NAME) == 0)
      return image.subspan(s.VirtualAddress, s.Misc.VirtualSize);
  }
  return {};
}
inline std::byte *uniqueInstruction(ll::memory::SignatureView pattern) {
  auto code = imageSection(".text");
  if (code.size() < pattern.size())
    return nullptr;
  auto *first = static_cast<std::byte *>(pattern.resolve(code, true));
  if (!first)
    return nullptr;
  auto tail = code.subspan(static_cast<size_t>(first - code.data()) + 1);
  return tail.size() >= pattern.size() && pattern.resolve(tail, true) ? nullptr
                                                                      : first;
}
} // namespace pier::hooks::engine
