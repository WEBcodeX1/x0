#pragma once
#include "../internal.hpp"
namespace x0 {
lv_obj_t* field(lv_obj_t* parent, const string& id, const string& type,
                const Json& a, const Json* initial);
void render_field(lv_obj_t* obj);
bool validate_field(lv_obj_t* obj);
}
