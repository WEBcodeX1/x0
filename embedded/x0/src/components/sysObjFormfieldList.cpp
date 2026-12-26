#include "sysObjFormfieldList.hpp"
#include "sysObjFormfieldItem.hpp"
#include "sysObjContextMenu.hpp"

namespace x0 {
lv_obj_t* form(lv_obj_t* parent, const string& id, const Json& a) {
    const auto& fields = get(a, "ObjectIDs");
    if (!fields.is_array()) {
        fail(id + ": expected ObjectIDs array");
        return nullptr;
    }
    auto* obj = bind_widget(box(parent), id, "FormfieldList", a);
    size_t index = 0;
    for (const auto& item : fields) {
        const auto key = display(item);
        auto* cell = grid_cell(obj, a, index++);
        auto* child = cell ? instance(cell, id + key, key) : nullptr;
        if (!child) {
            lv_obj_delete(obj);
            return nullptr;
        }
        data(child)["Form"] = id;
        if (!attrs(child).contains("KeyID")) data(child)["KeyID"] = key;
        if (a.contains("Disable")) disabled(child, true);
    }
    data(obj).erase("Grid");
    context_menu(obj, get(a, "ContextMenuItems"));
    return obj;
}

bool validate_form(lv_obj_t* obj) {
    const auto& a = attrs(obj);
    lv_obj_t* first = nullptr;
    for (const auto& item : get(a, "ObjectIDs")) {
        auto* child = widget(id_of(obj) + display(item));
        if (!child) return fail("missing form item: " + display(item));
        if (!validate(id_of(child)) && !first) first = child;
    }
    if (first) {
        lv_obj_set_style_border_width(first, 4, 0);
        style(first, str(attrs(first), "StyleValidateFailFirst"));
        const auto& key = get(attrs(first), "ValidateErrorTextID");
        show_error(a, key.is_string() ? translate(key) : translate("TXT.SYS.ERROR.FORMVALIDATE.DEFAULT"));
        return false;
    }
    for (const auto& group : get(a, "GroupValidate")) {
        Json values, result;
        collect(obj, values);
        Json args;
        for (const auto& id : get(group, "ObjectIDs"))
            args[display(id)] = get(values, display(id));
        if (!invoke("validate", str(group, "FunctionRef"), args, result) || result != true) {
            show_error(a, translate(get(group, "ValidateErrorTextID")));
            return false;
        }
    }
    for (const auto& item : get(a, "ObjectIDs")) {
        auto* child = widget(id_of(obj) + display(item));
        if (data(child).contains("Valid")) {
            lv_obj_remove_local_style_prop(child, LV_STYLE_BORDER_WIDTH, 0);
            lv_obj_remove_local_style_prop(child, LV_STYLE_BORDER_COLOR, 0);
            style(child, str(attrs(child), "Style"));
        }
    }
    show_error(a, "");
    return true;
}
}
