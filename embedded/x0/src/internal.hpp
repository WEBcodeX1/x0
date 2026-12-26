#pragma once

// Engine services shared by the components. Not part of the public interface.
#include <x0/ui.hpp>
#include "metadata.hpp"

namespace x0::ui {

// The board application behind the x0::Handler.
void setHost(Handler handler);
bool hasHost();
// Runs a host operation; reports an error if no handler accepts it.
bool invoke(const char* operation, const std::string& id,
            const JsonMinimal& arguments, JsonMinimal& result);
bool emit(const char* operation, const std::string& id, const JsonMinimal& arguments);

// The text for a text ID in the current language.
std::string translate(const JsonMinimal& text);
// The LVGL symbol for an icon style or icon markup.
std::string icon(const JsonMinimal& token);
// The caption described by TextID, DOMValue, HeaderTextID and icon attributes.
std::string caption(const JsonMinimal& attributes);

void setTheme(Theme theme);

// The live component id, or nullptr after reporting "missing <role>: <id>".
SysObjBase* require(const std::string& id, const char* role);
// Whether value is one of choices, comparing primitives by their text.
bool matches(const JsonMinimal& choices, const JsonMinimal& value);
// Runs the "Action" of a button or of a service result. source may be
// destroyed by it.
bool processAction(const JsonMinimal& action, SysObjBase& source);
// Reports events to the host and updates the components waiting for them.
void fireEvents(const JsonMinimal& events);
// Checks value against a named validation rule; attributes carry its limits.
bool checkValue(const std::string& rule, const JsonMinimal& value, const JsonMinimal& attributes);

}
