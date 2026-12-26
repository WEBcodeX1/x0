#include "metadata.hpp"
#include <cstdio>

namespace x0::ui {
namespace {
std::string error;

// The central tree is never destroyed: components still alive at program
// exit must not depend on the destruction order of static objects.
JsonMinimal& section(const char* name) {
    static JsonMinimal& tree = *new JsonMinimal(JsonMinimal::object());
    return tree[name];
}

// Reject unrelated top-level keys while parsing, not after building the DOM.
bool read(const std::string& path, JsonMinimal& out, const JsonMinimal& wanted) {
    auto* file = std::fopen(path.c_str(), "rb");
    if (!file) return fail("cannot open " + path);
    JsonMinimal::parser_callback_t filter;
    if (!wanted.is_null()) {
        filter = [&wanted](int depth, JsonMinimal::parse_event_t event, JsonMinimal& item) {
            return depth != 1 || event != JsonMinimal::parse_event_t::key ||
                   wanted.contains(item.get_ref<const std::string&>());
        };
    }
    out = JsonMinimal::parse(file, filter, false, true);
    const bool ok = !std::ferror(file) && out.is_object();
    std::fclose(file);
    return ok || fail("invalid JSON object or read error: " + path);
}

void dependencies(const JsonMinimal& node, JsonMinimal& wanted) {
    if (node.is_object()) {
        for (const char* key : {"InstanceOf", "ObjectInstanceOf"}) {
            if (!str(node, key).empty()) wanted[str(node, key)] = true;
        }
        for (const auto& id : get(node, "ObjectIDs")) {
            if (id.is_string()) wanted[id.get_ref<const std::string&>()] = true;
        }
    }
    if (node.is_structured()) for (const auto& child : node) dependencies(child, wanted);
}

bool resolve(const std::string& id, JsonMinimal& resolving) {
    auto& all = definitions();
    if (!all.contains(id)) return fail("missing object: " + id);
    auto& def = all[id];
    if (!def.is_object()) return fail("invalid definition: " + id);
    if (def.contains("InstanceOf")) {
        if (resolving.contains(id)) return fail("cyclic InstanceOf: " + id);
        resolving[id] = true;
        const std::string ref = str(def, "InstanceOf");
        if (!resolve(ref, resolving)) return false;
        const auto& base = all[ref];
        JsonMinimal& a = def["Attributes"];
        if (!a.is_null() && !a.is_object()) return fail("invalid Attributes: " + id);
        // Only materialize merged attributes for instances with local changes.
        if (def.contains("AttributesOverwrite") || !a.empty()) {
            JsonMinimal merged;
            const auto& source = str(base, "BaseID").empty() ? base : all[str(base, "BaseID")];
            merged = get(source, "Attributes");
            if (merged.is_null()) merged = JsonMinimal::object();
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
}

JsonMinimal& definitions() { static JsonMinimal& node = section("Definitions"); return node; }
JsonMinimal& skeleton() { static JsonMinimal& node = section("Skeleton"); return node; }
JsonMinimal& globals() { static JsonMinimal& node = section("Globals"); return node; }
JsonMinimal& objects() { static JsonMinimal& node = section("Objects"); return node; }
JsonMinimal& overrides() { static JsonMinimal& node = section("Overrides"); return node; }

const std::string& lastError() { return error; }

bool fail(const std::string& message) {
    error = message;
    std::fprintf(stderr, "x0: %s\n", message.c_str());
    return false;
}

void merge(JsonMinimal& dest, const JsonMinimal& src) {
    if (!src.is_object()) return;
    for (auto i = src.begin(); i != src.end(); ++i) {
        JsonMinimal& current = dest[i.key()];
        if (current.is_object() && i->is_object()) merge(current, *i);
        else if (current.is_array() && i->is_array())
            current.insert(current.end(), i->begin(), i->end());
        else current = *i;
    }
}

bool loadMetadata(const std::string& directory, const std::string& screen) {
    auto& all = definitions();
    auto& screens = skeleton();
    error.clear();
    all.clear();
    JsonMinimal wanted;
    if (!screen.empty()) wanted[screen] = true;
    if (!read(directory + "/skeleton.json", screens, wanted)) return false;
    if (!screen.empty() && !screens.contains(screen)) return fail("unknown screen: " + screen);
    if (!screen.empty()) wanted.clear();
    for (const auto& placements : screens) {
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
        if (!read(directory + "/object.json", all, wanted)) return false;
        if (screen.empty()) break;
        const auto count = wanted.size();
        dependencies(all, wanted);
        if (wanted.size() == count) break;
        all.clear();
    }
    JsonMinimal resolving;
    for (auto i = all.begin(); i != all.end(); ++i)
        if (!resolve(i.key(), resolving)) return false;
    for (const auto& placements : screens)
        for (const auto& placement : placements)
            if (!all.contains(placement.begin().key()))
                return fail("undefined skeleton object: " + placement.begin().key());
    return true;
}
}
