#include "internal.hpp"
#include "components/sysObjList.hpp"
#include "components/sysObjTabContainer.hpp"
#include <algorithm>
#include <cctype>

// Actions and events that connect components with each other.
namespace x0::ui {
SysObjBase* require(const std::string& id, const char* role) {
    auto* obj = SysObjFactory::find(id);
    if (!obj) fail(std::string("missing ") + role + ": " + id);
    return obj;
}

bool matches(const JsonMinimal& choices, const JsonMinimal& value) {
    for (const auto& choice : choices)
        if (choice == value || (choice.is_primitive() && value.is_primitive() &&
                               display(choice) == display(value))) return true;
    return false;
}

bool processAction(const JsonMinimal& a, SysObjBase& source) {
    std::string op = str(a, "Action");
    std::transform(op.begin(), op.end(), op.begin(), [](unsigned char c) { return std::tolower(c); });
    if (op.empty()) return true;
    if (op == "set" || op == "append") {
        const auto* from = SysObjFactory::find(str(a, "SrcDataObject"));
        auto* to = SysObjFactory::find(str(a, "DstDataObject"));
        if (!from || !to) return fail("unresolved data action: " + op);
        JsonMinimal values;
        from->getData(values);
        return to->setData(values);
    }
    if (op == "remove" || op == "remove-selected")
        return SysObjList::removeRows(source, op == "remove-selected");
    if (op == "tabswitch") {
        const auto& id = str(a, "TabContainer");
        auto* tabs = SysObjTabContainer::find(id);
        return tabs ? tabs->switchTab(str(a, "Tab")) : fail("invalid tab container: " + id);
    }
    if (op == "setglobalvar") {
        globals()[str(a, "SetVar")] = get(a, "SetValue");
        return true;
    }
    if (op == "switchscreen" || op == "openoverlay" || op == "closeoverlay")
        return emit(op.c_str(), str(a, "ScreenID"), a);
    auto* obj = require(str(a, "DstObjectID"), "action target");
    if (!obj) return false;
    if (op == "reset") return obj->reset();
    if (op == "enable" || op == "disable") obj->setVisible(op == "enable");
    else if (op == "activate" || op == "deactivate") obj->setActivated(op == "activate");
    else return fail("unknown action: " + op);
    return true;
}

void fireEvents(const JsonMinimal& events) {
    for (const auto& event : events) {
        const auto id = event.is_string() ? display(event) : str(event, "EventID");
        if (hasHost()) emit("event", id, event);
        SysObjFactory::forEach([&event](SysObjBase& obj) {
            if (matches(get(obj.attributes(), "UpdateOnEvents"), event)) obj.update();
        });
    }
}
}
