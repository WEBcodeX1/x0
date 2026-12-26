#include "sysObjTabContainer.hpp"
#include "sysObjSQLText.hpp"

namespace x0 {
static void activate(lv_obj_t* obj, const Json& tab) {
    data(obj)["Active"] = str(tab, "ID");
    globals["currentTabID"] = str(tab, "ID");
    fire(get(get(tab, "Attributes"), "FireEvents"));
}

static void selected(lv_event_t* event) {
    auto* obj = target(event);
    const auto& items = get(attrs(obj), "Tabs");
    auto index = lv_tabview_get_tab_active(obj);
    if (index < items.size() && str(data(obj), "Active") != str(items[index], "ID"))
        activate(obj, items[index]);
}

bool switch_tab(const string& id, const string& tab) {
    auto* obj = widget(id);
    if (!obj || type_of(obj) != "TabContainer") return fail("invalid tab container: " + id);
    unsigned index = 0;
    for (const auto& item : get(attrs(obj), "Tabs")) {
        if (str(item, "ID") == tab) {
            lv_tabview_set_active(obj, index, LV_ANIM_OFF);
            activate(obj, item);
            return true;
        }
        ++index;
    }
    return fail(id + ": unknown tab " + tab);
}

void tab_titles(lv_obj_t* obj) {
    unsigned index = 0;
    for (const auto& item : get(attrs(obj), "Tabs"))
        lv_tabview_rename_tab(obj, index++, caption(get(item, "Attributes")).c_str());
}

lv_obj_t* tabs(lv_obj_t* parent, const string& id, const Json& a) {
    const auto& items = get(a, "Tabs");
    if (!items.is_array() || items.empty()) {
        fail(id + ": expected nonempty Tabs");
        return nullptr;
    }
    auto* obj = bind_widget(lv_tabview_create(parent), id, "TabContainer", a);
    lv_obj_set_size(obj, lv_pct(100), lv_pct(100));
    lv_obj_remove_flag(lv_tabview_get_content(obj), LV_OBJ_FLAG_SCROLLABLE);
    string initial = str(items[0], "ID");
    for (const auto& item : items) {
        const auto& tab = str(item, "ID");
        const auto& config = get(item, "Attributes");
        if (tab.empty() || !config.is_object() || widget(tab + "Content")) {
            fail(id + ": invalid tab " + tab);
            lv_obj_delete(obj);
            return nullptr;
        }
        auto* page = lv_tabview_add_tab(obj, caption(config).c_str());
        bind_widget(page, tab + "Content", "TabPage", empty);
        lv_obj_set_flex_flow(page, LV_FLEX_FLOW_COLUMN);
        auto* button = lv_obj_get_child(lv_tabview_get_tab_bar(obj), -1);
        style(button, str(config, "Style"));
        if (a.contains("DisableClick")) lv_obj_remove_flag(button, LV_OBJ_FLAG_CLICKABLE);
        if (flag(config, "Default")) initial = tab;
    }
    data(obj)["Default"] = initial;
    lv_obj_add_event_cb(obj, selected, LV_EVENT_VALUE_CHANGED, nullptr);
    switch_tab(id, initial);
    return obj;
}
}
