/* Ventana, teclado, mandos y audio de Win32 sobre SDL2 (ver include/windows.h).
   La ventana se crea y sus eventos se leen en el hilo de render del juego
   (r_init y su bucle de PeekMessage). Los mandos se abren al llegar sus
   eventos y se leen desde cualquier hilo como XInputGetState. */
#include "windows.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_vulkan.h>
#include <pthread.h>

static SDL_Window *win;
static WNDPROC wndproc;

static void sdl_sub(Uint32 f) {
    static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
    pthread_mutex_lock(&m);
    if (!SDL_WasInit(f)) {
        SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
        SDL_SetHint(SDL_HINT_NO_SIGNAL_HANDLERS, "1");   /* SIGTERM (cerrar desde Steam) cierra el juego */
        SDL_SetHint(SDL_HINT_VIDEO_X11_NET_WM_BYPASS_COMPOSITOR, "0");
        if (SDL_InitSubSystem(f)) fprintf(stderr, "[sdl] %s\n", SDL_GetError());
    }
    pthread_mutex_unlock(&m);
}

/* ---------- teclas: VK de Windows <-> SDL ---------- */
static int vk_of(SDL_Keycode k) {
    if (k >= SDLK_a && k <= SDLK_z) return 'A' + (int)(k - SDLK_a);
    if (k >= SDLK_0 && k <= SDLK_9) return '0' + (int)(k - SDLK_0);
    if (k >= SDLK_F1 && k <= SDLK_F12) return VK_F1 + (int)(k - SDLK_F1);
    switch (k) {
    case SDLK_BACKSPACE: return VK_BACK; case SDLK_TAB: return VK_TAB; case SDLK_RETURN: case SDLK_KP_ENTER: return VK_RETURN;
    case SDLK_ESCAPE: return VK_ESCAPE; case SDLK_SPACE: return VK_SPACE; case SDLK_PAUSE: return VK_PAUSE;
    case SDLK_LEFT: return VK_LEFT; case SDLK_UP: return VK_UP; case SDLK_RIGHT: return VK_RIGHT; case SDLK_DOWN: return VK_DOWN;
    case SDLK_LSHIFT: return VK_LSHIFT; case SDLK_RSHIFT: return VK_RSHIFT; case SDLK_LCTRL: return VK_LCONTROL; case SDLK_RCTRL: return VK_RCONTROL;
    case SDLK_LALT: case SDLK_RALT: return VK_MENU;
    case SDLK_KP_0: return VK_NUMPAD0; case SDLK_KP_1: return VK_NUMPAD1; case SDLK_KP_2: return VK_NUMPAD2; case SDLK_KP_3: return VK_NUMPAD3;
    case SDLK_KP_4: return VK_NUMPAD4; case SDLK_KP_5: return VK_NUMPAD5; case SDLK_KP_6: return VK_NUMPAD6; case SDLK_KP_7: return VK_NUMPAD7;
    case SDLK_KP_8: return VK_NUMPAD8; case SDLK_KP_9: return VK_NUMPAD9; case SDLK_KP_MULTIPLY: return VK_MULTIPLY; case SDLK_KP_PLUS: return VK_ADD;
    case SDLK_KP_MINUS: return VK_SUBTRACT; case SDLK_KP_PERIOD: return VK_DECIMAL; case SDLK_KP_DIVIDE: return VK_DIVIDE;
    }
    return 0;
}
static int key_down(const Uint8 *ks, int vk) {
    SDL_Scancode s = SDL_SCANCODE_UNKNOWN;
    if (vk >= 'A' && vk <= 'Z') s = SDL_GetScancodeFromKey(SDLK_a + (vk - 'A'));
    else if (vk >= '0' && vk <= '9') s = SDL_GetScancodeFromKey(SDLK_0 + (vk - '0'));
    else if (vk >= VK_F1 && vk < VK_F1 + 12) s = SDL_SCANCODE_F1 + (vk - VK_F1);
    else if (vk >= VK_NUMPAD1 && vk <= VK_NUMPAD9) s = SDL_SCANCODE_KP_1 + (vk - VK_NUMPAD1);
    else switch (vk) {
    case VK_NUMPAD0: s = SDL_SCANCODE_KP_0; break;
    case VK_BACK: s = SDL_SCANCODE_BACKSPACE; break; case VK_TAB: s = SDL_SCANCODE_TAB; break;
    case VK_RETURN: return ks[SDL_SCANCODE_RETURN] || ks[SDL_SCANCODE_KP_ENTER];
    case VK_ESCAPE: s = SDL_SCANCODE_ESCAPE; break; case VK_SPACE: s = SDL_SCANCODE_SPACE; break;
    case VK_LEFT: s = SDL_SCANCODE_LEFT; break; case VK_UP: s = SDL_SCANCODE_UP; break;
    case VK_RIGHT: s = SDL_SCANCODE_RIGHT; break; case VK_DOWN: s = SDL_SCANCODE_DOWN; break;
    case VK_SHIFT: return ks[SDL_SCANCODE_LSHIFT] || ks[SDL_SCANCODE_RSHIFT];
    case VK_CONTROL: return ks[SDL_SCANCODE_LCTRL] || ks[SDL_SCANCODE_RCTRL];
    case VK_MENU: return ks[SDL_SCANCODE_LALT] || ks[SDL_SCANCODE_RALT];
    case VK_LSHIFT: s = SDL_SCANCODE_LSHIFT; break; case VK_RSHIFT: s = SDL_SCANCODE_RSHIFT; break;
    case VK_LCONTROL: s = SDL_SCANCODE_LCTRL; break; case VK_RCONTROL: s = SDL_SCANCODE_RCTRL; break;
    case VK_MULTIPLY: s = SDL_SCANCODE_KP_MULTIPLY; break; case VK_ADD: s = SDL_SCANCODE_KP_PLUS; break;
    case VK_SUBTRACT: s = SDL_SCANCODE_KP_MINUS; break; case VK_DECIMAL: s = SDL_SCANCODE_KP_PERIOD; break;
    case VK_DIVIDE: s = SDL_SCANCODE_KP_DIVIDE; break;
    }
    return s != SDL_SCANCODE_UNKNOWN && ks[s];
}
SHORT GetAsyncKeyState(int vk) {
    if (!win) return 0;
    const Uint8 *ks = SDL_GetKeyboardState(NULL);
    return key_down(ks, vk) ? (SHORT)0x8000 : 0;
}
SHORT GetKeyState(int vk) { return GetAsyncKeyState(vk); }

/* ---------- mandos: XInputGetState ---------- */
static pthread_mutex_t pads_m = PTHREAD_MUTEX_INITIALIZER;
static SDL_GameController *pads[4];
static void pad_added(int dev) {
    if (!SDL_IsGameController(dev)) return;
    SDL_GameController *c = SDL_GameControllerOpen(dev);
    if (!c) return;
    pthread_mutex_lock(&pads_m);
    int i = 0;
    while (i < 4 && pads[i] && pads[i] != c) i++;
    if (i < 4 && !pads[i]) { pads[i] = c; fprintf(stderr, "[sdl] mando %d: %s\n", i + 1, SDL_GameControllerName(c)); }
    pthread_mutex_unlock(&pads_m);
}
static void pad_removed(SDL_JoystickID id) {
    pthread_mutex_lock(&pads_m);
    for (int i = 0; i < 4; i++)
        if (pads[i] && SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(pads[i])) == id) {
            SDL_GameControllerClose(pads[i]);
            for (int k = i; k < 3; k++) pads[k] = pads[k + 1];   /* como XInput: el siguiente pasa a este puesto */
            pads[3] = NULL;
            break;
        }
    pthread_mutex_unlock(&pads_m);
}
typedef struct { DWORD pkt; WORD b; BYTE lt, rt; SHORT lx, ly, rx, ry; } XState;
static SHORT inv(Sint16 v) { return (SHORT)(v == -32768 ? 32767 : -v); }
DWORD tvc_XInputGetState(DWORD i, void *out) {
    XState *s = out;
    memset(s, 0, sizeof *s);
    if (i >= 4) return 1167;
    pthread_mutex_lock(&pads_m);
    SDL_GameController *c = pads[i];
    if (!c) { pthread_mutex_unlock(&pads_m); return 1167; }   /* ERROR_DEVICE_NOT_CONNECTED */
    static const struct { SDL_GameControllerButton b; WORD m; } map[] = {
        {SDL_CONTROLLER_BUTTON_DPAD_UP, 1}, {SDL_CONTROLLER_BUTTON_DPAD_DOWN, 2}, {SDL_CONTROLLER_BUTTON_DPAD_LEFT, 4},
        {SDL_CONTROLLER_BUTTON_DPAD_RIGHT, 8}, {SDL_CONTROLLER_BUTTON_START, 0x10}, {SDL_CONTROLLER_BUTTON_BACK, 0x20},
        {SDL_CONTROLLER_BUTTON_LEFTSTICK, 0x40}, {SDL_CONTROLLER_BUTTON_RIGHTSTICK, 0x80}, {SDL_CONTROLLER_BUTTON_LEFTSHOULDER, 0x100},
        {SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, 0x200}, {SDL_CONTROLLER_BUTTON_A, 0x1000}, {SDL_CONTROLLER_BUTTON_B, 0x2000},
        {SDL_CONTROLLER_BUTTON_X, 0x4000}, {SDL_CONTROLLER_BUTTON_Y, 0x8000}};
    for (unsigned k = 0; k < sizeof map / sizeof map[0]; k++)
        if (SDL_GameControllerGetButton(c, map[k].b)) s->b |= map[k].m;
    s->lt = (BYTE)(SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_TRIGGERLEFT) >> 7);
    s->rt = (BYTE)(SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) >> 7);
    s->lx = SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_LEFTX);
    s->ly = inv(SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_LEFTY));   /* XInput: arriba es positivo */
    s->rx = SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_RIGHTX);
    s->ry = inv(SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_RIGHTY));
    pthread_mutex_unlock(&pads_m);
    return 0;
}
/* Fabricante del primer mando (iconos de botones automáticos: Sony, Nintendo o Xbox) */
UINT GetRawInputDeviceList(RAWINPUTDEVICELIST *l, UINT *n, UINT sz) {
    (void)sz;
    pthread_mutex_lock(&pads_m);
    UINT k = pads[0] ? 1 : 0;
    if (l && k) { l[0].hDevice = pads[0]; l[0].dwType = RIM_TYPEHID; }
    pthread_mutex_unlock(&pads_m);
    if (!l) { *n = k; return 0; }
    return k;
}
UINT GetRawInputDeviceInfoA(HANDLE d, UINT cmd, void *data, UINT *sz) {
    (void)cmd; (void)sz;
    RID_DEVICE_INFO *i = data;
    i->dwType = RIM_TYPEHID;
    i->hid.dwVendorId = SDL_GameControllerGetVendor((SDL_GameController *)d);
    i->hid.dwProductId = SDL_GameControllerGetProduct((SDL_GameController *)d);
    i->hid.usUsagePage = 1; i->hid.usUsage = 5;
    return sizeof *i;
}

/* ---------- ventana y mensajes ---------- */
WORD RegisterClassA(const WNDCLASSA *wc) { wndproc = wc->lpfnWndProc; return 1; }
HWND CreateWindowA(LPCSTR cls, LPCSTR title, DWORD style, int x, int y, int w, int h, HWND parent, void *menu, HINSTANCE inst, void *param) {
    (void)cls; (void)style; (void)x; (void)y; (void)parent; (void)menu; (void)inst; (void)param;
    sdl_sub(SDL_INIT_VIDEO | SDL_INIT_EVENTS);
    sdl_sub(SDL_INIT_GAMECONTROLLER);
    win = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h,
                           SDL_WINDOW_VULKAN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI | SDL_WINDOW_SHOWN);
    if (!win) fprintf(stderr, "[sdl] ventana: %s\n", SDL_GetError());
    SDL_ShowCursor(SDL_DISABLE);
    return win;
}
void tvc_set_fullscreen(HWND h, int on) { SDL_SetWindowFullscreen((SDL_Window *)h, on ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0); }

/* PostMessage desde otros hilos: cola propia */
static pthread_mutex_t post_m = PTHREAD_MUTEX_INITIALIZER;
static MSG posted[32]; static unsigned post_h, post_t;
BOOL PostMessageA(HWND h, UINT m, WPARAM w, LPARAM l) {
    pthread_mutex_lock(&post_m);
    if (post_h - post_t < 32) posted[post_h++ % 32] = (MSG){h, m, w, l, 0, {0, 0}};
    pthread_mutex_unlock(&post_m);
    return TRUE;
}
BOOL PeekMessageA(MSG *m, HWND h, UINT a, UINT b, UINT rm) {
    (void)h; (void)a; (void)b; (void)rm;
    pthread_mutex_lock(&post_m);
    if (post_t != post_h) { *m = posted[post_t++ % 32]; pthread_mutex_unlock(&post_m); return TRUE; }
    pthread_mutex_unlock(&post_m);
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        memset(m, 0, sizeof *m);
        m->hwnd = win;
        switch (e.type) {
        case SDL_QUIT: m->message = WM_CLOSE; return TRUE;
        case SDL_WINDOWEVENT:
            if (e.window.event == SDL_WINDOWEVENT_CLOSE) { m->message = WM_CLOSE; return TRUE; }
            if (e.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
                int w, hh; SDL_Vulkan_GetDrawableSize(win, &w, &hh);
                m->message = WM_SIZE; m->lParam = MAKELPARAM(w, hh); return TRUE;
            }
            break;
        case SDL_KEYDOWN: {
            int vk = vk_of(e.key.keysym.sym);
            if (!vk) break;
            int alt = (e.key.keysym.mod & KMOD_ALT) != 0;
            m->message = alt ? WM_SYSKEYDOWN : WM_KEYDOWN;
            m->wParam = (WPARAM)vk;
            m->lParam = (alt ? (1 << 29) : 0) | (e.key.repeat ? (1 << 30) : 0);
            return TRUE;
        }
        case SDL_CONTROLLERDEVICEADDED: pad_added(e.cdevice.which); break;
        case SDL_CONTROLLERDEVICEREMOVED: pad_removed(e.cdevice.which); break;
        }
    }
    return FALSE;
}
LRESULT DispatchMessageA(const MSG *m) { return wndproc ? wndproc(m->hwnd, m->message, m->wParam, m->lParam) : 0; }
BOOL SetWindowTextA(HWND h, const char *t) { if (h) SDL_SetWindowTitle((SDL_Window *)h, t); return TRUE; }
BOOL GetClientRect(HWND h, RECT *r) {
    int w = 0, hh = 0;
    if (h) SDL_Vulkan_GetDrawableSize((SDL_Window *)h, &w, &hh);
    r->left = r->top = 0; r->right = w; r->bottom = hh;
    return TRUE;
}
HWND GetForegroundWindow(void) { return win; }   /* gamescope: la ventana del juego es la única */
int MessageBoxA(HWND h, const char *text, const char *title, UINT type) {
    fprintf(stderr, "[%s] %s\n", title, text);
    SDL_ShowSimpleMessageBox(type & MB_ICONERROR ? SDL_MESSAGEBOX_ERROR : SDL_MESSAGEBOX_INFORMATION, title, text, (SDL_Window *)h);
    return 1;
}
BOOL EnumDisplaySettingsA(const char *dev, DWORD mode, DEVMODEA *dm) {
    (void)dev;
    if (mode != ENUM_CURRENT_SETTINGS) return FALSE;
    sdl_sub(SDL_INIT_VIDEO);
    SDL_DisplayMode d;
    int idx = win ? SDL_GetWindowDisplayIndex(win) : 0;
    if (SDL_GetCurrentDisplayMode(idx < 0 ? 0 : idx, &d)) return FALSE;
    dm->dmPelsWidth = (DWORD)d.w; dm->dmPelsHeight = (DWORD)d.h; dm->dmBitsPerPel = 32;
    dm->dmDisplayFrequency = (DWORD)(d.refresh_rate > 0 ? d.refresh_rate : 60);
    return TRUE;
}

/* ---------- Vulkan ---------- */
unsigned tvc_vk_instance_extensions(HWND h, const char **out, unsigned max) {
    unsigned n = max;
    if (!SDL_Vulkan_GetInstanceExtensions((SDL_Window *)h, &n, out)) { fprintf(stderr, "[sdl] %s\n", SDL_GetError()); return 0; }
    return n;
}
int tvc_vk_create_surface(HWND h, void *instance, void *surface) {
    if (!SDL_Vulkan_CreateSurface((SDL_Window *)h, *(VkInstance *)instance, (VkSurfaceKHR *)surface)) {
        fprintf(stderr, "[sdl] superficie Vulkan: %s\n", SDL_GetError());
        return 0;
    }
    return 1;
}

/* ---------- waveOut: cola de WAVEHDR que consume el callback de SDL ---------- */
typedef struct { SDL_AudioDeviceID dev; HANDLE ev; WAVEHDR *q[16]; unsigned qh, qt, pos; pthread_mutex_t m; } WaveOut;
static void audio_cb(void *u, Uint8 *out, int len) {
    WaveOut *w = u;
    pthread_mutex_lock(&w->m);
    while (len > 0) {
        if (w->qt == w->qh) { memset(out, 0, (size_t)len); break; }
        WAVEHDR *h = w->q[w->qt % 16];
        unsigned left = h->dwBufferLength - w->pos, n = left < (unsigned)len ? left : (unsigned)len;
        memcpy(out, h->lpData + w->pos, n);
        out += n; len -= (int)n; w->pos += n;
        if (w->pos >= h->dwBufferLength) {
            w->qt++; w->pos = 0;
            h->dwFlags |= WHDR_DONE;
            if (w->ev) SetEvent(w->ev);
        }
    }
    pthread_mutex_unlock(&w->m);
}
MMRESULT waveOutOpen(HWAVEOUT *wo, UINT dev, const WAVEFORMATEX *f, DWORD_PTR cb, DWORD_PTR inst, DWORD fl) {
    (void)dev; (void)inst; (void)fl;
    sdl_sub(SDL_INIT_AUDIO);
    WaveOut *w = calloc(1, sizeof *w);
    pthread_mutex_init(&w->m, NULL);
    w->ev = (HANDLE)cb;
    SDL_AudioSpec want = {0}, got;
    want.freq = (int)f->nSamplesPerSec; want.format = AUDIO_S16SYS; want.channels = (Uint8)f->nChannels;
    want.samples = 512; want.callback = audio_cb; want.userdata = w;
    w->dev = SDL_OpenAudioDevice(NULL, 0, &want, &got, 0);
    if (!w->dev) { fprintf(stderr, "[sdl] audio: %s\n", SDL_GetError()); free(w); return 2; }
    SDL_PauseAudioDevice(w->dev, 0);
    *wo = w;
    return MMSYSERR_NOERROR;
}
MMRESULT waveOutPrepareHeader(HWAVEOUT wo, WAVEHDR *h, UINT sz) { (void)wo; (void)sz; h->dwFlags |= WHDR_PREPARED; return 0; }
MMRESULT waveOutWrite(HWAVEOUT wo, WAVEHDR *h, UINT sz) {
    (void)sz;
    WaveOut *w = wo;
    pthread_mutex_lock(&w->m);
    h->dwFlags &= ~(DWORD)WHDR_DONE;
    if (w->qh - w->qt < 16) w->q[w->qh++ % 16] = h;
    pthread_mutex_unlock(&w->m);
    return 0;
}
