#include "sysObjContextMenu.hpp"
#include "sysObjList.hpp"
#include <algorithm>

namespace x0::ui {
namespace {
const char* const kMenu = "$menu";

// Runs the function of a menu item for the component that opened the menu.
void execute(const JsonMinimal& item, const std::string& owner) {
    auto* obj = SysObjFactory::find(owner);
    if (!obj || item.is_null()) return;
    const auto& fn = str(item, "InternalFunction");
    auto& clipboard = globals()["Clipboard"];
    if (fn == "get-data") {
        clipboard = JsonMinimal::object();
        obj->getData(clipboard);
    } else if (fn == "set-data") {
        if (!clipboard.is_object()) fail("empty clipboard");
        else obj->setData(clipboard);
    } else if (fn == "get-set-data" || fn == "set-screen-global-var") {
        JsonMinimal values;
        obj->getData(values);
        if (fn == "get-set-data") {
            const auto& id = str(item, "DstObjectID");
            if (auto* destination = SysObjFactory::find(id)) destination->setData(values);
            else emit("set", id, values);
        } else {
            const auto& key = str(item, "DataSrcKeyID");
            globals()[str(item, "DstScreenID")][key] = get(values, key);
        }
    } else if (fn == "remove" || fn == "remove-selected") SysObjList::removeRows(*obj, fn == "remove-selected");
    else if (fn == "reset") obj->reset();
    else if (!fn.empty()) emit(fn.c_str(), owner, item);
    if (item.contains("CallbackFunction")) emit("callback", owner, item);
    if (item.contains("OverlayScreenID")) emit("openoverlay", str(item, "OverlayScreenID"), item);
    fireEvents(get(item, "FireEvents"));
}

// One entry of the menu. The entry without attributes closes the menu.
class SysObjContextMenuItem final : public SysObjBase {
private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override {
        const auto text = attributes().is_null() ?
            LV_SYMBOL_CLOSE " " + translate("TXT.CONTEXTMENU.HEADER") : caption(attributes());
        return lv_list_add_button(parent, nullptr, text.c_str());
    }

    bool init(const JsonMinimal*) override {
        listen(LV_EVENT_CLICKED);
        return true;
    }

    // Removing rows renders the list again, which destroys the row that opened
    // the menu and with it the menu and this entry: nothing below may use
    // the entry after execute().
    void onClick() override {
        const auto& item = attributes();
        const auto* menu = SysObjFactory::find(kMenu);
        const std::string owner = menu ? str(menu->state(), "Owner") : std::string();
        execute(item, owner);
        SysObjContextMenu::close();
    }
};
}

bool SysObjContextMenu::available(const SysObjBase& owner, const JsonMinimal& items) {
    if (items.is_null()) return false;
    return items.is_array() || fail(owner.id() + ": expected menu items array");
}

void SysObjContextMenu::open(const SysObjBase& owner, const JsonMinimal& items) {
    if (owner.isDisabled()) return;
    close();
    auto* menu = SysObjFactory::emplace<SysObjContextMenu>(lv_layer_top(), kMenu, "ContextMenu", kNull);
    if (!menu) return;
    menu->state()["Owner"] = owner.id();
    lv_point_t pos{};
    if (auto* input = lv_indev_active()) lv_indev_get_point(input, &pos);
    lv_obj_set_pos(menu->handle(), pos.x, pos.y);
    const std::string prefix = std::string(kMenu) + ".";
    SysObjFactory::emplace<SysObjContextMenuItem>(menu->handle(), prefix + "close", "MenuItem", kNull);
    size_t index = 0;
    for (const auto& item : items)
        SysObjFactory::emplace<SysObjContextMenuItem>(
            menu->handle(), prefix + std::to_string(++index), "MenuItem", item);
    lv_obj_update_layout(menu->handle());
    auto* layer = lv_layer_top();
    lv_obj_set_pos(menu->handle(),
                   std::max<int32_t>(0, std::min(pos.x, lv_obj_get_width(layer) - lv_obj_get_width(menu->handle()))),
                   std::max<int32_t>(0, std::min(pos.y, lv_obj_get_height(layer) - lv_obj_get_height(menu->handle()))));
}

void SysObjContextMenu::close() {
    if (auto* menu = SysObjFactory::find(kMenu)) SysObjFactory::destroy(*menu);
}

void SysObjContextMenu::close(const SysObjBase& owner) {
    const auto* menu = SysObjFactory::find(kMenu);
    if (menu && str(menu->state(), "Owner") == owner.id()) close();
}

lv_obj_t* SysObjContextMenu::createWidget(lv_obj_t* parent) const {
    return lv_list_create(parent);
}
}
