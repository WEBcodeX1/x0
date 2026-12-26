#include "sysObjScreen.hpp"

namespace x0::ui {
namespace {
// RefID names the logical parent and drives the recursion; ElementID, if
// present, names the component that takes the widget instead.
bool place(const SysObjBase& parent, const JsonMinimal& placements, size_t& count) {
    for (const auto& item : placements) {
        const auto entry = item.begin();
        if (str(*entry, "RefID") != parent.id()) continue;
        const auto& slot = str(*entry, "ElementID");
        const auto* destination = slot.empty() ? &parent : SysObjFactory::find(slot);
        if (!destination) return fail(entry.key() + ": missing ElementID " + slot);
        const auto* child = SysObjFactory::create(destination->handle(), entry.key());
        if (!child || !place(*child, placements, count)) return false;
        ++count;
    }
    return true;
}
}

lv_obj_t* SysObjScreen::createWidget(lv_obj_t* parent) const {
    return createBox(parent);
}

bool SysObjScreen::init(const JsonMinimal*) {
    lv_obj_set_size(handle(), lv_pct(100), lv_pct(100));
    lv_obj_add_flag(handle(), LV_OBJ_FLAG_SCROLLABLE);
    const auto& placements = get(skeleton(), id());
    size_t count = 0;
    if (!place(*this, placements, count)) return false;
    return count == placements.size() || fail(id() + ": unreachable or cyclic RefID");
}
}
