#pragma once
#include "../internal.hpp"

namespace x0::ui {

// A form (Type "FormfieldList"): the form items named by "ObjectIDs",
// arranged in a grid, validated together and reachable by their KeyID.
class SysObjFormfieldList final : public SysObjBase {
public:
    ~SysObjFormfieldList() override;

    bool validate() override;
    bool reset() override;

private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override;
    bool init(const JsonMinimal* initial) override;
    void onLongPress() override;
};

}
