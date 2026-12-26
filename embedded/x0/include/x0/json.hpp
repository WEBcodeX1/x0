#pragma once

#define JSON_NOEXCEPTION
#define JSON_DIAGNOSTICS 0
#define JSON_USE_IMPLICIT_CONVERSIONS 0

#include <cstdint>
#include <map>
#include <string>
#include <vector>
#include <nlohmann/json.hpp>

namespace x0 {
// The only data model of the engine: a nlohmann::basic_json with 32-bit
// numbers instead of the 64-bit defaults. Pass it by reference or pointer.
using JsonMinimal = nlohmann::basic_json<
    std::map, std::vector, std::string, bool,
    std::int32_t, std::uint32_t, float>;
}
