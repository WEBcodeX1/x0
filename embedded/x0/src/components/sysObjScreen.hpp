#pragma once
#include "../internal.hpp"

namespace x0::ui {

// The root of a mounted screen (compare sysScreen.js): a scrollable container
// that creates the components of its skeleton.json entry. Its ID is the
// screen ID.
class SysObjScreen final : public SysObjBase {
private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override;
    bool init(const JsonMinimal* initial) override;
};

}
