#include "internal.hpp"
#include <cstdlib>

// Layout and styling helpers of SysObjBase.
namespace x0::ui {
namespace {
Theme theme = nullptr;

void setHidden(lv_obj_t* widget, bool hidden) {
    if (hidden) lv_obj_add_flag(widget, LV_OBJ_FLAG_HIDDEN);
    else lv_obj_remove_flag(widget, LV_OBJ_FLAG_HIDDEN);
}

void disableTree(lv_obj_t* widget, bool disabled) {
    if (disabled) lv_obj_add_state(widget, LV_STATE_DISABLED);
    else lv_obj_remove_state(widget, LV_STATE_DISABLED);
    for (uint32_t i = 0; i < lv_obj_get_child_count(widget); ++i)
        disableTree(lv_obj_get_child(widget, i), disabled);
}

const JsonMinimal& cycle(const JsonMinimal& value, size_t index) {
    if (!value.is_array()) return value;
    return value.empty() ? kNull : value[index % value.size()];
}
}

void setTheme(Theme fn) { theme = fn; }

void SysObjBase::setVisible(bool visible) { setHidden(obj_, !visible); }
void SysObjBase::setDisabled(bool disabled) { disableTree(obj_, disabled); }
bool SysObjBase::isDisabled() const { return lv_obj_has_state(obj_, LV_STATE_DISABLED); }
void SysObjBase::applyStyle(const std::string& classes) { applyStyle(obj_, classes); }

lv_obj_t* SysObjBase::createBox(lv_obj_t* parent, bool row) {
    auto* obj = lv_obj_create(parent);
    lv_obj_remove_style_all(obj);
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(obj, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(obj, row ? LV_FLEX_FLOW_ROW : LV_FLEX_FLOW_COLUMN);
    return obj;
}

void SysObjBase::applyStyle(lv_obj_t* obj, const std::string& classes) {
    size_t start = 0;
    while (start < classes.size()) {
        auto end = classes.find(' ', start);
        auto token = classes.substr(start, end - start);
        if (token == "row") lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_ROW_WRAP);
        else if (token == "col") lv_obj_set_flex_grow(obj, 1);
        else if (token.rfind("col-", 0) == 0) {
            int n = std::atoi(token.c_str() + token.rfind('-') + 1);
            if (n > 0 && n <= 12) {
                lv_obj_set_flex_grow(obj, 0);
                lv_obj_set_width(obj, lv_pct(n * 100 / 12));
            }
        } else if (token == "w-100") lv_obj_set_width(obj, lv_pct(100));
        else if (token == "d-none") setHidden(obj, true);
        else if (token == "border") lv_obj_set_style_border_width(obj, 1, 0);
        else if (token == "border-4") lv_obj_set_style_border_width(obj, 4, 0);
        else if (token == "border-secondary") lv_obj_set_style_border_color(obj, lv_color_hex(0x6c757d), 0);
        else if (token == "border-danger") lv_obj_set_style_border_color(obj, lv_color_hex(0xdc3545), 0);
        else if (token == "border-success") lv_obj_set_style_border_color(obj, lv_color_hex(0x198754), 0);
        else if (token == "rounded") lv_obj_set_style_radius(obj, 5, 0);
        else if (token == "rounded-0") lv_obj_set_style_radius(obj, 0, 0);
        else if (token == "text-center") lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, 0);
        else if (token == "text-end") lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, 0);
        else if (token == "btn-primary" || token == "bg-info") {
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0d6efd), 0);
            lv_obj_set_style_bg_opa(obj, token == "btn-primary" ? LV_OPA_COVER : LV_OPA_20, 0);
        } else if (token.rfind("text-primary", 0) == 0)
            lv_obj_set_style_text_color(obj, lv_color_hex(0x084298), 0);
        else if (token.rfind("text-danger", 0) == 0 || token.rfind("text-success", 0) == 0)
            lv_obj_set_style_text_color(obj, lv_color_hex(token[5] == 'd' ? 0xdc3545 : 0x198754), 0);
        else if (token.size() >= 3 && token[0] == 'p' && token[token.size()-2] == '-' &&
                 token.back() >= '0' && token.back() <= '5') {
            int n = (token.back() - '0') * 3;
            if (token[1] == '-') lv_obj_set_style_pad_all(obj, n, 0);
            if (token[1] == 't' || token[1] == 'y') lv_obj_set_style_pad_top(obj, n, 0);
            if (token[1] == 'b' || token[1] == 'y') lv_obj_set_style_pad_bottom(obj, n, 0);
            if (token[1] == 's' || token[1] == 'x') lv_obj_set_style_pad_left(obj, n, 0);
            if (token[1] == 'e' || token[1] == 'x') lv_obj_set_style_pad_right(obj, n, 0);
        }
        if (end == std::string::npos) break;
        start = end + 1;
    }
    if (theme && !classes.empty()) theme(obj, classes);
}

// Both counters count source elements, not generated wrappers. Each pattern
// cycles independently, e.g. RowAfterElements:[4,2], ColAfterElements:2.
lv_obj_t* SysObjBase::gridCell(const JsonMinimal& a, std::size_t index) {
    auto& grid = state()["Grid"];
    if (index == 0) grid = JsonMinimal::object();
    auto advance = [&](const std::string& axis, lv_obj_t* parent) {
        int next = number(grid, axis);
        if (next > static_cast<int>(index)) return lv_obj_get_child(parent, -1);
        int pos = number(grid, axis + "Index");
        const auto& count = cycle(get(a, axis + "AfterElements"), pos);
        int width = count.is_number_integer() ? count.get<int>() : 1;
        if (width <= 0 || width > 65535) {
            fail("invalid " + axis + "AfterElements");
            return static_cast<lv_obj_t*>(nullptr);
        }
        grid[axis] = next + width;
        grid[axis + "Index"] = pos + 1;
        auto* child = createBox(parent, axis == "Row");
        if (axis == "Col") lv_obj_set_flex_grow(child, 1);
        applyStyle(child, display(cycle(get(a, axis + "Style"), pos)));
        return child;
    };
    auto* row = advance("Row", obj_);
    auto* cell = row ? advance("Col", row) : nullptr;
    if (!cell && row) fail(id() + ": column spans a row boundary");
    return cell;
}
}
