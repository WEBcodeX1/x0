#include "internal.hpp"
#include <cmath>
#include <cstdlib>

// Validation rules for form values (compare sysFormfieldValidate.js).
namespace x0::ui {
namespace {
using std::string;

bool digits(std::string_view text) {
    return !text.empty() && text.find_first_not_of("0123456789") == string::npos;
}

bool date(const string& text, bool german) {
    if (text.size() != 10) return false;
    const std::string_view input(text);
    const auto year = input.substr(german ? 6 : 0, 4);
    const auto month = input.substr(german ? 3 : 5, 2);
    const auto day = input.substr(german ? 0 : 8, 2);
    if (german ? text[2] != '.' || text[5] != '.' : text[4] != '-' || text[7] != '-') return false;
    if (!digits(year) || !digits(month) || !digits(day)) return false;
    int y = std::atoi(year.data()), m = std::atoi(month.data()), d = std::atoi(day.data());
    static constexpr int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = y % 4 == 0 && (y % 100 != 0 || y % 400 == 0);
    return y > 0 && m >= 1 && m <= 12 && d >= 1 && d <= days[m] + (leap && m == 2);
}

bool within(const string& text, const JsonMinimal& a) {
    char* end;
    float n = std::strtof(text.c_str(), &end);
    if (text.empty() || *end || !std::isfinite(n)) return false;
    for (const char* key : {"Min", "Max"}) if (a.contains(key)) {
        auto bound = display(get(a, key));
        float limit = std::strtof(bound.c_str(), &end);
        if (bound.empty() || *end || !std::isfinite(limit)) return fail(string("invalid ") + key);
        if (std::string_view(key) == "Min" ? n < limit : n > limit) return false;
    }
    return true;
}
}

// Avoid bringing std::regex and its exception paths into ESP-IDF builds.
bool checkValue(const string& rule, const JsonMinimal& value, const JsonMinimal& a) {
    const auto s = display(value);
    const string letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const string alnum = letters + "0123456789";
    auto only = [&](const string& allowed) {
        return !s.empty() && s.find_first_not_of(allowed) == string::npos;
    };
    if (rule == "DefaultInteger" || rule == "Quantity") return digits(s) && s[0] != '0';
    if (rule == "ZipCodeGerman") return s.size() == 5 && digits(s) && s[0] != '0';
    if (rule == "PhoneNrAreaGerman") return s.size() >= 3 && s.size() <= 8 && s[0] == '0' && s[1] != '0' && digits(s);
    if (rule == "PhoneNrCountryCode") return s.size() == 3 && s[0] == '+' && digits(s.substr(1));
    if (rule == "DefaultAtoZ") return only(letters);
    if (rule == "DefaultAtoZUpper") return only("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    if (rule == "DefaultAtoZPlusNumbers") return only(alnum);
    if (rule == "UserName" || rule == "UserGroup") return only(alnum + "_");
    if (rule == "UserPass") return only(alnum + ",!?_#");
    if (rule == "NameUnitedStates") return only(letters + ".- ");
    if (rule == "DefaultString" || rule == "NameGerman") {
        const auto allowed = rule == "NameGerman" ? letters + ".- " : alnum + " \"/.-+:;,=<>_#&$!?()";
        for (size_t i = 0; i < s.size(); ++i) {
            if (allowed.find(s[i]) != string::npos) continue;
            if (s[i] != '\xc3' || ++i == s.size() ||
                std::string_view("\xa4\xb6\xbc\x84\x96\x9c\x9f").find(s[i]) == string::npos) return false;
        }
        return !s.empty();
    }
    if (rule == "MailAddress") {
        auto at = s.find('@');
        return at != string::npos && at > 0 && at + 1 < s.size() &&
               s.find_first_not_of(alnum + "-._") == at &&
               s.find_first_not_of(alnum + "-.", at + 1) == string::npos;
    }
    if (rule == "StreetNr") {
        auto pos = s.find_first_not_of("0123456789");
        if (pos == string::npos) return !s.empty();
        return pos != 0 && s.find_first_not_of("abcdef", pos + (s[pos] == ' ')) == string::npos;
    }
    if (rule == "BarcodeZebra") return s.size() == 20 && digits(s);
    if (rule == "EuroWithCents") return s.size() >= 5 && s[0] != '0' && s[s.size()-3] == ',' &&
        digits(s.substr(0, s.size()-3)) && digits(s.substr(s.size()-2));
    if (rule == "MinMax" || rule == "Float") return within(s, a);
    if (rule == "DateInternational" || rule == "DateGerman") return date(s, rule == "DateGerman");
    JsonMinimal result;
    return invoke("validate", rule, value, result) && result == true;
}
}
