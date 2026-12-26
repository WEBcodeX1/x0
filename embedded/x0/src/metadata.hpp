#pragma once

// The central JSON tree with its loader and lookup helpers. Independent of LVGL.
#include <x0/json.hpp>
#include <string>
#include <string_view>

namespace x0::ui {

// The node standing in for an absent key or for "no attributes".
inline const JsonMinimal kNull;

inline const JsonMinimal& get(const JsonMinimal& node, std::string_view key) {
    const auto found = node.find(key);
    return found == node.end() ? kNull : *found;
}

inline const std::string& str(const JsonMinimal& node, std::string_view key) {
    static const std::string blank;
    const auto* text = get(node, key).get_ptr<const std::string*>();
    return text ? *text : blank;
}

inline bool flag(const JsonMinimal& node, std::string_view key, bool fallback = false) {
    const auto& value = get(node, key);
    return value.is_boolean() ? value.get<bool>() : fallback;
}

inline int number(const JsonMinimal& node, std::string_view key, int fallback = 0) {
    const auto& value = get(node, key);
    return value.is_number_integer() ? value.get<int>() : fallback;
}

// A primitive as the text presented to the user.
inline std::string display(const JsonMinimal& value) {
    if (value.is_string()) return value.get_ref<const std::string&>();
    return value.is_primitive() && !value.is_null() ? value.dump() : "";
}

// Sections of the one central tree. Components point at nodes in here and
// nothing is copied out of it:
//   definitions  object.json with InstanceOf resolved
//   skeleton     skeleton.json
//   globals      global and per-screen variables
//   objects      one runtime node per live component, keyed by ID
//   overrides    attributes of instances created with AttributesOverwrite
JsonMinimal& definitions();
JsonMinimal& skeleton();
JsonMinimal& globals();
JsonMinimal& objects();
JsonMinimal& overrides();

// Reads skeleton.json and object.json from directory. With a screen only
// that screen and the definitions it refers to are kept.
bool loadMetadata(const std::string& directory, const std::string& screen);
// Merges src into dest: objects recursively, arrays by appending.
void merge(JsonMinimal& dest, const JsonMinimal& src);

// Records and logs an error. Always returns false.
bool fail(const std::string& message);
const std::string& lastError();

}
