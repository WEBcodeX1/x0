#include "sysObjInfoParagraph.hpp"

namespace x0::ui {
lv_obj_t* SysObjInfoParagraph::createWidget(lv_obj_t* parent) const {
    return createBox(parent);
}

bool SysObjInfoParagraph::init(const JsonMinimal*) {
    const auto& texts = get(attributes(), "Text");
    if (!texts.is_array()) return fail(id() + ": Text must be an array");
    if (!attributes().contains("Style")) applyStyle("p-3 border rounded bg-info");
    auto* column = createBox(handle());
    int index = 0;
    for (const auto& text : texts) {
        if (!text.is_object() ||
            !SysObjFactory::createOfType(column, id() + "Text" + std::to_string(++index), "SQLText", text))
            return fail(id() + ": invalid Text entry");
    }
    return true;
}
}
