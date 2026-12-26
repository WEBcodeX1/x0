#pragma once

// The metadata test does not link or emulate LVGL. Only the declarations
// referenced by inline helpers in internal.hpp are required.
struct lv_obj_t;
struct lv_event_t;
void* lv_obj_get_user_data(lv_obj_t*);
void* lv_event_get_current_target(lv_event_t*);
