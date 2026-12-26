#pragma once
#include "../internal.hpp"

namespace x0::ui {

// The context menu of a form, list row or list header: one list on the top
// layer, opened by a long press, with an entry for closing and one entry per
// menu item. Only one menu is open at a time.
class SysObjContextMenu final : public SysObjBase {
public:
    // Whether items describe a menu. Malformed items are reported for owner.
    static bool available(const SysObjBase& owner, const JsonMinimal& items);
    static void open(const SysObjBase& owner, const JsonMinimal& items);
    static void close();
    // Closes the menu if owner opened it. Every owner calls this when it is
    // destroyed, so an open menu never refers to a component that is gone.
    static void close(const SysObjBase& owner);

private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override;
};

}
