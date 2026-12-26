#include "components/sysObjButton.hpp"
#include "components/sysObjContextMenu.hpp"
#include "components/sysObjFormfieldItem.hpp"
#include "components/sysObjFormfieldList.hpp"
#include "components/sysObjInfoParagraph.hpp"
#include "components/sysObjList.hpp"
#include "components/sysObjSQLText.hpp"
#include "components/sysObjTabContainer.hpp"

namespace x0 {
Handler host = nullptr;
std::map<string, lv_obj_t*> widgets;
static std::map<string, const Json*> properties;
static Json nodes, overrides, building;
static lv_obj_t* root = nullptr;

void set_handler(Handler handler) { host = handler; }

lv_obj_t* widget(const string& id) {
    auto i = widgets.find(id);
    return i == widgets.end() ? nullptr : i->second;
}

bool owned(lv_obj_t* obj) {
    if (!obj || !lv_obj_get_user_data(obj)) return false;
    for (const auto& item : widgets) if (item.second == obj) return true;
    return false;
}

const Json* state(const string& id) {
    return nodes.contains(id) ? &nodes[id] : nullptr;
}

const Json& attributes(const string& id) {
    auto i = properties.find(id);
    if (i != properties.end()) return *i->second;
    const auto& def = get(definitions, id);
    const string& base = str(def, "BaseID");
    return get(base.empty() ? def : get(definitions, base), "Attributes");
}

static void deleted(lv_event_t* event) {
    auto* obj = target(event);
    if (root == obj) root = nullptr;
    const string id = id_of(obj);
    if (auto* keyboard = widget("$keyboard"); keyboard && keyboard != obj &&
        lv_keyboard_get_textarea(keyboard) == obj) {
        lv_keyboard_set_textarea(keyboard, nullptr);
        lv_obj_delete(keyboard);
    }
    if (auto* menu = widget("$menu"); menu && str(data(menu), "Owner") == id)
        close_menu();
    lv_obj_set_user_data(obj, nullptr);
    widgets.erase(id);
    properties.erase(id);
    if (overrides.contains(id)) overrides.erase(id);
    nodes.erase(id);
}

lv_obj_t* bind_widget(lv_obj_t* obj, const string& id, const string& type, const Json& a) {
    if (!obj || id.empty() || widget(id)) {
        fail("invalid or duplicate widget: " + id);
        if (obj) lv_obj_delete(obj);
        return nullptr;
    }
    widgets[id] = obj;
    properties[id] = &a;
    Json& node = nodes[id];
    node["ID"] = id;
    node["Type"] = type;
    lv_obj_set_user_data(obj, &node);
    lv_obj_add_event_cb(obj, deleted, LV_EVENT_DELETE, nullptr);
    style(obj, str(a, "DOMType"));
    style(obj, str(a, "Style"));
    if (flag(a, "Disabled")) lv_obj_add_state(obj, LV_STATE_DISABLED);
    return obj;
}

lv_obj_t* build(lv_obj_t* parent, const string& id, const string& type,
                const Json& a, const Json* value) {
    if (!parent || widget(id) || id.empty() || (!a.is_null() && !a.is_object())) {
        fail("invalid parent, ID or attributes: " + id);
        return nullptr;
    }
    if (type == "Button" || type == "ButtonInternal" || type == "Link" || type == "ButtonCallback")
        return button(parent, id, type, a);
    if (type == "SQLText" || type == "Text") return label(parent, id, a);
    if (type == "InfoParagraph") return paragraph(parent, id, a);
    if (type == "TabContainer") return tabs(parent, id, a);
    if (type == "List") return list(parent, id, a);
    if (type == "FormfieldList") return form(parent, id, a);
    if (type == "FormfieldText" || type == "FormfieldTextarea" ||
        type == "FormfieldPulldown" || type == "FormfieldDynPulldown" ||
        type == "FormfieldCheckbox" || type == "FormfieldLabel" || type == "FormfieldHidden")
        return field(parent, id, type, a, value);
    if (type == "DivUnique" || type == "Div") {
        auto* obj = bind_widget(box(parent), id, type, a);
        if (obj && str(a, "DOMType") == "hr") {
            lv_obj_set_height(obj, 1);
            lv_obj_set_style_bg_opa(obj, LV_OPA_50, 0);
        }
        return obj;
    }
    fail(id + ": unsupported Type " + type);
    return nullptr;
}

lv_obj_t* instance(lv_obj_t* parent, const string& id, const string& ref,
                   const Json* value, const Json& changes) {
    if (!definitions.contains(ref) || building.contains(ref) || widget(id)) {
        fail(id + ": unresolved, duplicate or recursive object " + ref);
        return nullptr;
    }
    building[ref] = true;
    const auto& def = definitions[ref];
    const auto& base = str(def, "BaseID");
    const Json* a = &get(base.empty() ? def : get(definitions, base), "Attributes");
    if (changes.is_object()) {
        overrides[id] = *a;
        for (auto i = changes.begin(); i != changes.end(); ++i) overrides[id][i.key()] = *i;
        a = &overrides[id];
    }
    auto* obj = build(parent, id, str(def, "Type"), *a, value);
    if (!obj && overrides.contains(id)) overrides.erase(id);
    building.erase(ref);
    return obj;
}

lv_obj_t* create(lv_obj_t* parent, const string& id) {
    return instance(parent, id, id);
}

static bool descend(lv_obj_t* parent, const Json& placements, size_t& count) {
    for (const auto& item : placements) {
        const auto entry = item.begin();
        if (str(*entry, "RefID") != id_of(parent)) continue;
        const auto& slot = str(*entry, "ElementID");
        auto* destination = slot.empty() ? parent : widget(slot);
        if (!destination) return fail(entry.key() + ": missing ElementID " + slot);
        // An error target is a placement for feedback from forms and lists,
        // not another public component constructor.
        lv_obj_t* child;
        if (str(get(definitions, entry.key()), "Type") == "ErrorContainer") {
            child = bind_widget(lv_label_create(destination), entry.key(), "Feedback", empty);
            if (child) {
                lv_label_set_text(child, "");
                style(child, "text-danger p-2 w-100");
                visible(child, false);
            }
        } else child = create(destination, entry.key());
        if (!child || !descend(child, placements, count)) return false;
        ++count;
    }
    return true;
}

bool mount(lv_obj_t* parent, const string& screen, Handler handler) {
    if (!parent || !skeleton.contains(screen)) return fail("invalid mount: " + screen);
    unmount();
    host = handler;
    root = bind_widget(box(parent), screen, "Screen", empty);
    if (!root) return false;
    lv_obj_set_size(root, lv_pct(100), lv_pct(100));
    lv_obj_add_flag(root, LV_OBJ_FLAG_SCROLLABLE);
    size_t count = 0;
    if (!descend(root, skeleton[screen], count)) {
        unmount();
        return false;
    }
    if (count != skeleton[screen].size()) {
        unmount();
        return fail(screen + ": unreachable or cyclic RefID");
    }
    return true;
}

void unmount() {
    close_menu();
    if (root) lv_obj_delete(root);
    while (!widgets.empty()) lv_obj_delete(widgets.begin()->second);
    host = nullptr;
    globals.clear();
}
}
