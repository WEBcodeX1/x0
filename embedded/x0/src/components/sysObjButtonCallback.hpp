#pragma once
#include "sysObjButton.hpp"

namespace x0::ui {

// A button that calls a function of another component (Type "ButtonCallback").
// A list handles the calls of its pagination buttons; any other call is
// passed to the host as "callback".
class SysObjButtonCallback final : public SysObjButton {
public:
    static SysObjButtonCallback* find(const std::string& id);
    // Creates a button with fixed text that calls function of owner.
    static SysObjButtonCallback* create(lv_obj_t* parent, const std::string& id,
                                        const std::string& owner, const std::string& function,
                                        const JsonMinimal& arguments, const std::string& text);

    void setCallback(const std::string& owner, const std::string& function,
                     const JsonMinimal& arguments);

private:
    void onClick() override;
};

}
