/** json.h: emits valid JSON string literals for shared output. */
#pragma once

#include <string>
#include <string_view>

#include "nlohmann/json.hpp"

namespace pier {
[[nodiscard]] inline std::string jsonStringLiteral(std::string_view value) {
  auto jsonValue = nlohmann::json(std::string{value});
  return jsonValue.dump(-1, ' ', false,
                        nlohmann::json::error_handler_t::replace);
}
} // namespace pier
