#pragma once
#include "../internal.hpp"
namespace x0 {
lv_obj_t* list(lv_obj_t* parent, const string& id, const Json& a);
bool render_list(lv_obj_t* obj);
bool replace_rows(lv_obj_t* obj, const Json& rows);
bool append(lv_obj_t* obj, const Json& values);
bool remove_rows(lv_obj_t* obj, bool selected);
void navigate(lv_obj_t* obj, const string& function, int index);
}
