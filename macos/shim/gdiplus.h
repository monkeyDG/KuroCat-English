// The few GDI+ classes the shared outfit code uses, drawn with Core Graphics.
#pragma once
#include <CoreGraphics/CoreGraphics.h>
#include <vector>

namespace Gdiplus {

struct Color { BYTE a, r, g, b; Color(BYTE a_, BYTE r_, BYTE g_, BYTE b_) : a(a_), r(r_), g(g_), b(b_) {} };
struct PointF { float X, Y; PointF(float x = 0, float y = 0) : X(x), Y(y) {} };
enum LineJoin { LineJoinMiter, LineJoinBevel, LineJoinRound };
enum LineCap { LineCapFlat, LineCapSquare, LineCapRound };

/// GDI+ cardinal spline: controls are p +/- tension/3 * (next - previous).
inline void addSpline(CGMutablePathRef p, const PointF* v, int n, float tension, bool closed) {
    if (n < 2) return;
    auto tangent = [&](int i, float& x, float& y) {
        int a = closed ? (i + n - 1) % n : (i > 0 ? i - 1 : 0), b = closed ? (i + 1) % n : (i < n - 1 ? i + 1 : n - 1);
        x = (v[b].X - v[a].X) * tension / 3; y = (v[b].Y - v[a].Y) * tension / 3;
    };
    CGPathMoveToPoint(p, nullptr, v[0].X, v[0].Y);
    for (int i = 0; i < (closed ? n : n - 1); ++i) {
        int j = (i + 1) % n; float ax, ay, bx, by; tangent(i, ax, ay); tangent(j, bx, by);
        CGPathAddCurveToPoint(p, nullptr, v[i].X + ax, v[i].Y + ay, v[j].X - bx, v[j].Y - by, v[j].X, v[j].Y);
    }
    if (closed) CGPathCloseSubpath(p);
}

struct GraphicsPath {
    CGMutablePathRef p = CGPathCreateMutable();
    GraphicsPath() {}
    GraphicsPath(const GraphicsPath&) = delete;
    GraphicsPath& operator=(const GraphicsPath&) = delete;
    ~GraphicsPath() { CGPathRelease(p); }
    void AddPolygon(const PointF* v, INT n) {
        if (n < 1) return;
        CGPathMoveToPoint(p, nullptr, v[0].X, v[0].Y);
        for (int i = 1; i < n; ++i) CGPathAddLineToPoint(p, nullptr, v[i].X, v[i].Y);
        CGPathCloseSubpath(p);
    }
    void AddClosedCurve(const PointF* v, INT n, float tension) { addSpline(p, v, n, tension, true); }
};
struct Pen {
    Color c; float w; CGLineJoin join = kCGLineJoinMiter; CGLineCap cap = kCGLineCapButt;
    Pen(Color c_, float w_) : c(c_), w(w_) {}
    void SetLineJoin(LineJoin) { join = kCGLineJoinRound; }
    void SetStartCap(LineCap) { cap = kCGLineCapRound; }
    void SetEndCap(LineCap) { cap = kCGLineCapRound; }
};
struct SolidBrush { Color c; explicit SolidBrush(Color c_) : c(c_) {} };

struct Graphics {
    CGContextRef ctx;
    explicit Graphics(CGContextRef c) : ctx(c) {}
    void stroke(const Pen& n, CGPathRef p) {
        CGContextSaveGState(ctx);
        CGContextSetRGBStrokeColor(ctx, n.c.r / 255.0, n.c.g / 255.0, n.c.b / 255.0, n.c.a / 255.0);
        CGContextSetLineWidth(ctx, n.w); CGContextSetLineJoin(ctx, n.join); CGContextSetLineCap(ctx, n.cap);
        CGContextAddPath(ctx, p); CGContextStrokePath(ctx);
        CGContextRestoreGState(ctx);
    }
    void DrawPath(const Pen* n, const GraphicsPath* p) { stroke(*n, p->p); }
    void DrawCurve(const Pen* n, const PointF* v, INT count, float tension) {
        GraphicsPath p; addSpline(p.p, v, count, tension, false); stroke(*n, p.p);
    }
    void FillPath(const SolidBrush* b, const GraphicsPath* p) {
        CGContextSaveGState(ctx);
        CGContextSetRGBFillColor(ctx, b->c.r / 255.0, b->c.g / 255.0, b->c.b / 255.0, b->c.a / 255.0);
        CGContextAddPath(ctx, p->p); CGContextEOFillPath(ctx);
        CGContextRestoreGState(ctx);
    }
};

} // namespace Gdiplus
