#pragma once
#include "../internal.hpp"

namespace x0::ui {

// A highlighted box with one text per "Text" entry (Type "InfoParagraph").
class SysObjInfoParagraph final : public SysObjBase {
private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override;
    bool init(const JsonMinimal* initial) override;
};

}
