#include "sysObjDiv.hpp"

namespace x0::ui {
lv_obj_t* SysObjDiv::createWidget(lv_obj_t* parent) const {
    return createBox(parent);
}

bool SysObjDiv::init(const JsonMinimal*) {
    if (str(attributes(), "DOMType") == "hr") {
        lv_obj_set_height(handle(), 1);
        lv_obj_set_style_bg_opa(handle(), LV_OPA_50, 0);
    }
    return true;
}
}
