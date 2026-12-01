#include "Outfits.h"
#include <string>
#include "../windows/src/SeasonalOutfits.hpp"

using namespace outfits;

static std::string utf8(const wchar_t* s) { // the names are all in the basic plane
    std::string o;
    for (; *s; ++s) {
        unsigned c = (unsigned)*s;
        if (c < 0x80) o += (char)c;
        else if (c < 0x800) { o += (char)(0xC0 | c >> 6); o += (char)(0x80 | (c & 63)); }
        else { o += (char)(0xE0 | c >> 12); o += (char)(0x80 | (c >> 6 & 63)); o += (char)(0x80 | (c & 63)); }
    }
    return o;
}
static bool okCountry(int i) { return i >= 0 && i < (int)countries().size(); }

int kuro_outfit_count(void) { return Count; }
const char* kuro_outfit_name(int id) { static std::string s; s = utf8(outfits::name(id)); return s.c_str(); }
int kuro_country_count(void) { return (int)countries().size(); }
const char* kuro_country_name(int i) { static std::string s; s = okCountry(i) ? utf8(countries()[i].name) : ""; return s.c_str(); }
int kuro_country_code(int i) { return okCountry(i) ? packCode(countries()[i].code) : 0; }
int kuro_country_index(int code) { return findCountry(code); }
int kuro_detect_country(void) { return detectCountry(); }
void kuro_use_country(int code) { useCountry(code); }
int kuro_resolve_outfit(int choice) { return resolve(choice); }
int kuro_outfit_for(int y, int m, int d, int i) { return okCountry(i) ? forDate(y, m, d, i) : 0; }

// Same placement as drawOutfitHat / drawOutfitNeck in windows/src/CatRenderer.hpp.
void kuro_draw_hat(CGContextRef ctx, int id, double time, double x, double y, double tilt, double yaw, double pitch, double hs, bool outline) {
    if (id <= 0 || id >= Count) return;
    Gdiplus::Graphics g(ctx);
    const double cy = std::cos(yaw), sy = std::sin(yaw), cp = std::cos(pitch), sp = std::sin(pitch), c = std::cos(tilt), s = std::sin(tilt);
    Brush2 b{ g, [=](V v, float z) {
        double px = v.x * 1.14, py = -28.0 + (v.y + 28.0) * 1.14;
        double qx = px * cy + z * sy, qz = -px * sy + z * cy, qy = py * cp + qz * sp;
        return Gdiplus::PointF((float)(x + (qx * c - qy * s) * hs), (float)(y + (qx * s + qy * c) * hs));
    }, outline };
    drawHat(b, id, (float)time);
}
void kuro_draw_neck(CGContextRef ctx, int id, double time, double x, double y, double rot, double width, double shift, bool outline) {
    if (id <= 0 || id >= Count) return;
    Gdiplus::Graphics g(ctx);
    const double c = std::cos(rot), s = std::sin(rot);
    Brush2 b{ g, [=](V v, float) {
        double px = v.x * width + shift;
        return Gdiplus::PointF((float)(x + px * c - v.y * s), (float)(y + px * s + v.y * c));
    }, outline };
    drawNeck(b, id, (float)time);
}
