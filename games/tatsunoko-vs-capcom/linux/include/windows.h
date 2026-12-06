/* windows.h para Linux (steamdeck.ports): lo justo de Win32 que usa el runtime
   de TvC Stars, implementado sobre POSIX (compat.c), SDL2 (sdl.c) y cairo/pango
   (gdiplus.h, gdip.c). No es una capa general: cada función hace lo que el
   runtime espera de ella y nada más. Las rutas con «\» se aceptan en todas las
   funciones de archivos (se cambian por «/»), y GetModuleFileName devuelve la
   ruta del ejecutable con «\», porque el runtime la corta con strrchr(p,'\\'). */
#pragma once
#ifndef TVC_WIN32COMPAT_H
#define TVC_WIN32COMPAT_H

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <wchar.h>
#include <alloca.h>
#include <sched.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- tipos ---- */
typedef int BOOL;
typedef uint8_t BYTE;
typedef uint16_t WORD;
typedef uint32_t DWORD, UINT, ULONG, UINT32;
typedef int32_t LONG, INT;
typedef int16_t SHORT;
typedef int64_t LONGLONG;
typedef uint64_t ULONGLONG, ULONG64, DWORD64;
typedef uintptr_t ULONG_PTR, DWORD_PTR, UINT_PTR, SIZE_T, WPARAM;
typedef intptr_t LONG_PTR, LPARAM, LRESULT;
typedef void VOID;
typedef void *PVOID, *LPVOID, *HANDLE, *HMODULE, *HINSTANCE, *HICON, *HCURSOR, *HDC, *HGLRC, *HKEY, *HGLOBAL, *HMONITOR;
typedef void *HWND;           /* SDL_Window* */
typedef void *HWAVEOUT;
typedef char CHAR, *LPSTR;
typedef const char *LPCSTR;
typedef wchar_t WCHAR, *LPWSTR;
typedef const wchar_t *LPCWSTR;
typedef float FLOAT;
typedef long HRESULT;
typedef struct { uint32_t Data1; uint16_t Data2, Data3; uint8_t Data4[8]; } GUID, CLSID, IID;
typedef struct { DWORD LowPart; LONG HighPart; } LUID;
typedef union { struct { DWORD LowPart; LONG HighPart; }; LONGLONG QuadPart; } LARGE_INTEGER;
typedef struct { DWORD dwLowDateTime, dwHighDateTime; } FILETIME;
typedef struct { LONG left, top, right, bottom; } RECT;
typedef struct { LONG x, y; } POINT;

#define WINAPI
#define APIENTRY
#define CALLBACK
#define __stdcall
#define __declspec(x)
#define TRUE 1
#define FALSE 0
#define MAX_PATH 260
#define INFINITE 0xFFFFFFFFu
#define INVALID_HANDLE_VALUE ((HANDLE)(intptr_t)-1)
#define INVALID_FILE_ATTRIBUTES 0xFFFFFFFFu
#define FILE_ATTRIBUTE_DIRECTORY 0x10
#define FILE_ATTRIBUTE_NORMAL 0x80
#define ERROR_SUCCESS 0
#define WAIT_OBJECT_0 0
#define WAIT_TIMEOUT 258
#define S_OK 0
#define E_FAIL ((HRESULT)0x80004005L)
#define SUCCEEDED(h) ((HRESULT)(h) >= 0)
#define FAILED(h) ((HRESULT)(h) < 0)
#define LOWORD(l) ((WORD)((DWORD_PTR)(l) & 0xFFFF))
#define HIWORD(l) ((WORD)(((DWORD_PTR)(l) >> 16) & 0xFFFF))
#define MAKEWORD(a, b) ((WORD)(((BYTE)(a)) | ((WORD)((BYTE)(b))) << 8))
#define MAKELPARAM(l, h) ((LPARAM)(DWORD)(((WORD)(l)) | ((DWORD)((WORD)(h))) << 16))
#define MAKEINTRESOURCEA(i) ((LPSTR)(ULONG_PTR)((WORD)(i)))
#define CP_ACP 0
#define CP_UTF8 65001

/* ---- C de Microsoft ---- */
#define _stricmp strcasecmp
#define _strnicmp strncasecmp
#define _strdup strdup
#define _wcsdup wcsdup
#define _alloca alloca
#define _putenv putenv
#define _fseeki64 fseeko
#define _ftelli64 ftello
void *_aligned_malloc(size_t size, size_t align);
void _aligned_free(void *p);

/* ---- archivos: «\» -> «/» ---- */
FILE *tvc_fopen(const char *path, const char *mode);
#define fopen tvc_fopen
typedef struct {
    DWORD dwFileAttributes;
    FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
    DWORD nFileSizeHigh, nFileSizeLow, dwReserved0, dwReserved1;
    char cFileName[MAX_PATH];
    char cAlternateFileName[14];
} WIN32_FIND_DATAA;
HANDLE FindFirstFileA(const char *pattern, WIN32_FIND_DATAA *fd);
BOOL FindNextFileA(HANDLE h, WIN32_FIND_DATAA *fd);
BOOL FindClose(HANDLE h);
DWORD GetFileAttributesA(const char *path);
BOOL CreateDirectoryA(const char *path, void *sa);
BOOL DeleteFileA(const char *path);
BOOL RemoveDirectoryA(const char *path);
BOOL MoveFileA(const char *from, const char *to);
DWORD GetModuleFileNameA(HMODULE m, char *out, DWORD n);
DWORD GetModuleFileNameW(HMODULE m, wchar_t *out, DWORD n);
DWORD GetCurrentDirectoryW(DWORD n, wchar_t *out);
wchar_t *GetCommandLineW(void);
BOOL SetEnvironmentVariableA(const char *k, const char *v);
int MultiByteToWideChar(UINT cp, DWORD fl, const char *s, int n, wchar_t *o, int on);
int WideCharToMultiByte(UINT cp, DWORD fl, const wchar_t *s, int n, char *o, int on, const char *d, BOOL *u);

/* ---- tiempo ---- */
void Sleep(DWORD ms);
DWORD GetTickCount(void);
BOOL QueryPerformanceCounter(LARGE_INTEGER *c);
BOOL QueryPerformanceFrequency(LARGE_INTEGER *f);
static inline UINT timeBeginPeriod(UINT p) { (void)p; return 0; }
typedef struct { WORD wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds; } SYSTEMTIME;
void GetLocalTime(SYSTEMTIME *st);
HANDLE CreateWaitableTimerExW(void *sa, const wchar_t *name, DWORD fl, DWORD acc); /* NULL: el runtime usa Sleep */
BOOL SetWaitableTimer(HANDLE t, const LARGE_INTEGER *due, LONG per, void *cb, void *arg, BOOL res);

/* ---- atómicos ---- */
#define YieldProcessor() __builtin_ia32_pause()
#define InterlockedExchange(p, v) __atomic_exchange_n((p), (v), __ATOMIC_SEQ_CST)
#define InterlockedIncrement(p) __atomic_add_fetch((p), 1, __ATOMIC_SEQ_CST)
#define InterlockedDecrement(p) __atomic_sub_fetch((p), 1, __ATOMIC_SEQ_CST)
#define InterlockedCompareExchange(p, v, c) __sync_val_compare_and_swap((p), (c), (v))
BOOL WaitOnAddress(volatile void *addr, void *cmp, SIZE_T size, DWORD ms);
void WakeByAddressSingle(void *addr);
void WakeByAddressAll(void *addr);

/* ---- hilos y sincronización ---- */
typedef DWORD (*LPTHREAD_START_ROUTINE)(LPVOID);
HANDLE CreateThread(void *sa, SIZE_T stack, LPTHREAD_START_ROUTINE fn, LPVOID arg, DWORD fl, DWORD *id);
HANDLE GetCurrentThread(void);
HANDLE GetCurrentProcess(void);
DWORD GetCurrentThreadId(void);
BOOL SwitchToThread(void);
#define THREAD_PRIORITY_LOWEST (-2)
#define THREAD_PRIORITY_BELOW_NORMAL (-1)
#define THREAD_PRIORITY_NORMAL 0
#define THREAD_PRIORITY_ABOVE_NORMAL 1
#define THREAD_PRIORITY_HIGHEST 2
#define THREAD_PRIORITY_TIME_CRITICAL 15
#define ABOVE_NORMAL_PRIORITY_CLASS 0x8000
static inline BOOL SetThreadPriority(HANDLE t, int p) { (void)t; (void)p; return TRUE; }
static inline BOOL SetPriorityClass(HANDLE p, DWORD c) { (void)p; (void)c; return TRUE; }
#define DUPLICATE_SAME_ACCESS 2
BOOL DuplicateHandle(HANDLE sp, HANDLE s, HANDLE tp, HANDLE *t, DWORD acc, BOOL inh, DWORD opt);
BOOL GetThreadTimes(HANDLE t, FILETIME *c, FILETIME *e, FILETIME *k, FILETIME *u);
BOOL GetProcessTimes(HANDLE p, FILETIME *c, FILETIME *e, FILETIME *k, FILETIME *u);
DWORD WaitForSingleObject(HANDLE h, DWORD ms);
BOOL CloseHandle(HANDLE h);
HANDLE CreateEventA(void *sa, BOOL manual, BOOL initial, const char *name);
BOOL SetEvent(HANDLE h);
BOOL ResetEvent(HANDLE h);
__attribute__((noreturn)) void ExitProcess(UINT code);

typedef struct { void *p; } CRITICAL_SECTION, CONDITION_VARIABLE, SRWLOCK;
#define SRWLOCK_INIT {0}
#define CONDITION_VARIABLE_INIT {0}
void InitializeCriticalSection(CRITICAL_SECTION *cs);
void DeleteCriticalSection(CRITICAL_SECTION *cs);
void EnterCriticalSection(CRITICAL_SECTION *cs);
void LeaveCriticalSection(CRITICAL_SECTION *cs);
void InitializeConditionVariable(CONDITION_VARIABLE *cv);
BOOL SleepConditionVariableCS(CONDITION_VARIABLE *cv, CRITICAL_SECTION *cs, DWORD ms);
void WakeConditionVariable(CONDITION_VARIABLE *cv);
void WakeAllConditionVariable(CONDITION_VARIABLE *cv);
void AcquireSRWLockExclusive(SRWLOCK *l);
void ReleaseSRWLockExclusive(SRWLOCK *l);

typedef struct { void *p; } INIT_ONCE, *PINIT_ONCE;
#define INIT_ONCE_STATIC_INIT {0}
typedef BOOL (*PINIT_ONCE_FN)(PINIT_ONCE, PVOID, PVOID *);
BOOL InitOnceExecuteOnce(INIT_ONCE *o, PINIT_ONCE_FN fn, PVOID p, PVOID *ctx);

/* fibras (ucontext) */
typedef void (*LPFIBER_START_ROUTINE)(LPVOID);
LPVOID CreateFiberEx(SIZE_T commit, SIZE_T reserve, DWORD fl, LPFIBER_START_ROUTINE fn, LPVOID arg);
LPVOID ConvertThreadToFiber(LPVOID arg);
void SwitchToFiber(LPVOID fiber);

/* grupo de hilos */
typedef void *PTP_CALLBACK_INSTANCE, *PTP_CALLBACK_ENVIRON;
typedef void (*PTP_SIMPLE_CALLBACK)(PTP_CALLBACK_INSTANCE, PVOID);
BOOL TrySubmitThreadpoolCallback(PTP_SIMPLE_CALLBACK cb, PVOID ctx, PTP_CALLBACK_ENVIRON env);

typedef struct { WORD wProcessorArchitecture, wReserved; DWORD dwPageSize; LPVOID lpMinimumApplicationAddress, lpMaximumApplicationAddress;
    DWORD_PTR dwActiveProcessorMask; DWORD dwNumberOfProcessors, dwProcessorType, dwAllocationGranularity; WORD wProcessorLevel, wProcessorRevision; } SYSTEM_INFO;
void GetSystemInfo(SYSTEM_INFO *si);

/* ---- memoria (lo que usa mem_init: reserva de 4 GB con vistas compartidas) ---- */
#define MEM_RESERVE 0x2000
#define MEM_RELEASE 0x8000
#define PAGE_NOACCESS 0x01
#define PAGE_READWRITE 0x04
#define PAGE_GUARD 0x100
HANDLE CreateFileMappingA(HANDLE f, void *sa, DWORD prot, DWORD hi, DWORD lo, const char *name);
BOOL VirtualFree(LPVOID addr, SIZE_T size, DWORD type);
BOOL VirtualProtect(LPVOID addr, SIZE_T size, DWORD prot, DWORD *old);

/* ---- bibliotecas: vulkan-1.dll -> libvulkan.so.1; xinput y kernelbase, internas ---- */
HMODULE LoadLibraryA(const char *name);
HMODULE GetModuleHandleA(const char *name);
void *GetProcAddress(HMODULE m, const char *name);

/* ---- excepciones (solo depuración en el runtime: aquí no hacen nada) ---- */
typedef struct { DWORD ExceptionCode, ExceptionFlags; void *ExceptionRecord, *ExceptionAddress; DWORD NumberParameters; ULONG_PTR ExceptionInformation[15]; } EXCEPTION_RECORD;
typedef struct { DWORD EFlags; } CONTEXT;
typedef struct { EXCEPTION_RECORD *ExceptionRecord; CONTEXT *ContextRecord; } EXCEPTION_POINTERS;
typedef LONG (*PVECTORED_EXCEPTION_HANDLER)(EXCEPTION_POINTERS *);
#define EXCEPTION_ACCESS_VIOLATION 0xC0000005u
#define EXCEPTION_SINGLE_STEP 0x80000004u
#define EXCEPTION_CONTINUE_EXECUTION (-1)
#define EXCEPTION_CONTINUE_SEARCH 0
PVOID AddVectoredExceptionHandler(ULONG first, PVECTORED_EXCEPTION_HANDLER h);

/* ---- registro y procesos (preferencia de GPU de Windows: aquí falla y se salta) ---- */
#define HKEY_CURRENT_USER ((HKEY)(ULONG_PTR)0x80000001)
#define RRF_RT_REG_SZ 2
#define REG_SZ 1
static inline LONG RegGetValueW(HKEY k, const wchar_t *s, const wchar_t *v, DWORD f, DWORD *t, void *d, DWORD *n) { (void)k; (void)s; (void)v; (void)f; (void)t; (void)d; (void)n; return 2; }
static inline LONG RegSetKeyValueW(HKEY k, const wchar_t *s, const wchar_t *v, DWORD t, const void *d, DWORD n) { (void)k; (void)s; (void)v; (void)t; (void)d; (void)n; return 2; }
#define STD_INPUT_HANDLE ((DWORD)-10)
#define STD_OUTPUT_HANDLE ((DWORD)-11)
#define STD_ERROR_HANDLE ((DWORD)-12)
#define STARTF_USESTDHANDLES 0x100
static inline HANDLE GetStdHandle(DWORD n) { (void)n; return 0; }
typedef struct { DWORD cb; void *r[8]; DWORD dwFlags; WORD w[2]; void *r2; HANDLE hStdInput, hStdOutput, hStdError; } STARTUPINFOW;
typedef struct { HANDLE hProcess, hThread; DWORD dwProcessId, dwThreadId; } PROCESS_INFORMATION;
/* CreateProcessW con el propio ejecutable (reiniciar el juego desde su menú): exec, no vuelve */
BOOL CreateProcessW(const wchar_t *app, wchar_t *cmd, void *pa, void *ta, BOOL inh, DWORD fl, void *env, const wchar_t *dir, STARTUPINFOW *si, PROCESS_INFORMATION *pi);
static inline BOOL GetExitCodeProcess(HANDLE p, DWORD *c) { (void)p; *c = 0; return TRUE; }

/* ---- ventana (SDL2) ---- */
typedef LRESULT (*WNDPROC)(HWND, UINT, WPARAM, LPARAM);
typedef struct { UINT style; WNDPROC lpfnWndProc; int cbClsExtra, cbWndExtra; HINSTANCE hInstance; HICON hIcon; HCURSOR hCursor; void *hbrBackground; LPCSTR lpszMenuName, lpszClassName; } WNDCLASSA;
typedef struct { HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; } MSG;
#define CS_OWNDC 0x20
#define IDC_ARROW MAKEINTRESOURCEA(32512)
#define CW_USEDEFAULT ((int)0x80000000)
#define WS_OVERLAPPEDWINDOW 0x00CF0000L
#define WS_VISIBLE 0x10000000L
#define PM_REMOVE 1
#define WM_SIZE 0x0005
#define WM_CLOSE 0x0010
#define WM_KEYDOWN 0x0100
#define WM_KEYUP 0x0101
#define WM_SYSKEYDOWN 0x0104
#define WM_APP 0x8000
#define MB_ICONERROR 0x10
#define MB_ICONINFORMATION 0x40
#define MB_OK 0
static inline HCURSOR LoadCursor(HINSTANCE i, LPCSTR n) { (void)i; (void)n; return 0; }
static inline HICON LoadIconA(HINSTANCE i, LPCSTR n) { (void)i; (void)n; return 0; }
WORD RegisterClassA(const WNDCLASSA *wc);
static inline BOOL AdjustWindowRect(RECT *r, DWORD s, BOOL m) { (void)r; (void)s; (void)m; return TRUE; }
HWND CreateWindowA(LPCSTR cls, LPCSTR title, DWORD style, int x, int y, int w, int h, HWND parent, void *menu, HINSTANCE inst, void *param);
BOOL PeekMessageA(MSG *m, HWND h, UINT a, UINT b, UINT rm);
static inline BOOL TranslateMessage(const MSG *m) { (void)m; return FALSE; }
LRESULT DispatchMessageA(const MSG *m);
BOOL PostMessageA(HWND h, UINT m, WPARAM w, LPARAM l);
static inline LRESULT DefWindowProcA(HWND h, UINT m, WPARAM w, LPARAM l) { (void)h; (void)m; (void)w; (void)l; return 0; }
BOOL SetWindowTextA(HWND h, const char *t);
BOOL GetClientRect(HWND h, RECT *r);
HWND GetForegroundWindow(void);
static inline HDC GetDC(HWND h) { (void)h; return 0; }
int MessageBoxA(HWND h, const char *text, const char *title, UINT type);
SHORT GetKeyState(int vk);
SHORT GetAsyncKeyState(int vk);
/* pantalla completa (sustituye al cambio de estilo de ventana de render.c) */
void tvc_set_fullscreen(HWND h, int on);
/* Vulkan: extensiones de instancia y superficie de la ventana de SDL */
unsigned tvc_vk_instance_extensions(HWND h, const char **out, unsigned max);
int tvc_vk_create_surface(HWND h, void *instance, void *surface);

typedef struct { DWORD dmSize; DWORD dmBitsPerPel, dmPelsWidth, dmPelsHeight, dmDisplayFrequency, dmFields; } DEVMODEA;
#define ENUM_CURRENT_SETTINGS ((DWORD)-1)
#define DM_BITSPERPEL 0x40000
#define DM_PELSWIDTH 0x80000
#define DM_PELSHEIGHT 0x100000
#define DM_DISPLAYFREQUENCY 0x400000
#define CDS_FULLSCREEN 4
#define DISP_CHANGE_SUCCESSFUL 0
BOOL EnumDisplaySettingsA(const char *dev, DWORD mode, DEVMODEA *dm);
static inline LONG ChangeDisplaySettingsExA(const char *d, DEVMODEA *m, HWND h, DWORD f, void *p) { (void)d; (void)m; (void)h; (void)f; (void)p; return -1; }

/* ---- teclas virtuales ---- */
#define VK_BACK 0x08
#define VK_TAB 0x09
#define VK_RETURN 0x0D
#define VK_SHIFT 0x10
#define VK_CONTROL 0x11
#define VK_MENU 0x12
#define VK_PAUSE 0x13
#define VK_ESCAPE 0x1B
#define VK_SPACE 0x20
#define VK_LEFT 0x25
#define VK_UP 0x26
#define VK_RIGHT 0x27
#define VK_DOWN 0x28
#define VK_NUMPAD0 0x60
#define VK_NUMPAD1 0x61
#define VK_NUMPAD2 0x62
#define VK_NUMPAD3 0x63
#define VK_NUMPAD4 0x64
#define VK_NUMPAD5 0x65
#define VK_NUMPAD6 0x66
#define VK_NUMPAD7 0x67
#define VK_NUMPAD8 0x68
#define VK_NUMPAD9 0x69
#define VK_MULTIPLY 0x6A
#define VK_ADD 0x6B
#define VK_SUBTRACT 0x6D
#define VK_DECIMAL 0x6E
#define VK_DIVIDE 0x6F
#define VK_F1 0x70
#define VK_F9 0x78
#define VK_F11 0x7A
#define VK_F12 0x7B
#define VK_LSHIFT 0xA0
#define VK_RSHIFT 0xA1
#define VK_LCONTROL 0xA2
#define VK_RCONTROL 0xA3

/* ---- winmm: mandos DirectInput (no hay: SDL los da como XInput) ---- */
typedef struct { WORD wMid, wPid; char szPname[32]; UINT r[16]; } JOYCAPSA;
typedef struct { UINT wXpos, wYpos, wZpos, wButtons; } JOYINFO;
typedef struct { DWORD dwSize, dwFlags, dwXpos, dwYpos, dwZpos, dwRpos, dwUpos, dwVpos, dwButtons, dwButtonNumber, dwPOV, dwReserved1, dwReserved2; } JOYINFOEX;
#define JOYERR_NOERROR 0
#define JOY_RETURNALL 0xFF
#define JOYSTICKID1 0
static inline UINT joyGetNumDevs(void) { return 0; }
static inline UINT joyGetDevCapsA(UINT_PTR i, JOYCAPSA *c, UINT n) { (void)i; (void)c; (void)n; return 167; }
static inline UINT joyGetPos(UINT i, JOYINFO *j) { (void)i; (void)j; return 167; }
static inline UINT joyGetPosEx(UINT i, JOYINFOEX *j) { (void)i; (void)j; return 167; }

/* ---- Raw Input (solo para saber el fabricante del mando) ---- */
typedef struct { HANDLE hDevice; DWORD dwType; } RAWINPUTDEVICELIST;
typedef struct { DWORD cbSize, dwType; union { struct { DWORD dwVendorId, dwProductId, dwVersionNumber; WORD usUsagePage, usUsage; } hid; }; } RID_DEVICE_INFO;
#define RIM_TYPEHID 2
#define RIDI_DEVICEINFO 0x2000000b
UINT GetRawInputDeviceList(RAWINPUTDEVICELIST *l, UINT *n, UINT sz);
UINT GetRawInputDeviceInfoA(HANDLE d, UINT cmd, void *data, UINT *sz);

/* ---- waveOut (SDL audio) ---- */
typedef struct { WORD wFormatTag, nChannels; DWORD nSamplesPerSec, nAvgBytesPerSec; WORD nBlockAlign, wBitsPerSample, cbSize; } WAVEFORMATEX;
typedef struct wavehdr_tag { LPSTR lpData; DWORD dwBufferLength, dwBytesRecorded; DWORD_PTR dwUser; DWORD dwFlags, dwLoops; struct wavehdr_tag *lpNext; DWORD_PTR reserved; } WAVEHDR;
#define WAVE_FORMAT_PCM 1
#define WAVE_MAPPER ((UINT)-1)
#define CALLBACK_EVENT 0x50000
#define MMSYSERR_NOERROR 0
#define WHDR_DONE 1
#define WHDR_PREPARED 2
typedef UINT MMRESULT;
MMRESULT waveOutOpen(HWAVEOUT *wo, UINT dev, const WAVEFORMATEX *f, DWORD_PTR cb, DWORD_PTR inst, DWORD fl);
MMRESULT waveOutPrepareHeader(HWAVEOUT wo, WAVEHDR *h, UINT sz);
MMRESULT waveOutWrite(HWAVEOUT wo, WAVEHDR *h, UINT sz);

#ifdef __cplusplus
}
#endif
#endif
