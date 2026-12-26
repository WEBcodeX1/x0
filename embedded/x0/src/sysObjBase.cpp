#include "internal.hpp"

namespace x0::ui {
namespace {
void collect(lv_obj_t* widget, JsonMinimal& out, bool raw) {
    const SysObjBase* component = SysObjBase::from(widget);
    if (component && component->state().contains("Value")) {
        const auto& node = component->state();
        const auto& key = str(node, "KeyID").empty() ? component->id() : str(node, "KeyID");
        if (raw) {
            auto& item = out[component->id()];
            item["ObjectType"] = component->type();
            item["KeyID"] = key;
            item["ObjectValue"] = get(node, "Value");
        } else out[key] = get(node, "Value");
        return;
    }
    for (uint32_t i = 0; i < lv_obj_get_child_count(widget); ++i)
        collect(lv_obj_get_child(widget, i), out, raw);
}

// Layout containers between two components are plain widgets: look through them.
bool distribute(lv_obj_t* widget, const JsonMinimal& values) {
    for (uint32_t i = 0; i < lv_obj_get_child_count(widget); ++i) {
        lv_obj_t* child = lv_obj_get_child(widget, i);
        SysObjBase* component = SysObjBase::from(child);
        if (component ? !component->setData(values) : !distribute(child, values)) return false;
    }
    return true;
}

void activate(lv_obj_t* widget, bool activated) {
    if (SysObjBase* component = SysObjBase::from(widget))
        component->state()["Deactivated"] = !activated;
    for (uint32_t i = 0; i < lv_obj_get_child_count(widget); ++i)
        activate(lv_obj_get_child(widget, i), activated);
}
}

SysObjBase::~SysObjBase() {
    // Still bound: the component goes first and takes its widget along.
    if (obj_ && lv_obj_get_user_data(obj_) == this) {
        lv_obj_set_user_data(obj_, nullptr);
        lv_obj_delete(obj_);
    }
    if (!state_) return;
    // The ID is stored in the node that is erased with it.
    std::string id;
    if (auto* stored = (*state_)["ID"].get_ptr<std::string*>()) id = std::move(*stored);
    if (overrides().contains(id)) overrides().erase(id);
    objects().erase(id);
}

bool SysObjBase::attach(lv_obj_t* parent, const JsonMinimal& attributes, JsonMinimal& state) {
    attributes_ = &attributes;
    state_ = &state;
    obj_ = createWidget(parent);
    if (!obj_) return false;
    lv_obj_set_user_data(obj_, this);
    listen(LV_EVENT_DELETE);
    applyStyle(str(attributes, "DOMType"));
    applyStyle(str(attributes, "Style"));
    if (flag(attributes, "Disabled")) lv_obj_add_state(obj_, LV_STATE_DISABLED);
    return true;
}

void SysObjBase::listen(lv_event_code_t code) {
    lv_obj_add_event_cb(obj_, &SysObjBase::dispatch, code, nullptr);
}

// The one LVGL callback of all components: finds the component of the widget
// and calls the handler for the event.
void SysObjBase::dispatch(lv_event_t* event) {
    auto* widget = static_cast<lv_obj_t*>(lv_event_get_current_target(event));
    auto* self = static_cast<SysObjBase*>(lv_obj_get_user_data(widget));
    if (!self) return;  // unbound: the component is being destroyed
    switch (lv_event_get_code(event)) {
    case LV_EVENT_PRESSED:
    case LV_EVENT_SHORT_CLICKED:
    case LV_EVENT_CLICKED:
        self->onClick();
        break;
    case LV_EVENT_LONG_PRESSED:
        self->onLongPress();
        break;
    case LV_EVENT_VALUE_CHANGED:
        self->onValueChanged();
        break;
    case LV_EVENT_FOCUSED:
        self->onFocus();
        break;
    case LV_EVENT_DEFOCUSED:
    case LV_EVENT_READY:
    case LV_EVENT_CANCEL:
        self->onBlur();
        break;
    case LV_EVENT_DELETE:
        // LVGL deletes the widget itself: unbind it and destroy the component only.
        lv_obj_set_user_data(widget, nullptr);
        SysObjFactory::destroy(*self);
        break;
    default:
        break;
    }
}

SysObjBase* SysObjBase::from(lv_obj_t* widget) {
    if (!widget) return nullptr;
    // An application may nest its own widgets and user data in a component.
    auto* candidate = static_cast<SysObjBase*>(lv_obj_get_user_data(widget));
    return SysObjFactory::owns(candidate) ? candidate : nullptr;
}

// A component is unbound until the factory attaches it, and stays so if that fails.
const std::string& SysObjBase::id() const { return str(state_ ? *state_ : kNull, "ID"); }
const std::string& SysObjBase::type() const { return str(state_ ? *state_ : kNull, "Type"); }

bool SysObjBase::setValue(const JsonMinimal& value) {
    if (!state().contains("Value")) return setData(value);
    state()["Value"] = value;
    return true;
}

bool SysObjBase::setData(const JsonMinimal& values) {
    if (!values.is_object()) return fail(id() + ": expected key/value data");
    if (state().contains("Value")) {
        const auto& key = str(state(), "KeyID");
        return !values.contains(key) || setValue(get(values, key));
    }
    return distribute(obj_, values);
}

void SysObjBase::getData(JsonMinimal& out, bool raw) const { collect(obj_, out, raw); }

bool SysObjBase::validate() {
    JsonMinimal result;
    return invoke("validate", id(), state(), result) && result == true;
}

void SysObjBase::setActivated(bool activated) { activate(obj_, activated); }

bool SysObjBase::init(const JsonMinimal*) { return true; }
bool SysObjBase::reset() { return true; }
void SysObjBase::refreshText() {}
void SysObjBase::update() {}
void SysObjBase::onClick() {}
void SysObjBase::onLongPress() {}
void SysObjBase::onValueChanged() {}
void SysObjBase::onFocus() {}
void SysObjBase::onBlur() {}
}
