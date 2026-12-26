#pragma once
#include "../internal.hpp"

namespace x0::ui {

// A button that validates, runs its action and then calls its "OnClick"
// service (Type "Button"). It is also the base of the other button types.
class SysObjButton : public SysObjBase {
public:
    void setText(const std::string& text);
    void refreshText() override;

protected:
    lv_obj_t* createWidget(lv_obj_t* parent) const override;
    bool init(const JsonMinimal* initial) override;
    void onClick() override;
    // Runs the "OnResult" actions.
    bool onServiceResult(const JsonMinimal& result) override;

    // Validation, action and events of a click. Returns false if the click
    // was rejected or if the button did not survive its own action.
    bool processActions();
};

}
