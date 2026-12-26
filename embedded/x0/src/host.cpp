#include "internal.hpp"

// The bridge to the board application: host operations and translated texts.
namespace x0::ui {
namespace {
Handler host = nullptr;
}

void setHost(Handler handler) { host = handler; }
bool hasHost() { return host != nullptr; }

bool invoke(const char* operation, const std::string& id,
            const JsonMinimal& arguments, JsonMinimal& result) {
    return (host && host(operation, id, arguments, result)) ||
           fail(id + ": unhandled operation " + operation);
}

bool emit(const char* operation, const std::string& id, const JsonMinimal& arguments) {
    JsonMinimal result;
    return invoke(operation, id, arguments, result);
}

std::string translate(const JsonMinimal& text) {
    if (!text.is_string()) return display(text);
    const auto& key = text.get_ref<const std::string&>();
    JsonMinimal value;
    if (host && host("text", key, text, value) && value.is_string()) return display(value);
    return "Missing Text with ID:" + key;
}

std::string icon(const JsonMinimal& token) {
    if (!token.is_string()) return {};
    const auto& name = token.get_ref<const std::string&>();
    JsonMinimal glyph;
    if (host && host("icon", name, token, glyph) && glyph.is_string()) return display(glyph);
    if (name.find("trash") != std::string::npos) return LV_SYMBOL_TRASH;
    if (name.find("xmark") != std::string::npos) return LV_SYMBOL_CLOSE;
    if (name.find("left") != std::string::npos) return LV_SYMBOL_LEFT;
    if (name.find("right") != std::string::npos) return LV_SYMBOL_RIGHT;
    if (name.find("arrow-up") != std::string::npos) return LV_SYMBOL_UP;
    if (name.find("arrow-down") != std::string::npos) return LV_SYMBOL_DOWN;
    if (name.find("floppy") != std::string::npos) return LV_SYMBOL_SAVE;
    if (name.find("copy") != std::string::npos) return LV_SYMBOL_COPY;
    if (name.find("paste") != std::string::npos) return LV_SYMBOL_PASTE;
    if (name.find("list") != std::string::npos) return LV_SYMBOL_LIST;
    return LV_SYMBOL_BULLET;
}

std::string caption(const JsonMinimal& a) {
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
}
