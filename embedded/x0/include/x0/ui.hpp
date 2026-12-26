#pragma once

#include "json.hpp"
#include "sysObjBase.hpp"
#include "sysObjFactory.hpp"
#include <lvgl.h>

// Application interface of the engine. The functions address components by
// their x0 ID; x0::ui::SysObjFactory and x0::ui::SysObjBase give access to the
// components themselves and take additional component classes.
namespace x0 {

// Initialize LVGL and mount the filesystem on the board before calling load().
// All calls run on the LVGL task. Arguments are borrowed for the call only.
// Queue navigation in the host; do not destroy widgets from a handler.
// Return false for unhandled operations. "text" and "icon" return strings;
// "validate" returns a boolean (true = valid); "request" can finish later
// with complete() using the supplied RequestID, or set result immediately.
// Event, callback, notify, error, switchscreen, openoverlay and closeoverlay
// operations deliver x0 IDs and JSON payloads to the board application.
using Handler = bool (*)(const char* operation, const std::string& id,
                         const JsonMinimal& arguments, JsonMinimal& result);

// Optional board theme: apply application fonts, DOMType hints and CSS
// tokens after the portable LVGL defaults, including generated grid cells.
using Theme = void (*)(lv_obj_t* widget, const std::string& classes);
void set_theme(Theme theme);

// One active screen per engine. directory contains object.json and skeleton.json.
// An empty screen retains the complete catalog for mounting individual objects.
bool load(const std::string& directory, const std::string& screen = {});
bool mount(lv_obj_t* parent, const std::string& screen, Handler handler = nullptr);
void unmount();
const std::string& last_error();

// For embedding individual definitions in an existing LVGL layout. Set the
// host after load() if using create() without mount().
void set_handler(Handler handler);
lv_obj_t* create(lv_obj_t* parent, const std::string& id);
lv_obj_t* widget(const std::string& id);
// Borrowed references: widget state expires on deletion/page change;
// definitions expire on load(). Reserve LVGL object user_data for x0.
const JsonMinimal& attributes(const std::string& id);
const JsonMinimal* state(const std::string& id);
// A list accepts a row object (append) or row array (replace); forms accept
// values keyed by KeyID. Direct changes do not synthesize user input events.
bool set_value(const std::string& id, const JsonMinimal& value);
bool set_callback(const std::string& id, const std::string& owner,
                  const std::string& function, const JsonMinimal& arguments);
bool validate(const std::string& id);
bool reset(const std::string& id);
bool switch_tab(const std::string& id, const std::string& tab);
bool complete(const std::string& id, std::uint32_t request, const JsonMinimal& result);
void fire(const JsonMinimal& events);
void refresh_text();

}
