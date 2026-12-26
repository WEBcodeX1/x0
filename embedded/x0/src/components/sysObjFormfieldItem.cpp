#include "sysObjFormfieldItem.hpp"
#include "sysObjErrorContainer.hpp"
#include "sysObjList.hpp"

namespace x0::ui {
namespace {
const char* const kKeyboard = "$keyboard";

// The on-screen keyboard, created on the top layer while a text is edited.
class SysObjKeyboard final : public SysObjBase {
private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override {
        return lv_keyboard_create(parent);
    }
};
}

//- SysObjFormfieldItem

void SysObjFormfieldItem::initKey() {
    const auto& a = attributes();
    state()["KeyID"] = str(a, "KeyID").empty() ? id() : str(a, "KeyID");
    if (a.contains("Disabled")) lv_obj_add_state(handle(), LV_STATE_DISABLED);
}

bool SysObjFormfieldItem::init(const JsonMinimal* initial) {
    const auto& a = attributes();
    auto& node = state();
    initKey();
    if (initial) node["Value"] = *initial;
    else if (a.contains("GlobalVar") && globals().contains(str(a, "GlobalVar")))
        node["Value"] = get(globals(), str(a, "GlobalVar"));
    else node["Value"] = get(a, "Value");
    if (isReadOnly()) lv_obj_remove_flag(handle(), LV_OBJ_FLAG_CLICKABLE);
    return true;
}

bool SysObjFormfieldItem::isReadOnly() const { return attributes().contains("ReadOnly"); }

bool SysObjFormfieldItem::isNumeric() const {
    return attributes().contains("Number") || str(attributes(), "Type") == "number";
}

void SysObjFormfieldItem::render() {}
void SysObjFormfieldItem::readInput() {}

void SysObjFormfieldItem::redraw() {
    state()["Rendering"] = true;
    render();
    state()["Rendering"] = false;
}

void SysObjFormfieldItem::refreshText() { redraw(); }

bool SysObjFormfieldItem::setValue(const JsonMinimal& value) {
    auto& node = state();
    if (!node.contains("Value")) return SysObjBase::setValue(value);
    node["Value"] = value;
    node.erase("ResetValue");
    node.erase("PendingChange");
    redraw();
    SysObjList::syncCell(*this);
    return true;
}

bool SysObjFormfieldItem::reset() {
    const auto& a = attributes();
    if (a.contains("GlobalVar")) return setValue(get(globals(), str(a, "GlobalVar")));
    if (state().contains("ResetValue")) return setValue(get(state(), "ResetValue"));
    redraw();
    return true;
}

bool SysObjFormfieldItem::validate() {
    const auto& a = attributes();
    const auto& value = get(state(), "Value");
    const auto& rule = str(a, "ValidateRef");
    if (flag(state(), "Deactivated")) return true;
    bool nullable = flag(a, "ValidateNullable") && display(value).empty();
    bool valid = nullable || rule.empty() || checkValue(rule, value, a);
    if (!nullable && !display(value).empty()) {
        if (str(a, "Type") == "date") valid &= checkValue("DateInternational", value, a);
        if (isNumeric()) valid &= checkValue("MinMax", value, a);
    }
    state()["Valid"] = valid;
    if (!rule.empty() || !valid || str(a, "Type") == "date" || isNumeric()) {
        lv_obj_set_style_border_width(handle(), 1, 0);
        lv_obj_set_style_border_color(handle(), lv_color_hex(valid ? 0x198754 : 0xdc3545), 0);
        applyStyle(str(a, valid ? "StyleValidateOk" : "StyleValidateFail"));
    }
    return valid;
}

bool SysObjFormfieldItem::acceptInput() {
    auto& node = state();
    if (flag(node, "Rendering")) return false;
    if (isDisabled() || isReadOnly()) {
        redraw();
        return false;
    }
    if (!attributes().contains("AutoUpdateOnChange") && !node.contains("ResetValue"))
        node["ResetValue"] = std::move(node["Value"]);
    readInput();
    SysObjList::syncCell(*this);
    return true;
}

void SysObjFormfieldItem::onValueChanged() {
    if (acceptInput()) processOnChange();
}

void SysObjFormfieldItem::processOnChange() {
    const auto& changes = get(attributes(), "OnChange");
    const auto& value = get(state(), "Value");
    auto run = [&](const JsonMinimal& change) {
        const auto& id = str(change, "ObjectID");
        if (!id.empty()) {
            auto* to = SysObjFactory::find(id);
            if (!to) to = SysObjFactory::find(str(state(), "Form") + id);
            if (!to) {
                fail("missing change target: " + id);
                return;
            }
            if (matches(get(change, "EnableOnValues"), value)) to->setDisabled(false);
            if (matches(get(change, "DisableOnValues"), value)) to->setDisabled(true);
            bool activate = matches(get(change, "ActivateOnValues"), value);
            if (activate || matches(get(change, "DeactivateOnValues"), value)) {
                to->setVisible(activate);
                to->setActivated(activate);
            }
        }
        fireEvents(get(change, "FireEvents"));
    };
    if (changes.is_array()) for (const auto& item : changes) run(item);
    else if (changes.is_object()) run(changes);
    if (!changes.is_null()) SysObjErrorContainer::hideAll();
}

//- SysObjFormfieldItemText, SysObjFormfieldItemTextarea

SysObjFormfieldItemText::~SysObjFormfieldItemText() {
    closeKeyboard(true);
}

lv_obj_t* SysObjFormfieldItemText::createWidget(lv_obj_t* parent) const {
    return lv_textarea_create(parent);
}

bool SysObjFormfieldItemText::init(const JsonMinimal* initial) { return initText(initial, true); }
bool SysObjFormfieldItemTextarea::init(const JsonMinimal* initial) { return initText(initial, false); }

bool SysObjFormfieldItemText::initText(const JsonMinimal* initial, bool oneLine) {
    const auto& a = attributes();
    auto* obj = handle();
    SysObjFormfieldItem::init(initial);
    lv_obj_set_width(obj, lv_pct(100));
    lv_textarea_set_one_line(obj, oneLine);
    if (str(a, "Type") == "password") lv_textarea_set_password_mode(obj, true);
    if (isNumeric()) lv_textarea_set_accepted_chars(obj, "0123456789-+.");
    if (str(a, "Type") == "date") lv_textarea_set_accepted_chars(obj, "0123456789-");
    int length = number(a, "MaxLength");
    if (length > 0) lv_textarea_set_max_length(obj, length);
    int rows = number(a, "Rows");
    if (rows > 0 && rows <= 256) lv_obj_set_height(obj, rows * 20 + 12);
    for (auto code : {LV_EVENT_FOCUSED, LV_EVENT_DEFOCUSED, LV_EVENT_READY, LV_EVENT_CANCEL,
                      LV_EVENT_VALUE_CHANGED})
        listen(code);
    redraw();
    return true;
}

void SysObjFormfieldItemText::render() {
    const auto& a = attributes();
    auto placeholder = a.contains("PlaceholderTextID") ?
        translate(get(a, "PlaceholderTextID")) : str(a, "Placeholder");
    lv_textarea_set_placeholder_text(handle(), placeholder.c_str());
    lv_textarea_set_text(handle(), display(get(state(), "Value")).c_str());
    readInput();
}

void SysObjFormfieldItemText::readInput() {
    state()["Value"] = lv_textarea_get_text(handle());
}

// A text reports its change when editing ends, unless "OnChange" asks for
// another trigger.
void SysObjFormfieldItemText::onValueChanged() {
    if (!acceptInput()) return;
    const auto& trigger = str(get(attributes(), "OnChange"), "Type");
    if (trigger.empty() || trigger == "change") {
        if (attributes().contains("OnChange")) state()["PendingChange"] = true;
    } else processOnChange();
}

void SysObjFormfieldItemText::onFocus() {
    if (isDisabled() || isReadOnly()) return;
    auto* keyboard = SysObjFactory::find(kKeyboard);
    if (!keyboard)
        keyboard = SysObjFactory::emplace<SysObjKeyboard>(lv_layer_top(), kKeyboard, "Keyboard", kNull);
    if (!keyboard) return;
    bool numeric = isNumeric() || str(attributes(), "Type") == "date";
    lv_keyboard_set_mode(keyboard->handle(), numeric ? LV_KEYBOARD_MODE_NUMBER : LV_KEYBOARD_MODE_TEXT_LOWER);
    lv_keyboard_set_textarea(keyboard->handle(), handle());
}

void SysObjFormfieldItemText::onBlur() {
    closeKeyboard(false);
    if (flag(state(), "PendingChange")) {
        state().erase("PendingChange");
        processOnChange();
    }
}

// Closes the keyboard if it edits this text. detach: the text is going away.
void SysObjFormfieldItemText::closeKeyboard(bool detach) {
    auto* keyboard = handle() ? SysObjFactory::find(kKeyboard) : nullptr;
    if (!keyboard || lv_keyboard_get_textarea(keyboard->handle()) != handle()) return;
    if (detach) lv_keyboard_set_textarea(keyboard->handle(), nullptr);
    SysObjFactory::destroy(*keyboard);
}

//- SysObjFormfieldItemPulldown, SysObjFormfieldItemDynPulldown

lv_obj_t* SysObjFormfieldItemPulldown::createWidget(lv_obj_t* parent) const {
    return lv_dropdown_create(parent);
}

bool SysObjFormfieldItemPulldown::init(const JsonMinimal* initial) {
    const auto& a = attributes();
    if (a.contains("Options") && !get(a, "Options").is_array())
        return fail(id() + ": Options must be an array");
    SysObjFormfieldItem::init(initial);
    lv_obj_set_width(handle(), lv_pct(100));
    listen(LV_EVENT_VALUE_CHANGED);
    redraw();
    return true;
}

// A selection is always one of its options.
bool SysObjFormfieldItemPulldown::validate() { return true; }

// Options received from a service replace the ones of the attributes.
const JsonMinimal& SysObjFormfieldItemPulldown::options() const {
    return get(state().contains("Options") ? state() : attributes(), "Options");
}

const JsonMinimal& SysObjFormfieldItemPulldown::option(size_t index) const {
    const auto& a = attributes();
    if (flag(a, "AddNoneItem")) {
        if (!index) return get(a, "AddNoneItemValue");
        --index;
    }
    const auto& items = options();
    return items.is_array() && index < items.size() ? get(items[index], "Value") : kNull;
}

void SysObjFormfieldItemPulldown::render() {
    const auto& a = attributes();
    const auto& items = options();
    auto& value = state()["Value"];
    std::string labels;
    size_t index = 0, selected = 0;
    if (flag(a, "AddNoneItem")) {
        labels = translate(get(a, "AddNoneItemTxtID"));
        ++index;
    }
    for (const auto& item : items) {
        if (index) labels += '\n';
        labels += item.contains("Display") ? display(get(item, "Display")) : translate(get(item, "TextID"));
        if (value.is_null() ? flag(item, "Default") : display(value) == display(get(item, "Value")))
            selected = index;
        ++index;
    }
    lv_dropdown_set_options(handle(), labels.c_str());
    if (index) {
        lv_dropdown_set_selected(handle(), selected);
        value = option(selected);
    } else if (state().contains("Options")) value = nullptr;
}

void SysObjFormfieldItemPulldown::readInput() {
    state()["Value"] = option(lv_dropdown_get_selected(handle()));
}

bool SysObjFormfieldItemDynPulldown::init(const JsonMinimal* initial) {
    return SysObjFormfieldItemPulldown::init(initial) && callService("ServiceURL", "ServiceID");
}

void SysObjFormfieldItemDynPulldown::update() {
    callService("ServiceURL", "ServiceID");
}

bool SysObjFormfieldItemDynPulldown::onServiceResult(const JsonMinimal& result) {
    if (!result.is_array()) return fail(id() + ": expected options array");
    state()["Options"] = result;
    redraw();
    return true;
}

//- SysObjFormfieldItemCheckbox

lv_obj_t* SysObjFormfieldItemCheckbox::createWidget(lv_obj_t* parent) const {
    return lv_checkbox_create(parent);
}

bool SysObjFormfieldItemCheckbox::init(const JsonMinimal* initial) {
    SysObjFormfieldItem::init(initial);
    lv_checkbox_set_text(handle(), "");
    if (state()["Value"].is_null()) state()["Value"] = false;
    listen(LV_EVENT_VALUE_CHANGED);
    redraw();
    return true;
}

void SysObjFormfieldItemCheckbox::render() {
    if (flag(state(), "Value")) lv_obj_add_state(handle(), LV_STATE_CHECKED);
    else lv_obj_remove_state(handle(), LV_STATE_CHECKED);
}

void SysObjFormfieldItemCheckbox::readInput() {
    state()["Value"] = lv_obj_has_state(handle(), LV_STATE_CHECKED);
}

//- SysObjFormfieldItemLabel

lv_obj_t* SysObjFormfieldItemLabel::createWidget(lv_obj_t* parent) const {
    return lv_label_create(parent);
}

bool SysObjFormfieldItemLabel::init(const JsonMinimal*) {
    const auto& a = attributes();
    initKey();
    applyStyle(str(a, "TextStyle"));
    if (a.contains("LabelFor")) {
        lv_obj_add_flag(handle(), LV_OBJ_FLAG_CLICKABLE);
        listen(LV_EVENT_CLICKED);
    }
    redraw();
    return true;
}

bool SysObjFormfieldItemLabel::validate() { return true; }
bool SysObjFormfieldItemLabel::reset() { return true; }

void SysObjFormfieldItemLabel::render() {
    lv_label_set_text(handle(), caption(attributes()).c_str());
}

void SysObjFormfieldItemLabel::onClick() {
    const auto& ref = str(attributes(), "LabelFor");
    auto* input = SysObjFactory::find(str(state(), "Form") + ref);
    if (!input) input = SysObjFactory::find(ref);
    if (input) lv_obj_send_event(input->handle(), LV_EVENT_FOCUSED, nullptr);
}

//- SysObjFormfieldItemHidden

lv_obj_t* SysObjFormfieldItemHidden::createWidget(lv_obj_t* parent) const {
    return lv_obj_create(parent);
}

bool SysObjFormfieldItemHidden::init(const JsonMinimal* initial) {
    SysObjFormfieldItem::init(initial);
    setVisible(false);
    redraw();
    return true;
}
}
