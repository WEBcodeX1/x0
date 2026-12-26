#include "sysObjSQLText.hpp"
#include "sysObjFormfieldItem.hpp"
#include "sysObjTabContainer.hpp"

namespace x0 {
string translate(const Json& text) {
    if (!text.is_string()) return display(text);
    const auto& key = text.get_ref<const string&>();
    Json value;
    if (host && host("text", key, text, value) && value.is_string()) return display(value);
    return "Missing Text with ID:" + key;
}

string icon(const Json& token) {
    if (!token.is_string()) return {};
    const auto& name = token.get_ref<const string&>();
    Json glyph;
    if (host && host("icon", name, token, glyph) && glyph.is_string()) return display(glyph);
    if (name.find("trash") != string::npos) return LV_SYMBOL_TRASH;
    if (name.find("xmark") != string::npos) return LV_SYMBOL_CLOSE;
    if (name.find("left") != string::npos) return LV_SYMBOL_LEFT;
    if (name.find("right") != string::npos) return LV_SYMBOL_RIGHT;
    if (name.find("arrow-up") != string::npos) return LV_SYMBOL_UP;
    if (name.find("arrow-down") != string::npos) return LV_SYMBOL_DOWN;
    if (name.find("floppy") != string::npos) return LV_SYMBOL_SAVE;
    if (name.find("copy") != string::npos) return LV_SYMBOL_COPY;
    if (name.find("paste") != string::npos) return LV_SYMBOL_PASTE;
    if (name.find("list") != string::npos) return LV_SYMBOL_LIST;
    return LV_SYMBOL_BULLET;
}

string caption(const Json& a) {
    if (a.contains("HeaderTextID")) {
        const auto glyph = icon(get(a, "HeaderIconStyle"));
        return (glyph.empty() ? "" : glyph + " ") + translate(get(a, "HeaderTextID"));
    }
    if (a.contains("DOMValue")) {
        const auto& value = get(a, "DOMValue");
        return str(a, "DOMValue").rfind("<i ", 0) == 0 ? icon(value) : display(value);
    }
    auto text = translate(get(a, a.contains("TextID") ? "TextID" : "ID"));
    if (a.contains("FormButton")) return text;
    if (a.contains("IconStyle")) text = icon(get(a, "IconStyle")) + " " + text;
    if (a.contains("IconStylePost")) text += " " + icon(get(a, "IconStylePost"));
    return text;
}

lv_obj_t* label(lv_obj_t* parent, const string& id, const Json& a) {
    auto* obj = bind_widget(lv_label_create(parent), id, "SQLText", a);
    if (!obj) return nullptr;
    lv_obj_set_width(obj, lv_pct(100));
    lv_label_set_long_mode(obj, LV_LABEL_LONG_WRAP);
    lv_label_set_text(obj, caption(a).c_str());
    return obj;
}

void refresh_text() {
    for (const auto& entry : widgets) {
        auto* obj = entry.second;
        const auto& type = type_of(obj);
        if (type == "SQLText") lv_label_set_text(obj, caption(attrs(obj)).c_str());
        else if (type == "Button" || type == "ButtonInternal" || type == "Link" ||
                 (type == "ButtonCallback" && attrs(obj).is_object()))
            lv_label_set_text(lv_obj_get_child(obj, 0), caption(attrs(obj)).c_str());
        else if (type == "TabContainer") tab_titles(obj);
        else if (type.rfind("Formfield", 0) == 0 && type != "FormfieldList") render_field(obj);
    }
}
}
