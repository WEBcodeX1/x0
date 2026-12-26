#include <x0/ui.hpp>
#include <cassert>

using namespace x0;
static JsonMinimal last_request;
static JsonMinimal callback;
static std::string language = "a";
static bool handler(const char* operation, const std::string& id, const JsonMinimal& args, JsonMinimal& result) {
    const std::string op = operation;
    if (op == "text") result = language + ":" + id;
    if (op == "request") {
        if (id == "Dynamic") result = JsonMinimal::parse(R"([{"Value":7,"Display":"seven"}])");
        else last_request = args;
    }
    if (op == "callback") callback = args;
    return op != "icon";
}

static void send(const char* id, lv_event_code_t event) {
    auto* obj = widget(id);
    assert(obj);
    lv_obj_send_event(obj, event, nullptr);
}

int main() {
#ifndef X0_LVGL_DOUBLE
    lv_init();
    auto* display = lv_display_create(480, 320);
    static uint8_t buffer[480 * 32 * 4];
    lv_display_set_buffers(display, buffer, nullptr, sizeof(buffer), LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(display, [](lv_display_t* d, const lv_area_t*, uint8_t*) {
        lv_display_flush_ready(d);
    });
#endif
    auto* screen = lv_screen_active();
    assert(load("test/integration/config/tabcontainer/static", "Screen1"));
    assert(mount(screen, "Screen1", handler));
    assert(lv_obj_get_parent(widget("SQLText2")) == widget("Tab2Content"));
    assert(lv_tabview_get_tab_active(widget("TabContainer1")) == 1);
    assert(switch_tab("TabContainer1", "Tab4"));
    assert(state("TabContainer1")->at("Active") == "Tab4");
    assert(reset("TabContainer1"));
    assert(state("TabContainer1")->at("Active") == "Tab2");
    language = "b";
    refresh_text();
    assert(std::string(lv_label_get_text(widget("SQLText2"))) == "b:TXT.BASIC-TABCONTAINER-TEST.TEXT2");
#ifndef X0_LVGL_DOUBLE
    lv_refr_now(display);
#endif
    assert(load("test/integration/config/list-navigation-dyn/static", "Screen1"));
    assert(!widget("SQLText2"));
    assert(mount(screen, "Screen1", handler));
    for (int i = 0; i < 5; ++i) {
        assert(set_value("FormfieldListSrcListCol1", std::to_string(i)));
        send("AddListEntryButton", LV_EVENT_PRESSED);
    }
    assert(state("ListDst")->at("Value").size() == 5);
    assert(!widget("TR_ListDst_4"));
    send("ListDstPaginationMainRowBtRight", LV_EVENT_PRESSED);
    assert(!widget("TR_ListDst_0") && widget("TR_ListDst_4"));
    assert(std::string(lv_label_get_text(widget("TC_ListDst_ListCol1_r4"))) == "4");
    send("TR_ListDst_4", LV_EVENT_SHORT_CLICKED);
    send("TR_ListDst_4", LV_EVENT_LONG_PRESSED);
    send("$menu.2", LV_EVENT_CLICKED);
    assert(!widget("$menu") && state("ListDst")->at("Value").size() == 4);
    assert(widget("TR_ListDst_0"));

    assert(load("static/meta", "ExamplesOverlay"));
    assert(mount(screen, "ExamplesOverlay", handler));
    assert(!set_value("ExamplesOverlayList", JsonMinimal::object()));
    assert(!lv_obj_has_flag(widget("ExamplesOverlayListErrorOutput"), LV_OBJ_FLAG_HIDDEN));
    assert(set_value("ExamplesOverlayFormlistWorkerName", "Ada"));
    assert(set_value("ExamplesOverlayFormlistWorkerSurename", "Lovelace"));
    send("ExamplesOverlayFormlist", LV_EVENT_LONG_PRESSED);
    send("$menu.1", LV_EVENT_CLICKED);
    send("ExamplesOverlayListHdrRow", LV_EVENT_LONG_PRESSED);
    send("$menu.1", LV_EVENT_CLICKED);
    assert(lv_obj_has_flag(widget("ExamplesOverlayListErrorOutput"), LV_OBJ_FLAG_HIDDEN));
    const auto& rows = state("ExamplesOverlayList")->at("Value");
    assert(rows.at(0).at("WorkerName") == "Ada" && rows.at(0).at("PersonalNr") == 1);
    JsonMinimal batch = JsonMinimal::array();
    for (int i = 0; i < 8; ++i) {
        JsonMinimal row;
        row["WorkerName"] = std::to_string(i);
        row["WorkerSurename"] = "Test";
        row["PersonalNr"] = 99;
        batch.push_back(std::move(row));
    }
    assert(set_value("ExamplesOverlayList", batch));
    assert(!widget("TR_ExamplesOverlayList_6"));
    assert(rows.at(7).at("PersonalNr") == 8);
    assert(set_value("ExamplesOverlayList", batch.at(0)));
    assert(rows.at(8).at("PersonalNr") == 9);
    send("TR_ExamplesOverlayList_0", LV_EVENT_LONG_PRESSED);
    send("$menu.3", LV_EVENT_CLICKED);
    assert(rows.size() == 8 && rows.at(6).at("WorkerName") == "7");
    for (size_t i = 0; i < rows.size(); ++i) assert(rows.at(i).at("PersonalNr") == i + 1);
    assert(!widget("TR_ExamplesOverlayList_6"));
    send("ExamplesOverlayListPaginationMainRowBtRight", LV_EVENT_PRESSED);
    assert(std::string(lv_label_get_text(widget("TC_ExamplesOverlayList_PersonalNr_r6"))) == "7");
    send("ExamplesOverlayFormlistWorkerName", LV_EVENT_FOCUSED);
    assert(widget("$keyboard"));
    assert(load("static/meta"));
    assert(!widget("$keyboard"));
    set_handler(handler);
    assert(create(screen, "ExamplesBasicBodyInfo"));
    assert(widget("ExamplesBasicBodyInfoText3"));
    assert(create(screen, "ExamplesOverlayFormlist"));
    assert(lv_dropdown_get_selected(widget("ExamplesOverlayFormlistTeamGroup")) == 2);
    assert(set_value("ExamplesOverlayFormlistTeamGroup", 10));
    assert(lv_dropdown_get_selected(widget("ExamplesOverlayFormlistTeamGroup")) == 0);
    assert(create(screen, "ExamplesOverlayEditOverlayDataFormWorkerPayment"));
    assert(set_value("ExamplesOverlayEditOverlayDataFormWorkerPayment", JsonMinimal::object()));
    send("TC_ExamplesOverlayEditOverlayDataFormWorkerPayment_BtnRemove_r0", LV_EVENT_PRESSED);
    assert(state("ExamplesOverlayEditOverlayDataFormWorkerPayment")->at("Value").empty());

    assert(load("embedded/x0/test/static", "Main"));
    assert(mount(screen, "Main", handler));
    assert(state("Dynamic")->at("Value") == 7);
    assert(set_callback("Callback", "Form", "custom", "args"));
    send("Callback", LV_EVENT_PRESSED);
    assert(callback.at("Argument") == "args" && callback.at("Owner") == "Form");
    send("Save", LV_EVENT_PRESSED);
    assert(last_request.is_null());
    lv_textarea_set_text(widget("FormName"), "Ada");
    lv_textarea_set_text(widget("FormNotes"), "keep");
    assert(reset("Form"));
    assert(state("FormName")->at("Value") == "");
    assert(state("FormNotes")->at("Value") == "keep");
    assert(set_value("FormName", "Ada"));
    assert(set_value("FormBirthDate", "2025-02-29"));
    assert(!validate("Form"));
    assert(set_value("FormBirthDate", "2024-02-29"));
    send("Save", LV_EVENT_PRESSED);
    assert(last_request.at("RequestMethod") == "POST");
    assert(last_request.at("RequestData").at("FormHidden").at("KeyID") == "tag");
    assert(last_request.at("RequestData").at("FormName").at("ObjectValue") == "Ada");
    auto ticket = last_request.at("RequestID").get<std::uint32_t>();
    assert(complete("Save", ticket, JsonMinimal::object()));
    assert(lv_obj_has_flag(widget("Save"), LV_OBJ_FLAG_HIDDEN));
    assert(!complete("Save", ticket, JsonMinimal::object()));
    lv_obj_add_state(widget("FormCheck"), LV_STATE_CHECKED);
    send("FormCheck", LV_EVENT_VALUE_CHANGED);
    assert(lv_obj_has_state(widget("FormName"), LV_STATE_DISABLED));
    unmount();
    assert(!state("Form") && !widget("Save"));
    assert(!complete("Save", ticket, JsonMinimal::object()));
#ifndef X0_LVGL_DOUBLE
    lv_display_delete(display);
    lv_deinit();
#endif
}
