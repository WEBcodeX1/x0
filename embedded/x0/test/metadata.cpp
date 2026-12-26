// Host-only test of the central JSON tree: links src/metadata.cpp alone.
#include "../src/metadata.hpp"
#include <cassert>

int main() {
    using namespace x0;
    using namespace x0::ui;
    assert(loadMetadata("static/meta", "ExamplesBasic"));
    assert(skeleton().size() == 1);
    assert(definitions().contains("ExamplesBasicEditableList"));
    assert(definitions().contains("WorkerName"));
    assert(!definitions().contains("IntroductionHeader"));
    const auto& tabs = definitions().at("ExamplesBasicTabs").at("Attributes").at("Tabs");
    assert(tabs.at(2).at("ID") == "TabExamplesEditableList");

    assert(loadMetadata("static/meta", "ExamplesOverlay"));
    const auto& source = definitions().at("ExamplesCopyPasteFormSource").at("Attributes");
    const auto& instance = definitions().at("ExamplesOverlayFormlist");
    assert(instance.at("Type") == "FormfieldList");
    assert(instance.at("Attributes").at("ObjectIDs").size() == 6);
    assert(source.at("ObjectIDs").size() == 10);
    assert(instance.at("Attributes").at("RowAfterElements") == source.at("RowAfterElements"));

    assert(!loadMetadata("static/meta", "UnknownScreen"));
    assert(!lastError().empty());
    assert(JsonMinimal::parse("{/*comment*/\"Value\":42}", nullptr, false, true).at("Value") == 42);
    assert(JsonMinimal::parse("{", nullptr, false, true).is_discarded());
}
