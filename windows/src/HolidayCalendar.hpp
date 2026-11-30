// HolidayCalendar.hpp — which outfit to wear on a date, per country. Offline: only the local date and tables in the exe.
// Included by SeasonalOutfits.hpp after the outfit Ids. To add a country, add one line to countries().
#pragma once
#include <cstdlib>
#include <vector>
#include "HolidayDates.hpp"

namespace outfits {

// ---- Dates (day numbers count from 2000-01-01) --------------------------------------------------

inline int dayNumber(int y, int m, int d) {
    y -= m <= 2;
    int era = y / 400, yoe = y - era * 400, doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    return era * 146097 + yoe * 365 + yoe / 4 - yoe / 100 + doy - 730425;
}
/// 0 = Sunday.
inline int weekdayOf(int n) { return ((n + 6) % 7 + 7) % 7; }
/// Western Easter Sunday (Meeus/Jones/Butcher).
inline int easter(int y) {
    int a = y % 19, b = y / 100, c = y % 100, d = b / 4, e = b % 4, f = (b + 8) / 25, g = (b - f + 1) / 3;
    int h = (19 * a + b - d - g + 15) % 30, i = c / 4, k = c % 4, l = (32 + 2 * e + 2 * i - h - k) % 7;
    int m = (a + 11 * h + 22 * l) / 451;
    return dayNumber(y, (h + l - 7 * m + 114) / 31, (h + l - 7 * m + 114) % 31 + 1);
}
/// Orthodox Easter Sunday on the Gregorian calendar.
inline int orthodoxEaster(int y) {
    int d = (19 * (y % 19) + 15) % 30, e = (2 * (y % 4) + 4 * (y % 7) - d + 34) % 7, k = d + e + 114;
    return dayNumber(y, k / 31, k % 31 + 1) + (y / 100 - y / 400 - 2);
}

// ---- Rules --------------------------------------------------------------------------------------

struct Rule {
    enum Kind { Fixed, Nth, Last, OnOrBefore, EasterOff, OrthodoxOff, Table, NotSunday } kind;
    int a, b, c;        // month/day, month/n/weekday, offset ...
    int outfit;
    int before, after;  // days worn before and after the holiday itself
    const unsigned short* table = nullptr;
    int tableSize = 0;

    /// Calls f(dayNumber) for each occurrence that could matter around year y.
    template <class F> void each(int y, F f) const {
        if (kind == Table) { for (int i = 0; i < tableSize; ++i) f((int)table[i] + a); return; }
        for (int q = y - 1; q <= y + 1; ++q) switch (kind) {
            case Fixed: f(dayNumber(q, a, b)); break;
            case NotSunday: { int n = dayNumber(q, a, b); f(weekdayOf(n) == 0 ? n - 1 : n); break; }
            case Nth: { int n = dayNumber(q, a, 1); f(n + (c - weekdayOf(n) + 7) % 7 + 7 * (b - 1)); break; }
            case Last: case OnOrBefore: { int n = kind == Last ? dayNumber(a == 12 ? q + 1 : q, a == 12 ? 1 : a + 1, 1) - 1 : dayNumber(q, a, b); f(n - (weekdayOf(n) - c + 7) % 7); break; }
            case EasterOff: f(easter(q) + a); break;
            case OrthodoxOff: f(orthodoxEaster(q) + a); break;
            default: break;
        }
    }
    /// Days between the holiday and n if n is inside this rule's window, otherwise -1.
    int distance(int n, int y) const {
        int best = -1;
        each(y, [&](int h) { if (n >= h - before && n <= h + after) { int d = std::abs(n - h); if (best < 0 || d < best) best = d; } });
        return best;
    }
};
enum { Sun, Mon, Tue, Wed, Thu, Fri, Sat };
inline Rule on(int m, int d, int o, int bef = 6, int aft = 1) { return { Rule::Fixed, m, d, 0, o, bef, aft }; }
inline Rule nth(int m, int n, int wd, int o, int bef = 6, int aft = 0) { return { Rule::Nth, m, n, wd, o, bef, aft }; }
inline Rule onOrBefore(int m, int d, int wd, int o, int bef = 6, int aft = 0) { return { Rule::OnOrBefore, m, d, wd, o, bef, aft }; }
inline Rule eastern(int off, int o, int bef, int aft) { return { Rule::EasterOff, off, 0, 0, o, bef, aft }; }
inline Rule orthodox(int off, int o, int bef, int aft) { return { Rule::OrthodoxOff, off, 0, 0, o, bef, aft }; }
template <int N> Rule listed(const unsigned short (&t)[N], int o, int bef, int aft) { return { Rule::Table, 0, 0, 0, o, bef, aft, t, N }; }

/// Holidays many countries share. Windows are the same everywhere; a country's own rules take precedence.
enum Shared : unsigned {
    NY = 1, VAL = 2, PAT = 4, EAS = 8, OEAS = 16, HAL = 32, XMAS = 64, LNY = 128, SEOL = 256, MOON = 512, CHUS = 1024,
    CARN = 2048, KINGS = 4096, EID = 8192, EIDS = 16384,
    WEST = NY | VAL | EAS | HAL | XMAS
};
inline const std::vector<std::pair<unsigned, Rule>>& sharedRules() {
    static const std::vector<std::pair<unsigned, Rule>> r = {
        { NY, on(1, 1, NewYear, 5, 1) }, { VAL, on(2, 14, Valentine, 13, 1) }, { PAT, on(3, 17, StPatrick, 16, 0) },
        { EAS, eastern(0, Easter, 14, 1) }, { OEAS, orthodox(0, Easter, 14, 1) }, { HAL, on(10, 31, Halloween, 30, 0) },
        { XMAS, on(12, 25, Santa, 30, 1) }, { LNY, listed(kLunarNewYear, LunarNewYear, 10, 7) }, { SEOL, listed(kSeollal, LunarNewYear, 7, 2) },
        { MOON, listed(kMidAutumn, MidAutumn, 10, 1) }, { CHUS, listed(kChuseok, MidAutumn, 7, 2) }, { CARN, eastern(-47, Carnival, 7, 0) },
        { KINGS, on(1, 6, Crown, 3, 0) }, { EID, listed(kEidFitr, Lantern, 29, 2) }, { EID, listed(kEidAdha, Lantern, 4, 3) },
        { EIDS, listed(kEidFitr, Lantern, 2, 1) }, { EIDS, listed(kEidAdha, Lantern, 2, 1) },
    };
    return r;
}

// ---- Countries ----------------------------------------------------------------------------------

enum Climate { North, South, Tropical, Monsoon };
struct Country {
    char code[3];
    const wchar_t* name;
    Climate climate;
    unsigned shared;
    unsigned colours[3];      // for the National Day outfit
    std::vector<Rule> rules;  // holidays of its own
    bool vertical = false;    // flag has vertical stripes
};

inline const std::vector<Country>& countries() {
    constexpr unsigned R = 0xD3222F, W = 0xFFFDFA, B = 0x2B4A9B, G = 0x2F9E4D, Y = 0xF6C445, K = 0x2A2A30, O = 0xF08A24, S = 0x74B4E4;
    constexpr int ND = NationalDay;
    static const std::vector<Country> list = {
        { "AR", L"Argentina", South, (WEST | CARN | KINGS), { S, W, S }, { on(5, 25, ND, 4, 0), on(7, 9, ND) } },
        { "AU", L"Australia", South, WEST | PAT, { G, Y, G }, { on(1, 26, BushHat), on(4, 25, Remembrance, 7, 0), on(11, 11, Remembrance, 3, 0), nth(6, 2, Mon, Crown) } },
        { "AT", L"Austria", North, WEST | CARN | KINGS, { R, W, R }, { on(10, 26, ND, 3, 0) } },
        { "BD", L"Bangladesh", Monsoon, NY | EID, { G, R, G }, { on(3, 26, ND, 3, 0), on(12, 16, ND) } },
        { "BE", L"Belgium", North, WEST | CARN, { K, Y, R }, { on(7, 21, ND), on(11, 11, Remembrance, 3, 0) }, true },
        { "BR", L"Brazil", South, NY | EAS | HAL | XMAS | CARN, { G, Y, B }, { on(6, 12, Valentine, 11, 1), on(9, 7, ND) } },
        { "CA", L"Canada", North, WEST | PAT, { R, W, R }, { onOrBefore(5, 24, Mon, Crown), on(7, 1, CanadaDay, 7, 1), nth(10, 2, Mon, Harvest, 13, 0), on(11, 11, Remembrance, 10, 0), on(12, 25, Santa, 43, 1) } },
        { "CL", L"Chile", South, WEST, { B, W, R }, { on(9, 18, ND, 6, 1) } },
        { "CN", L"China", North, NY | VAL | LNY | MOON, { R, Y, R }, { on(10, 1, ND, 2, 2) } },
        { "CO", L"Colombia", Tropical, WEST | CARN | KINGS, { Y, B, R }, { on(7, 20, ND) } },
        { "CZ", L"Czechia", North, WEST, { B, W, R }, { on(10, 28, ND, 2, 0) } },
        { "DK", L"Denmark", North, WEST | CARN, { R, W, R }, { on(6, 5, ND) } },
        { "EG", L"Egypt", Tropical, NY | EID, { R, W, K }, { on(7, 23, ND), orthodox(1, Spring, 2, 0) } },
        { "FI", L"Finland", North, WEST, { W, B, W }, { on(12, 6, ND, 2, 0), onOrBefore(6, 26, Sat, Spring), on(12, 13, Lucia, 1, 0) } },
        { "FR", L"France", North, WEST | CARN | KINGS, { B, W, R }, { on(7, 14, Beret) }, true },
        { "DE", L"Germany", North, WEST | CARN, { K, R, Y }, { on(10, 3, ND, 1, 0), nth(10, 1, Sun, Alpine, 15, 0) } },
        { "GR", L"Greece", North, NY | VAL | OEAS | HAL | XMAS, { B, W, B }, { on(3, 25, ND), orthodox(-48, Carnival, 8, 0), on(10, 28, ND, 2, 0) } },
        { "HU", L"Hungary", North, WEST, { R, W, G }, { on(3, 15, ND, 3, 0), on(8, 20, ND) } },
        { "IN", L"India", Monsoon, NY | VAL | XMAS | EIDS, { O, W, G }, { on(1, 26, ND), listed(kHoli, Holi, 6, 1), on(8, 15, ND), listed(kDiwali, Diwali, 10, 2) } },
        { "ID", L"Indonesia", Tropical, NY | XMAS | EID | LNY, { R, W, R }, { on(8, 17, ND) } },
        { "IE", L"Ireland", North, WEST | PAT, { G, W, O }, {}, true },
        { "IL", L"Israel", North, NY, { W, B, W }, { listed(kPurim, Carnival, 6, 1), listed(kYomHaatzmaut, ND, 4, 0), listed(kRoshHashanah, Harvest, 7, 1), listed(kHanukkah, Hanukkah, 5, 7) } },
        { "IT", L"Italy", North, WEST | CARN | KINGS, { G, W, R }, { on(6, 2, ND) }, true },
        { "JP", L"Japan", North, NY | VAL | HAL | XMAS, { R, W, R }, { on(4, 2, CherryBlossom, 10, 10), listed(kMidAutumn, MidAutumn, 5, 0) } },
        { "KE", L"Kenya", Tropical, NY | VAL | EAS | XMAS | EIDS, { K, R, G }, { on(6, 1, ND, 4, 0), on(12, 12, ND, 4, 0) } },
        { "MY", L"Malaysia", Tropical, NY | XMAS | LNY | EID, { R, W, B }, { on(8, 31, ND), on(9, 16, ND, 2, 0), listed(kDiwali, Diwali, 5, 1) } },
        { "MX", L"Mexico", North, NY | VAL | EAS | XMAS | KINGS, { G, W, R }, { on(9, 16, ND), on(10, 31, Halloween, 30, -3), on(11, 2, Marigold, 4, 0) }, true },
        { "NL", L"Netherlands", North, WEST | CARN, { R, W, B }, { { Rule::NotSunday, 4, 27, 0, OrangeCrown, 6, 0 } } },
        { "NZ", L"New Zealand", South, WEST | PAT, { K, W, K }, { on(2, 6, ND, 4, 0), on(4, 25, Remembrance, 7, 0), nth(6, 1, Mon, Crown) } },
        { "NG", L"Nigeria", Tropical, NY | VAL | EAS | XMAS | EIDS, { G, W, G }, { on(6, 12, ND, 3, 0), on(10, 1, ND) }, true },
        { "NO", L"Norway", North, WEST, { R, W, B }, { on(5, 17, ND), on(12, 13, Lucia, 1, 0) } },
        { "PK", L"Pakistan", Monsoon, NY | EID, { G, W, G }, { on(3, 23, ND, 3, 0), on(8, 14, ND) } },
        { "PE", L"Peru", South, WEST, { R, W, R }, { on(7, 28, ND, 6, 1) }, true },
        { "PH", L"Philippines", Monsoon, WEST | LNY, { B, R, Y }, { on(6, 12, ND), on(12, 25, Santa, 54, 1) } },
        { "PL", L"Poland", North, WEST | KINGS, { W, R, W }, { on(5, 3, ND), on(11, 11, ND) } },
        { "PT", L"Portugal", North, WEST | CARN, { G, R, Y }, { on(4, 25, ND, 2, 0), on(6, 10, ND) } },
        { "RO", L"Romania", North, NY | VAL | OEAS | HAL | XMAS, { B, Y, R }, { on(12, 1, ND, 3, 0) }, true },
        { "RU", L"Russia", North, NY | VAL | OEAS, { W, B, R }, { on(1, 7, Santa, 38, 0), on(1, 1, NewYear, 2, 1), on(6, 12, ND) } },
        { "SA", L"Saudi Arabia", Tropical, EID, { G, W, G }, { on(2, 22, ND, 3, 0), on(9, 23, ND) } },
        { "SG", L"Singapore", Tropical, NY | VAL | XMAS | LNY | MOON | EIDS, { R, W, R }, { on(8, 9, ND), listed(kDiwali, Diwali, 5, 1) } },
        { "ZA", L"South Africa", South, NY | VAL | EAS | XMAS, { G, Y, K }, { on(4, 27, ND), on(9, 24, ND, 4, 0) } },
        { "KR", L"South Korea", North, NY | VAL | HAL | XMAS | SEOL | CHUS, { W, R, B }, { on(8, 15, ND, 4, 0), on(4, 5, CherryBlossom, 10, 7), on(10, 3, ND, 1, 0) } },
        { "ES", L"Spain", North, WEST | CARN | KINGS, { R, Y, R }, { on(10, 12, ND, 3, 0) } },
        { "SE", L"Sweden", North, WEST, { B, Y, B }, { on(6, 6, ND, 4, 0), onOrBefore(6, 26, Sat, Spring), on(12, 13, Lucia, 3, 0) } },
        { "CH", L"Switzerland", North, WEST | CARN, { R, W, R }, { on(8, 1, ND) } },
        { "TW", L"Taiwan", North, NY | VAL | XMAS | LNY | MOON, { R, W, B }, { on(10, 10, ND, 3, 0) } },
        { "TH", L"Thailand", Monsoon, NY | VAL | LNY, { R, W, B }, { on(4, 13, Spring, 4, 2), on(12, 5, ND, 4, 0) } },
        { "TR", L"Türkiye", North, NY | VAL | EID, { R, W, R }, { on(4, 23, ND, 3, 0), on(8, 30, ND, 3, 0), on(10, 29, ND) } },
        { "UA", L"Ukraine", North, NY | VAL | OEAS | XMAS, { B, Y, B }, { on(8, 24, ND) } },
        { "AE", L"United Arab Emirates", Tropical, NY | EID, { G, W, R }, { on(12, 2, ND) } },
        { "GB", L"United Kingdom", North, WEST | PAT, { R, W, B }, { nth(6, 2, Sat, Crown), on(11, 11, Remembrance, 10, 0) } },
        { "US", L"United States", North, WEST | PAT, { R, W, B }, { on(7, 4, StarsStripes, 14, 1), nth(11, 4, Thu, Turkey, 20, 0), on(12, 25, Santa, 33, 1) } },
        { "VN", L"Vietnam", Monsoon, NY | VAL | XMAS | LNY | MOON, { R, Y, R }, { on(9, 2, ND) } },
        { "XX", L"International", North, NY | VAL | EAS | HAL | XMAS, { B, W, Y }, {} },
    };
    return list;
}

inline int packCode(const char* c) { return (c[0] << 8) | c[1]; }
inline int findCountry(int packed) {
    const auto& l = countries();
    for (size_t i = 0; i < l.size(); ++i) if (packCode(l[i].code) == packed) return (int)i;
    return -1;
}
/// Country from the Windows region setting; International when it is not on the list.
inline int detectCountry() {
    wchar_t iso[8] = {};
    GEOID geo = GetUserGeoID(GEOCLASS_NATION);
    if (geo != GEOID_NOT_AVAILABLE && GetGeoInfoW(geo, GEO_ISO2, iso, 8, 0) == 3) {
        char c[3] = { (char)iso[0], (char)iso[1], 0 };
        int i = findCountry(packCode(c));
        if (i >= 0) return i;
    }
    return (int)countries().size() - 1;
}
/// Index into countries() of the calendar in use.
inline int& activeCountry() { static int i = (int)countries().size() - 1; return i; }
/// Saved choice: 0 = follow the Windows region, otherwise the packed ISO code.
inline void useCountry(int saved) {
    int i = saved ? findCountry(saved) : -1;
    activeCountry() = i >= 0 ? i : detectCountry();
}

/// Everyday look when no holiday is near.
inline int seasonal(Climate c, int m, int d) {
    if (c == Tropical) return Summer;
    if (c == Monsoon) return (m >= 6 && m <= 9) ? Rain : Summer;
    if (c == South) { m += 6; if (m > 12) m -= 12; }
    int t = m * 100 + d;
    if (t >= 320 && t <= 531) return Spring;
    if (t >= 601 && t <= 907) return Summer;
    if (t >= 908 && t <= 1130) return Autumn;
    return Winter;
}
/// The holiday whose run-up we are in (the country's own first, then shared ones; the nearest wins), else the season.
inline int forDate(int y, int m, int d, int country) {
    const Country& c = countries()[country];
    int n = dayNumber(y, m, d), best = -1, pick = None;
    auto consider = [&](const Rule& r) { int k = r.distance(n, y); if (k >= 0 && (best < 0 || k < best)) { best = k; pick = r.outfit; } };
    for (const Rule& r : c.rules) consider(r);
    if (best >= 0) return pick;
    for (const auto& s : sharedRules()) if (c.shared & s.first) consider(s.second);
    return best >= 0 ? pick : seasonal(c.climate, m, d);
}
inline int today() {
    SYSTEMTIME st; GetLocalTime(&st);
    // housekeeping asks twice a second; only recompute when the date or country changes
    static int key = -1, value = None;
    int k = (dayNumber(st.wYear, st.wMonth, st.wDay) << 8) | activeCountry();
    if (k != key) { value = forDate(st.wYear, st.wMonth, st.wDay, activeCountry()); key = k; }
    return value;
}

/// Saved choice: 0 = automatic, 1 = none, 2.. = a fixed outfit (Id + 1).
inline int resolve(int choice) {
    if (choice <= 0 || choice > Count) return today();
    return choice - 1;
}

} // namespace outfits
