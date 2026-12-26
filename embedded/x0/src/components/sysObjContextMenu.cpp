#include "sysObjContextMenu.hpp"
#include "sysObjSQLText.hpp"
#include "sysObjList.hpp"

namespace x0 {
static lv_obj_t* menu;

void close_menu() {
    if (menu) lv_obj_delete(menu);
}

static void clicked(lv_event_t* event) {
    auto* button = target(event);
    const string owner = str(data(menu), "Owner");
    auto* obj = widget(owner);
    const auto& item = attrs(button);
    if (!obj || item.is_null()) {
        close_menu();
        return;
    }
    const auto& fn = str(item, "InternalFunction");
    auto& clipboard = globals["Clipboard"];
    if (fn == "get-data") {
        clipboard = Json::object();
        collect(obj, clipboard);
    } else if (fn == "set-data") {
        if (!clipboard.is_object()) fail("empty clipboard");
        else x0::apply(obj, clipboard);
    } else if (fn == "get-set-data" || fn == "set-screen-global-var") {
        Json values;
        collect(obj, values);
        if (fn == "get-set-data") {
            const auto& id = str(item, "DstObjectID");
            if (auto* destination = widget(id)) x0::apply(destination, values);
            else emit("set", id, values);
        } else {
            const auto& key = str(item, "DataSrcKeyID");
            globals[str(item, "DstScreenID")][key] = get(values, key);
        }
    } else if (fn == "remove" || fn == "remove-selected") remove_rows(obj, fn == "remove-selected");
    else if (fn == "reset") reset(owner);
    else if (!fn.empty()) emit(fn.c_str(), owner, item);
    if (item.contains("CallbackFunction")) emit("callback", owner, item);
    if (item.contains("OverlayScreenID")) emit("openoverlay", str(item, "OverlayScreenID"), item);
    fire(get(item, "FireEvents"));
    close_menu();
}

static void open(lv_event_t* event) {
    auto* obj = target(event);
    if (lv_obj_has_state(obj, LV_STATE_DISABLED)) return;
    const auto& items = *static_cast<const Json*>(lv_event_get_user_data(event));
    close_menu();
    menu = bind_widget(lv_list_create(lv_layer_top()), "$menu", "ContextMenu", empty);
    if (!menu) return;
    lv_obj_add_event_cb(menu, [](lv_event_t*) { menu = nullptr; }, LV_EVENT_DELETE, nullptr);
    data(menu)["Owner"] = id_of(obj);
    lv_point_t pos{};
    if (auto* input = lv_indev_active()) lv_indev_get_point(input, &pos);
    lv_obj_set_pos(menu, pos.x, pos.y);
    auto add = [](const string& id, const Json& a, const string& text) {
        auto* entry = bind_widget(lv_list_add_button(menu, nullptr, text.c_str()), id, "MenuItem", a);
        if (entry) lv_obj_add_event_cb(entry, clicked, LV_EVENT_CLICKED, nullptr);
    };
    add("$menu.close", empty, LV_SYMBOL_CLOSE " " + translate("TXT.CONTEXTMENU.HEADER"));
    size_t index = 0;
    for (const auto& item : items) add("$menu." + std::to_string(++index), item, caption(item));
    lv_obj_update_layout(menu);
    auto* layer = lv_layer_top();
    lv_obj_set_pos(menu, std::max<int32_t>(0, std::min(pos.x, lv_obj_get_width(layer) - lv_obj_get_width(menu))),
                   std::max<int32_t>(0, std::min(pos.y, lv_obj_get_height(layer) - lv_obj_get_height(menu))));
}

void context_menu(lv_obj_t* obj, const Json& items) {
    if (items.is_null()) return;
    if (!items.is_array()) {
        fail(id_of(obj) + ": expected menu items array");
        return;
    }
    lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(obj, open, LV_EVENT_LONG_PRESSED, const_cast<Json*>(&items));
}
}
