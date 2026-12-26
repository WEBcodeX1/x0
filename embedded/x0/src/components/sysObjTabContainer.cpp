#include "sysObjTabContainer.hpp"

namespace x0::ui {
namespace {
const char* const kType = "TabContainer";

// The page of one tab. Its title belongs to the container.
class SysObjTab final : public SysObjBase {
private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override {
        return lv_tabview_add_tab(parent, "");
    }
};
}

SysObjTabContainer* SysObjTabContainer::find(const std::string& id) {
    auto* obj = SysObjFactory::find(id);
    return obj && obj->type() == kType ? static_cast<SysObjTabContainer*>(obj) : nullptr;
}

lv_obj_t* SysObjTabContainer::createWidget(lv_obj_t* parent) const {
    return lv_tabview_create(parent);
}

bool SysObjTabContainer::init(const JsonMinimal*) {
    const auto& a = attributes();
    const auto& items = get(a, "Tabs");
    if (!items.is_array() || items.empty()) return fail(id() + ": expected nonempty Tabs");
    lv_obj_set_size(handle(), lv_pct(100), lv_pct(100));
    lv_obj_remove_flag(lv_tabview_get_content(handle()), LV_OBJ_FLAG_SCROLLABLE);
    const std::string* initial = &str(items[0], "ID");
    for (const auto& item : items) {
        const auto& tab = str(item, "ID");
        const auto& config = get(item, "Attributes");
        const auto* page = tab.empty() || !config.is_object() ? nullptr :
            SysObjFactory::emplace<SysObjTab>(handle(), tab + "Content", "TabPage", kNull);
        if (!page) return fail(id() + ": invalid tab " + tab);
        lv_obj_set_flex_flow(page->handle(), LV_FLEX_FLOW_COLUMN);
        auto* button = lv_obj_get_child(lv_tabview_get_tab_bar(handle()), -1);
        applyStyle(button, str(config, "Style"));
        if (a.contains("DisableClick")) lv_obj_remove_flag(button, LV_OBJ_FLAG_CLICKABLE);
        if (flag(config, "Default")) initial = &tab;
    }
    state()["Default"] = *initial;
    refreshText();
    listen(LV_EVENT_VALUE_CHANGED);
    return switchTab(*initial);
}

void SysObjTabContainer::activate(const JsonMinimal& tab) {
    state()["Active"] = str(tab, "ID");
    globals()["currentTabID"] = str(tab, "ID");
    fireEvents(get(get(tab, "Attributes"), "FireEvents"));
}

void SysObjTabContainer::onValueChanged() {
    const auto& items = get(attributes(), "Tabs");
    auto index = lv_tabview_get_tab_active(handle());
    if (index < items.size() && str(state(), "Active") != str(items[index], "ID"))
        activate(items[index]);
}

bool SysObjTabContainer::switchTab(const std::string& tab) {
    unsigned index = 0;
    for (const auto& item : get(attributes(), "Tabs")) {
        if (str(item, "ID") == tab) {
            lv_tabview_set_active(handle(), index, LV_ANIM_OFF);
            activate(item);
            return true;
        }
        ++index;
    }
    return fail(id() + ": unknown tab " + tab);
}

bool SysObjTabContainer::setValue(const JsonMinimal& value) {
    return switchTab(display(value));
}

bool SysObjTabContainer::reset() {
    return switchTab(str(state(), "Default"));
}

void SysObjTabContainer::refreshText() {
    unsigned index = 0;
    for (const auto& item : get(attributes(), "Tabs"))
        lv_tabview_rename_tab(handle(), index++, caption(get(item, "Attributes")).c_str());
}
}
