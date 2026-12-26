#include "sysObjFormfieldItem.hpp"
#include "sysObjSQLText.hpp"

namespace x0 {
static const Json& options(lv_obj_t* obj) {
    return get(data(obj).contains("Options") ? data(obj) : attrs(obj), "Options");
}

static const Json& option(lv_obj_t* obj, size_t index) {
    const auto& a = attrs(obj);
    if (flag(a, "AddNoneItem")) {
        if (!index) return get(a, "AddNoneItemValue");
        --index;
    }
    const auto& items = options(obj);
    return items.is_array() && index < items.size() ? get(items[index], "Value") : empty;
}

static void dropdown(lv_obj_t* obj) {
    const auto& a = attrs(obj);
    const auto& items = options(obj);
    auto& value = data(obj)["Value"];
    string labels;
    size_t index = 0, selected = 0;
    if (flag(a, "AddNoneItem")) {
        labels = translate(get(a, "AddNoneItemTxtID"));
        ++index;
    }
    for (const auto& item : items) {
        if (index) labels += '\n';
        labels += item.contains("Display") ? display(get(item, "Display")) : translate(get(item, "TextID"));
        if (value.is_null() ? flag(item, "Default") : display(value) == display(get(item, "Value")))
            selected = index;
        ++index;
    }
    lv_dropdown_set_options(obj, labels.c_str());
    if (index) {
        lv_dropdown_set_selected(obj, selected);
        value = option(obj, selected);
    } else if (data(obj).contains("Options")) value = nullptr;
}

void render_field(lv_obj_t* obj) {
    const auto& type = type_of(obj);
    const auto& a = attrs(obj);
    auto& node = data(obj);
    node["Rendering"] = true;
    if (type == "FormfieldCheckbox") {
        if (flag(node, "Value")) lv_obj_add_state(obj, LV_STATE_CHECKED);
        else lv_obj_remove_state(obj, LV_STATE_CHECKED);
    } else if (type == "FormfieldPulldown" || type == "FormfieldDynPulldown") {
        dropdown(obj);
    } else if (type == "FormfieldLabel") {
        lv_label_set_text(obj, caption(a).c_str());
    } else if (type != "FormfieldHidden") {
        auto placeholder = a.contains("PlaceholderTextID") ?
            translate(get(a, "PlaceholderTextID")) : str(a, "Placeholder");
        lv_textarea_set_placeholder_text(obj, placeholder.c_str());
        lv_textarea_set_text(obj, display(get(node, "Value")).c_str());
        node["Value"] = lv_textarea_get_text(obj);
    }
    node["Rendering"] = false;
}

static void edited(lv_event_t* event) {
    auto* obj = target(event);
    auto& node = data(obj);
    if (flag(node, "Rendering")) return;
    if (lv_obj_has_state(obj, LV_STATE_DISABLED) || attrs(obj).contains("ReadOnly")) {
        render_field(obj);
        return;
    }
    const auto& type = type_of(obj);
    const auto& a = attrs(obj);
    if (!a.contains("AutoUpdateOnChange") && !node.contains("ResetValue"))
        node["ResetValue"] = std::move(node["Value"]);
    if (type == "FormfieldCheckbox") node["Value"] = lv_obj_has_state(obj, LV_STATE_CHECKED);
    else if (type == "FormfieldPulldown" || type == "FormfieldDynPulldown")
        node["Value"] = option(obj, lv_dropdown_get_selected(obj));
    else node["Value"] = lv_textarea_get_text(obj);
    sync_cell(obj);
    const auto& trigger = str(get(a, "OnChange"), "Type");
    bool text = type == "FormfieldText" || type == "FormfieldTextarea";
    if (text && (trigger.empty() || trigger == "change")) {
        if (a.contains("OnChange")) node["PendingChange"] = true;
    } else changed(obj);
}

static void focus_label(lv_event_t* event) {
    auto* obj = target(event);
    const auto& ref = str(attrs(obj), "LabelFor");
    auto* input = widget(str(data(obj), "Form") + ref);
    if (!input) input = widget(ref);
    if (input) lv_obj_send_event(input, LV_EVENT_FOCUSED, nullptr);
}

static void input_focus(lv_event_t* event) {
    auto* obj = target(event);
    auto* keyboard = widget("$keyboard");
    if (lv_event_get_code(event) != LV_EVENT_FOCUSED) {
        if (keyboard && lv_keyboard_get_textarea(keyboard) == obj) lv_obj_delete(keyboard);
        if (flag(data(obj), "PendingChange")) {
            data(obj).erase("PendingChange");
            changed(obj);
        }
        return;
    }
    if (lv_obj_has_state(obj, LV_STATE_DISABLED) || attrs(obj).contains("ReadOnly")) return;
    if (!keyboard) keyboard = bind_widget(lv_keyboard_create(lv_layer_top()), "$keyboard", "Keyboard", empty);
    const auto& a = attrs(obj);
    bool numeric = a.contains("Number") || str(a, "Type") == "number" || str(a, "Type") == "date";
    lv_keyboard_set_mode(keyboard, numeric ? LV_KEYBOARD_MODE_NUMBER : LV_KEYBOARD_MODE_TEXT_LOWER);
    lv_keyboard_set_textarea(keyboard, obj);
}

lv_obj_t* field(lv_obj_t* parent, const string& id, const string& type,
                const Json& a, const Json* initial) {
    lv_obj_t* obj;
    bool select = type == "FormfieldPulldown" || type == "FormfieldDynPulldown";
    bool text = type == "FormfieldText" || type == "FormfieldTextarea";
    if (select) {
        if (a.contains("Options") && !get(a, "Options").is_array()) {
            fail(id + ": Options must be an array");
            return nullptr;
        }
        obj = lv_dropdown_create(parent);
    } else if (type == "FormfieldLabel") obj = lv_label_create(parent);
    else if (type == "FormfieldCheckbox") obj = lv_checkbox_create(parent);
    else if (type == "FormfieldHidden") obj = lv_obj_create(parent);
    else obj = lv_textarea_create(parent);
    bind_widget(obj, id, type, a);
    if (text || select) lv_obj_set_width(obj, lv_pct(100));
    auto& node = data(obj);
    node["KeyID"] = str(a, "KeyID").empty() ? id : str(a, "KeyID");
    if (a.contains("Disabled")) lv_obj_add_state(obj, LV_STATE_DISABLED);
    if (type == "FormfieldLabel") {
        style(obj, str(a, "TextStyle"));
        if (a.contains("LabelFor")) {
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_add_event_cb(obj, focus_label, LV_EVENT_CLICKED, nullptr);
        }
    } else {
        if (initial) node["Value"] = *initial;
        else if (a.contains("GlobalVar") && globals.contains(str(a, "GlobalVar")))
            node["Value"] = get(globals, str(a, "GlobalVar"));
        else node["Value"] = get(a, "Value");
        if (type == "FormfieldHidden") visible(obj, false);
        if (type == "FormfieldCheckbox") {
            lv_checkbox_set_text(obj, "");
            if (node["Value"].is_null()) node["Value"] = false;
        }
        if (text) {
            lv_textarea_set_one_line(obj, type == "FormfieldText");
            if (str(a, "Type") == "password") lv_textarea_set_password_mode(obj, true);
            if (a.contains("Number") || str(a, "Type") == "number")
                lv_textarea_set_accepted_chars(obj, "0123456789-+.");
            if (str(a, "Type") == "date") lv_textarea_set_accepted_chars(obj, "0123456789-");
            int length = number(a, "MaxLength");
            if (length > 0) lv_textarea_set_max_length(obj, length);
            int rows = number(a, "Rows");
            if (rows > 0 && rows <= 256) lv_obj_set_height(obj, rows * 20 + 12);
            for (auto code : {LV_EVENT_FOCUSED, LV_EVENT_DEFOCUSED, LV_EVENT_READY, LV_EVENT_CANCEL})
                lv_obj_add_event_cb(obj, input_focus, code, nullptr);
        }
        if (a.contains("ReadOnly")) lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
        if (type != "FormfieldHidden") lv_obj_add_event_cb(obj, edited, LV_EVENT_VALUE_CHANGED, nullptr);
    }
    render_field(obj);
    if (type == "FormfieldDynPulldown" && !request(obj)) {
        lv_obj_delete(obj);
        return nullptr;
    }
    return obj;
}

bool validate_field(lv_obj_t* obj) {
    const auto& a = attrs(obj);
    const auto& value = get(data(obj), "Value");
    const auto& rule = str(a, "ValidateRef");
    if (flag(data(obj), "Deactivated") || type_of(obj) == "FormfieldLabel" ||
        type_of(obj) == "FormfieldPulldown" || type_of(obj) == "FormfieldDynPulldown") return true;
    bool nullable = flag(a, "ValidateNullable") && display(value).empty();
    bool valid = nullable || rule.empty() || check_value(rule, value, a);
    if (!nullable && !display(value).empty()) {
        if (str(a, "Type") == "date") valid &= check_value("DateInternational", value, a);
        if (a.contains("Number") || str(a, "Type") == "number") valid &= check_value("MinMax", value, a);
    }
    data(obj)["Valid"] = valid;
    if (!rule.empty() || !valid || str(a, "Type") == "date" || a.contains("Number") ||
        str(a, "Type") == "number") {
        lv_obj_set_style_border_width(obj, 1, 0);
        lv_obj_set_style_border_color(obj, lv_color_hex(valid ? 0x198754 : 0xdc3545), 0);
        style(obj, str(a, valid ? "StyleValidateOk" : "StyleValidateFail"));
    }
    return valid;
}
}
