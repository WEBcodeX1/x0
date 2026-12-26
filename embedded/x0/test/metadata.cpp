// Host-only test: link with src/metadata.cpp, not the widget factory.
#include "../src/internal.hpp"
#include <cassert>

namespace x0 {
void unmount() {}
}

int main() {
    using namespace x0;
    assert(load("static/meta", "ExamplesBasic"));
    assert(skeleton.size() == 1);
    assert(definitions.contains("ExamplesBasicEditableList"));
    assert(definitions.contains("WorkerName"));
    assert(!definitions.contains("IntroductionHeader"));
    const auto& tabs = definitions.at("ExamplesBasicTabs").at("Attributes").at("Tabs");
    assert(tabs.at(2).at("ID") == "TabExamplesEditableList");

    assert(load("static/meta", "ExamplesOverlay"));
    const auto& source = definitions.at("ExamplesCopyPasteFormSource").at("Attributes");
    const auto& instance = definitions.at("ExamplesOverlayFormlist");
    assert(instance.at("Type") == "FormfieldList");
    assert(instance.at("Attributes").at("ObjectIDs").size() == 6);
    assert(source.at("ObjectIDs").size() == 10);
    assert(instance.at("Attributes").at("RowAfterElements") == source.at("RowAfterElements"));

    assert(!load("static/meta", "UnknownScreen"));
    assert(!last_error().empty());
    assert(Json::parse("{/*comment*/\"Value\":42}", nullptr, false, true).at("Value") == 42);
    assert(Json::parse("{", nullptr, false, true).is_discarded());
}
