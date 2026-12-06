/* Partes del runtime de TvC Stars que en Linux no están (por ahora):
   - vid.c: vídeos HD en MP4 con Media Foundation (se ven los THP del disco).
   - net.c: juego en línea (winsock, UPnP por COM).
   - rb_gl.c: OpenGL por WGL; en Linux siempre Vulkan (render.c). */
#include "rb.h"

volatile int g_vid_off;
void vid_read(const char *p, uint64_t off) { (void)p; (void)off; }
uint32_t vid_tex(uint32_t addr, int w, int h, int fresh) { (void)addr; (void)w; (void)h; (void)fresh; return 0; }

int g_net;
const char *g_nand = "nand";
int net_init(int argc, char **argv, const char *root) {
    (void)root;
    for (int i = 1; i < argc; i++)
        if (!strcmp(argv[i], "--host") || !strcmp(argv[i], "--join"))
            fprintf(stderr, "[net] el juego en línea no está en la versión de Linux\n");
    return 0;
}
void net_frame(uint32_t f, uint64_t local, uint64_t *p1, uint64_t *p2) { (void)f; *p1 = local; *p2 = 0; }
int net_desync(void) { return 0; }
void net_quit(void) {}

static int gl_init0(HWND h, int s, int m) { (void)h; (void)s; (void)m; return 0; }
const RB rb_gl = {"OpenGL", gl_init0};
