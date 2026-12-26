#include "components/sysObjFormfieldItem.hpp"
#include "components/sysObjFormfieldList.hpp"
#include "components/sysObjList.hpp"
#include <cctype>

namespace x0 {
bool invoke(const char* op, const string& id, const Json& args, Json& result) {
    return (host && host(op, id, args, result)) || fail(id + ": unhandled operation " + op);
}

bool emit(const char* op, const string& id, const Json& args) {
    Json result;
    return invoke(op, id, args, result);
}

void show_error(const Json& a, const string& message) {
    const auto& id = str(a, "ErrorContainer");
    if (!id.empty()) {
        auto* feedback = widget(id);
        if (feedback && type_of(feedback) == "Feedback") {
            lv_label_set_text(feedback, message.c_str());
            visible(feedback, !message.empty());
        }
        if (host) emit("error", id, message);
    }
    if (!message.empty()) fail(id.empty() ? message : id + ": " + message);
}

void collect(lv_obj_t* obj, Json& out, bool raw) {
    if (owned(obj) && data(obj).contains("Value")) {
        const auto& node = data(obj);
        const auto& key = str(node, "KeyID").empty() ? id_of(obj) : str(node, "KeyID");
        if (raw) {
            auto& item = out[id_of(obj)];
            item["ObjectType"] = type_of(obj);
            item["KeyID"] = key;
            item["ObjectValue"] = get(node, "Value");
        } else out[key] = get(node, "Value");
        return;
    }
    for (uint32_t i = 0; i < lv_obj_get_child_count(obj); ++i)
        collect(lv_obj_get_child(obj, i), out, raw);
}

bool apply(lv_obj_t* obj, const Json& values) {
    if (!obj || !values.is_object()) return fail("expected target and key/value data");
    if (owned(obj)) {
        if (type_of(obj) == "ListHeader") obj = widget(str(data(obj), "List"));
        if (!obj) return fail("missing list");
        if (type_of(obj) == "List") return append(obj, values);
        if (data(obj).contains("Value")) {
            const auto& key = str(data(obj), "KeyID");
            return !values.contains(key) || set_value(id_of(obj), get(values, key));
        }
    }
    for (uint32_t i = 0; i < lv_obj_get_child_count(obj); ++i)
        if (!x0::apply(lv_obj_get_child(obj, i), values)) return false;
    return true;
}

bool set_value(const string& id, const Json& value) {
    auto* obj = widget(id);
    if (!obj) return fail("unknown object: " + id);
    auto& node = data(obj);
    const auto& type = type_of(obj);
    if (type == "List") return value.is_object() ? append(obj, value) : replace_rows(obj, value);
    if (type == "TabContainer") return switch_tab(id, display(value));
    if (!node.contains("Value")) return x0::apply(obj, value);
    node["Value"] = value;
    node.erase("ResetValue");
    node.erase("PendingChange");
    if (type == "ListValue") lv_label_set_text(obj, display(value).c_str());
    else render_field(obj);
    sync_cell(obj);
    return true;
}

bool validate(const string& id) {
    auto* obj = widget(id);
    if (!obj) return fail("missing validation target: " + id);
    if (type_of(obj) == "FormfieldList") return validate_form(obj);
    if (type_of(obj).rfind("Formfield", 0) == 0) return validate_field(obj);
    Json result;
    return invoke("validate", id, data(obj), result) && result == true;
}

bool reset(const string& id) {
    auto* obj = widget(id);
    if (!obj) return fail("missing reset target: " + id);
    const auto& type = type_of(obj);
    const auto& a = attrs(obj);
    if (type == "TabContainer") return switch_tab(id, str(data(obj), "Default"));
    if (type == "List") return render_list(obj);
    if (type == "FormfieldList") {
        for (const auto& item : get(a, "ObjectIDs"))
            if (!reset(id + display(item))) return false;
        show_error(a, "");
    } else if (type.rfind("Formfield", 0) == 0 && type != "FormfieldLabel") {
        if (a.contains("GlobalVar")) return set_value(id, get(globals, str(a, "GlobalVar")));
        if (data(obj).contains("ResetValue")) return set_value(id, get(data(obj), "ResetValue"));
        render_field(obj);
    }
    return true;
}

static void activated(lv_obj_t* obj, bool active) {
    if (owned(obj)) data(obj)["Deactivated"] = !active;
    for (uint32_t i = 0; i < lv_obj_get_child_count(obj); ++i)
        activated(lv_obj_get_child(obj, i), active);
}

bool action(const Json& a, lv_obj_t* source) {
    string op = str(a, "Action");
    std::transform(op.begin(), op.end(), op.begin(), [](unsigned char c) { return std::tolower(c); });
    if (op.empty()) return true;
    if (op == "set" || op == "append") {
        auto* from = widget(str(a, "SrcDataObject"));
        auto* to = widget(str(a, "DstDataObject"));
        if (!from || !to) return fail("unresolved data action: " + op);
        Json values;
        collect(from, values);
        return x0::apply(to, values);
    }
    if (op == "remove" || op == "remove-selected") return remove_rows(source, op == "remove-selected");
    if (op == "tabswitch") return switch_tab(str(a, "TabContainer"), str(a, "Tab"));
    if (op == "setglobalvar") {
        globals[str(a, "SetVar")] = get(a, "SetValue");
        return true;
    }
    if (op == "switchscreen" || op == "openoverlay" || op == "closeoverlay")
        return emit(op.c_str(), str(a, "ScreenID"), a);
    const auto& id = str(a, "DstObjectID");
    auto* obj = widget(id);
    if (!obj) return fail("missing action target: " + id);
    if (op == "reset") return reset(id);
    if (op == "enable" || op == "disable") visible(obj, op == "enable");
    else if (op == "activate" || op == "deactivate") activated(obj, op == "activate");
    else return fail("unknown action: " + op);
    return true;
}

static bool matches(const Json& choices, const Json& value) {
    for (const auto& choice : choices)
        if (choice == value || (choice.is_primitive() && value.is_primitive() &&
                               display(choice) == display(value))) return true;
    return false;
}

void changed(lv_obj_t* obj) {
    const auto& changes = get(attrs(obj), "OnChange");
    const auto& value = get(data(obj), "Value");
    auto run = [&](const Json& change) {
        const auto& id = str(change, "ObjectID");
        if (!id.empty()) {
            auto* to = widget(id);
            if (!to) to = widget(str(data(obj), "Form") + id);
            if (!to) {
                fail("missing change target: " + id);
                return;
            }
            if (matches(get(change, "EnableOnValues"), value)) disabled(to, false);
            if (matches(get(change, "DisableOnValues"), value)) disabled(to, true);
            bool activate = matches(get(change, "ActivateOnValues"), value);
            if (activate || matches(get(change, "DeactivateOnValues"), value)) {
                visible(to, activate);
                activated(to, activate);
            }
        }
        fire(get(change, "FireEvents"));
    };
    if (changes.is_array()) for (const auto& item : changes) run(item);
    else if (changes.is_object()) run(changes);
    if (!changes.is_null()) for (const auto& item : widgets)
        if (type_of(item.second) == "Feedback") visible(item.second, false);
}

void fire(const Json& events) {
    for (const auto& event : events) {
        const auto id = event.is_string() ? display(event) : str(event, "EventID");
        if (host) emit("event", id, event);
        for (const auto& item : widgets) {
            auto* obj = item.second;
            if (type_of(obj) == "FormfieldDynPulldown" && matches(get(attrs(obj), "UpdateOnEvents"), event))
                request(obj);
        }
    }
}
}
