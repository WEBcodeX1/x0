#include "sysObjErrorContainer.hpp"

namespace x0::ui {
namespace {
const char* const kType = "ErrorContainer";
}

SysObjErrorContainer* SysObjErrorContainer::find(const std::string& id) {
    auto* obj = SysObjFactory::find(id);
    return obj && obj->type() == kType ? static_cast<SysObjErrorContainer*>(obj) : nullptr;
}

void SysObjErrorContainer::show(const JsonMinimal& attributes, const std::string& message) {
    const auto& id = str(attributes, "ErrorContainer");
    if (!id.empty()) {
        if (auto* container = find(id)) container->displayError(message);
        if (hasHost()) emit("error", id, message);
    }
    if (!message.empty()) fail(id.empty() ? message : id + ": " + message);
}

void SysObjErrorContainer::hideAll() {
    SysObjFactory::forEach([](SysObjBase& obj) {
        if (obj.type() == kType) obj.setVisible(false);
    });
}

void SysObjErrorContainer::displayError(const std::string& message) {
    lv_label_set_text(handle(), message.c_str());
    setVisible(!message.empty());
}

lv_obj_t* SysObjErrorContainer::createWidget(lv_obj_t* parent) const {
    return lv_label_create(parent);
}

bool SysObjErrorContainer::init(const JsonMinimal*) {
    applyStyle("text-danger p-2 w-100");
    displayError("");
    return true;
}
}
