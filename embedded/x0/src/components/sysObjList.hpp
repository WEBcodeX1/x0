#pragma once
#include "../internal.hpp"

namespace x0::ui {

// A table of data rows (Type "List"): a header, one row of cell components
// per data row and optional pagination. The state holds the rows as "Value",
// the selection as "Selected" and the shown page as "Page".
class SysObjList final : public SysObjBase {
public:
    static SysObjList* find(const std::string& id);
    // Removes the row that source belongs to, or the selected rows of its
    // list. source is a list, a list row, a list header or a cell component.
    static bool removeRows(const SysObjBase& source, bool selected);
    // Copies the value of a cell component into the data row of its list.
    static void syncCell(const SysObjBase& cell);

    // A row object is appended; a row array replaces all rows.
    bool setValue(const JsonMinimal& value) override;
    // Key/value data becomes a new row.
    bool setData(const JsonMinimal& values) override;
    // Renders the rows again.
    bool reset() override;
    // Turns the page: "navLeft", "navRight", or "navIndex" to page index.
    void navigate(const std::string& function, int index);

private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override;
    bool init(const JsonMinimal* initial) override;

    bool append(const JsonMinimal& values);
    bool replaceRows(const JsonMinimal& rows);
    // Numbers the generated columns from row first on and renders.
    bool rowsChanged(size_t first);
    bool render();
    bool renderHeader();
    bool renderRow(int index);
};

}
