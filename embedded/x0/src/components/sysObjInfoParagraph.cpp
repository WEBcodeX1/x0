#include "sysObjInfoParagraph.hpp"
#include "sysObjSQLText.hpp"

namespace x0 {
lv_obj_t* paragraph(lv_obj_t* parent, const string& id, const Json& a) {
    const auto& texts = get(a, "Text");
    if (!texts.is_array()) {
        fail(id + ": Text must be an array");
        return nullptr;
    }
    auto* obj = bind_widget(box(parent), id, "InfoParagraph", a);
    if (!a.contains("Style")) style(obj, "p-3 border rounded bg-info");
    auto* column = box(obj);
    int index = 0;
    for (const auto& text : texts) {
        if (!text.is_object() || !label(column, id + "Text" + std::to_string(++index), text)) {
            fail(id + ": invalid Text entry");
            lv_obj_delete(obj);
            return nullptr;
        }
    }
    return obj;
}
}
