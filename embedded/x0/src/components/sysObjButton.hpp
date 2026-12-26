#pragma once
#include "../internal.hpp"
namespace x0 {
lv_obj_t* button(lv_obj_t* parent, const string& id, const string& type, const Json& a);
bool button_actions(lv_obj_t* obj);
}
