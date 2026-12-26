#pragma once
#include "../internal.hpp"

namespace x0::ui {

// The place where forms and lists report errors (Type "ErrorContainer"):
// a label that is hidden while there is nothing to report.
class SysObjErrorContainer final : public SysObjBase {
public:
    static SysObjErrorContainer* find(const std::string& id);
    // Reports message in the container named by attributes["ErrorContainer"]
    // and to the host; an empty message clears the container.
    static void show(const JsonMinimal& attributes, const std::string& message);
    static void hideAll();

    void displayError(const std::string& message);

private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override;
    bool init(const JsonMinimal* initial) override;
};

}
