#pragma once
#include "../internal.hpp"

namespace x0::ui {

// A tab view (Type "TabContainer"). Each tab page is the component
// "<TabID>Content", the target of ElementID placements in skeleton.json.
// Its value is the ID of the active tab.
class SysObjTabContainer final : public SysObjBase {
public:
    static SysObjTabContainer* find(const std::string& id);

    bool switchTab(const std::string& tab);
    bool setValue(const JsonMinimal& value) override;
    // Returns to the default tab.
    bool reset() override;
    void refreshText() override;

private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override;
    bool init(const JsonMinimal* initial) override;
    void onValueChanged() override;
    void activate(const JsonMinimal& tab);
};

}
