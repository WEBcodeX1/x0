#pragma once

#include "sysObjBase.hpp"
#include <memory>
#include <string_view>
#include <utility>

namespace x0::ui {

// Creates, owns and finds the components (compare sysFactory.js).
//
// A registry maps every metadata "Type" to its component class, so a new
// component is one class plus one registry entry. The factory owns each
// component through a std::unique_ptr until its widget is deleted or the
// component is destroyed here.
class SysObjFactory {
public:
    using Creator = std::unique_ptr<SysObjBase> (*)();

    // The Creator of component class T.
    template <class T>
    static std::unique_ptr<SysObjBase> make() { return std::make_unique<T>(); }

    // Registers a component class for a metadata Type, for example
    // registerType("Gauge", &SysObjFactory::make<Gauge>). type must stay valid
    // for the lifetime of the program. A registered type is never replaced.
    static bool registerType(const char* type, Creator creator);
    static bool isRegistered(std::string_view type);

    // Creates component id from its definition in object.json.
    static SysObjBase* create(lv_obj_t* parent, const std::string& id);
    // Creates component id from another definition: value is its initial
    // value and overrides replaces single attributes for this instance.
    static SysObjBase* create(lv_obj_t* parent, const std::string& id, const std::string& definition,
                              const JsonMinimal* value = nullptr, const JsonMinimal* overrides = nullptr);
    // Creates component id of a registered type. attributes must outlive it.
    static SysObjBase* createOfType(lv_obj_t* parent, const std::string& id, const std::string& type,
                                    const JsonMinimal& attributes, const JsonMinimal* value = nullptr);
    // Creates a part of another component: an instance of class T that is no
    // registered type on its own, such as a list row. attributes must outlive it.
    template <class T>
    static T* emplace(lv_obj_t* parent, const std::string& id, const char* type,
                      const JsonMinimal& attributes, const JsonMinimal* value = nullptr) {
        auto component = std::make_unique<T>();
        T* created = component.get();
        return adopt(std::move(component), parent, id, type, attributes, value) ? created : nullptr;
    }

    static SysObjBase* find(std::string_view id);
    // Whether candidate is a live component. candidate is not dereferenced.
    static bool owns(const SysObjBase* candidate);
    // Destroys a component together with its widget and the components below.
    static void destroy(SysObjBase& component);
    static void destroyAll();

    // Calls visit(SysObjBase&) for every component in ID order. Components
    // may be created or destroyed while visiting.
    template <class Visitor>
    static void forEach(Visitor&& visit) {
        std::string cursor;
        for (SysObjBase* component = next(nullptr); component; component = next(&cursor)) {
            cursor = component->id();
            visit(*component);
        }
    }

private:
    static SysObjBase* adopt(std::unique_ptr<SysObjBase> component, lv_obj_t* parent,
                             const std::string& id, std::string_view type,
                             const JsonMinimal& attributes, const JsonMinimal* value);
    static SysObjBase* bind(std::unique_ptr<SysObjBase> component, lv_obj_t* parent,
                            const std::string& id, std::string_view type,
                            const JsonMinimal& attributes, const JsonMinimal* value);
    static SysObjBase* next(const std::string* after);
};

}
