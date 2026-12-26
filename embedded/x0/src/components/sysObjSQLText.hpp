#pragma once
#include "../internal.hpp"

namespace x0::ui {

// A translated text (Types "SQLText" and "Text"): a wrapping label.
class SysObjSQLText final : public SysObjBase {
public:
    void refreshText() override;

private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override;
    bool init(const JsonMinimal* initial) override;
};

}
