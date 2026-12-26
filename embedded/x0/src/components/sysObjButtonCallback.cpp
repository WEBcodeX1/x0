#include "sysObjButtonCallback.hpp"
#include "sysObjList.hpp"

namespace x0::ui {
namespace {
const char* const kType = "ButtonCallback";
}

SysObjButtonCallback* SysObjButtonCallback::find(const std::string& id) {
    auto* obj = SysObjFactory::find(id);
    return obj && obj->type() == kType ? static_cast<SysObjButtonCallback*>(obj) : nullptr;
}

SysObjButtonCallback* SysObjButtonCallback::create(
        lv_obj_t* parent, const std::string& id, const std::string& owner,
        const std::string& function, const JsonMinimal& arguments, const std::string& text) {
    if (!SysObjFactory::createOfType(parent, id, kType, kNull)) return nullptr;
    auto* button = find(id);
    if (!button) return nullptr;
    button->setCallback(owner, function, arguments);
    button->setText(text);
    return button;
}

void SysObjButtonCallback::setCallback(const std::string& owner, const std::string& function,
                                       const JsonMinimal& arguments) {
    auto& config = state();
    config["Owner"] = owner;
    config["Function"] = function;
    config["Argument"] = arguments;
}

void SysObjButtonCallback::onClick() {
    if (isDisabled()) return;
    const auto& config = state();
    // Navigating renders the list again, which destroys its pagination buttons.
    if (auto* list = SysObjList::find(str(config, "Owner")))
        list->navigate(str(config, "Function"), number(config, "Argument"));
    else emit("callback", id(), config);
}
}
