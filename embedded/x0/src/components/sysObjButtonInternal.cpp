#include "sysObjButtonInternal.hpp"
#include "sysObjButton.hpp"

namespace x0 {
void internal_pressed(lv_event_t* event) {
    button_actions(target(event));
}
}
