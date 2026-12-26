#include "components/sysObjButton.hpp"
#include "components/sysObjButtonCallback.hpp"
#include "components/sysObjButtonInternal.hpp"
#include "components/sysObjDiv.hpp"
#include "components/sysObjErrorContainer.hpp"
#include "components/sysObjFormfieldItem.hpp"
#include "components/sysObjFormfieldList.hpp"
#include "components/sysObjInfoParagraph.hpp"
#include "components/sysObjList.hpp"
#include "components/sysObjSQLText.hpp"
#include "components/sysObjTabContainer.hpp"
#include <map>
#include <vector>

namespace x0::ui {
namespace {
using Creator = SysObjFactory::Creator;
using Entry = std::pair<std::string_view, Creator>;

// The component class of every metadata "Type" (compare SetupClasses in
// sysFactory.js). Listing the classes here also keeps them in a static library.
const Entry builtin[] = {
    {"Button", &SysObjFactory::make<SysObjButton>},
    {"ButtonInternal", &SysObjFactory::make<SysObjButtonInternal>},
    {"Link", &SysObjFactory::make<SysObjButtonInternal>},
    {"ButtonCallback", &SysObjFactory::make<SysObjButtonCallback>},
    {"SQLText", &SysObjFactory::make<SysObjSQLText>},
    {"Text", &SysObjFactory::make<SysObjSQLText>},
    {"InfoParagraph", &SysObjFactory::make<SysObjInfoParagraph>},
    {"TabContainer", &SysObjFactory::make<SysObjTabContainer>},
    {"List", &SysObjFactory::make<SysObjList>},
    {"FormfieldList", &SysObjFactory::make<SysObjFormfieldList>},
    {"FormfieldText", &SysObjFactory::make<SysObjFormfieldItemText>},
    {"FormfieldTextarea", &SysObjFactory::make<SysObjFormfieldItemTextarea>},
    {"FormfieldPulldown", &SysObjFactory::make<SysObjFormfieldItemPulldown>},
    {"FormfieldDynPulldown", &SysObjFactory::make<SysObjFormfieldItemDynPulldown>},
    {"FormfieldCheckbox", &SysObjFactory::make<SysObjFormfieldItemCheckbox>},
    {"FormfieldLabel", &SysObjFactory::make<SysObjFormfieldItemLabel>},
    {"FormfieldHidden", &SysObjFactory::make<SysObjFormfieldItemHidden>},
    {"Div", &SysObjFactory::make<SysObjDiv>},
    {"DivUnique", &SysObjFactory::make<SysObjDiv>},
    {"ErrorContainer", &SysObjFactory::make<SysObjErrorContainer>},
};

// Like the central tree, the factory state is never destroyed.
std::vector<Entry>& registered() {
    static auto& types = *new std::vector<Entry>;
    return types;
}

// The live components. A key is a view of the "ID" in the runtime node of its
// component, which outlives the entry: the node is erased by ~SysObjBase.
using Components = std::map<std::string_view, std::unique_ptr<SysObjBase>>;
Components& components() {
    static auto& all = *new Components;
    return all;
}

Creator creatorOf(std::string_view type) {
    for (const auto& entry : builtin) if (entry.first == type) return entry.second;
    for (const auto& entry : registered()) if (entry.first == type) return entry.second;
    return nullptr;
}
}

bool SysObjFactory::registerType(const char* type, Creator creator) {
    if (!type || !*type || !creator || creatorOf(type)) return false;
    registered().emplace_back(type, creator);
    return true;
}

bool SysObjFactory::isRegistered(std::string_view type) { return creatorOf(type) != nullptr; }

SysObjBase* SysObjFactory::find(std::string_view id) {
    const auto found = components().find(id);
    return found == components().end() ? nullptr : found->second.get();
}

bool SysObjFactory::owns(const SysObjBase* candidate) {
    if (!candidate) return false;
    for (const auto& item : components()) if (item.second.get() == candidate) return true;
    return false;
}

SysObjBase* SysObjFactory::next(const std::string* after) {
    const auto found = after ? components().upper_bound(*after) : components().begin();
    return found == components().end() ? nullptr : found->second.get();
}

void SysObjFactory::destroy(SysObjBase& component) {
    const auto found = components().find(component.id());
    if (found == components().end() || found->second.get() != &component) return;
    // Unregister before destroying: deleting the widget comes back here for
    // every component below it.
    const std::unique_ptr<SysObjBase> doomed = std::move(found->second);
    components().erase(found);
}

void SysObjFactory::destroyAll() {
    while (!components().empty()) destroy(*components().begin()->second);
}

SysObjBase* SysObjFactory::bind(std::unique_ptr<SysObjBase> component, lv_obj_t* parent,
                                const std::string& id, std::string_view type,
                                const JsonMinimal& attributes, const JsonMinimal* value) {
    if (!component || !parent || id.empty() || find(id) ||
        (!attributes.is_null() && !attributes.is_object())) {
        fail("invalid parent, ID or attributes: " + id);
        return nullptr;
    }
    JsonMinimal& node = objects()[id];
    node["ID"] = id;
    node["Type"] = std::string(type);
    auto* created = component.get();
    // A component that fails here is destroyed and removes its node again.
    if (!created->attach(parent, attributes, node)) {
        fail(id + ": widget creation failed");
        return nullptr;
    }
    components().emplace(str(node, "ID"), std::move(component));
    if (!created->init(value)) {
        if (find(id) == created) destroy(*created);
        return nullptr;
    }
    return created;
}

// A registered type is created by its registered class only, which is what
// allows a component to be identified by its "Type".
SysObjBase* SysObjFactory::adopt(std::unique_ptr<SysObjBase> component, lv_obj_t* parent,
                                 const std::string& id, std::string_view type,
                                 const JsonMinimal& attributes, const JsonMinimal* value) {
    if (creatorOf(type)) {
        fail(id + ": " + std::string(type) + " is a registered type");
        return nullptr;
    }
    return bind(std::move(component), parent, id, type, attributes, value);
}

SysObjBase* SysObjFactory::createOfType(lv_obj_t* parent, const std::string& id,
                                        const std::string& type, const JsonMinimal& attributes,
                                        const JsonMinimal* value) {
    const Creator creator = creatorOf(type);
    if (!creator) {
        fail(id + ": unsupported Type " + type);
        return nullptr;
    }
    return bind(creator(), parent, id, type, attributes, value);
}

SysObjBase* SysObjFactory::create(lv_obj_t* parent, const std::string& id) {
    return create(parent, id, id);
}

SysObjBase* SysObjFactory::create(lv_obj_t* parent, const std::string& id,
                                  const std::string& definition, const JsonMinimal* value,
                                  const JsonMinimal* changes) {
    // The definitions being instantiated, to stop one that contains itself.
    static JsonMinimal building;
    if (!definitions().contains(definition) || building.contains(definition) || find(id)) {
        fail(id + ": unresolved, duplicate or recursive object " + definition);
        return nullptr;
    }
    building[definition] = true;
    const auto& def = definitions()[definition];
    const auto& base = str(def, "BaseID");
    const JsonMinimal* a = &get(base.empty() ? def : get(definitions(), base), "Attributes");
    if (changes && changes->is_object()) {
        auto& merged = overrides()[id];
        merged = *a;
        for (auto i = changes->begin(); i != changes->end(); ++i) merged[i.key()] = *i;
        a = &merged;
    }
    auto* created = createOfType(parent, id, str(def, "Type"), *a, value);
    if (!created && overrides().contains(id)) overrides().erase(id);
    building.erase(definition);
    return created;
}
}
