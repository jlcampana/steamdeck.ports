/* La API plana de GDI+ que usa hires.c (texturas HD de Dolphin y su volcado):
   cargar un PNG, leer sus píxeles en BGRA sin premultiplicar
   (PixelFormat32bppARGB) y guardar un PNG desde BGRA. Con cairo, que trabaja
   premultiplicado: se convierte al leer y al guardar. */
#include "windows.h"
#include <cairo/cairo.h>

typedef struct { UINT32 v; void *cb; BOOL a, b; } GSI;
typedef struct { UINT W, H; INT Stride, Fmt; void *Scan0; UINT_PTR r; } BD;
typedef struct { INT X, Y, W, H; } GR;
typedef struct { cairo_surface_t *s; uint8_t *bits; } Img;

static void wpath(char *o, const wchar_t *w, size_t n) {
    WideCharToMultiByte(CP_UTF8, 0, w, -1, o, (int)n, 0, 0);
    for (char *p = o; *p; p++) if (*p == '\\') *p = '/';
}
int GdiplusStartup(ULONG_PTR *t, const GSI *in, void *out) { (void)in; (void)out; *t = 1; return 0; }
int GdipCreateBitmapFromFile(const WCHAR *file, void **bm) {
    char p[1024]; wpath(p, file, sizeof p);
    cairo_surface_t *s = cairo_image_surface_create_from_png(p);
    if (cairo_surface_status(s)) { cairo_surface_destroy(s); return 2; }
    Img *i = calloc(1, sizeof *i); i->s = s; *bm = i;
    return 0;
}
int GdipGetImageWidth(void *bm, UINT *w) { *w = (UINT)cairo_image_surface_get_width(((Img *)bm)->s); return 0; }
int GdipGetImageHeight(void *bm, UINT *h) { *h = (UINT)cairo_image_surface_get_height(((Img *)bm)->s); return 0; }
int GdipBitmapLockBits(void *bm, const GR *r, UINT flags, INT fmt, BD *bd) {
    (void)flags; (void)fmt;
    Img *i = bm;
    cairo_surface_flush(i->s);
    const uint8_t *src = cairo_image_surface_get_data(i->s);
    int stride = cairo_image_surface_get_stride(i->s);
    cairo_format_t cf = cairo_image_surface_get_format(i->s);
    free(i->bits);
    i->bits = malloc((size_t)r->W * r->H * 4);
    for (int y = 0; y < r->H; y++) {
        const uint32_t *s = (const uint32_t *)(src + (size_t)(r->Y + y) * stride) + r->X;
        uint8_t *d = i->bits + (size_t)y * r->W * 4;
        for (int x = 0; x < r->W; x++, d += 4) {
            uint32_t px = s[x];
            unsigned a = cf == CAIRO_FORMAT_RGB24 ? 255 : px >> 24, rr = (px >> 16) & 255, g = (px >> 8) & 255, b = px & 255;
            if (a && a < 255) { rr = rr * 255 / a; g = g * 255 / a; b = b * 255 / a; }
            d[0] = (uint8_t)b; d[1] = (uint8_t)g; d[2] = (uint8_t)rr; d[3] = (uint8_t)a;
        }
    }
    bd->W = (UINT)r->W; bd->H = (UINT)r->H; bd->Stride = r->W * 4; bd->Fmt = fmt; bd->Scan0 = i->bits;
    return 0;
}
int GdipBitmapUnlockBits(void *bm, BD *bd) { (void)bm; (void)bd; return 0; }
int GdipDisposeImage(void *bm) { Img *i = bm; cairo_surface_destroy(i->s); free(i->bits); free(i); return 0; }
int GdipCreateBitmapFromScan0(INT w, INT h, INT stride, INT fmt, BYTE *scan, void **bm) {
    (void)fmt;
    cairo_surface_t *s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, w, h);
    uint8_t *dst = cairo_image_surface_get_data(s);
    int ds = cairo_image_surface_get_stride(s);
    for (int y = 0; y < h; y++) {
        const uint8_t *p = scan + (size_t)y * stride;
        uint32_t *d = (uint32_t *)(dst + (size_t)y * ds);
        for (int x = 0; x < w; x++, p += 4) {
            unsigned a = p[3];
            d[x] = a << 24 | (p[2] * a / 255) << 16 | (p[1] * a / 255) << 8 | (p[0] * a / 255);
        }
    }
    cairo_surface_mark_dirty(s);
    Img *i = calloc(1, sizeof *i); i->s = s; *bm = i;
    return 0;
}
int GdipSaveImageToFile(void *bm, const WCHAR *file, const CLSID *enc, const void *par) {
    (void)enc; (void)par;
    char p[1024]; wpath(p, file, sizeof p);
    return cairo_surface_write_to_png(((Img *)bm)->s, p) == CAIRO_STATUS_SUCCESS ? 0 : 2;
}
