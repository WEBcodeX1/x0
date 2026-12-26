#include "sysObjList.hpp"
#include "sysObjButtonCallback.hpp"
#include "sysObjContextMenu.hpp"
#include "sysObjSQLText.hpp"

namespace x0 {
static string row_id(const string& id, int index) {
    return "TR_" + id + "_" + std::to_string(index);
}

static void select_row(lv_event_t* e) {
    auto* row = target(e);
    auto* list = widget(str(data(row), "List"));
    if (!list || !flag(attrs(list), "RowsSelectable", true)) return;
    auto& selected = data(list)["Selected"];
    auto key = std::to_string(number(data(row), "Index"));
    if (selected.contains(key)) {
        selected.erase(key);
        lv_obj_remove_state(row, LV_STATE_CHECKED);
    } else {
        selected[key] = true;
        lv_obj_add_state(row, LV_STATE_CHECKED);
    }
}

void sync_cell(lv_obj_t* obj) {
    const auto& cell = data(obj);
    auto* list = widget(str(cell, "List"));
    if (!list || !cell.contains("Value")) return;
    auto& values = data(list)["Value"];
    size_t index = number(cell, "Index");
    if (index < values.size()) values[index][str(cell, "KeyID")] = get(cell, "Value");
}

static bool make_row(lv_obj_t* list, int index) {
    const auto& id = id_of(list);
    const auto& a = attrs(list);
    auto& values = data(list)["Value"][index];
    if (!values.is_object()) return fail(id + ": expected row object");
    auto* row = bind_widget(box(list), row_id(id, index), "ListRow", empty);
    if (!row) return false;
    data(row)["List"] = id;
    data(row)["Index"] = index;
    lv_obj_add_flag(row, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(row, lv_color_hex(0x6c757d), LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(row, LV_OPA_50, LV_STATE_CHECKED);
    if (get(data(list), "Selected").contains(std::to_string(index))) lv_obj_add_state(row, LV_STATE_CHECKED);
    lv_obj_add_event_cb(row, select_row, LV_EVENT_SHORT_CLICKED, nullptr);
    context_menu(row, get(a, "ContextMenuItems"));
    size_t pos = 0;
    for (const auto& column : get(a, "Columns")) {
        const auto& key = str(column, "ID");
        const auto& value = get(values, key);
        auto* cell = grid_cell(row, a, pos++);
        if (!cell) return false;
        const string cid = "TC_" + id + "_" + key + "_r" + std::to_string(index);
        lv_obj_t* child;
        if (column.contains("ObjectInstanceOf"))
            child = instance(cell, cid, str(column, "ObjectInstanceOf"), &value,
                             get(column, "AttributesOverwrite"));
        else if (column.contains("ObjectType"))
            child = build(cell, cid, str(column, "ObjectType"), get(column, "ObjectAttributes"), &value);
        else {
            child = bind_widget(lv_label_create(cell), cid, "ListValue", empty);
            if (child) {
                lv_label_set_text(child, display(value).c_str());
                data(child)["Value"] = value;
            }
        }
        if (!child) return false;
        data(child)["List"] = id;
        data(child)["Index"] = index;
        data(child)["KeyID"] = key;
        if (!flag(column, "IndexGenerator")) sync_cell(child);
    }
    data(row).erase("Grid");
    return true;
}

static bool header(lv_obj_t* obj) {
    const auto& a = attrs(obj);
    const auto& id = id_of(obj);
    auto* row = bind_widget(box(obj, true), id + "HdrRow", "ListHeader", empty);
    if (!row) return false;
    style(row, str(a, "HeaderRowStyle"));
    for (const auto& col : get(a, "Columns")) {
        auto* cell = box(row);
        const auto& name = str(col, "ID");
        style(cell, col.contains("HeaderStyle") ? str(col, "HeaderStyle") : str(get(a, "HeaderStyle"), name));
        if (col.contains("HeaderTextID")) {
            if (!label(cell, id + name + "HeaderDisplayText", col)) return false;
        }
    }
    data(row)["List"] = id;
    context_menu(row, get(a, "HeaderContextMenuItems"));
    return true;
}

bool render_list(lv_obj_t* obj) {
    const auto& a = attrs(obj);
    auto& node = data(obj);
    const auto& id = id_of(obj);
    const int count = number(a, "RowCount", 10);
    if (count < 1) return fail(id + ": RowCount must be positive");
    lv_obj_clean(obj);
    if (!flag(a, "DisableHeader") && !header(obj)) return false;
    int size = node["Value"].size();
    bool paging = flag(a, "Navigation");
    int pages = size ? 1 + (size - 1) / count : 0;
    int page = paging ? std::clamp(number(node, "Page"), 0, std::max(0, pages - 1)) : 0;
    node["Page"] = page;
    int start = page * count;
    int end = paging ? start + std::min(count, size - start) : size;
    for (int i = start; i < end; ++i)
        if (!make_row(obj, i)) return false;
    if (paging) {
        auto* bar = box(obj, true);
        lv_obj_add_flag(bar, LV_OBJ_FLAG_SCROLLABLE);
        auto add = [&](const string& suffix, const string& fn, int arg, const string& label) {
            return callback_button(bar, id + "PaginationMainRow" + suffix, id, fn, arg, label);
        };
        if (!add("BtLeft", "navLeft", 0, LV_SYMBOL_LEFT)) return false;
        for (int i = 0; i < pages; ++i) {
            auto number = std::to_string(i + 1);
            auto* button = add("BtPageItem" + number, "navIndex", i, number);
            if (!button) return false;
            if (i == page) lv_obj_add_state(button, LV_STATE_CHECKED);
        }
        if (!add("BtRight", "navRight", 0, LV_SYMBOL_RIGHT)) return false;
    }
    return true;
}

void navigate(lv_obj_t* obj, const string& function, int index) {
    auto& node = data(obj);
    if (function == "navIndex") node["Page"] = index;
    else node["Page"] = number(node, "Page") + (function == "navLeft" ? -1 : 1);
    render_list(obj);
}

// Generated values belong to the data sent to services, including rows that
// have no widgets on the current page.
static bool rows_changed(lv_obj_t* obj, size_t first) {
    auto& rows = data(obj)["Value"];
    for (const auto& column : get(attrs(obj), "Columns")) {
        if (!flag(column, "IndexGenerator")) continue;
        const auto& key = str(column, "ID");
        for (size_t i = first; i < rows.size(); ++i) rows[i][key] = i + 1;
    }
    return render_list(obj);
}

bool replace_rows(lv_obj_t* obj, const Json& rows) {
    if (!rows.is_array()) return fail(id_of(obj) + ": expected rows");
    for (const auto& row : rows)
        if (!row.is_object()) return fail(id_of(obj) + ": invalid row");
    auto& node = data(obj);
    node["Value"] = rows;
    node["Selected"].clear();
    node["Page"] = 0;
    return rows_changed(obj, 0);
}

bool remove_rows(lv_obj_t* obj, bool selected) {
    auto* list = type_of(obj) == "List" ? obj : widget(str(data(obj), "List"));
    if (!list) return fail("missing list for row removal");
    auto& node = data(list);
    auto& rows = node["Value"];
    size_t first = rows.size();
    for (int i = static_cast<int>(rows.size()) - 1; i >= 0; --i) {
        if (selected ? node["Selected"].contains(std::to_string(i)) : number(data(obj), "Index", -1) == i) {
            first = static_cast<size_t>(i);
            rows.erase(first);
        }
    }
    node["Selected"].clear();
    return rows_changed(list, first);
}

bool append(lv_obj_t* obj, const Json& values) {
    const auto& a = attrs(obj);
    auto& rows = data(obj)["Value"];
    auto reject = [&](const char* key) {
        show_error(a, translate(key));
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
        if (!check_value(str(*i, "RegexTemplate"), get(values, i.key()), *i)) {
            show_error(a, str(*i, "ErrorMsg"));
            return false;
        }
    }
    Json row = Json::object();
    for (const auto& col : get(a, "Columns")) {
        const auto& name = str(col, "ID");
        if (values.contains(name)) row[name] = get(values, name);
    }
    rows.push_back(std::move(row));
    show_error(a, "");
    return rows_changed(obj, rows.size() - 1);
}

lv_obj_t* list(lv_obj_t* parent, const string& id, const Json& a) {
    const auto& cols = get(a, "Columns");
    if (!cols.is_array() || (a.contains("Value") && !get(a, "Value").is_array())) {
        fail(id + ": Columns and Value must be arrays");
        return nullptr;
    }
    for (const auto& col : cols) if (str(col, "ID").empty()) {
        fail(id + ": missing column ID");
        return nullptr;
    }
    auto* obj = bind_widget(box(parent), id, "List", a);
    const bool ok = a.contains("Value") ? replace_rows(obj, get(a, "Value")) : replace_rows(obj, Json::array());
    if (!ok) {
        lv_obj_delete(obj);
        return nullptr;
    }
    return obj;
}
}
