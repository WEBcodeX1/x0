#include "sysObjButtonCallback.hpp"
#include "sysObjButton.hpp"
#include "sysObjList.hpp"

namespace x0 {
bool set_callback(const string& id, const string& owner, const string& function, const Json& arguments) {
    auto* obj = widget(id);
    if (!obj || type_of(obj) != "ButtonCallback") return fail("invalid callback button: " + id);
    auto& config = data(obj);
    config["Owner"] = owner;
    config["Function"] = function;
    config["Argument"] = arguments;
    return true;
}

void callback_pressed(lv_event_t* event) {
    auto* obj = target(event);
    if (lv_obj_has_state(obj, LV_STATE_DISABLED)) return;
    const auto& config = data(obj);
    auto* owner = widget(str(config, "Owner"));
    if (owner && type_of(owner) == "List")
        navigate(owner, str(config, "Function"), number(config, "Argument"));
    else emit("callback", id_of(obj), config);
}

lv_obj_t* callback_button(lv_obj_t* parent, const string& id, const string& owner,
                          const string& function, int argument, const string& label) {
    auto* obj = button(parent, id, "ButtonCallback", empty);
    if (!obj) return nullptr;
    set_callback(id, owner, function, argument);
    lv_label_set_text(lv_obj_get_child(obj, 0), label.c_str());
    return obj;
}
}
