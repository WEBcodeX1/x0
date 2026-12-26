#include "sysObjButton.hpp"
#include "sysObjButtonInternal.hpp"
#include "sysObjButtonCallback.hpp"
#include "sysObjSQLText.hpp"

namespace x0 {
bool button_actions(lv_obj_t* obj) {
    const auto& a = attrs(obj);
    const auto& checks = get(a, "Validate");
    if (lv_obj_has_state(obj, LV_STATE_DISABLED)) return false;
    if (checks.contains("SrcDataObject") && !validate(str(a, "SrcDataObject"))) {
        show_error(checks, translate(get(checks, "ErrorText")));
        return false;
    }
    if (checks.contains("FormlistsAll")) {
        for (const auto& item : widgets)
            if (type_of(item.second) == "FormfieldList" && !validate(item.first)) return false;
    }
    for (const auto& form : get(checks, "Formlists"))
        if (!validate(display(form))) return false;
    for (const auto& group : get(checks, "Objects")) {
        Json result;
        if (!invoke("validate", str(group, "FunctionRef"), group, result) || result != true) {
            show_error(group, translate(get(group, "ValidateErrorTextID")));
            return false;
        }
    }
    const string id = id_of(obj);
    if (!action(a, obj) || widget(id) != obj) return false;
    fire(get(a, "FireEvents"));
    return widget(id) == obj;
}

static void pressed(lv_event_t* e) {
    auto* obj = target(e);
    if (button_actions(obj) && !str(attrs(obj), "OnClick").empty()) request(obj);
}

lv_obj_t* button(lv_obj_t* parent, const string& id, const string& type, const Json& a) {
    auto* obj = bind_widget(lv_button_create(parent), id, type, a);
    if (!obj) return nullptr;
    auto* text = lv_label_create(obj);
    lv_label_set_text(text, caption(a).c_str());
    lv_obj_center(text);
    auto cb = type == "Button" ? pressed : type == "ButtonCallback" ? callback_pressed : internal_pressed;
    lv_obj_add_event_cb(obj, cb, LV_EVENT_PRESSED, nullptr);
    return obj;
}
}
