/* Las clases de GDI+ que usa menu.cpp (el menú de opciones del juego, F1 o
   Back), sobre cairo y pango. Solo lo que dibuja ese menú: rectángulos
   redondeados, degradados, líneas, elipses y texto en una línea o en un
   rectángulo con «…». Los colores son ARGB; el mapa de bits es BGRA
   premultiplicado (PixelFormat32bppPARGB = CAIRO_FORMAT_ARGB32). */
#pragma once
#include "windows.h"
#include <cairo/cairo.h>
#include <pango/pangocairo.h>
#include <string>
#include <vector>

#define PixelFormat32bppPARGB 0xE200B

namespace Gdiplus {
typedef float REAL;
enum SmoothingMode { SmoothingModeAntiAlias = 4 };
enum TextRenderingHint { TextRenderingHintAntiAliasGridFit = 3 };
enum PixelOffsetMode { PixelOffsetModeHalf = 4 };
enum LineCap { LineCapFlat = 0, LineCapRound = 2 };
enum FontStyle { FontStyleRegular = 0, FontStyleBold = 1 };
enum Unit { UnitPixel = 2 };
enum StringAlignment { StringAlignmentNear = 0, StringAlignmentCenter = 1, StringAlignmentFar = 2 };
enum StringTrimming { StringTrimmingNone = 0, StringTrimmingEllipsisWord = 4 };
enum FlushIntention { FlushIntentionFlush = 0, FlushIntentionSync = 1 };
struct GdiplusStartupInput { UINT32 GdiplusVersion = 1; void *cb = nullptr; BOOL a = FALSE, b = FALSE; };
inline int GdiplusStartup(ULONG_PTR *t, const GdiplusStartupInput *, void *) { *t = 1; return 0; }

struct Color {
    BYTE a = 255, r = 0, g = 0, b = 0;
    Color() {}
    Color(BYTE R, BYTE G, BYTE B) : r(R), g(G), b(B) {}
    Color(BYTE A, BYTE R, BYTE G, BYTE B) : a(A), r(R), g(G), b(B) {}
};
struct PointF { REAL X = 0, Y = 0; PointF() {} PointF(REAL x, REAL y) : X(x), Y(y) {} };
struct RectF { REAL X = 0, Y = 0, Width = 0, Height = 0; RectF() {} RectF(REAL x, REAL y, REAL w, REAL h) : X(x), Y(y), Width(w), Height(h) {} };

namespace detail {
inline void rgba(cairo_t *c, Color k) { cairo_set_source_rgba(c, k.r / 255.0, k.g / 255.0, k.b / 255.0, k.a / 255.0); }
inline void stop(cairo_pattern_t *p, double o, Color k) { cairo_pattern_add_color_stop_rgba(p, o, k.r / 255.0, k.g / 255.0, k.b / 255.0, k.a / 255.0); }
inline std::string utf8(const wchar_t *s, int n) {
    if (n < 0) n = (int)wcslen(s);
    std::string o((size_t)n * 4 + 1, '\0');
    int k = WideCharToMultiByte(CP_UTF8, 0, s, n, &o[0], (int)o.size(), nullptr, nullptr);
    o.resize((size_t)(k > 0 ? k : 0));
    return o;
}
}

class Brush {
public:
    virtual ~Brush() {}
    virtual void apply(cairo_t *c) const = 0;
};
class SolidBrush : public Brush {
    Color k;
public:
    SolidBrush(const Color &c) : k(c) {}
    void apply(cairo_t *c) const override { detail::rgba(c, k); }
};
class LinearGradientBrush : public Brush {
    PointF p0, p1;
    std::vector<std::pair<double, Color>> stops;
public:
    LinearGradientBrush(const PointF &a, const PointF &b, const Color &c0, const Color &c1) : p0(a), p1(b), stops{{0.0, c0}, {1.0, c1}} {}
    int SetInterpolationColors(const Color *c, const REAL *pos, int n) {
        stops.clear();
        for (int i = 0; i < n; i++) stops.push_back({pos[i], c[i]});
        return 0;
    }
    void apply(cairo_t *c) const override {
        cairo_pattern_t *p = cairo_pattern_create_linear(p0.X, p0.Y, p1.X, p1.Y);
        for (auto &s : stops) detail::stop(p, s.first, s.second);
        cairo_set_source(c, p);
        cairo_pattern_destroy(p);
    }
};
class Pen {
public:
    Color k; REAL w; LineCap cap = LineCapFlat;
    Pen(const Color &c, REAL width = 1) : k(c), w(width) {}
    int SetStartCap(LineCap c) { cap = c; return 0; }
    int SetEndCap(LineCap c) { cap = c; return 0; }
    void apply(cairo_t *c) const {
        detail::rgba(c, k);
        cairo_set_line_width(c, w);
        cairo_set_line_cap(c, cap == LineCapRound ? CAIRO_LINE_CAP_ROUND : CAIRO_LINE_CAP_BUTT);
    }
};

class GraphicsPath {
    struct Op { int kind; REAL x, y, w, h, a0, sw; };   /* 0 arco, 1 rectángulo, 2 cerrar */
    std::vector<Op> ops;
public:
    int AddArc(REAL x, REAL y, REAL w, REAL h, REAL start, REAL sweep) { ops.push_back({0, x, y, w, h, start, sweep}); return 0; }
    int AddRectangle(const RectF &r) { ops.push_back({1, r.X, r.Y, r.Width, r.Height, 0, 0}); return 0; }
    int CloseFigure() { ops.push_back({2, 0, 0, 0, 0, 0, 0}); return 0; }
    void build(cairo_t *c) const {
        cairo_new_path(c);
        for (auto &o : ops) {
            if (o.kind == 1) { cairo_rectangle(c, o.x, o.y, o.w, o.h); continue; }
            if (o.kind == 2) { cairo_close_path(c); continue; }
            if (o.w <= 0 || o.h <= 0) continue;
            /* GDI+: grados en el sentido de las agujas del reloj, como cairo con y hacia abajo */
            const double d = 3.14159265358979323846 / 180.0;
            cairo_save(c);
            cairo_translate(c, o.x + o.w / 2, o.y + o.h / 2);
            cairo_scale(c, o.w / 2, o.h / 2);
            if (o.sw >= 0) cairo_arc(c, 0, 0, 1, o.a0 * d, (o.a0 + o.sw) * d);
            else cairo_arc_negative(c, 0, 0, 1, o.a0 * d, (o.a0 + o.sw) * d);
            cairo_restore(c);
        }
    }
};

class FontFamily {
public:
    std::string name;
    FontFamily(const wchar_t *n) : name(detail::utf8(n, -1)) {}
};
class Graphics;
class Font {
public:
    PangoFontDescription *fd;
    Font(const FontFamily *f, REAL px, int style, Unit) {
        fd = pango_font_description_from_string((f->name + ", Noto Sans, DejaVu Sans, Sans").c_str());
        pango_font_description_set_weight(fd, style & FontStyleBold ? PANGO_WEIGHT_BOLD : PANGO_WEIGHT_NORMAL);
        pango_font_description_set_absolute_size(fd, px * PANGO_SCALE);
    }
    ~Font() { pango_font_description_free(fd); }
    Font(const Font &) = delete;
    REAL GetHeight(const Graphics *g) const;
};
class StringFormat {
public:
    StringAlignment line = StringAlignmentNear;
    StringTrimming trim = StringTrimmingNone;
    int SetLineAlignment(StringAlignment a) { line = a; return 0; }
    int SetTrimming(StringTrimming t) { trim = t; return 0; }
    static const StringFormat *GenericTypographic() { static StringFormat f; return &f; }
};

class Bitmap {
public:
    cairo_surface_t *s;
    Bitmap(INT w, INT h, INT stride, INT fmt, BYTE *scan) {
        (void)fmt;
        s = cairo_image_surface_create_for_data(scan, CAIRO_FORMAT_ARGB32, w, h, stride);
    }
    ~Bitmap() { cairo_surface_destroy(s); }
};

class Graphics {
public:
    cairo_t *c;
    PangoLayout *lay;
    Graphics(Bitmap *b) {
        c = cairo_create(b->s);
        lay = pango_cairo_create_layout(c);
        cairo_font_options_t *o = cairo_font_options_create();
        cairo_font_options_set_antialias(o, CAIRO_ANTIALIAS_GRAY);
        cairo_font_options_set_hint_style(o, CAIRO_HINT_STYLE_NONE);
        cairo_font_options_set_hint_metrics(o, CAIRO_HINT_METRICS_OFF);
        pango_cairo_context_set_font_options(pango_layout_get_context(lay), o);
        cairo_font_options_destroy(o);
        pango_layout_context_changed(lay);
    }
    ~Graphics() { g_object_unref(lay); cairo_destroy(c); }
    Graphics(const Graphics &) = delete;
    int SetSmoothingMode(SmoothingMode) { return 0; }
    int SetTextRenderingHint(TextRenderingHint) { return 0; }
    int SetPixelOffsetMode(PixelOffsetMode) { return 0; }
    void Flush(FlushIntention = FlushIntentionFlush) { cairo_surface_flush(cairo_get_target(c)); }

    int FillPath(const Brush *b, const GraphicsPath *p) { p->build(c); b->apply(c); cairo_fill(c); return 0; }
    int DrawPath(const Pen *pen, const GraphicsPath *p) { p->build(c); pen->apply(c); cairo_stroke(c); return 0; }
    int FillRectangle(const Brush *b, REAL x, REAL y, REAL w, REAL h) { cairo_new_path(c); cairo_rectangle(c, x, y, w, h); b->apply(c); cairo_fill(c); return 0; }
    int DrawLine(const Pen *pen, REAL x1, REAL y1, REAL x2, REAL y2) { cairo_new_path(c); cairo_move_to(c, x1, y1); cairo_line_to(c, x2, y2); pen->apply(c); cairo_stroke(c); return 0; }
    void ellipse(REAL x, REAL y, REAL w, REAL h) {
        cairo_new_path(c);
        if (w <= 0 || h <= 0) return;
        cairo_save(c); cairo_translate(c, x + w / 2, y + h / 2); cairo_scale(c, w / 2, h / 2);
        cairo_arc(c, 0, 0, 1, 0, 2 * 3.14159265358979323846); cairo_restore(c);
    }
    int DrawEllipse(const Pen *pen, REAL x, REAL y, REAL w, REAL h) { ellipse(x, y, w, h); pen->apply(c); cairo_stroke(c); return 0; }
    int FillEllipse(const Brush *b, REAL x, REAL y, REAL w, REAL h) { ellipse(x, y, w, h); b->apply(c); cairo_fill(c); return 0; }

    void set_text(const wchar_t *s, int n, const Font *f) {
        std::string u = detail::utf8(s, n);
        pango_layout_set_font_description(lay, f->fd);
        pango_layout_set_width(lay, -1);
        pango_layout_set_height(lay, -1);
        pango_layout_set_wrap(lay, PANGO_WRAP_WORD);
        pango_layout_set_ellipsize(lay, PANGO_ELLIPSIZE_NONE);
        pango_layout_set_text(lay, u.c_str(), (int)u.size());
    }
    int MeasureString(const wchar_t *s, int n, const Font *f, const PointF &o, const StringFormat *, RectF *r) {
        set_text(s, n, f);
        PangoRectangle lg; pango_layout_get_extents(lay, nullptr, &lg);
        *r = RectF(o.X, o.Y, (REAL)lg.width / PANGO_SCALE, (REAL)lg.height / PANGO_SCALE);
        return 0;
    }
    int DrawString(const wchar_t *s, int n, const Font *f, const PointF &o, const StringFormat *, const Brush *b) {
        set_text(s, n, f);
        b->apply(c);
        cairo_move_to(c, o.X, o.Y);
        pango_cairo_show_layout(c, lay);
        cairo_new_path(c);
        return 0;
    }
    int DrawString(const wchar_t *s, int n, const Font *f, const RectF &r, const StringFormat *sf, const Brush *b) {
        set_text(s, n, f);
        pango_layout_set_width(lay, (int)(r.Width * PANGO_SCALE));
        if (sf && sf->trim != StringTrimmingNone) {
            pango_layout_set_height(lay, (int)(r.Height * PANGO_SCALE));
            pango_layout_set_ellipsize(lay, PANGO_ELLIPSIZE_END);
        }
        PangoRectangle lg; pango_layout_get_extents(lay, nullptr, &lg);
        double th = (double)lg.height / PANGO_SCALE, y = r.Y;
        if (sf && sf->line == StringAlignmentCenter) y += (r.Height - th) / 2;
        else if (sf && sf->line == StringAlignmentFar) y += r.Height - th;
        cairo_save(c);
        cairo_rectangle(c, r.X, r.Y, r.Width, r.Height); cairo_clip(c);
        b->apply(c);
        cairo_move_to(c, r.X, y);
        pango_cairo_show_layout(c, lay);
        cairo_restore(c);
        cairo_new_path(c);
        return 0;
    }
};

inline REAL Font::GetHeight(const Graphics *g) const {
    PangoContext *ctx = pango_layout_get_context(g->lay);
    PangoFontMetrics *m = pango_context_get_metrics(ctx, fd, nullptr);
    REAL h = (REAL)(pango_font_metrics_get_ascent(m) + pango_font_metrics_get_descent(m)) / PANGO_SCALE;
    pango_font_metrics_unref(m);
    return h;
}
}
