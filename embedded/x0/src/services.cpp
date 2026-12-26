#include "internal.hpp"

// Service requests of SysObjBase.
namespace x0::ui {
namespace {
bool sources(const JsonMinimal& config, JsonMinimal& payload) {
    const auto& refs = get(config, "SrcDataObjects");
    if (refs.is_array()) {
        for (const auto& ref : refs) {
            auto id = display(ref);
            const auto* obj = require(id, "source");
            if (!obj) return false;
            obj->getData(payload[id], !obj->attributes().contains("SrcDataFormat"));
        }
    } else if (refs.is_object()) {
        for (auto i = refs.begin(); i != refs.end(); ++i) {
            const auto& type = str(*i, "Type");
            const auto& screen = str(*i, "ScreenID");
            if (type == "HardcodedValues") merge(payload, get(*i, "Values"));
            else if (type == "GlobalVar") payload[i.key()] = get(globals(), i.key());
            else if (type == "ScreenGlobalVar") payload[i.key()] = get(get(globals(), screen), i.key());
            else if (type == "HierarchyRootObject" || type == "GlobalObject") {
                const auto& id = type == "GlobalObject" ? i.key() : screen;
                const auto* obj = require(id, "source");
                if (!obj) return false;
                obj->getData(payload[id], type == "GlobalObject");
            } else return fail("unknown source type: " + type);
        }
    }
    const auto& checks = get(config, "Validate");
    for (const auto& form : get(checks, "Formlists")) {
        const auto* obj = require(display(form), "form");
        if (!obj) return false;
        obj->getData(payload, true);
    }
    if (checks.contains("FormlistsAll"))
        SysObjFactory::forEach([&payload](const SysObjBase& obj) {
            if (obj.type() == "FormfieldList") obj.getData(payload, true);
        });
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
}

bool SysObjBase::callService(const char* urlKey, const char* serviceKey) {
    static std::uint32_t sequence;
    const auto& a = attributes();
    const auto& url = str(a, urlKey);
    if (url.empty()) return fail(id() + ": missing service URL");
    JsonMinimal args, result;
    args["URL"] = url;
    args["RequestMethod"] = str(a, "RequestMethod") == "GET" ? "GET" : "POST";
    args["RequestData"] = JsonMinimal::object();
    if (!sources(a, args["RequestData"])) return false;
    if (a.contains("ServiceID")) args["ServiceData"][serviceKey] = get(a, "ServiceID");
    const auto ticket = ++sequence;
    state()["RequestID"] = ticket;
    args["RequestID"] = ticket;
    if (a.contains("Notify")) emit("notify", id(), get(a, "Notify"));
    if (!invoke("request", id(), args, result)) {
        state().erase("RequestID");
        return false;
    }
    return result.is_null() || completeService(ticket, result);
}

bool SysObjBase::completeService(std::uint32_t request, const JsonMinimal& result) {
    if (get(state(), "RequestID") != request) return fail(id() + ": stale request");
    state().erase("RequestID");
    const bool success = !result.contains("ErrorCode") && !result.contains("error");
    // Prepared up front: the result may run actions that destroy this component.
    const std::string self = id();
    JsonMinimal message;
    if (attributes().contains("Notify")) {
        message["msg-type"] = "sys-indicator";
        message["notify-id"] = str(get(attributes(), "Notify"), "ID");
        message["notify-status"] = success ? "SUCCESS" : "ERROR";
    }
    if (success && !onServiceResult(result)) return false;
    if (!message.is_null()) emit("notify", self, message);
    return success || fail(self + ": service error");
}

bool SysObjBase::onServiceResult(const JsonMinimal&) { return true; }
}
