#pragma once

#include "json.hpp"
#include <lvgl.h>
#include <cstddef>
#include <cstdint>
#include <string>

namespace x0::ui {

// Base class of every x0 component (compare sysBaseObject.js).
//
// A component is behavior only. Besides its LVGL widget it holds two pointers
// into the central JSON tree and no other data:
//   attributes()  its definition from object.json, read-only
//   state()       its runtime node: "ID", "Type", "Value", ...
// Properties are looked up in these nodes whenever they are needed. Derived
// classes add no data members and never copy JSON fields.
//
// SysObjFactory owns a component through a std::unique_ptr and the component
// owns its widget. Destroying the component deletes the widget; deleting the
// widget, for example together with its LVGL parent, destroys the component
// through LV_EVENT_DELETE. Either way its runtime node leaves the tree, so a
// SysObjBase* is valid only until its widget is deleted.
class SysObjBase {
public:
    virtual ~SysObjBase();
    SysObjBase(const SysObjBase&) = delete;
    SysObjBase& operator=(const SysObjBase&) = delete;

    lv_obj_t* handle() const { return obj_; }
    const std::string& id() const;
    const std::string& type() const;
    const JsonMinimal& attributes() const { return *attributes_; }
    const JsonMinimal& state() const { return *state_; }
    JsonMinimal& state() { return *state_; }

    // The component bound to an LVGL widget; nullptr for any other widget.
    static SysObjBase* from(lv_obj_t* widget);

    // Assigns the value of a value holder. A component without a value
    // forwards key/value data to setData().
    virtual bool setValue(const JsonMinimal& value);
    // Hands key/value data, keyed by KeyID, to this component or to the value
    // holders below it.
    virtual bool setData(const JsonMinimal& values);
    // Collects the values at and below this component, keyed by KeyID. With
    // raw, keyed by ID as {"ObjectType", "KeyID", "ObjectValue"}.
    void getData(JsonMinimal& out, bool raw = false) const;

    virtual bool validate();
    virtual bool reset();
    // Renders the translated texts again, after a language change.
    virtual void refreshText();
    // Reloads the component from its data source, after a matching event.
    virtual void update();

    // Finishes the request started by callService().
    bool completeService(std::uint32_t request, const JsonMinimal& result);

    // Applies x0 style classes: grid, spacing, border and color tokens.
    void applyStyle(const std::string& classes);
    void setVisible(bool visible);
    // Enables or disables the widget including everything below it.
    void setDisabled(bool disabled);
    bool isDisabled() const;
    // Activates or deactivates validation of the components at and below.
    void setActivated(bool activated);

protected:
    SysObjBase() = default;

    // Creates the LVGL widget of this component below parent.
    virtual lv_obj_t* createWidget(lv_obj_t* parent) const = 0;
    // Completes the bound component: checks its attributes, builds its
    // content and subscribes to events. initial is the value from a data row.
    // On false the factory destroys the component again.
    virtual bool init(const JsonMinimal* initial);
    // Receives a successful service result. False reports a failure.
    virtual bool onServiceResult(const JsonMinimal& result);

    // LVGL events, delivered for the codes passed to listen():
    //   onClick         LV_EVENT_PRESSED, LV_EVENT_SHORT_CLICKED or LV_EVENT_CLICKED
    //   onLongPress     LV_EVENT_LONG_PRESSED
    //   onValueChanged  LV_EVENT_VALUE_CHANGED
    //   onFocus         LV_EVENT_FOCUSED
    //   onBlur          LV_EVENT_DEFOCUSED, LV_EVENT_READY or LV_EVENT_CANCEL
    // A handler may destroy its own component and must not use it afterwards.
    virtual void onClick();
    virtual void onLongPress();
    virtual void onValueChanged();
    virtual void onFocus();
    virtual void onBlur();
    void listen(lv_event_code_t code);

    // Sends the service request described by the attributes to the host:
    // urlKey names the attribute holding the URL, serviceKey the request
    // field receiving the ServiceID.
    bool callService(const char* urlKey, const char* serviceKey);

    // A transparent flex container, as column or row.
    static lv_obj_t* createBox(lv_obj_t* parent, bool row = false);
    static void applyStyle(lv_obj_t* widget, const std::string& classes);
    // The cell for child number index of the grid described by layout
    // (RowAfterElements, ColAfterElements, RowStyle, ColStyle). Call it with
    // ascending indexes and erase state()["Grid"] after the last one.
    lv_obj_t* gridCell(const JsonMinimal& layout, std::size_t index);

private:
    friend class SysObjFactory;
    bool attach(lv_obj_t* parent, const JsonMinimal& attributes, JsonMinimal& state);
    static void dispatch(lv_event_t* event);

    lv_obj_t* obj_ = nullptr;
    const JsonMinimal* attributes_ = nullptr;
    JsonMinimal* state_ = nullptr;
};

}
