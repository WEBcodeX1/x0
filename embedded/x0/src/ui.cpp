#include "internal.hpp"
#include "components/sysObjButtonCallback.hpp"
#include "components/sysObjScreen.hpp"
#include "components/sysObjTabContainer.hpp"

// The application interface declared in x0/ui.hpp, on top of the components.
namespace x0 {
using ui::SysObjBase;
using ui::SysObjFactory;

void set_theme(Theme theme) { ui::setTheme(theme); }
void set_handler(Handler handler) { ui::setHost(handler); }
const std::string& last_error() { return ui::lastError(); }

bool load(const std::string& directory, const std::string& screen) {
    unmount();
    return ui::loadMetadata(directory, screen);
}

bool mount(lv_obj_t* parent, const std::string& screen, Handler handler) {
    if (!parent || !ui::skeleton().contains(screen)) return ui::fail("invalid mount: " + screen);
    unmount();
    ui::setHost(handler);
    if (SysObjFactory::emplace<ui::SysObjScreen>(parent, screen, "Screen", ui::kNull)) return true;
    unmount();
    return false;
}

void unmount() {
    SysObjFactory::destroyAll();
    ui::setHost(nullptr);
    ui::globals().clear();
}

lv_obj_t* create(lv_obj_t* parent, const std::string& id) {
    const auto* obj = SysObjFactory::create(parent, id);
    return obj ? obj->handle() : nullptr;
}

lv_obj_t* widget(const std::string& id) {
    const auto* obj = SysObjFactory::find(id);
    return obj ? obj->handle() : nullptr;
}

const JsonMinimal* state(const std::string& id) {
    const auto* obj = SysObjFactory::find(id);
    return obj ? &obj->state() : nullptr;
}

const JsonMinimal& attributes(const std::string& id) {
    if (const auto* obj = SysObjFactory::find(id)) return obj->attributes();
    const auto& def = ui::get(ui::definitions(), id);
    const auto& base = ui::str(def, "BaseID");
    return ui::get(base.empty() ? def : ui::get(ui::definitions(), base), "Attributes");
}

bool set_value(const std::string& id, const JsonMinimal& value) {
    auto* obj = SysObjFactory::find(id);
    return obj ? obj->setValue(value) : ui::fail("unknown object: " + id);
}

bool set_callback(const std::string& id, const std::string& owner,
                  const std::string& function, const JsonMinimal& arguments) {
    auto* button = ui::SysObjButtonCallback::find(id);
    if (!button) return ui::fail("invalid callback button: " + id);
    button->setCallback(owner, function, arguments);
    return true;
}

bool validate(const std::string& id) {
    auto* obj = ui::require(id, "validation target");
    return obj && obj->validate();
}

bool reset(const std::string& id) {
    auto* obj = ui::require(id, "reset target");
    return obj && obj->reset();
}

bool switch_tab(const std::string& id, const std::string& tab) {
    auto* tabs = ui::SysObjTabContainer::find(id);
    return tabs ? tabs->switchTab(tab) : ui::fail("invalid tab container: " + id);
}

bool complete(const std::string& id, std::uint32_t request, const JsonMinimal& result) {
    auto* obj = SysObjFactory::find(id);
    return obj ? obj->completeService(request, result) : ui::fail(id + ": stale request");
}

void fire(const JsonMinimal& events) { ui::fireEvents(events); }

void refresh_text() {
    SysObjFactory::forEach([](SysObjBase& obj) { obj.refreshText(); });
}
}
