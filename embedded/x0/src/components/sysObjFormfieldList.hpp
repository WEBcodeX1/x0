#pragma once
#include "../internal.hpp"
namespace x0 {
lv_obj_t* form(lv_obj_t* parent, const string& id, const Json& a);
bool validate_form(lv_obj_t* obj);
}
