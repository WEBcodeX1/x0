#pragma once
#include "../internal.hpp"
namespace x0 {
void callback_pressed(lv_event_t* event);
lv_obj_t* callback_button(lv_obj_t* parent, const string& id, const string& owner,
                          const string& function, int argument, const string& label);
}
