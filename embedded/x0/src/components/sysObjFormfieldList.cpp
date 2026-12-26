#include "sysObjFormfieldList.hpp"
#include "sysObjContextMenu.hpp"
#include "sysObjErrorContainer.hpp"

namespace x0::ui {
SysObjFormfieldList::~SysObjFormfieldList() {
    SysObjContextMenu::close(*this);
}

lv_obj_t* SysObjFormfieldList::createWidget(lv_obj_t* parent) const {
    return createBox(parent);
}

bool SysObjFormfieldList::init(const JsonMinimal*) {
    const auto& a = attributes();
    const auto& fields = get(a, "ObjectIDs");
    if (!fields.is_array()) return fail(id() + ": expected ObjectIDs array");
    size_t index = 0;
    for (const auto& item : fields) {
        const auto key = display(item);
        auto* cell = gridCell(a, index++);
        auto* child = cell ? SysObjFactory::create(cell, id() + key, key) : nullptr;
        if (!child) return false;
        child->state()["Form"] = id();
        if (!child->attributes().contains("KeyID")) child->state()["KeyID"] = key;
        if (a.contains("Disable")) child->setDisabled(true);
    }
    state().erase("Grid");
    if (SysObjContextMenu::available(*this, get(a, "ContextMenuItems"))) {
        lv_obj_add_flag(handle(), LV_OBJ_FLAG_CLICKABLE);
        listen(LV_EVENT_LONG_PRESSED);
    }
    return true;
}

void SysObjFormfieldList::onLongPress() {
    SysObjContextMenu::open(*this, get(attributes(), "ContextMenuItems"));
}

bool SysObjFormfieldList::validate() {
    const auto& a = attributes();
    SysObjBase* first = nullptr;
    for (const auto& item : get(a, "ObjectIDs")) {
        auto* child = require(id() + display(item), "form item");
        if (!child) return false;
        if (!child->validate() && !first) first = child;
    }
    if (first) {
        lv_obj_set_style_border_width(first->handle(), 4, 0);
        first->applyStyle(str(first->attributes(), "StyleValidateFailFirst"));
        const auto& key = get(first->attributes(), "ValidateErrorTextID");
        SysObjErrorContainer::show(a, key.is_string() ? translate(key) :
                                      translate("TXT.SYS.ERROR.FORMVALIDATE.DEFAULT"));
        return false;
    }
    for (const auto& group : get(a, "GroupValidate")) {
        JsonMinimal values, result;
        getData(values);
        JsonMinimal args;
        for (const auto& key : get(group, "ObjectIDs"))
            args[display(key)] = get(values, display(key));
        if (!invoke("validate", str(group, "FunctionRef"), args, result) || result != true) {
            SysObjErrorContainer::show(a, translate(get(group, "ValidateErrorTextID")));
            return false;
        }
    }
    for (const auto& item : get(a, "ObjectIDs")) {
        auto* child = SysObjFactory::find(id() + display(item));
        if (child && child->state().contains("Valid")) {
            lv_obj_remove_local_style_prop(child->handle(), LV_STYLE_BORDER_WIDTH, 0);
            lv_obj_remove_local_style_prop(child->handle(), LV_STYLE_BORDER_COLOR, 0);
            child->applyStyle(str(child->attributes(), "Style"));
        }
    }
    SysObjErrorContainer::show(a, "");
    return true;
}

bool SysObjFormfieldList::reset() {
    const auto& a = attributes();
    for (const auto& item : get(a, "ObjectIDs")) {
        auto* child = require(id() + display(item), "reset target");
        if (!child || !child->reset()) return false;
    }
    SysObjErrorContainer::show(a, "");
    return true;
}
}
