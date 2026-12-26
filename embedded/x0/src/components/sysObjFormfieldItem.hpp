#pragma once
#include "../internal.hpp"

namespace x0::ui {

// Base of the form items (compare sysFormfieldItem in sysObjFormfieldItem.js).
// The state holds the "Value"; the widget shows it and reports user input.
class SysObjFormfieldItem : public SysObjBase {
public:
    bool setValue(const JsonMinimal& value) override;
    bool validate() override;
    // Returns to the global variable or to the value before the first input.
    bool reset() override;
    void refreshText() override;

protected:
    // Sets "KeyID" and the initial "Value": from the data row, the global
    // variable or the attributes, in this order.
    bool init(const JsonMinimal* initial) override;
    void initKey();
    void onValueChanged() override;

    // Shows the state in the widget.
    virtual void render();
    // Stores the input of the widget as "Value".
    virtual void readInput();

    // render() without taking the resulting widget events for user input.
    void redraw();
    // Takes over the input of the widget. False if it was not from the user
    // or was not allowed, in which case the widget shows the state again.
    bool acceptInput();
    // Runs "OnChange": enables, disables, activates or deactivates other
    // components depending on the value and fires events.
    void processOnChange();
    bool isReadOnly() const;
    bool isNumeric() const;
};

// "FormfieldText": a single line of text, edited with the on-screen keyboard.
class SysObjFormfieldItemText : public SysObjFormfieldItem {
public:
    ~SysObjFormfieldItemText() override;

protected:
    lv_obj_t* createWidget(lv_obj_t* parent) const override;
    bool init(const JsonMinimal* initial) override;
    bool initText(const JsonMinimal* initial, bool oneLine);
    void render() override;
    void readInput() override;
    void onValueChanged() override;
    void onFocus() override;
    void onBlur() override;

private:
    void closeKeyboard(bool detach);
};

// "FormfieldTextarea": several lines of text.
class SysObjFormfieldItemTextarea final : public SysObjFormfieldItemText {
private:
    bool init(const JsonMinimal* initial) override;
};

// "FormfieldPulldown": a selection from the "Options" of the attributes.
class SysObjFormfieldItemPulldown : public SysObjFormfieldItem {
public:
    bool validate() override;

protected:
    lv_obj_t* createWidget(lv_obj_t* parent) const override;
    bool init(const JsonMinimal* initial) override;
    void render() override;
    void readInput() override;

private:
    const JsonMinimal& options() const;
    const JsonMinimal& option(size_t index) const;
};

// "FormfieldDynPulldown": a selection from options delivered by a service.
class SysObjFormfieldItemDynPulldown final : public SysObjFormfieldItemPulldown {
public:
    void update() override;

private:
    bool init(const JsonMinimal* initial) override;
    bool onServiceResult(const JsonMinimal& result) override;
};

// "FormfieldCheckbox": a boolean value.
class SysObjFormfieldItemCheckbox final : public SysObjFormfieldItem {
private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override;
    bool init(const JsonMinimal* initial) override;
    void render() override;
    void readInput() override;
};

// "FormfieldLabel": a text without a value. A click focuses its "LabelFor" item.
class SysObjFormfieldItemLabel final : public SysObjFormfieldItem {
public:
    bool validate() override;
    bool reset() override;

private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override;
    bool init(const JsonMinimal* initial) override;
    void render() override;
    void onClick() override;
};

// "FormfieldHidden": a value without a visible widget.
class SysObjFormfieldItemHidden final : public SysObjFormfieldItem {
private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override;
    bool init(const JsonMinimal* initial) override;
};

}
