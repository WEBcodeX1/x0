#pragma once

#include <x0/ui.hpp>
#include <algorithm>
#include <string_view>

namespace x0 {
using std::string;
inline const Json empty;
extern Json definitions, skeleton, globals;
extern std::map<string, lv_obj_t*> widgets;
extern Handler host;

inline const Json& get(const Json& obj, std::string_view key) {
    auto i = obj.find(key);
    return i == obj.end() ? empty : *i;
}

inline const string& str(const Json& obj, std::string_view key) {
    static const string blank;
    auto p = get(obj, key).get_ptr<const string*>();
    return p ? *p : blank;
}

inline bool flag(const Json& obj, const string& key, bool fallback = false) {
    return get(obj, key).is_boolean() ? obj.value(key, fallback) : fallback;
}

inline int number(const Json& obj, const string& key, int fallback = 0) {
    return get(obj, key).is_number_integer() ? obj.value(key, fallback) : fallback;
}

inline string display(const Json& value) {
    if (value.is_string()) return value.get_ref<const string&>();
    return value.is_primitive() && !value.is_null() ? value.dump() : "";
}

inline Json& data(lv_obj_t* obj) {
    return *static_cast<Json*>(lv_obj_get_user_data(obj));
}

inline lv_obj_t* target(lv_event_t* e) {
    return static_cast<lv_obj_t*>(lv_event_get_current_target(e));
}

inline const string& id_of(lv_obj_t* obj) { return str(data(obj), "ID"); }
inline const string& type_of(lv_obj_t* obj) { return str(data(obj), "Type"); }
inline const Json& attrs(lv_obj_t* obj) { return attributes(id_of(obj)); }

bool fail(const string& message);
bool invoke(const char* op, const string& id, const Json& args, Json& result);
bool emit(const char* op, const string& id, const Json& args);
void merge(Json& dest, const Json& src);
lv_obj_t* bind_widget(lv_obj_t* obj, const string& id, const string& type, const Json& a);
lv_obj_t* build(lv_obj_t* parent, const string& id, const string& type,
                const Json& a, const Json* value = nullptr);
lv_obj_t* instance(lv_obj_t* parent, const string& id, const string& ref,
                   const Json* value = nullptr, const Json& overrides = empty);
void style(lv_obj_t* obj, const string& classes);
lv_obj_t* box(lv_obj_t* parent, bool row = false);
lv_obj_t* grid_cell(lv_obj_t* root, const Json& a, size_t index);
void disabled(lv_obj_t* obj, bool disable);
void visible(lv_obj_t* obj, bool show);
string translate(const Json& text);
string icon(const Json& token);
void collect(lv_obj_t* obj, Json& out, bool raw = false);
bool apply(lv_obj_t* obj, const Json& values);
bool action(const Json& a, lv_obj_t* source);
bool request(lv_obj_t* obj);
void changed(lv_obj_t* obj);
void show_error(const Json& a, const string& message);
bool check_value(const string& rule, const Json& value, const Json& a);
bool owned(lv_obj_t* obj);
void sync_cell(lv_obj_t* obj);
}
