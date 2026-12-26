#include "components/sysObjFormfieldItem.hpp"

namespace x0 {
static bool sources(const Json& config, Json& payload) {
    const auto& refs = get(config, "SrcDataObjects");
    if (refs.is_array()) {
        for (const auto& ref : refs) {
            auto id = display(ref);
            auto* obj = widget(id);
            if (!obj) return fail("missing source: " + id);
            collect(obj, payload[id], !attrs(obj).contains("SrcDataFormat"));
        }
    } else if (refs.is_object()) {
        for (auto i = refs.begin(); i != refs.end(); ++i) {
            const auto& type = str(*i, "Type");
            const auto& screen = str(*i, "ScreenID");
            if (type == "HardcodedValues") merge(payload, get(*i, "Values"));
            else if (type == "GlobalVar") payload[i.key()] = get(globals, i.key());
            else if (type == "ScreenGlobalVar") payload[i.key()] = get(get(globals, screen), i.key());
            else if (type == "HierarchyRootObject" || type == "GlobalObject") {
                const auto& id = type == "GlobalObject" ? i.key() : screen;
                auto* obj = widget(id);
                if (!obj) return fail("missing source: " + id);
                collect(obj, payload[id], type == "GlobalObject");
            } else return fail("unknown source type: " + type);
        }
    }
    const auto& checks = get(config, "Validate");
    for (const auto& form : get(checks, "Formlists")) {
        auto* obj = widget(display(form));
        if (!obj) return fail("missing form: " + display(form));
        collect(obj, payload, true);
    }
    if (checks.contains("FormlistsAll"))
        for (const auto& item : widgets)
            if (type_of(item.second) == "FormfieldList") collect(item.second, payload, true);
    const auto& transform = get(checks.contains("POSTRequestDataTransform") ? checks : config,
                                "POSTRequestDataTransform");
    if (transform.is_object()) for (auto i = transform.begin(); i != transform.end(); ++i) {
        if (payload.contains(i.key()) && i->is_string() && display(*i) != i.key()) {
            payload[display(*i)] = std::move(payload[i.key()]);
            payload.erase(i.key());
        }
    }
    return true;
}

bool request(lv_obj_t* obj) {
    static std::uint32_t sequence;
    const auto& a = attrs(obj);
    const auto& id = id_of(obj);
    const auto& url = str(a, type_of(obj) == "Button" ? "OnClick" : "ServiceURL");
    if (url.empty()) return fail(id + ": missing service URL");
    Json args, result;
    args["URL"] = url;
    args["RequestMethod"] = str(a, "RequestMethod") == "GET" ? "GET" : "POST";
    args["RequestData"] = Json::object();
    if (!sources(a, args["RequestData"])) return false;
    if (a.contains("ServiceID"))
        args["ServiceData"][type_of(obj) == "Button" ? "BackendServiceID" : "ServiceID"] = get(a, "ServiceID");
    const auto ticket = ++sequence;
    data(obj)["RequestID"] = ticket;
    args["RequestID"] = ticket;
    if (a.contains("Notify")) emit("notify", id, get(a, "Notify"));
    if (!invoke("request", id, args, result)) {
        data(obj).erase("RequestID");
        return false;
    }
    return result.is_null() || complete(id, ticket, result);
}

bool complete(const string& id, std::uint32_t request, const Json& result) {
    auto* obj = widget(id);
    if (!obj || get(data(obj), "RequestID") != request) return fail(id + ": stale request");
    data(obj).erase("RequestID");
    const auto& a = attrs(obj);
    bool success = !result.contains("ErrorCode") && !result.contains("error");
    if (success && type_of(obj) == "FormfieldDynPulldown") {
        if (!result.is_array()) return fail(id + ": expected options array");
        data(obj)["Options"] = result;
        render_field(obj);
    } else if (success) {
        const auto& on_result = get(a, "OnResult");
        auto run = [&](const Json& item) {
            if (!action(item, obj)) return false;
            fire(get(item, "FireEvents"));
            return true;
        };
        if (on_result.is_array()) {
            for (const auto& item : on_result) if (!run(item)) return false;
        } else if (on_result.is_object() && !run(on_result)) return false;
    }
    if (a.contains("Notify")) {
        Json message;
        message["msg-type"] = "sys-indicator";
        message["notify-id"] = str(get(a, "Notify"), "ID");
        message["notify-status"] = success ? "SUCCESS" : "ERROR";
        emit("notify", id, message);
    }
    return success || fail(id + ": service error");
}
}
