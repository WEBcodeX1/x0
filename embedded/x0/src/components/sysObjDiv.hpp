#pragma once
#include "../internal.hpp"

namespace x0::ui {

// A layout container (Types "Div" and "DivUnique"); DOMType "hr" draws a rule.
class SysObjDiv final : public SysObjBase {
private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override;
    bool init(const JsonMinimal* initial) override;
};

}
