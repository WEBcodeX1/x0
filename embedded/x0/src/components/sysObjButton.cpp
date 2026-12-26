#include "sysObjButton.hpp"
#include "sysObjErrorContainer.hpp"

namespace x0::ui {
lv_obj_t* SysObjButton::createWidget(lv_obj_t* parent) const {
    auto* button = lv_button_create(parent);
    lv_obj_center(lv_label_create(button));
    return button;
}

bool SysObjButton::init(const JsonMinimal*) {
    setText(caption(attributes()));
    listen(LV_EVENT_PRESSED);
    return true;
}

void SysObjButton::setText(const std::string& text) {
    lv_label_set_text(lv_obj_get_child(handle(), 0), text.c_str());
}

// A button without attributes keeps the text given by its creator.
void SysObjButton::refreshText() {
    if (attributes().is_object()) setText(caption(attributes()));
}

bool SysObjButton::processActions() {
    const auto& a = attributes();
    const auto& checks = get(a, "Validate");
    if (isDisabled()) return false;
    if (checks.contains("SrcDataObject")) {
        auto* obj = require(str(a, "SrcDataObject"), "validation target");
        if (!obj || !obj->validate()) {
            SysObjErrorContainer::show(checks, translate(get(checks, "ErrorText")));
            return false;
        }
    }
    if (checks.contains("FormlistsAll")) {
        bool valid = true;
        SysObjFactory::forEach([&valid](SysObjBase& obj) {
            if (valid && obj.type() == "FormfieldList") valid = obj.validate();
        });
        if (!valid) return false;
    }
    for (const auto& form : get(checks, "Formlists")) {
        auto* obj = require(display(form), "validation target");
        if (!obj || !obj->validate()) return false;
    }
    for (const auto& group : get(checks, "Objects")) {
        JsonMinimal result;
        if (!invoke("validate", str(group, "FunctionRef"), group, result) || result != true) {
            SysObjErrorContainer::show(group, translate(get(group, "ValidateErrorTextID")));
            return false;
        }
    }
    // The action may remove the list row that contains this button.
    const std::string self = id();
    if (!processAction(a, *this) || SysObjFactory::find(self) != this) return false;
    fireEvents(get(a, "FireEvents"));
    return SysObjFactory::find(self) == this;
}

void SysObjButton::onClick() {
    if (processActions() && !str(attributes(), "OnClick").empty())
        callService("OnClick", "BackendServiceID");
}

bool SysObjButton::onServiceResult(const JsonMinimal&) {
    const auto& actions = get(attributes(), "OnResult");
    const std::string self = id();
    auto run = [this, &self](const JsonMinimal& item) {
        if (SysObjFactory::find(self) != this || !processAction(item, *this)) return false;
        fireEvents(get(item, "FireEvents"));
        return true;
    };
    if (actions.is_array()) {
        for (const auto& item : actions) if (!run(item)) return false;
    } else if (actions.is_object() && !run(actions)) return false;
    return true;
}
}
