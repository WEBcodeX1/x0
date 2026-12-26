#pragma once
#include "sysObjButton.hpp"

namespace x0::ui {

// A button without a service call: validation, action and events only
// (Types "ButtonInternal" and "Link").
class SysObjButtonInternal final : public SysObjButton {
private:
    void onClick() override;
};

}
