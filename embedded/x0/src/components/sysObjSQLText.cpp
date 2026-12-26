#include "sysObjSQLText.hpp"

namespace x0::ui {
lv_obj_t* SysObjSQLText::createWidget(lv_obj_t* parent) const {
    return lv_label_create(parent);
}

bool SysObjSQLText::init(const JsonMinimal*) {
    lv_obj_set_width(handle(), lv_pct(100));
    lv_label_set_long_mode(handle(), LV_LABEL_LONG_WRAP);
    refreshText();
    return true;
}

void SysObjSQLText::refreshText() {
    lv_label_set_text(handle(), caption(attributes()).c_str());
}
}
