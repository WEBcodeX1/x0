#pragma once

// Host event/lifetime double only. The lvgl test target uses the real library.
#define X0_LVGL_DOUBLE
#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

#define LV_SYMBOL_BULLET "*"
#define LV_SYMBOL_CLOSE "X"
#define LV_SYMBOL_COPY "copy"
#define LV_SYMBOL_DOWN "down"
#define LV_SYMBOL_LEFT "<"
#define LV_SYMBOL_LIST "list"
#define LV_SYMBOL_PASTE "paste"
#define LV_SYMBOL_RIGHT ">"
#define LV_SYMBOL_SAVE "save"
#define LV_SYMBOL_TRASH "trash"
#define LV_SYMBOL_UP "up"

enum { LV_EVENT_CANCEL, LV_EVENT_CLICKED, LV_EVENT_DEFOCUSED, LV_EVENT_DELETE, LV_EVENT_FOCUSED,
       LV_EVENT_LONG_PRESSED, LV_EVENT_PRESSED, LV_EVENT_READY, LV_EVENT_SHORT_CLICKED, LV_EVENT_VALUE_CHANGED };
enum { LV_STATE_CHECKED = 1, LV_STATE_DISABLED = 2, LV_OBJ_FLAG_CLICKABLE = 1,
       LV_OBJ_FLAG_HIDDEN = 2, LV_OBJ_FLAG_SCROLLABLE = 4 };
enum { LV_ANIM_OFF, LV_FLEX_FLOW_COLUMN, LV_FLEX_FLOW_ROW, LV_FLEX_FLOW_ROW_WRAP,
       LV_STYLE_BORDER_WIDTH, LV_STYLE_BORDER_COLOR,
       LV_KEYBOARD_MODE_NUMBER, LV_KEYBOARD_MODE_TEXT_LOWER, LV_LABEL_LONG_WRAP, LV_OPA_20,
       LV_OPA_50, LV_OPA_COVER, LV_SIZE_CONTENT, LV_TEXT_ALIGN_CENTER, LV_TEXT_ALIGN_RIGHT };

using lv_event_code_t = int;
struct lv_point_t { int x, y; };
struct lv_obj_t;
struct lv_event_t { lv_obj_t* obj; int code; void* user; };
struct listener { void (*cb)(lv_event_t*); int code; void* user; };
struct lv_obj_t {
    lv_obj_t *parent = nullptr, *textarea = nullptr;
    void* user = nullptr;
    std::vector<lv_obj_t*> children;
    std::vector<listener> listeners;
    std::string text;
    unsigned selected = 0;
    int flags = LV_OBJ_FLAG_CLICKABLE, state = 0;
};

inline lv_obj_t* lv_layer_top() { static lv_obj_t layer; return &layer; }
inline lv_obj_t* lv_screen_active() { static lv_obj_t root; return &root; }
inline lv_obj_t* lv_obj_create(lv_obj_t* parent) {
    auto* obj = new lv_obj_t;
    obj->parent = parent;
    parent->children.push_back(obj);
    return obj;
}
inline auto lv_button_create = lv_obj_create, lv_label_create = lv_obj_create, lv_list_create = lv_obj_create;
inline auto lv_checkbox_create = lv_obj_create, lv_dropdown_create = lv_obj_create;
inline auto lv_keyboard_create = lv_obj_create, lv_textarea_create = lv_obj_create;
inline void lv_obj_set_user_data(lv_obj_t* obj, void* user) { obj->user = user; }
inline void* lv_obj_get_user_data(lv_obj_t* obj) { return obj->user; }
inline lv_obj_t* lv_obj_get_parent(lv_obj_t* obj) { return obj->parent; }
inline unsigned lv_obj_get_child_count(lv_obj_t* obj) { return obj->children.size(); }
inline lv_obj_t* lv_obj_get_child(lv_obj_t* obj, int i) {
    if (i < 0) i += obj->children.size();
    return static_cast<unsigned>(i) < obj->children.size() ? obj->children[i] : nullptr;
}
inline void lv_obj_add_event_cb(lv_obj_t* obj, void (*cb)(lv_event_t*), int code, void* user) {
    obj->listeners.push_back({cb, code, user});
}
inline void lv_obj_send_event(lv_obj_t* obj, int code, void*) {
    auto handlers = obj->listeners;
    for (auto h : handlers) if (h.code == code) {
        lv_event_t event{obj, code, h.user};
        h.cb(&event);
    }
}
inline void lv_obj_delete(lv_obj_t* obj);
inline void lv_obj_clean(lv_obj_t* obj) {
    while (!obj->children.empty()) lv_obj_delete(obj->children.back());
}
inline void lv_obj_delete(lv_obj_t* obj) {
    lv_obj_send_event(obj, LV_EVENT_DELETE, nullptr);
    lv_obj_clean(obj);
    auto& children = obj->parent->children;
    children.erase(std::find(children.begin(), children.end(), obj));
    delete obj;
}
inline void* lv_event_get_current_target(lv_event_t* e) { return e->obj; }
inline void* lv_event_get_user_data(lv_event_t* e) { return e->user; }
inline int lv_event_get_code(lv_event_t* e) { return e->code; }
inline void lv_obj_add_flag(lv_obj_t* o, int n) { o->flags |= n; }
inline void lv_obj_remove_flag(lv_obj_t* o, int n) { o->flags &= ~n; }
inline bool lv_obj_has_flag(lv_obj_t* o, int n) { return o->flags & n; }
inline void lv_obj_add_state(lv_obj_t* o, int n) { o->state |= n; }
inline void lv_obj_remove_state(lv_obj_t* o, int n) { o->state &= ~n; }
inline bool lv_obj_has_state(lv_obj_t* o, int n) { return o->state & n; }
inline void lv_label_set_text(lv_obj_t* o, const char* s) { o->text = s; }
inline const char* lv_label_get_text(lv_obj_t* o) { return o->text.c_str(); }
inline auto lv_checkbox_set_text = lv_label_set_text, lv_dropdown_set_options = lv_label_set_text;
inline auto lv_textarea_get_text = lv_label_get_text;
inline void lv_textarea_set_text(lv_obj_t* o, const char* s) {
    o->text = s;
    lv_obj_send_event(o, LV_EVENT_VALUE_CHANGED, nullptr);
}
inline void lv_keyboard_set_textarea(lv_obj_t* o, lv_obj_t* input) { o->textarea = input; }
inline lv_obj_t* lv_keyboard_get_textarea(lv_obj_t* o) { return o->textarea; }
inline void lv_dropdown_set_selected(lv_obj_t* o, unsigned i) { o->selected = i; }
inline unsigned lv_dropdown_get_selected(lv_obj_t* o) { return o->selected; }
inline auto lv_tabview_get_tab_active = lv_dropdown_get_selected;
inline void lv_tabview_set_active(lv_obj_t* o, unsigned i, int) { o->selected = i; }
inline lv_obj_t* lv_tabview_create(lv_obj_t* parent) {
    auto* obj = lv_obj_create(parent);
    lv_obj_create(obj);
    lv_obj_create(obj);
    return obj;
}
inline lv_obj_t* lv_tabview_get_content(lv_obj_t* o) { return o->children[1]; }
inline lv_obj_t* lv_tabview_get_tab_bar(lv_obj_t* o) { return o->children[0]; }
inline lv_obj_t* lv_tabview_add_tab(lv_obj_t* o, const char* title) {
    lv_obj_create(o->children[0])->text = title;
    return lv_obj_create(o->children[1]);
}
inline lv_obj_t* lv_list_add_button(lv_obj_t* o, const void*, const char* s) {
    auto* child = lv_obj_create(o);
    child->text = s;
    return child;
}
inline void* lv_indev_active() { return nullptr; }
inline int lv_obj_get_width(lv_obj_t*) { return 320; }
inline int lv_obj_get_height(lv_obj_t*) { return 240; }
inline int lv_pct(int n) { return n; }
inline int lv_color_hex(int rgb) { return rgb; }
inline void lv_indev_get_point(void*, lv_point_t*) {}
inline void lv_tabview_rename_tab(lv_obj_t*, unsigned, const char*) {}
inline void lv_textarea_set_accepted_chars(lv_obj_t*, const char*) {}
inline void lv_textarea_set_placeholder_text(lv_obj_t*, const char*) {}
inline void lv_obj_center(lv_obj_t*) {}
inline void lv_obj_remove_style_all(lv_obj_t*) {}
inline void lv_obj_remove_local_style_prop(lv_obj_t*, int, int) {}
inline void lv_obj_update_layout(lv_obj_t*) {}
inline void lv_obj_set_size(lv_obj_t*, int, int) {}
inline void lv_obj_set_pos(lv_obj_t*, int, int) {}
inline void lv_obj_set_height(lv_obj_t*, int) {}
inline void lv_obj_set_width(lv_obj_t*, int) {}
inline void lv_obj_set_flex_flow(lv_obj_t*, int) {}
inline void lv_obj_set_flex_grow(lv_obj_t*, int) {}
inline void lv_keyboard_set_mode(lv_obj_t*, int) {}
inline void lv_label_set_long_mode(lv_obj_t*, int) {}
inline void lv_textarea_set_max_length(lv_obj_t*, int) {}
inline void lv_textarea_set_one_line(lv_obj_t*, bool) {}
inline void lv_textarea_set_password_mode(lv_obj_t*, bool) {}
#define X0_STYLE(name) inline void lv_obj_set_style_##name(lv_obj_t*, int, int) {}
X0_STYLE(bg_color)
X0_STYLE(bg_opa)
X0_STYLE(border_color)
X0_STYLE(border_width)
X0_STYLE(pad_all)
X0_STYLE(pad_bottom)
X0_STYLE(pad_left)
X0_STYLE(pad_right)
X0_STYLE(pad_top)
X0_STYLE(radius)
X0_STYLE(text_align)
X0_STYLE(text_color)
#undef X0_STYLE
