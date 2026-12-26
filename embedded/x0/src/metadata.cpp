#include "internal.hpp"
#include <cstdio>

namespace x0 {
Json definitions, skeleton, globals;
static string error;

const string& last_error() { return error; }

bool fail(const string& message) {
    error = message;
    std::fprintf(stderr, "x0: %s\n", message.c_str());
    return false;
}

// Reject unrelated top-level keys while parsing, not after building the DOM.
static bool read(const string& path, Json& out, const Json& wanted) {
    auto* file = std::fopen(path.c_str(), "rb");
    if (!file) return fail("cannot open " + path);
    Json::parser_callback_t filter;
    if (!wanted.is_null()) {
        filter = [&wanted](int depth, Json::parse_event_t event, Json& item) {
            return depth != 1 || event != Json::parse_event_t::key ||
                   wanted.contains(item.get_ref<const string&>());
        };
    }
    out = Json::parse(file, filter, false, true);
    const bool ok = !std::ferror(file) && out.is_object();
    std::fclose(file);
    return ok || fail("invalid JSON object or read error: " + path);
}

void merge(Json& dest, const Json& src) {
    if (!src.is_object()) return;
    for (auto i = src.begin(); i != src.end(); ++i) {
        Json& current = dest[i.key()];
        if (current.is_object() && i->is_object()) merge(current, *i);
        else if (current.is_array() && i->is_array())
            current.insert(current.end(), i->begin(), i->end());
        else current = *i;
    }
}

static void dependencies(const Json& node, Json& wanted) {
    if (node.is_object()) {
        for (const char* key : {"InstanceOf", "ObjectInstanceOf"}) {
            if (!str(node, key).empty()) wanted[str(node, key)] = true;
        }
        for (const auto& id : get(node, "ObjectIDs")) {
            if (id.is_string()) wanted[id.get_ref<const string&>()] = true;
        }
    }
    if (node.is_structured()) for (const auto& child : node) dependencies(child, wanted);
}

static bool resolve(const string& id, Json& resolving) {
    if (!definitions.contains(id)) return fail("missing object: " + id);
    auto& def = definitions[id];
    if (!def.is_object()) return fail("invalid definition: " + id);
    if (def.contains("InstanceOf")) {
        if (resolving.contains(id)) return fail("cyclic InstanceOf: " + id);
        resolving[id] = true;
        const string ref = str(def, "InstanceOf");
        if (!resolve(ref, resolving)) return false;
        const auto& base = definitions[ref];
        Json& a = def["Attributes"];
        if (!a.is_null() && !a.is_object()) return fail("invalid Attributes: " + id);
        // Only materialize merged attributes for instances with local changes.
        if (def.contains("AttributesOverwrite") || !a.empty()) {
            Json merged;
            const auto& source = str(base, "BaseID").empty() ? base : definitions[str(base, "BaseID")];
            merged = get(source, "Attributes");
            if (merged.is_null()) merged = Json::object();
            const auto& overwrite = get(def, "AttributesOverwrite");
            if (!overwrite.is_null() && !overwrite.is_object())
                return fail("invalid AttributesOverwrite: " + id);
            for (auto i = overwrite.begin(); i != overwrite.end(); ++i)
                if (merged.contains(i.key())) merged[i.key()] = *i;
            merge(merged, a);
            a = std::move(merged);
        } else {
            def["BaseID"] = str(base, "BaseID").empty() ? ref : str(base, "BaseID");
            def.erase("Attributes");
        }
        def["Type"] = str(base, "Type");
        def.erase("InstanceOf");
        def.erase("AttributesOverwrite");
        resolving.erase(id);
    }
    return (!str(def, "Type").empty() &&
            (!def.contains("Attributes") || get(def, "Attributes").is_object())) ||
           fail("invalid Type or Attributes: " + id);
}

bool load(const string& directory, const string& screen) {
    unmount();
    error.clear();
    definitions.clear();
    Json wanted;
    if (!screen.empty()) wanted[screen] = true;
    if (!read(directory + "/skeleton.json", skeleton, wanted)) return false;
    if (!screen.empty() && !skeleton.contains(screen)) return fail("unknown screen: " + screen);
    if (!screen.empty()) wanted.clear();
    for (const auto& placements : skeleton) {
        if (!placements.is_array()) return fail("screen must contain a placement array");
        for (const auto& placement : placements) {
            if (!placement.is_object() || placement.size() != 1)
                return fail("expected a single skeleton ID");
            const auto entry = placement.begin();
            if (str(*entry, "RefID").empty() ||
                (entry->contains("ElementID") && str(*entry, "ElementID").empty()))
                return fail("invalid skeleton link: " + entry.key());
            if (!screen.empty()) wanted[entry.key()] = true;
        }
    }
    // References may precede or follow their users in object.json.
    for (;;) {
        if (!read(directory + "/object.json", definitions, wanted)) return false;
        if (screen.empty()) break;
        const auto count = wanted.size();
        dependencies(definitions, wanted);
        if (wanted.size() == count) break;
        definitions.clear();
    }
    Json resolving;
    for (auto i = definitions.begin(); i != definitions.end(); ++i)
        if (!resolve(i.key(), resolving)) return false;
    for (const auto& placements : skeleton)
        for (const auto& placement : placements)
            if (!definitions.contains(placement.begin().key()))
                return fail("undefined skeleton object: " + placement.begin().key());
    return true;
}
}
