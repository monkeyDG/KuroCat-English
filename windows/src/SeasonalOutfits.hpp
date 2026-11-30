// SeasonalOutfits.hpp — holiday hats & neckwear drawn as vector art on top of any standard cat skin,
// worn by date and country (see HolidayCalendar.hpp). No files, no network.
#pragma once
#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>
#include <algorithm>
#include <cmath>
#include <functional>
#include <vector>

namespace outfits {

// Saved in the registry as Id + 1: append new outfits just before Count.
enum Id : int { None = 0, NewYear, Winter, Valentine, StPatrick, Easter, Spring, Crown, CanadaDay, StarsStripes, NationalDay, Summer, Autumn, Rain, Harvest, Turkey,
    Halloween, Remembrance, Santa, LunarNewYear, MidAutumn, CherryBlossom, Diwali, Holi, Lantern, Hanukkah, Carnival, Marigold, Alpine, Beret, OrangeCrown, Lucia, BushHat, Count };

inline const wchar_t* name(int id) {
    static const wchar_t* n[Count] = { L"None", L"New Year Party", L"Winter Toque & Scarf", L"Valentine Hearts", L"St. Patrick's Day",
        L"Easter Bunny", L"Spring Flower Crown", L"Royal Crown", L"Canada Day", L"Stars & Stripes", L"National Day", L"Summer Straw Hat", L"Autumn Leaves",
        L"Rain Hat", L"Harvest Crown", L"Turkey Feathers", L"Halloween Witch", L"Remembrance Poppy", L"Christmas Santa", L"Lunar New Year", L"Mid-Autumn Moon",
        L"Cherry Blossoms", L"Diwali Lamp", L"Holi Colours", L"Crescent & Lantern", L"Hanukkah", L"Carnival Feathers", L"Marigold Crown", L"Alpine Hat",
        L"Beret & Tricolour", L"Orange Crown", L"Lucia Candles", L"Bush Hat" };
    return (id >= 0 && id < Count) ? n[id] : n[0];
}

} // namespace outfits

#include "HolidayCalendar.hpp"

namespace outfits {

// ---- Drawing ------------------------------------------------------------------------------------

using Gdiplus::Color; using Gdiplus::PointF; using Gdiplus::Graphics; using Gdiplus::GraphicsPath; using Gdiplus::Pen; using Gdiplus::SolidBrush;

struct V { float x, y; };
constexpr float OutlineW = 1.8f; // same width as the cat's white sticker outline

/// Maps artwork points to canvas points and paints them; in outline mode every shape only leaves its white border.
struct Brush2 {
    Graphics& g;
    std::function<PointF(V, float)> map; // (point, depth)
    bool outline;
    float unit = 1.0f;
    float z = 5.0f;

    static Color rgb(unsigned hex, int a = 255) { return Color((BYTE)a, (hex >> 16) & 255, (hex >> 8) & 255, hex & 255); }
    void paint(GraphicsPath& p, unsigned fill, int alpha, unsigned edge, float edgeW) {
        if (outline) {
            Pen w(Color(245, 255, 255, 255), OutlineW * 2 + edgeW);
            w.SetLineJoin(Gdiplus::LineJoinRound);
            g.DrawPath(&w, &p);
            return;
        }
        SolidBrush b(rgb(fill, alpha));
        g.FillPath(&b, &p);
        if (edgeW > 0) { Pen e(rgb(edge), edgeW); e.SetLineJoin(Gdiplus::LineJoinRound); g.DrawPath(&e, &p); }
    }
    std::vector<PointF> pts(const std::vector<V>& v) const { std::vector<PointF> o; for (V q : v) o.push_back(map(q, z)); return o; }
    /// Closed shape; tension 0 = straight edges.
    void shape(const std::vector<V>& v, unsigned fill, unsigned edge = 0, float edgeW = 0, float tension = 0.45f, int alpha = 255) {
        auto p = pts(v); GraphicsPath path;
        if (tension <= 0.01f) path.AddPolygon(p.data(), (INT)p.size()); else path.AddClosedCurve(p.data(), (INT)p.size(), tension);
        paint(path, fill, alpha, edge, edgeW);
    }
    void line(const std::vector<V>& v, unsigned c, float w, float tension = 0.5f, int alpha = 255) {
        auto p = pts(v);
        Pen pen(outline ? Color(245, 255, 255, 255) : rgb(c, alpha), (outline ? w + OutlineW * 2 : w) * unit);
        pen.SetStartCap(Gdiplus::LineCapRound); pen.SetEndCap(Gdiplus::LineCapRound); pen.SetLineJoin(Gdiplus::LineJoinRound);
        g.DrawCurve(&pen, p.data(), (INT)p.size(), tension);
    }
    void oval(float cx, float cy, float rx, float ry, unsigned fill, unsigned edge = 0, float edgeW = 0, int alpha = 255) {
        std::vector<V> v;
        for (int i = 0; i < 16; ++i) { float a = i * 0.3926991f; v.push_back({ cx + std::cos(a) * rx, cy + std::sin(a) * ry }); }
        shape(v, fill, edge, edgeW, 0.5f, alpha);
    }
    void dot(float cx, float cy, float r, unsigned fill, unsigned edge = 0, float edgeW = 0, int alpha = 255) { oval(cx, cy, r, r, fill, edge, edgeW, alpha); }
    void star(float cx, float cy, float r, unsigned fill, unsigned edge = 0, float edgeW = 0, float rot = 0) {
        std::vector<V> v;
        for (int i = 0; i < 10; ++i) { float a = rot - 1.5708f + i * 0.6283185f, q = i % 2 ? r * 0.45f : r; v.push_back({ cx + std::cos(a) * q, cy + std::sin(a) * q }); }
        shape(v, fill, edge, edgeW, 0);
    }
    void heart(float cx, float cy, float s, unsigned fill, unsigned edge = 0, float edgeW = 0) {
        std::vector<V> v;
        for (int i = 0; i < 28; ++i) {
            float a = i * 0.2243995f, q = std::sin(a);
            v.push_back({ cx + s * q * q * q, cy - s * (0.8125f * std::cos(a) - 0.3125f * std::cos(2 * a) - 0.125f * std::cos(3 * a) - 0.0625f * std::cos(4 * a)) });
        }
        shape(v, fill, edge, edgeW, 0.3f);
    }
    void flower(float cx, float cy, float r, unsigned petal, unsigned core) {
        for (int i = 0; i < 5; ++i) { float a = -1.5708f + i * 1.2566f; dot(cx + std::cos(a) * r * 0.62f, cy + std::sin(a) * r * 0.62f, r * 0.52f, petal); }
        dot(cx, cy, r * 0.40f, core);
    }
    void clover(float cx, float cy, float r, unsigned c) {
        line({ {cx, cy}, {cx + r * 0.25f, cy + r * 1.25f} }, c, 1.1f);
        for (int i = 0; i < 4; ++i) { float a = 0.7854f + i * 1.5708f; dot(cx + std::cos(a) * r * 0.55f, cy + std::sin(a) * r * 0.55f, r * 0.52f, c); }
    }
    void leaf(float cx, float cy, float s, float rot, unsigned c, unsigned vein) {
        float k = std::cos(rot), q = std::sin(rot);
        auto at = [&](float x, float y) { return V{ cx + (x * k - y * q) * s, cy + (x * q + y * k) * s }; };
        // five-lobed maple-ish leaf
        shape({ at(0, -1), at(.22f, -.55f), at(.62f, -.72f), at(.5f, -.2f), at(1, -.1f), at(.55f, .25f), at(.5f, .62f), at(0, .42f),
                at(-.5f, .62f), at(-.55f, .25f), at(-1, -.1f), at(-.5f, -.2f), at(-.62f, -.72f), at(-.22f, -.55f) }, c, vein, 0.6f, 0.12f);
        line({ at(0, -.55f), at(0, .95f) }, vein, 0.8f);
    }
    /// Pointed leaf for the Canada Day look.
    void maple(float cx, float cy, float s, unsigned c) {
        static const V half[11] = { {0, -1}, {.2f, -.62f}, {.42f, -.72f}, {.36f, -.28f}, {.62f, -.5f}, {.7f, -.34f}, {.98f, -.38f}, {.86f, -.1f}, {1, .04f}, {.52f, .42f}, {.56f, .6f} };
        std::vector<V> v;
        for (int i = 0; i < 11; ++i) v.push_back({ cx + half[i].x * s, cy + half[i].y * s });
        v.push_back({ cx + .07f * s, cy + .52f * s }); v.push_back({ cx + .07f * s, cy + s }); v.push_back({ cx - .07f * s, cy + s }); v.push_back({ cx - .07f * s, cy + .52f * s });
        for (int i = 10; i > 0; --i) v.push_back({ cx - half[i].x * s, cy + half[i].y * s });
        shape(v, c, 0, 0, 0);
    }
    /// A head of wheat leaning at angle rot (0 = straight up).
    void wheat(float cx, float cy, float s, float rot) {
        float k = std::cos(rot), q = std::sin(rot);
        auto at = [&](float x, float y) { return V{ cx + (x * k - y * q) * s, cy + (x * q + y * k) * s }; };
        line({ at(0, 8), at(0, -12) }, 0xB98A2E, 1.2f);
        for (int i = 0; i < 4; ++i) for (float e : { -1.0f, 1.0f }) {
            float y = 1 - i * 4.2f;
            shape({ at(e * 0.3f, y), at(e * 3.4f, y - 2.4f), at(e * 2.6f, y - 6.2f), at(e * 0.2f, y - 3.4f) }, 0xE9B94A, 0xA97B22, 0.6f, 0.4f);
        }
        shape({ at(-1.7f, -13.5f), at(0, -19), at(1.7f, -13.5f), at(0, -11) }, 0xE9B94A, 0xA97B22, 0.6f, 0.4f);
    }
    /// A garden poppy (four loose petals), not any organisation's pin.
    void poppy(float cx, float cy, float r) {
        const float px[4] = { -.48f, .48f, 0, 0 }, py[4] = { .02f, -.04f, -.5f, .46f };
        for (int i = 0; i < 4; ++i) oval(cx + px[i] * r, cy + py[i] * r, r * (i < 2 ? .62f : .72f), r * (i < 2 ? .70f : .58f), i < 2 ? 0xC41F2E : 0xDB3340, 0x8E1420, 0.7f);
        dot(cx, cy, r * .30f, 0x2B2326);
        for (int i = 0; i < 7; ++i) { float a = i * .8976f; dot(cx + std::cos(a) * r * .43f, cy + std::sin(a) * r * .43f, r * .065f, 0x2B2326); }
    }
    void marigold(float cx, float cy, float r, unsigned c, unsigned dark) {
        dot(cx, cy, r, c, dark, 0.7f);
        for (int i = 0; i < 8; ++i) { float a = i * .7854f; dot(cx + std::cos(a) * r * .62f, cy + std::sin(a) * r * .62f, r * .30f, c, dark, 0.5f); }
        dot(cx, cy, r * .38f, c, dark, 0.5f);
    }
    void crescent(float cx, float cy, float r, unsigned c, unsigned dark) {
        std::vector<V> v;
        for (int i = 0; i <= 14; ++i) { float a = -0.75f + i * (6.2832f - 1.5f) / 14 * -1.0f - 0.75f; v.push_back({ cx + std::cos(a) * r, cy + std::sin(a) * r }); }
        for (int i = 13; i >= 1; --i) { float a = -0.75f + i * (6.2832f - 1.5f) / 14 * -1.0f - 0.75f; v.push_back({ cx + r * .30f + std::cos(a) * r * .76f, cy - r * .0f + std::sin(a) * r * .76f }); }
        shape(v, c, dark, 0.8f, 0.2f);
    }
    /// Two overlapping triangles.
    void sixStar(float cx, float cy, float r, unsigned c, float w) {
        for (float q : { -1.0f, 1.0f }) line({ {cx, cy + q * r}, {cx + r * .866f, cy - q * r * .5f}, {cx - r * .866f, cy - q * r * .5f}, {cx, cy + q * r} }, c, w, 0);
    }
    void lampion(float cx, float cy, float r, unsigned c, unsigned dark) {
        line({ {cx, cy + r}, {cx, cy + r * 1.9f} }, 0xF6C445, 1.6f);
        oval(cx, cy, r * 1.12f, r * .92f, c, dark, 0.8f);
        line({ {cx - r * .42f, cy - r * .8f}, {cx - r * .62f, cy}, {cx - r * .42f, cy + r * .8f} }, dark, 0.7f, 0.5f, 150); line({ {cx + r * .42f, cy - r * .8f}, {cx + r * .62f, cy}, {cx + r * .42f, cy + r * .8f} }, dark, 0.7f, 0.5f, 150);
        oval(cx, cy - r * .88f, r * .55f, r * .22f, 0xF6C445); oval(cx, cy + r * .88f, r * .55f, r * .22f, 0xF6C445);
    }
    void flame(float cx, float cy, float s, float lean) {
        shape({ {cx, cy}, {cx - 2.6f * s, cy - 2.6f * s}, {cx + lean, cy - 8.4f * s}, {cx + 2.6f * s, cy - 2.6f * s} }, 0xFFB52E, 0xE8761C, 0.6f, 0.4f);
        oval(cx, cy - 2.3f * s, 1.1f * s, 1.7f * s, 0xFFF3B0);
    }
    static unsigned darker(unsigned c) { return (((c >> 16 & 255) * 165 / 255) << 16) | (((c >> 8 & 255) * 165 / 255) << 8) | ((c & 255) * 165 / 255); }
    /// Headband across the crown.
    void band(unsigned c, float w) { line({ {-25, -21}, {-14, -29.5f}, {0, -32}, {14, -29.5f}, {25, -21} }, c, w); }
    /// Points along the headband, u = -1..1.
    static V onBand(float u, float lift = 0) { float x = u * 25; return { x, -32 + x * x * 0.0176f - lift }; }
    void coronet(unsigned c, unsigned dark, unsigned velvet, unsigned g1, unsigned g2) {
        shape({ {-19, -27}, {-24, -50}, {-13, -41.5f}, {-9, -57}, {0, -44}, {9, -57}, {13, -41.5f}, {24, -50}, {19, -27}, {0, -32} }, c, dark, 1.0f, 0.04f);
        shape({ {-19.2f, -27}, {-20.2f, -33.5f}, {0, -38}, {20.2f, -33.5f}, {19.2f, -27}, {0, -32} }, velvet, dark, 0.8f, 0.25f);
        dot(-24, -51, 2.6f, g1, darker(g1), 0.6f); dot(24, -51, 2.6f, g1, darker(g1), 0.6f);
        dot(-9, -58, 2.8f, g2, darker(g2), 0.6f); dot(9, -58, 2.8f, g2, darker(g2), 0.6f);
        dot(0, -35.2f, 2.5f, 0xFF7FB0, 0xB93662, 0.5f); dot(-11, -33.6f, 1.8f, 0xFFF3B0); dot(11, -33.6f, 1.8f, 0xFFF3B0);
        line({ {-15, -39}, {-17.5f, -45} }, 0xFFFFFF, 1.6f, 0.5f, 150);
    }
    void bow(float cx, float cy, float s, unsigned c, unsigned dark) {
        if (s > 0.8f) { s *= 1.4f; cy -= 1.0f; }
        for (float q : { -1.0f, 1.0f })
            shape({ {cx, cy}, {cx + q * 7 * s, cy - 5.6f * s}, {cx + q * 12 * s, cy - 4 * s}, {cx + q * 12 * s, cy + 4 * s}, {cx + q * 7 * s, cy + 5.6f * s} }, c, dark, 0.8f, 0.25f);
        for (float q : { -1.0f, 1.0f }) line({ {cx + q * 4 * s, cy - 0.5f}, {cx + q * 8.5f * s, cy - 1.5f * s} }, dark, 0.8f);
        oval(cx, cy, 3.2f * s, 3.6f * s, c, dark, 0.8f);
    }
    /// Curved brim seen from slightly above: front edge dips, matching the top of the head.
    void brim(float w, float y, float h, unsigned c, unsigned dark) {
        shape({ {-w, y + 2}, {-w * 0.6f, y - h * 0.55f}, {0, y - h}, {w * 0.6f, y - h * 0.55f}, {w, y + 2}, {w * 0.62f, y + h * 0.75f}, {0, y + h * 0.35f}, {-w * 0.62f, y + h * 0.75f} }, c, dark, 0.9f, 0.5f);
    }
};

/// Head-space artwork: (0,0) head centre, crown of the head at about y = -30, ear tips at (±26, -52).
inline void drawHat(Brush2& b, int id, float time) {
    float sway = std::sin(time * 2.1f);
    switch (id) {
    case Santa: {
        float tx = sway * 1.2f;
        b.shape({ {-20, -27}, {-16, -42}, {-5, -56}, {10, -62}, {25, -57}, {33 + tx, -44}, {35 + tx, -38}, {30 + tx, -37}, {25, -44}, {19, -45}, {20, -36}, {21, -27}, {0, -31} }, 0xD3293A, 0x9C1526, 1.0f, 0.42f);
        b.line({ {19, -45}, {14, -50}, {7, -51} }, 0x9C1526, 1.3f);
        b.line({ {-11, -38}, {-6, -47}, {2, -54} }, 0xEE6470, 2.4f, 0.5f, 170);
        b.dot(34 + tx, -34, 6.0f, 0xFFFDF8, 0xD9D3C8, 0.8f);
        b.dot(32.5f + tx, -35.5f, 1.6f, 0xFFFFFF);
        // fluffy fur trim
        for (int pass = 0; pass < 2; ++pass)
            for (int i = 0; i < 9; ++i) {
                float u = -1 + i * 0.25f, x = u * 22.5f, y = -31.5f + u * u * 5.5f;
                if (pass == 0) b.dot(x, y, 5.1f, 0xD9D3C8); else b.dot(x, y, 4.5f, 0xFFFDF8);
            }
        break;
    }
    case NewYear:
        b.shape({ {-15, -27}, {1, -66}, {17, -27}, {0, -31} }, 0x3D4CC2, 0x27328C, 1.0f, 0.06f);
        b.shape({ {-10.8f, -37}, {12.8f, -36.5f}, {10.7f, -42}, {-8.4f, -43} }, 0xF6C445, 0, 0, 0);
        b.shape({ {-5.9f, -49}, {8.0f, -48.5f}, {5.9f, -54}, {-3.6f, -55} }, 0xF6C445, 0, 0, 0);
        b.dot(-6, -32.5f, 1.5f, 0xFF7FB0); b.dot(3, -33.5f, 1.5f, 0x7FE0D0); b.dot(10, -31.5f, 1.4f, 0xFF7FB0); b.dot(1, -45.6f, 1.5f, 0xFF7FB0);
        b.line({ {-16, -27}, {0, -31.5f}, {18, -27} }, 0xF6C445, 3.2f);
        b.star(1, -67, 7.0f, 0xFFDB5C, 0xC9962A, 0.8f, sway * 0.18f);
        break;
    case Winter:
        b.dot(0 + sway * 0.5f, -57, 6.6f, 0xFFFFFF, 0xC9D6E2, 0.9f);
        b.shape({ {-22, -28}, {-19, -43}, {-9, -52}, {0, -54}, {9, -52}, {19, -43}, {22, -28}, {0, -33} }, 0x4A86C5, 0x2F5F95, 1.0f, 0.45f);
        b.line({ {-19.5f, -42}, {0, -46.5f}, {19.5f, -42} }, 0xFFFFFF, 3.0f);
        for (float x : { -11.0f, 0.0f, 11.0f }) b.star(x, -41.5f + std::fabs(x) * 0.14f + (x == 0 ? 2.5f : 4.0f), 2.0f, 0xFFFFFF);
        b.line({ {-22, -26}, {-11, -30.5f}, {0, -32}, {11, -30.5f}, {22, -26} }, 0x2F5F95, 9.4f);
        b.line({ {-22, -26}, {-11, -30.5f}, {0, -32}, {11, -30.5f}, {22, -26} }, 0xDCE9F5, 7.8f);
        for (int i = -4; i <= 4; ++i) { float x = i * 5.0f, y = -32 + x * x * 0.0122f; b.line({ {x, y - 2.6f}, {x, y + 2.6f} }, 0xAFC6DC, 0.9f); }
        break;
    case Valentine:
        b.line({ {-25, -21}, {-14, -29.5f}, {0, -32}, {14, -29.5f}, {25, -21} }, 0xD94A78, 3.6f);
        for (float q : { -1.0f, 1.0f }) {
            float hx = q * 13 + sway * 2.2f, hy = -55 + std::fabs(sway) * 0.8f;
            b.line({ {q * 7, -31}, {q * 8 + sway, -40}, {q * 11 + sway, -46} }, 0xB93662, 1.4f);
            b.heart(hx, hy, 8.2f, 0xF2557F, 0xB93662, 0.9f);
            b.dot(hx - 3.2f, hy - 3.2f, 1.4f, 0xFFC1D2);
        }
        break;
    case StPatrick:
        b.shape({ {-15, -30}, {-15.5f, -54}, {0, -57}, {15.5f, -54}, {15, -30}, {0, -33} }, 0x2F9E4D, 0x1D6E33, 1.0f, 0.18f);
        b.shape({ {-15.2f, -33}, {-15.4f, -40}, {0, -42.5f}, {15.4f, -40}, {15.2f, -33}, {0, -36} }, 0x24302A, 0, 0, 0.18f);
        b.brim(25, -29, 4.6f, 0x2F9E4D, 0x1D6E33);
        b.shape({ {-4.6f, -43}, {4.6f, -43}, {4.6f, -34}, {-4.6f, -34} }, 0xF2C230, 0xB98A12, 0.8f, 0);
        b.shape({ {-2.2f, -40.6f}, {2.2f, -40.6f}, {2.2f, -36.4f}, {-2.2f, -36.4f} }, 0x24302A, 0, 0, 0);
        b.clover(9.5f, -48, 3.8f, 0x8EDB7C);
        break;
    case Easter:
        for (float q : { -1.0f, 1.0f }) {
            float lean = sway * 1.4f;
            b.shape({ {q * 4, -30}, {q * 3 + lean * .5f, -50}, {q * 8 + lean, -70}, {q * 13 + lean, -70}, {q * 15 + lean * .6f, -50}, {q * 13, -28} }, 0xFFFDF9, 0xCFC3BC, 1.0f, 0.45f);
            b.shape({ {q * 6.5f, -34}, {q * 6 + lean * .5f, -50}, {q * 9.5f + lean, -64}, {q * 12 + lean * .6f, -50}, {q * 11, -33} }, 0xF7B6C6, 0, 0, 0.45f);
        }
        b.line({ {-25, -21}, {-14, -29.5f}, {0, -32}, {14, -29.5f}, {25, -21} }, 0xB79BE0, 4.0f);
        b.bow(0, -32, 0.55f, 0xF9D65C, 0xC99F2A);
        break;
    case Spring: {
        b.line({ {-26, -20}, {-14, -28.5f}, {0, -31.5f}, {14, -28.5f}, {26, -20} }, 0x5FA052, 2.6f);
        for (float x : { -20.0f, -7.0f, 7.0f, 20.0f }) { float y = -31.5f + x * x * 0.0165f; b.oval(x, y - 3.5f, 3.6f, 1.9f, 0x77BD66); b.oval(x + 2, y + 2.2f, 3.2f, 1.7f, 0x5FA052); }
        const unsigned pet[5] = { 0xF7A8C4, 0xFFF6EC, 0xC9A7F0, 0xFFE08A, 0xF7A8C4 }, core[5] = { 0xF9D65C, 0xF2B63C, 0xFFF3B0, 0xE58A3C, 0xF9D65C };
        for (int i = 0; i < 5; ++i) { float x = -24 + i * 12.0f, y = -31.5f + x * x * 0.0165f; b.flower(x, y, i == 2 ? 6.4f : 5.4f, pet[i], core[i]); }
        break;
    }
    case Crown: b.coronet(0xF6C445, 0xB58620, 0x6B3FA0, 0xE4574F, 0x5FB8E8); break;
    case OrangeCrown: b.coronet(0xF58A1F, 0xB25A0C, 0xFFB65C, 0xFFE08A, 0xFFE08A); break;
    case CanadaDay:
        // red and white toque with a leaf patch
        b.dot(0 + sway * 0.5f, -57, 6.6f, 0xFFFFFF, 0xD5C9C9, 0.9f);
        b.shape({ {-22, -28}, {-19, -43}, {-9, -52}, {0, -54}, {9, -52}, {19, -43}, {22, -28}, {0, -33} }, 0xD3222F, 0x98131E, 1.0f, 0.45f);
        b.line({ {-22, -26}, {-11, -30.5f}, {0, -32}, {11, -30.5f}, {22, -26} }, 0xB9B0B0, 9.4f);
        b.line({ {-22, -26}, {-11, -30.5f}, {0, -32}, {11, -30.5f}, {22, -26} }, 0xFFFDFA, 7.8f);
        for (int i = -4; i <= 4; ++i) { float x = i * 5.0f, y = -32 + x * x * 0.0122f; b.line({ {x, y - 2.6f}, {x, y + 2.6f} }, 0xDCD3D0, 0.9f); }
        b.maple(0, -44.5f, 7.6f, 0xFFFDFA);
        break;
    case NationalDay: {
        // bowler, rosette and a waving pennant in the country's colours
        const unsigned* c = countries()[activeCountry()].colours;
        b.line({ {-11, -38}, {-17, -74} }, 0x8A6A45, 1.8f);
        float wv = sway * 1.4f;
        for (int i = 2; i >= 0; --i) {
            if (countries()[activeCountry()].vertical) {
                float x = -16.2f - i * 6.0f, up = i == 1 ? -1.0f + wv : i == 2 ? 0.6f - wv : 0, dn = i == 0 ? -1.0f + wv : i == 1 ? 0.6f - wv : 1 - wv;
                b.shape({ {x, -73 + up}, {x - 6, -73 + dn}, {x - 5.2f, -57.4f + dn}, {x + 1.6f, -57.4f + up} }, c[i], Brush2::darker(c[i]), 0.5f, 0);
                continue;
            }
            float y = -73 + i * 5.2f, x = -17 + i * 0.9f;
            b.shape({ {x, y}, {x - 8, y - 1.6f + wv}, {x - 17, y + 1 - wv}, {x - 17, y + 6.2f - wv}, {x - 8, y + 3.6f + wv}, {x, y + 5.2f} }, c[i], Brush2::darker(c[i]), 0.5f, 0.12f);
        }
        b.shape({ {-18, -30}, {-17, -45}, {0, -53}, {17, -45}, {18, -30}, {0, -33} }, c[0], Brush2::darker(c[0]), 1.0f, 0.42f);
        b.shape({ {-18, -31.5f}, {-17.8f, -38}, {0, -41.5f}, {17.8f, -38}, {18, -31.5f}, {0, -34.8f} }, c[1], Brush2::darker(c[1]), 0.6f, 0.25f);
        b.brim(26, -29, 4.6f, c[0], Brush2::darker(c[0]));
        b.line({ {10, -36}, {8, -25} }, c[2], 3.0f); b.line({ {13, -36}, {16, -25.5f} }, c[2], 3.0f);
        b.dot(11.5f, -38, 6.4f, c[2], Brush2::darker(c[2]), 0.7f); b.dot(11.5f, -38, 4.3f, c[1], Brush2::darker(c[1]), 0.5f); b.dot(11.5f, -38, 2.2f, c[0]);
        break;
    }
    case StarsStripes:
        b.shape({ {-14.5f, -30}, {-16.5f, -61}, {0, -64}, {16.5f, -61}, {14.5f, -30}, {0, -33} }, 0xFFFDF8, 0x9FA6B8, 1.0f, 0.1f);
        for (int i = 0; i < 4; ++i) { float u = -0.82f + i * 0.547f; b.line({ {u * 15.4f, -62.2f + u * u * 2.2f + 1.5f}, {u * 13.6f, -42} }, 0xD3293A, 3.8f); }
        b.shape({ {-14.7f, -32}, {-15.5f, -43}, {0, -46}, {15.5f, -43}, {14.7f, -32}, {0, -35} }, 0x2B4A9B, 0, 0, 0.15f);
        b.star(-8.6f, -38.6f, 2.7f, 0xFFFFFF); b.star(0, -40.4f, 3.0f, 0xFFFFFF); b.star(8.6f, -38.6f, 2.7f, 0xFFFFFF);
        b.brim(25, -29, 4.6f, 0x2B4A9B, 0x1B3170);
        break;
    case Summer:
        b.shape({ {-16, -30}, {-14, -44}, {0, -50}, {14, -44}, {16, -30}, {0, -33} }, 0xEFCB7F, 0xB98F42, 1.0f, 0.4f);
        for (int i = 0; i < 3; ++i) b.line({ {-11.5f + i, -41.5f - i * 1.6f}, {0, -45.5f - i * 1.3f}, {11.5f - i, -41.5f - i * 1.6f} }, 0xCDA356, 0.7f, 0.5f, 190);
        b.shape({ {-16, -31.5f}, {-15.6f, -37}, {0, -40}, {15.6f, -37}, {16, -31.5f}, {0, -34.5f} }, 0xE4574F, 0, 0, 0.25f);
        b.brim(33, -28, 5.6f, 0xF3D592, 0xB98F42);
        b.line({ {-25, -28}, {-12, -31}, {0, -31.6f}, {12, -31}, {25, -28} }, 0xCDA356, 0.8f, 0.5f, 190);
        b.flower(13.5f, -35.5f, 5.2f, 0xFFFDF6, 0xF6B93C);
        break;
    case Autumn: {
        b.line({ {-26, -20}, {-14, -28.5f}, {0, -31.5f}, {14, -28.5f}, {26, -20} }, 0x7A5230, 2.4f);
        const unsigned c[7] = { 0xC8452B, 0xE08A2B, 0xB9572A, 0xE9B43A, 0xC8452B, 0xE08A2B, 0xB9572A };
        for (int k : { 0, 6, 2, 4, 1, 5, 3 }) { float x = -24 + k * 8.0f, y = -33 + x * x * 0.0185f; b.leaf(x, y, 8.6f, x * 0.038f, c[k], 0x6E3417); }
        b.dot(-4.5f, -29, 1.8f, 0xA81F2D); b.dot(-1.5f, -27.4f, 1.8f, 0xC32B39);
        break;
    }
    case Halloween: {
        float tx = sway * 1.0f;
        b.shape({ {-16, -30}, {-11, -45}, {-5, -60}, {3 + tx, -70}, {14 + tx, -68}, {9, -60}, {11, -45}, {16, -30}, {0, -33} }, 0x3A2A55, 0x1D1330, 1.0f, 0.22f);
        b.line({ {-7, -54}, {0, -56.5f}, {6, -55} }, 0x241838, 1.3f);
        b.shape({ {-15.8f, -31.5f}, {-13.6f, -39}, {0, -42}, {13.6f, -39}, {15.8f, -31.5f}, {0, -34.5f} }, 0xF08A24, 0, 0, 0.25f);
        b.brim(33, -28, 5.2f, 0x3A2A55, 0x1D1330);
        b.shape({ {-4.6f, -42.4f}, {4.6f, -42.4f}, {4.6f, -33.6f}, {-4.6f, -33.6f} }, 0xF6D04A, 0xB08A14, 0.8f, 0);
        b.shape({ {-2.2f, -40}, {2.2f, -40}, {2.2f, -36}, {-2.2f, -36} }, 0xF08A24, 0, 0, 0);
        break;
    }
    case Rain:
        b.shape({ {-18, -30}, {-17, -44}, {0, -52}, {17, -44}, {18, -30}, {0, -33} }, 0xF7CB3B, 0xC2931A, 1.0f, 0.42f);
        b.line({ {0, -51}, {0, -35} }, 0xD9A92A, 0.9f); b.line({ {-5, -49.5f}, {-10, -42}, {-11.5f, -34} }, 0xD9A92A, 0.9f); b.line({ {5, -49.5f}, {10, -42}, {11.5f, -34} }, 0xD9A92A, 0.9f);
        b.brim(33, -27.5f, 6.0f, 0xF9D65C, 0xC2931A);
        for (float x : { -24.0f, 4.0f, 23.0f }) { float y = -52 + std::fabs(x) * 0.5f; b.shape({ {x, y - 5}, {x + 2.4f, y}, {x, y + 2}, {x - 2.4f, y} }, 0x7CC4EE, 0x4A92C0, 0.6f, 0.5f); }
        break;
    case Harvest: {
        // wheat, maple leaves, cranberries and a little pumpkin
        for (int k : { 0, 5, 1, 4, 2, 3 }) { float u = -1 + k * 0.4f; b.wheat(u * 18, -37 + u * u * 5, 0.95f, u * 0.75f + sway * 0.02f); }
        b.line({ {-26, -20}, {-14, -28.5f}, {0, -31.5f}, {14, -28.5f}, {26, -20} }, 0x7A5230, 3.0f);
        b.leaf(-22, -24.5f, 7.6f, -0.7f, 0xC8452B, 0x6E3417); b.leaf(22, -24.5f, 7.6f, 0.7f, 0xE08A2B, 0x6E3417);
        b.leaf(-12.5f, -29.5f, 7.4f, -0.4f, 0xE9B43A, 0x8C4A27); b.leaf(12.5f, -29.5f, 7.4f, 0.4f, 0xC8452B, 0x6E3417);
        b.line({ {0.2f, -37}, {1.6f, -41} }, 0x4E7A36, 2.0f);
        b.oval(0, -31.5f, 8.6f, 6.8f, 0xF08A24, 0xA9530E, 0.9f);
        b.line({ {-3, -37}, {-4.4f, -31.5f}, {-3, -26} }, 0xC9690F, 0.8f, 0.5f, 170); b.line({ {3, -37}, {4.4f, -31.5f}, {3, -26} }, 0xC9690F, 0.8f, 0.5f, 170);
        b.dot(-9.2f, -26.6f, 1.9f, 0xA81F2D); b.dot(9.2f, -26.6f, 1.9f, 0xA81F2D); b.dot(-17.5f, -24, 1.8f, 0xC32B39); b.dot(17.5f, -24, 1.8f, 0xC32B39);
        break;
    }
    case LunarNewYear:
        b.band(0xC41F2E, 4.6f); b.band(0xF6C445, 1.0f);
        for (float q : { -1.0f, 1.0f }) {
            float lx = q * 17 + sway * 1.6f;
            b.line({ {q * 8, -31}, {q * 10 + sway * .6f, -50}, {lx, -57} }, 0x9C7A1E, 1.6f);
            b.lampion(lx, -48, 6.8f, 0xD3222F, 0x8E1420);
        }
        b.flower(0, -34, 5.6f, 0xF7A8C4, 0xF6C445);
        break;
    case MidAutumn:
        b.dot(0, -51, 18.5f, 0xF9DF87, 0xD3A93A, 1.0f);
        b.dot(-9, -58, 2.6f, 0xEFCB62); b.dot(9.5f, -47, 3.2f, 0xEFCB62); b.dot(8, -61, 1.7f, 0xEFCB62);
        // the rabbit in the moon
        for (float q : { -1.0f, 1.0f }) b.oval(-1.5f + q * 2.5f, -59 + sway * .3f, 1.7f, 6.0f, 0xFFFDF9, 0xCBB58E, 0.6f);
        b.dot(-1.5f, -50.5f, 5.6f, 0xFFFDF9, 0xCBB58E, 0.6f); b.dot(-3.4f, -51, 0.8f, 0x4A3A35); b.dot(0.4f, -51, 0.8f, 0x4A3A35); b.dot(-1.5f, -48.9f, 0.7f, 0xE58F8A);
        b.band(0x7A4FA3, 4.4f); b.band(0xF6C445, 1.0f);
        b.flower(-13, -30.5f, 4.4f, 0xF9D65C, 0xE08A2B); b.flower(13, -30.5f, 4.4f, 0xF9D65C, 0xE08A2B);
        break;
    case CherryBlossom: {
        b.line({ {-27, -18}, {-15, -28.5f}, {0, -31.5f}, {14, -30}, {28, -33} }, 0x6E4A3A, 2.6f); b.line({ {10, -31}, {17, -40}, {19, -47} }, 0x6E4A3A, 1.8f); b.line({ {-13, -29}, {-17, -38} }, 0x6E4A3A, 1.5f);
        const float p[9][3] = { {-23,-23,4.6f}, {-13,-30,5.4f}, {-2,-33,6.2f}, {9,-32,5.2f}, {19,-31.5f,5.0f}, {28,-34,4.2f}, {18,-42,4.4f}, {19.5f,-50,3.6f}, {-17.5f,-40,4.2f} };
        for (auto& q : p) b.flower(q[0], q[1], q[2], q[2] > 5 ? 0xFFD3E2 : 0xF9B4CC, 0xE77FA3);
        b.oval(-27 + sway * 2, -48, 2.2f, 1.3f, 0xF9B4CC); b.oval(6 - sway * 2, -53, 2.0f, 1.2f, 0xFFD3E2);
        break;
    }
    case Diwali:
        b.band(0xC2185B, 4.4f); b.band(0xF6C445, 1.2f);
        for (int i = -3; i <= 3; ++i) if (i) { V q = Brush2::onBand(i * 0.3f, 1.5f); b.marigold(q.x, q.y, 3.9f, i % 2 ? 0xF5A11F : 0xF2C230, 0xB9700C); }
        b.flame(0, -43, 1.35f, sway * 1.2f);
        b.shape({ {-13, -42}, {-6, -40.6f}, {6, -40.6f}, {13, -42}, {9, -33}, {0, -30.5f}, {-9, -33} }, 0xC4692E, 0x84401A, 0.9f, 0.35f);
        b.oval(0, -41.2f, 9.5f, 1.7f, 0xF6C445); for (float x : { -5.0f, 0.0f, 5.0f }) b.dot(x, -36, 1.2f, 0xFFE79A);
        break;
    case Holi: {
        const unsigned c[7] = { 0xF23D8B, 0xFFC61A, 0x23B5A8, 0x8E4FD0, 0x3FA9F5, 0x6CC43A, 0xFF7A2E };
        const float s[9][3] = { {-20,-49,6}, {-7,-57,7}, {8,-58,6}, {21,-48,6.4f}, {-29,-37,4.2f}, {29,-36,4.4f}, {0,-47,8}, {-13,-44,6.5f}, {13,-44,6.5f} };
        for (int i = 0; i < 9; ++i) b.oval(s[i][0] + sway * .5f, s[i][1], s[i][2], s[i][2] * .86f, c[i % 7]);
        b.band(0x2F9E4D, 2.6f);
        for (int i = -3; i <= 3; ++i) { V q = Brush2::onBand(i * 0.31f, 1.0f); b.flower(q.x, q.y, 5.2f, c[i + 3], 0xFFF3B0); }
        break;
    }
    case Lantern:
        b.band(0x1F7A6B, 5.0f); b.band(0xF6C445, 1.0f);
        b.crescent(-2 + sway * .6f, -47, 13.5f, 0xF9D65C, 0xB58620);
        b.line({ {-2, -33}, {-2 + sway * .3f, -35} }, 0xB58620, 2.0f);
        b.star(9 + sway * .6f, -49, 5.4f, 0xFFF0B8, 0xB58620, 0.7f, sway * 0.12f);
        b.dot(-15, -29, 1.7f, 0xF6C445); b.dot(15, -29, 1.7f, 0xF6C445);
        break;
    case Hanukkah:
        b.band(0x2B59B0, 4.6f); b.band(0xDCE9F5, 1.2f);
        for (float q : { -1.0f, 1.0f }) {
            float sx = q * 14 + sway * 2.0f;
            b.line({ {q * 7, -31}, {q * 9 + sway, -40}, {q * 12 + sway, -46} }, 0x9FB4D0, 1.4f);
            b.dot(sx, -55, 9.2f, 0xF4F8FF, 0x2B59B0, 0.9f); b.sixStar(sx, -55, 6.0f, 0x2B59B0, 1.4f);
        }
        break;
    case Carnival: {
        const unsigned c[7] = { 0x7B3FA8, 0x2F9E4D, 0xF6C445, 0xE23B68, 0xF6C445, 0x2F9E4D, 0x7B3FA8 };
        for (int k : { 0, 6, 1, 5, 2, 4, 3 }) {
            float a = (k - 3) * 0.33f + sway * 0.03f, s = std::sin(a), q = std::cos(a);
            auto at = [&](float u, float v) { return V{ u * q + v * s, -32 + u * s - v * q }; };
            b.shape({ at(-1.6f, 2), at(-5.4f, 20), at(-3, 33), at(0, 37), at(3, 33), at(5.4f, 20), at(1.6f, 2) }, c[k], Brush2::darker(c[k]), 0.8f, 0.45f);
            b.line({ at(0, 4), at(0, 31) }, Brush2::darker(c[k]), 0.8f);
        }
        b.band(0xF6C445, 5.6f); b.band(0xB58620, 1.0f);
        b.dot(0, -33, 3.8f, 0xE23B68, 0x8E1438, 0.7f); for (float u : { -0.6f, -0.3f, 0.3f, 0.6f }) { V p = Brush2::onBand(u); b.dot(p.x, p.y, 1.7f, 0x7B3FA8); }
        break;
    }
    case Marigold:
        b.band(0x4E7A36, 2.6f);
        for (int k : { -4, 4, -3, 3, -2, 2, -1, 1, 0 }) { V q = Brush2::onBand(k * 0.25f, 1.5f + (k % 2 ? 1.6f : 0)); b.marigold(q.x, q.y, 6.4f - std::abs(k) * 0.35f, k % 2 ? 0xF2B21F : 0xF08A24, 0xA9530E); }
        b.flower(0, -36, 5.0f, 0xE23B68, 0xFFE08A);
        break;
    case Alpine:
        b.line({ {11, -36}, {17, -52}, {15 + sway, -66} }, 0x7A5230, 1.2f);
        b.shape({ {11, -38}, {10, -54}, {16 + sway, -69}, {21 + sway, -56}, {17, -42} }, 0xD8D2C4, 0x8A8172, 0.8f, 0.4f);
        b.shape({ {-16, -30}, {-13, -46}, {-4, -52}, {1, -47}, {9, -49}, {14, -42}, {16, -30}, {0, -33} }, 0x4F7A4A, 0x2F5230, 1.0f, 0.3f);
        b.shape({ {-16, -31.5f}, {-15.2f, -37}, {0, -40}, {15.2f, -37}, {16, -31.5f}, {0, -34.6f} }, 0x2F3B2C, 0, 0, 0.25f);
        b.line({ {-15.4f, -34}, {0, -37}, {15.4f, -34} }, 0xE9D9A8, 1.0f);
        b.brim(27, -28.5f, 4.8f, 0x4F7A4A, 0x2F5230);
        b.flower(11.5f, -36, 4.2f, 0xFFFDF6, 0xF6C445);
        break;
    case Beret:
        b.line({ {-3, -52}, {-1.5f, -57.5f} }, 0x1B2450, 2.6f);
        b.shape({ {-21, -27}, {-30, -36}, {-26, -46}, {-6, -53}, {14, -50}, {25, -40}, {22, -28}, {0, -32} }, 0x2B3A7A, 0x1B2450, 1.0f, 0.5f);
        b.line({ {-22, -40}, {-14, -46}, {-4, -48.5f} }, 0x5568AE, 2.0f, 0.5f, 170);
        b.line({ {-21.5f, -26}, {-11, -30.5f}, {0, -32}, {11, -30.5f}, {22, -26.5f} }, 0x1B2450, 4.4f);
        break;
    case Lucia:
        for (float u : { -0.72f, -0.26f, 0.26f, 0.72f }) {
            V q = Brush2::onBand(u, 0);
            b.shape({ {q.x - 2.3f, q.y}, {q.x - 2.3f, q.y - 16}, {q.x + 2.3f, q.y - 16}, {q.x + 2.3f, q.y} }, 0xFFFDF3, 0xCFC3A8, 0.7f, 0);
            b.flame(q.x, q.y - 16.5f, 0.95f, sway * 0.8f);
        }
        b.band(0x2F7A45, 4.0f);
        for (int i = -5; i <= 5; ++i) { V q = Brush2::onBand(i * 0.19f, 0); b.oval(q.x, q.y - 2.2f, 3.4f, 1.8f, i % 2 ? 0x3E9A58 : 0x2F7A45); b.oval(q.x + 2, q.y + 1.9f, 3.2f, 1.7f, 0x2F7A45); }
        for (float u : { -0.85f, -0.5f, 0.0f, 0.5f, 0.85f }) { V q = Brush2::onBand(u, 0); b.dot(q.x, q.y, 2.0f, 0xD3222F, 0x8E1420, 0.5f); }
        break;
    case BushHat:
        b.shape({ {-17, -30}, {-15, -46}, {-6, -50}, {0, -47}, {6, -50}, {15, -46}, {17, -30}, {0, -33} }, 0xB98A55, 0x7D5A31, 1.0f, 0.32f);
        b.shape({ {-17, -31.5f}, {-16.4f, -37}, {0, -40}, {16.4f, -37}, {17, -31.5f}, {0, -34.6f} }, 0x5B3F26, 0, 0, 0.25f);
        b.brim(34, -28, 5.6f, 0xC79A63, 0x7D5A31);
        for (float x : { 9.0f, 12.5f, 16.0f }) b.dot(x, -37 - (x == 12.5f ? 3.0f : 0), 2.5f, 0xF6D04A, 0xC9962A, 0.4f);
        b.oval(8, -33.5f, 4.0f, 1.5f, 0x5FA052); b.oval(17.5f, -33, 3.6f, 1.4f, 0x4E8A42);
        break;
    case Remembrance: break; // a poppy only, no hat
    case Turkey: {
        // turkey-tail fan behind a little brown felt hat
        const unsigned fan[5] = { 0xC8452B, 0xE9A23A, 0x8C4A27, 0xE9A23A, 0xC8452B };
        for (int k : { 0, 4, 1, 3, 2 }) {
            float a = (k - 2) * 0.42f + sway * 0.02f, s = std::sin(a), c = std::cos(a);
            auto at = [&](float u, float v) { return V{ u * c + v * s, -34 + u * s - v * c }; };
            b.shape({ at(-2, 4), at(-5.2f, 22), at(0, 33), at(5.2f, 22), at(2, 4) }, fan[k], 0x5C2F16, 0.9f, 0.45f);
            b.oval(at(0, 25).x, at(0, 25).y, 2.0f, 2.0f, 0xFFF0C9);
        }
        b.shape({ {-14, -30}, {-12, -50}, {0, -52}, {12, -50}, {14, -30}, {0, -33} }, 0x5B4636, 0x35271D, 1.0f, 0.16f);
        b.shape({ {-14, -31.5f}, {-13.2f, -38.5f}, {0, -41}, {13.2f, -38.5f}, {14, -31.5f}, {0, -34.5f} }, 0x2E231B, 0, 0, 0.2f);
        b.brim(26, -29, 4.6f, 0x5B4636, 0x35271D);
        b.shape({ {-4.6f, -42}, {4.6f, -42}, {4.6f, -33.4f}, {-4.6f, -33.4f} }, 0xF2C230, 0xB98A12, 0.8f, 0);
        b.shape({ {-2.2f, -39.8f}, {2.2f, -39.8f}, {2.2f, -35.6f}, {-2.2f, -35.6f} }, 0x2E231B, 0, 0, 0);
        break;
    }
    }
}

/// Neck-space artwork: (0,0) just under the chin, body about ±38 wide there.
inline void drawNeck(Brush2& b, int id, float time) {
    float sway = std::sin(time * 2.1f);
    auto collar = [&](unsigned c, unsigned dark) {
        b.line({ {-39, -9.5f}, {-21, -0.5f}, {0, 2.6f}, {21, -0.5f}, {39, -9.5f} }, dark, 5.4f);
        b.line({ {-39, -9.5f}, {-21, -0.5f}, {0, 2.6f}, {21, -0.5f}, {39, -9.5f} }, c, 4.0f);
    };
    auto scarf = [&](unsigned c, unsigned dark, unsigned stripe) {
        b.shape({ {10, 2}, {20, 0}, {22 + sway * .6f, 28}, {10 + sway * .6f, 30} }, c, dark, 0.9f, 0.12f);
        b.line({ {11.5f, 20}, {21, 19} }, stripe, 2.4f);
        for (float x : { 12.0f, 15.0f, 18.0f, 21.0f }) b.line({ {x + sway * .6f, 29}, {x + sway * .8f, 33} }, dark, 1.1f);
        b.line({ {-38, -8}, {-20, 0}, {0, 3}, {20, 0}, {38, -8} }, dark, 11.6f);
        b.line({ {-38, -8}, {-20, 0}, {0, 3}, {20, 0}, {38, -8} }, c, 9.8f);
        for (float x : { -27.0f, -10.0f, 28.0f }) { float y = 3 - x * x * 0.0076f; b.line({ {x - 0.8f, y - 3.6f}, {x + 0.8f, y + 3.6f} }, stripe, 2.4f); }
        b.oval(14, 1.5f, 7.0f, 6.4f, c, dark, 0.9f);
    };
    switch (id) {
    case Santa:
        collar(0xD3293A, 0x9C1526);
        for (float q : { -1.0f, 1.0f }) b.oval(q * 6.4f, 3, 5.2f, 2.6f, 0x2F8A4A, 0x1C5F31, 0.7f);
        b.dot(0 + sway * 0.5f, 7.4f, 5.4f, 0xF6C445, 0xB58620, 0.9f);
        b.line({ {-4.6f + sway * .5f, 7.6f}, {4.6f + sway * .5f, 7.6f} }, 0xB58620, 0.9f);
        b.dot(sway * .5f, 9.8f, 1.2f, 0x6B4A10);
        b.dot(-1.8f + sway * .5f, 5.2f, 1.1f, 0xFFF1BF);
        break;
    case NewYear: b.bow(0, 4, 1.05f, 0x2A2E45, 0x11131F); b.dot(0, 3, 1.9f, 0xF6C445); break;
    case Winter: scarf(0xD95B5B, 0xA33B3F, 0xFFF1E6); break;
    case Valentine: b.bow(0, 4, 1.0f, 0xF58CAB, 0xC2486F); b.heart(0, 3.2f, 4.6f, 0xE23B68); break;
    case StPatrick: b.bow(0, 4, 1.0f, 0x2F9E4D, 0x1D6E33); b.clover(0, 2.2f, 4.0f, 0xA8E89A); break;
    case Easter: b.bow(0, 4, 1.05f, 0xA9D8F0, 0x5F9DBF); for (float x : { -12.0f, 12.0f }) b.dot(x, 3, 2.0f, 0xFFF3B0); break;
    case Spring: collar(0x77BD66, 0x4E8A42); b.flower(0, 4.5f, 6.0f, 0xF7A8C4, 0xF9D65C); break;
    case Crown: b.bow(0, 4, 1.05f, 0x6B3FA0, 0x43246B); b.dot(0, 3, 3.6f, 0xF6C445, 0xB58620, 0.8f); b.dot(0, 3, 1.5f, 0xFF7FB0); break;
    case OrangeCrown: b.bow(0, 4, 1.05f, 0xF58A1F, 0xB25A0C); b.dot(0, 3, 2.6f, 0xFFE08A, 0xB25A0C, 0.7f); break;
    case CanadaDay: b.bow(0, 4, 1.05f, 0xD3222F, 0x98131E); b.dot(0, 3, 6.0f, 0xFFFDFA, 0xD5C9C9, 0.7f); b.maple(0, 3, 4.6f, 0xD3222F); break;
    case NationalDay: {
        const unsigned* c = countries()[activeCountry()].colours;
        b.bow(0, 4, 1.05f, c[0], Brush2::darker(c[0]));
        for (float q : { -1.0f, 1.0f }) b.line({ {q * 11.2f, -1.4f}, {q * 11.9f, 7.4f} }, c[1], 2.6f);
        b.dot(0, 3, 4.6f, c[2], Brush2::darker(c[2]), 0.7f); b.dot(0, 3, 2.2f, c[1]);
        break;
    }
    case Rain: b.bow(0, 4, 1.0f, 0x5FB8E8, 0x2F6F95); break;
    case Harvest: b.bow(0, 4, 1.0f, 0xC8652B, 0x84391A); b.leaf(0, 3, 6.0f, 0, 0xE9B43A, 0x8C4A27); break;
    case Remembrance:
        collar(0x3B3A40, 0x1F1E23);
        b.line({ {19, 10}, {21, 15}, {20, 20} }, 0x4E7A36, 1.4f);
        b.oval(23.2f, 16.8f, 2.8f, 1.3f, 0x5FA052);
        b.poppy(18, 6, 8.2f);
        break;
    case LunarNewYear: collar(0xD3222F, 0x8E1420); b.line({ {0, 11}, {0, 18} }, 0xF6C445, 2.0f); b.dot(0, 7, 6.0f, 0xF6C445, 0xB58620, 0.9f); b.shape({ {-1.9f, 5.1f}, {1.9f, 5.1f}, {1.9f, 8.9f}, {-1.9f, 8.9f} }, 0x8E1420, 0, 0, 0); break;
    case MidAutumn: collar(0x7A4FA3, 0x4C2C6B); b.dot(0, 7, 6.6f, 0xC98A3C, 0x84501A, 0.9f); b.flower(0, 7, 5.0f, 0xE9B05C, 0xC98A3C); break;
    case CherryBlossom: b.bow(0, 4, 1.0f, 0xF9B4CC, 0xC96A92); b.flower(0, 3, 5.6f, 0xFFE6EF, 0xE77FA3); break;
    case Diwali: case Marigold: for (int i = 0; i < 9; ++i) { float x = -32 + i * 8.0f, y = 6 - x * x * 0.0128f; b.marigold(x, y, 5.2f, i % 2 ? 0xF2C230 : 0xF08A24, 0xA9530E); } break;
    case Holi: { const unsigned c[5] = { 0xF23D8B, 0x23B5A8, 0xFFC61A, 0x8E4FD0, 0x6CC43A }; for (int i = 0; i < 9; ++i) { float x = -32 + i * 8.0f, y = 6 - x * x * 0.0128f; b.flower(x, y, 5.6f, c[i % 5], 0xFFF3B0); } break; }
    case Lantern: collar(0x1F7A6B, 0x0F4A40); b.oval(0, 4.4f, 3.4f, 1.8f, 0xF6C445, 0xB58620, 0.6f); b.shape({ {-4.6f, 6}, {4.6f, 6}, {6.2f, 11}, {3.6f, 17}, {-3.6f, 17}, {-6.2f, 11} }, 0xFFE79A, 0xB58620, 1.0f, 0.05f); b.line({ {0, 6}, {0, 17} }, 0xB58620, 0.9f); b.line({ {-4, 17.6f}, {4, 17.6f} }, 0xB58620, 2.0f); break;
    case Hanukkah: collar(0x2B59B0, 0x183670); b.line({ {0, 2}, {0, 5} }, 0x8A6A45, 1.8f); b.shape({ {-5, 5}, {5, 5}, {5, 12}, {0, 18}, {-5, 12} }, 0xDCE9F5, 0x2B59B0, 0.9f, 0.04f); b.sixStar(0, 10, 3.0f, 0x2B59B0, 0.9f); break;
    case Carnival: { const unsigned c[3] = { 0x7B3FA8, 0xF6C445, 0x2F9E4D }; for (int i = 0; i < 13; ++i) { float x = -33 + i * 5.5f, y = 7 - x * x * 0.0135f; b.dot(x, y, 3.0f, c[i % 3], Brush2::darker(c[i % 3]), 0.6f); } break; }
    case Alpine: collar(0x3F6A3A, 0x28472A); b.shape({ {-6, 1.5f}, {6, 1.5f}, {7, 9}, {-7, 9} }, 0xFFFDF6, 0x9FB4D0, 0.6f, 0); for (float x : { -3.6f, 0.0f, 3.6f }) b.shape({ {x, 2}, {x + 1.7f, 5.2f}, {x, 8.4f}, {x - 1.7f, 5.2f} }, 0x3F8AD0, 0, 0, 0); break;
    case Beret: b.bow(0, 4, 1.05f, 0xFFFDFA, 0xA9AFC0); b.shape({ {-12, 0}, {-8, -1.5f}, {-8, 8}, {-12, 7} }, 0x2B4A9B, 0, 0, 0.2f); b.shape({ {12, 0}, {8, -1.5f}, {8, 8}, {12, 7} }, 0xD3222F, 0, 0, 0.2f); b.dot(0, 3, 2.6f, 0x2B4A9B); break;
    case Lucia: b.line({ {-3, 4}, {-7 + sway, 20} }, 0xC41F2E, 3.6f); b.line({ {3, 4}, {8 + sway, 19} }, 0xC41F2E, 3.6f); b.bow(0, 4, 1.0f, 0xD3222F, 0x8E1420); break;
    case BushHat: b.bow(0, 4, 1.0f, 0x2F7A45, 0x1B5230); b.dot(0, 3, 3.0f, 0xF6D04A, 0xC9962A, 0.7f); break;
    case StarsStripes:
        b.bow(0, 4, 1.05f, 0xD3293A, 0x8E1626);
        for (float q : { -1.0f, 1.0f }) b.line({ {q * 10.8f, -2.2f}, {q * 12.4f, 8.2f} }, 0xFFFFFF, 2.4f);
        b.dot(0, 3, 5.0f, 0x2B4A9B); b.star(0, 3, 3.8f, 0xFFFFFF);
        break;
    case Summer: {
        const unsigned p[5] = { 0xF2557F, 0xFFB13C, 0x9B6BD6, 0xFFB13C, 0xF2557F };
        for (int i = 0; i < 9; ++i) { float x = -32 + i * 8.0f, y = 6 - x * x * 0.0128f; b.flower(x, y, 5.8f, p[i % 5], 0xF9E08A); }
        break;
    }
    case Autumn: scarf(0xD9822B, 0x9A531A, 0x8C2F22); break;
    case Halloween:
        collar(0x3A2A55, 0x1D1330);
        b.line({ {0, 4}, {0.6f, 0.6f} }, 0x4E7A36, 1.8f);
        b.oval(0, 8, 7.2f, 5.8f, 0xF08A24, 0xA9530E, 0.9f);
        b.line({ {-2.6f, 3.4f}, {-3.6f, 8}, {-2.6f, 12.6f} }, 0xC9690F, 0.7f, 0.5f, 170); b.line({ {2.6f, 3.4f}, {3.6f, 8}, {2.6f, 12.6f} }, 0xC9690F, 0.7f, 0.5f, 170);
        b.shape({ {-4.2f, 7.4f}, {-2.6f, 4.8f}, {-1.2f, 7.4f} }, 0x2A1608, 0, 0, 0); b.shape({ {4.2f, 7.4f}, {2.6f, 4.8f}, {1.2f, 7.4f} }, 0x2A1608, 0, 0, 0);
        b.line({ {-3.8f, 9.4f}, {0, 11.2f}, {3.8f, 9.4f} }, 0x2A1608, 1.3f);
        break;
    case Turkey: b.bow(0, 4, 1.0f, 0xC8652B, 0x84391A); b.leaf(0, 3, 6.0f, 0, 0xE9B43A, 0x8C4A27); break;
    }
}

} // namespace outfits
