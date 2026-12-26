#include "sysObjList.hpp"
#include "sysObjButtonCallback.hpp"
#include "sysObjContextMenu.hpp"
#include "sysObjErrorContainer.hpp"
#include <algorithm>

namespace x0::ui {
namespace {
const char* const kType = "List";

// A plain cell: the value of a column without a component of its own.
class SysObjListValue final : public SysObjBase {
public:
    bool setValue(const JsonMinimal& value) override {
        state()["Value"] = value;
        lv_label_set_text(handle(), display(value).c_str());
        SysObjList::syncCell(*this);
        return true;
    }

private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override {
        return lv_label_create(parent);
    }

    bool init(const JsonMinimal* initial) override {
        if (initial) {
            lv_label_set_text(handle(), display(*initial).c_str());
            state()["Value"] = *initial;
        }
        return true;
    }
};

// The header row. Data given to it becomes a new row of its list.
class SysObjListHeader final : public SysObjBase {
public:
    ~SysObjListHeader() override { SysObjContextMenu::close(*this); }

    bool build(const SysObjList& list) {
        const auto& a = list.attributes();
        state()["List"] = list.id();
        applyStyle(str(a, "HeaderRowStyle"));
        for (const auto& column : get(a, "Columns")) {
            auto* cell = createBox(handle());
            const auto& name = str(column, "ID");
            applyStyle(cell, column.contains("HeaderStyle") ?
                str(column, "HeaderStyle") : str(get(a, "HeaderStyle"), name));
            if (column.contains("HeaderTextID") &&
                !SysObjFactory::createOfType(cell, list.id() + name + "HeaderDisplayText", "SQLText", column))
                return false;
        }
        if (SysObjContextMenu::available(*this, get(a, "HeaderContextMenuItems"))) {
            lv_obj_add_flag(handle(), LV_OBJ_FLAG_CLICKABLE);
            listen(LV_EVENT_LONG_PRESSED);
        }
        return true;
    }

    bool setData(const JsonMinimal& values) override {
        auto* list = SysObjList::find(str(state(), "List"));
        return list ? list->setData(values) : fail("missing list");
    }

private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override {
        return createBox(parent, true);
    }

    void onLongPress() override {
        if (const auto* list = SysObjList::find(str(state(), "List")))
            SysObjContextMenu::open(*this, get(list->attributes(), "HeaderContextMenuItems"));
    }
};

// One data row: a click selects it, a long press opens the row menu.
class SysObjListRow final : public SysObjBase {
public:
    ~SysObjListRow() override { SysObjContextMenu::close(*this); }

    // Creates one cell component per column of the list for data row index.
    bool build(const SysObjList& list, int index) {
        const auto& a = list.attributes();
        const auto& values = get(list.state(), "Value")[index];
        state()["List"] = list.id();
        state()["Index"] = index;
        lv_obj_add_flag(handle(), LV_OBJ_FLAG_CLICKABLE);
        lv_obj_set_style_bg_color(handle(), lv_color_hex(0x6c757d), LV_STATE_CHECKED);
        lv_obj_set_style_bg_opa(handle(), LV_OPA_50, LV_STATE_CHECKED);
        if (get(list.state(), "Selected").contains(std::to_string(index)))
            lv_obj_add_state(handle(), LV_STATE_CHECKED);
        listen(LV_EVENT_SHORT_CLICKED);
        if (SysObjContextMenu::available(*this, get(a, "ContextMenuItems")))
            listen(LV_EVENT_LONG_PRESSED);
        size_t pos = 0;
        for (const auto& column : get(a, "Columns")) {
            const auto& key = str(column, "ID");
            const auto& value = get(values, key);
            auto* cell = gridCell(a, pos++);
            if (!cell) return false;
            const std::string cid = "TC_" + list.id() + "_" + key + "_r" + std::to_string(index);
            SysObjBase* child;
            if (column.contains("ObjectInstanceOf"))
                child = SysObjFactory::create(cell, cid, str(column, "ObjectInstanceOf"), &value,
                                              &get(column, "AttributesOverwrite"));
            else if (column.contains("ObjectType"))
                child = SysObjFactory::createOfType(cell, cid, str(column, "ObjectType"),
                                                    get(column, "ObjectAttributes"), &value);
            else child = SysObjFactory::emplace<SysObjListValue>(cell, cid, "ListValue", kNull, &value);
            if (!child) return false;
            child->state()["List"] = list.id();
            child->state()["Index"] = index;
            child->state()["KeyID"] = key;
            if (!flag(column, "IndexGenerator")) SysObjList::syncCell(*child);
        }
        state().erase("Grid");
        return true;
    }

private:
    lv_obj_t* createWidget(lv_obj_t* parent) const override {
        return createBox(parent);
    }

    void onClick() override {
        auto* list = SysObjList::find(str(state(), "List"));
        if (!list || !flag(list->attributes(), "RowsSelectable", true)) return;
        auto& selected = list->state()["Selected"];
        auto key = std::to_string(number(state(), "Index"));
        if (selected.contains(key)) {
            selected.erase(key);
            lv_obj_remove_state(handle(), LV_STATE_CHECKED);
        } else {
            selected[key] = true;
            lv_obj_add_state(handle(), LV_STATE_CHECKED);
        }
    }

    void onLongPress() override {
        if (const auto* list = SysObjList::find(str(state(), "List")))
            SysObjContextMenu::open(*this, get(list->attributes(), "ContextMenuItems"));
    }
};
}

SysObjList* SysObjList::find(const std::string& id) {
    auto* obj = SysObjFactory::find(id);
    return obj && obj->type() == kType ? static_cast<SysObjList*>(obj) : nullptr;
}

void SysObjList::syncCell(const SysObjBase& cell) {
    const auto& node = cell.state();
    auto* list = find(str(node, "List"));
    if (!list || !node.contains("Value")) return;
    auto& values = list->state()["Value"];
    size_t index = number(node, "Index");
    if (index < values.size()) values[index][str(node, "KeyID")] = get(node, "Value");
}

lv_obj_t* SysObjList::createWidget(lv_obj_t* parent) const {
    return createBox(parent);
}

bool SysObjList::init(const JsonMinimal*) {
    const auto& a = attributes();
    const auto& cols = get(a, "Columns");
    if (!cols.is_array() || (a.contains("Value") && !get(a, "Value").is_array()))
        return fail(id() + ": Columns and Value must be arrays");
    for (const auto& col : cols)
        if (str(col, "ID").empty()) return fail(id() + ": missing column ID");
    return a.contains("Value") ? replaceRows(get(a, "Value")) : replaceRows(JsonMinimal::array());
}

bool SysObjList::renderRow(int index) {
    if (!state()["Value"][index].is_object()) return fail(id() + ": expected row object");
    auto* row = SysObjFactory::emplace<SysObjListRow>(
        handle(), "TR_" + id() + "_" + std::to_string(index), "ListRow", kNull);
    return row && row->build(*this, index);
}

bool SysObjList::renderHeader() {
    auto* row = SysObjFactory::emplace<SysObjListHeader>(handle(), id() + "HdrRow", "ListHeader", kNull);
    return row && row->build(*this);
}

bool SysObjList::render() {
    const auto& a = attributes();
    auto& node = state();
    const int count = number(a, "RowCount", 10);
    if (count < 1) return fail(id() + ": RowCount must be positive");
    lv_obj_clean(handle());
    if (!flag(a, "DisableHeader") && !renderHeader()) return false;
    int size = node["Value"].size();
    bool paging = flag(a, "Navigation");
    int pages = size ? 1 + (size - 1) / count : 0;
    int page = paging ? std::clamp(number(node, "Page"), 0, std::max(0, pages - 1)) : 0;
    node["Page"] = page;
    int start = page * count;
    int end = paging ? start + std::min(count, size - start) : size;
    for (int i = start; i < end; ++i)
        if (!renderRow(i)) return false;
    if (paging) {
        auto* bar = createBox(handle(), true);
        lv_obj_add_flag(bar, LV_OBJ_FLAG_SCROLLABLE);
        auto add = [&](const std::string& suffix, const char* fn, int arg, const std::string& label) {
            return SysObjButtonCallback::create(bar, id() + "PaginationMainRow" + suffix, id(), fn, arg, label);
        };
        if (!add("BtLeft", "navLeft", 0, LV_SYMBOL_LEFT)) return false;
        for (int i = 0; i < pages; ++i) {
            auto number = std::to_string(i + 1);
            auto* button = add("BtPageItem" + number, "navIndex", i, number);
            if (!button) return false;
            if (i == page) lv_obj_add_state(button->handle(), LV_STATE_CHECKED);
        }
        if (!add("BtRight", "navRight", 0, LV_SYMBOL_RIGHT)) return false;
    }
    return true;
}

bool SysObjList::reset() { return render(); }

// function may belong to a pagination button, which render() destroys.
void SysObjList::navigate(const std::string& function, int index) {
    auto& node = state();
    if (function == "navIndex") node["Page"] = index;
    else node["Page"] = number(node, "Page") + (function == "navLeft" ? -1 : 1);
    render();
}

// Generated values belong to the data sent to services, including rows that
// have no widgets on the current page.
bool SysObjList::rowsChanged(size_t first) {
    auto& rows = state()["Value"];
    for (const auto& column : get(attributes(), "Columns")) {
        if (!flag(column, "IndexGenerator")) continue;
        const auto& key = str(column, "ID");
        for (size_t i = first; i < rows.size(); ++i) rows[i][key] = i + 1;
    }
    return render();
}

bool SysObjList::replaceRows(const JsonMinimal& rows) {
    if (!rows.is_array()) return fail(id() + ": expected rows");
    for (const auto& row : rows)
        if (!row.is_object()) return fail(id() + ": invalid row");
    auto& node = state();
    node["Value"] = rows;
    node["Selected"].clear();
    node["Page"] = 0;
    return rowsChanged(0);
}

bool SysObjList::removeRows(const SysObjBase& source, bool selected) {
    auto* list = find(source.id());
    if (!list) list = find(str(source.state(), "List"));
    if (!list) return fail("missing list for row removal");
    // Read first: rendering the rows again destroys a source inside the list.
    const int target = number(source.state(), "Index", -1);
    auto& node = list->state();
    auto& rows = node["Value"];
    size_t first = rows.size();
    for (int i = static_cast<int>(rows.size()) - 1; i >= 0; --i) {
        if (selected ? node["Selected"].contains(std::to_string(i)) : target == i) {
            first = static_cast<size_t>(i);
            rows.erase(first);
        }
    }
    node["Selected"].clear();
    return list->rowsChanged(first);
}

bool SysObjList::append(const JsonMinimal& values) {
    const auto& a = attributes();
    auto& rows = state()["Value"];
    auto reject = [&](const char* key) {
        SysObjErrorContainer::show(a, translate(key));
        return false;
    };
    if (!values.is_object()) return reject("TXT.SYS.ERROR.TABLE.EMPTY_APPEND_DATA");
    if (a.contains("DataMaxRows") && static_cast<int>(rows.size()) >= number(a, "DataMaxRows"))
        return reject("TXT.SYS.ERROR.TABLE.MAX_ROW_COUNT");
    for (const auto& item : get(a, "CheckEmptyColumns"))
        if (display(get(values, display(item))).empty()) return reject("TXT.SYS.ERROR.TABLE.EMPTY_COLUMN_VALUE");
    const auto& key = str(a, "DoubleCheckColumn");
    if (!key.empty()) for (const auto& row : rows)
        if (get(row, key) == get(values, key)) return reject("TXT.SYS.ERROR.TABLE.COLUMN_DOUBLE_ENTRY");
    const auto& checks = get(a, "ValidateColumnRegEx");
    if (checks.is_object()) for (auto i = checks.begin(); i != checks.end(); ++i) {
        if (!checkValue(str(*i, "RegexTemplate"), get(values, i.key()), *i)) {
            SysObjErrorContainer::show(a, str(*i, "ErrorMsg"));
            return false;
        }
    }
    JsonMinimal row = JsonMinimal::object();
    for (const auto& col : get(a, "Columns")) {
        const auto& name = str(col, "ID");
        if (values.contains(name)) row[name] = get(values, name);
    }
    rows.push_back(std::move(row));
    SysObjErrorContainer::show(a, "");
    return rowsChanged(rows.size() - 1);
}

bool SysObjList::setValue(const JsonMinimal& value) {
    return value.is_object() ? append(value) : replaceRows(value);
}

bool SysObjList::setData(const JsonMinimal& values) {
    return values.is_object() ? append(values) : SysObjBase::setData(values);
}
}
