/* Win32 sobre POSIX para el runtime de TvC Stars (ver include/windows.h). */
#define _GNU_SOURCE
#include "windows.h"
#undef fopen
#include <dirent.h>
#include <dlfcn.h>
#include <errno.h>
#include <fnmatch.h>
#include <limits.h>
#include <linux/futex.h>
#include <pthread.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>

/* ---------- C de Microsoft ---------- */
void *_aligned_malloc(size_t size, size_t align) {
    void *p = NULL;
    if (align < sizeof(void *)) align = sizeof(void *);
    return posix_memalign(&p, align, size) ? NULL : p;
}
void _aligned_free(void *p) { free(p); }

/* ---------- rutas ---------- */
static void slashes(char *o, const char *p, size_t n) {
    size_t i = 0;
    for (; p[i] && i + 1 < n; i++) o[i] = p[i] == '\\' ? '/' : p[i];
    o[i] = 0;
}
#define FIXPATH(v, p) char v[PATH_MAX]; slashes(v, p, sizeof v)

FILE *tvc_fopen(const char *path, const char *mode) { FIXPATH(p, path); return fopen(p, mode); }

DWORD GetFileAttributesA(const char *path) {
    FIXPATH(p, path);
    struct stat st;
    if (stat(p, &st)) return INVALID_FILE_ATTRIBUTES;
    return S_ISDIR(st.st_mode) ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_NORMAL;
}
BOOL CreateDirectoryA(const char *path, void *sa) { (void)sa; FIXPATH(p, path); return mkdir(p, 0755) == 0; }
BOOL DeleteFileA(const char *path) { FIXPATH(p, path); return unlink(p) == 0; }
BOOL RemoveDirectoryA(const char *path) { FIXPATH(p, path); return rmdir(p) == 0; }
BOOL MoveFileA(const char *from, const char *to) {
    FIXPATH(a, from); FIXPATH(b, to);
    struct stat st;
    if (!stat(b, &st)) { errno = EEXIST; return FALSE; }   /* MoveFile no sobrescribe */
    return rename(a, b) == 0;
}

typedef struct { DIR *d; char dir[PATH_MAX]; char pat[256]; } Find;
static BOOL find_next(Find *f, WIN32_FIND_DATAA *fd) {
    struct dirent *e;
    while ((e = readdir(f->d))) {
        if (fnmatch(f->pat, e->d_name, FNM_CASEFOLD)) continue;
        memset(fd, 0, sizeof *fd);
        snprintf(fd->cFileName, sizeof fd->cFileName, "%s", e->d_name);
        char full[PATH_MAX + 260];
        snprintf(full, sizeof full, "%s/%s", f->dir, e->d_name);
        struct stat st;
        if (!stat(full, &st)) {
            fd->dwFileAttributes = S_ISDIR(st.st_mode) ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_NORMAL;
            fd->nFileSizeLow = (DWORD)st.st_size;
            fd->nFileSizeHigh = (DWORD)((uint64_t)st.st_size >> 32);
        } else fd->dwFileAttributes = FILE_ATTRIBUTE_NORMAL;
        return TRUE;
    }
    return FALSE;
}
HANDLE FindFirstFileA(const char *pattern, WIN32_FIND_DATAA *fd) {
    FIXPATH(p, pattern);
    Find *f = calloc(1, sizeof *f);
    char *s = strrchr(p, '/');
    if (s) { *s = 0; snprintf(f->dir, sizeof f->dir, "%s", *p ? p : "/"); snprintf(f->pat, sizeof f->pat, "%s", s + 1); }
    else { strcpy(f->dir, "."); snprintf(f->pat, sizeof f->pat, "%s", p); }
    if (!(f->d = opendir(f->dir)) || !find_next(f, fd)) {
        if (f->d) closedir(f->d);
        free(f);
        return INVALID_HANDLE_VALUE;
    }
    return f;
}
BOOL FindNextFileA(HANDLE h, WIN32_FIND_DATAA *fd) { return find_next((Find *)h, fd); }
BOOL FindClose(HANDLE h) { Find *f = h; if (!f || h == INVALID_HANDLE_VALUE) return FALSE; closedir(f->d); free(f); return TRUE; }

static char exe_path[PATH_MAX];
static void exe_init(void) {
    if (exe_path[0]) return;
    ssize_t n = readlink("/proc/self/exe", exe_path, sizeof exe_path - 1);
    exe_path[n > 0 ? n : 0] = 0;
}
DWORD GetModuleFileNameA(HMODULE m, char *out, DWORD n) {
    (void)m;
    exe_init();
    DWORD i = 0;
    for (; exe_path[i] && i + 1 < n; i++) out[i] = exe_path[i] == '/' ? '\\' : exe_path[i];
    if (n) out[i] = 0;
    return i;
}
DWORD GetModuleFileNameW(HMODULE m, wchar_t *out, DWORD n) {
    (void)m;
    exe_init();
    return (DWORD)MultiByteToWideChar(CP_UTF8, 0, exe_path, -1, out, (int)n);
}
DWORD GetCurrentDirectoryW(DWORD n, wchar_t *out) {
    char d[PATH_MAX];
    if (!getcwd(d, sizeof d)) return 0;
    return (DWORD)MultiByteToWideChar(CP_UTF8, 0, d, -1, out, (int)n);
}
static int g_argc; static char **g_argv;
__attribute__((constructor)) static void save_args(int argc, char **argv) { g_argc = argc; g_argv = argv; }
wchar_t *GetCommandLineW(void) { static wchar_t w[] = L""; return w; }
BOOL CreateProcessW(const wchar_t *app, wchar_t *cmd, void *pa, void *ta, BOOL inh, DWORD fl, void *env,
                    const wchar_t *dir, STARTUPINFOW *si, PROCESS_INFORMATION *pi) {
    (void)app; (void)cmd; (void)pa; (void)ta; (void)inh; (void)fl; (void)env; (void)dir; (void)si; (void)pi;
    exe_init();
    fflush(NULL);
    execv(exe_path, g_argv);   /* reiniciar el juego con los mismos argumentos */
    return FALSE;
}
BOOL SetEnvironmentVariableA(const char *k, const char *v) { return (v ? setenv(k, v, 1) : unsetenv(k)) == 0; }

int MultiByteToWideChar(UINT cp, DWORD fl, const char *s, int n, wchar_t *o, int on) {
    (void)cp; (void)fl;
    const unsigned char *p = (const unsigned char *)s, *e = n < 0 ? NULL : p + n;
    int k = 0;
    for (;;) {
        if (e ? p >= e : 0) break;
        uint32_t c = *p, extra = 0;
        if (!e && !c) { if (o && k < on) o[k] = 0; k++; break; }
        if (c >= 0xF0) { c &= 7; extra = 3; } else if (c >= 0xE0) { c &= 15; extra = 2; } else if (c >= 0xC0) { c &= 31; extra = 1; }
        p++;
        while (extra-- && *p && (!e || p < e)) c = (c << 6) | (*p++ & 63);
        if (o) { if (k >= on) return 0; o[k] = (wchar_t)c; }
        k++;
    }
    return k;
}
int WideCharToMultiByte(UINT cp, DWORD fl, const wchar_t *s, int n, char *o, int on, const char *d, BOOL *u) {
    (void)cp; (void)fl; (void)d; (void)u;
    int k = 0;
    for (int i = 0; n < 0 || i < n; i++) {
        uint32_t c = (uint32_t)s[i];
        char b[4]; int l;
        if (c < 0x80) { b[0] = (char)c; l = 1; }
        else if (c < 0x800) { b[0] = (char)(0xC0 | c >> 6); b[1] = (char)(0x80 | (c & 63)); l = 2; }
        else if (c < 0x10000) { b[0] = (char)(0xE0 | c >> 12); b[1] = (char)(0x80 | ((c >> 6) & 63)); b[2] = (char)(0x80 | (c & 63)); l = 3; }
        else { b[0] = (char)(0xF0 | c >> 18); b[1] = (char)(0x80 | ((c >> 12) & 63)); b[2] = (char)(0x80 | ((c >> 6) & 63)); b[3] = (char)(0x80 | (c & 63)); l = 4; }
        if (o) { if (k + l > on) return 0; memcpy(o + k, b, (size_t)l); }
        k += l;
        if (n < 0 && !c) break;
    }
    return k;
}

/* ---------- tiempo ---------- */
static uint64_t now_ns(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint64_t)t.tv_sec * 1000000000ull + (uint64_t)t.tv_nsec; }
void Sleep(DWORD ms) {
    if (!ms) { sched_yield(); return; }
    struct timespec t = {ms / 1000, (long)(ms % 1000) * 1000000L};
    while (nanosleep(&t, &t) && errno == EINTR) {}
}
DWORD GetTickCount(void) { return (DWORD)(now_ns() / 1000000ull); }
BOOL QueryPerformanceCounter(LARGE_INTEGER *c) { c->QuadPart = (LONGLONG)now_ns(); return TRUE; }
BOOL QueryPerformanceFrequency(LARGE_INTEGER *f) { f->QuadPart = 1000000000LL; return TRUE; }
void GetLocalTime(SYSTEMTIME *st) {
    struct timespec ts; clock_gettime(CLOCK_REALTIME, &ts);
    struct tm tm; localtime_r(&ts.tv_sec, &tm);
    st->wYear = (WORD)(tm.tm_year + 1900); st->wMonth = (WORD)(tm.tm_mon + 1); st->wDayOfWeek = (WORD)tm.tm_wday; st->wDay = (WORD)tm.tm_mday;
    st->wHour = (WORD)tm.tm_hour; st->wMinute = (WORD)tm.tm_min; st->wSecond = (WORD)tm.tm_sec; st->wMilliseconds = (WORD)(ts.tv_nsec / 1000000);
}
HANDLE CreateWaitableTimerExW(void *sa, const wchar_t *name, DWORD fl, DWORD acc) { (void)sa; (void)name; (void)fl; (void)acc; return NULL; }
BOOL SetWaitableTimer(HANDLE t, const LARGE_INTEGER *due, LONG per, void *cb, void *arg, BOOL res) { (void)t; (void)due; (void)per; (void)cb; (void)arg; (void)res; return FALSE; }

/* ---------- WaitOnAddress: futex sobre los 4 primeros bytes ---------- */
static long futex(volatile void *a, int op, uint32_t v, const struct timespec *t) { return syscall(SYS_futex, a, op | FUTEX_PRIVATE_FLAG, v, t, NULL, 0); }
BOOL WaitOnAddress(volatile void *addr, void *cmp, SIZE_T size, DWORD ms) {
    if (memcmp((const void *)addr, cmp, size)) return TRUE;
    uint32_t lo; memcpy(&lo, cmp, 4);
    struct timespec t = {ms / 1000, (long)(ms % 1000) * 1000000L};
    long r = futex(addr, FUTEX_WAIT, lo, ms == INFINITE ? NULL : &t);
    return !(r && errno == ETIMEDOUT);
}
void WakeByAddressSingle(void *addr) { futex(addr, FUTEX_WAKE, 1, NULL); }
void WakeByAddressAll(void *addr) { futex(addr, FUTEX_WAKE, INT_MAX, NULL); }

/* ---------- objetos con HANDLE ---------- */
enum { H_THREAD = 0x54480001, H_EVENT, H_MAPPING, H_PSEUDO };
typedef struct { int kind; } HObj;
typedef struct { int kind; pthread_t t; LPTHREAD_START_ROUTINE fn; LPVOID arg; pthread_mutex_t m; pthread_cond_t c; int done; } HThread;
typedef struct { int kind; pthread_mutex_t m; pthread_cond_t c; int manual, set; } HEvent;
typedef struct { int kind; int fd; size_t size; } HMapping;
static HObj pseudo = {H_PSEUDO};

static void abs_deadline(struct timespec *ts, DWORD ms) {
    clock_gettime(CLOCK_MONOTONIC, ts);
    ts->tv_sec += ms / 1000; ts->tv_nsec += (long)(ms % 1000) * 1000000L;
    if (ts->tv_nsec >= 1000000000L) { ts->tv_sec++; ts->tv_nsec -= 1000000000L; }
}
static void cond_init(pthread_cond_t *c) {
    pthread_condattr_t a; pthread_condattr_init(&a); pthread_condattr_setclock(&a, CLOCK_MONOTONIC);
    pthread_cond_init(c, &a); pthread_condattr_destroy(&a);
}

static void *thread_main(void *p) {
    HThread *t = p;
    t->fn(t->arg);
    pthread_mutex_lock(&t->m); t->done = 1; pthread_cond_broadcast(&t->c); pthread_mutex_unlock(&t->m);
    return NULL;
}
HANDLE CreateThread(void *sa, SIZE_T stack, LPTHREAD_START_ROUTINE fn, LPVOID arg, DWORD fl, DWORD *id) {
    (void)sa; (void)fl;
    HThread *t = calloc(1, sizeof *t);
    t->kind = H_THREAD; t->fn = fn; t->arg = arg;
    pthread_mutex_init(&t->m, NULL); cond_init(&t->c);
    pthread_attr_t a; pthread_attr_init(&a);
    pthread_attr_setstacksize(&a, stack > (8u << 20) ? stack : (8u << 20));
    pthread_attr_setdetachstate(&a, PTHREAD_CREATE_DETACHED);
    if (pthread_create(&t->t, &a, thread_main, t)) { pthread_attr_destroy(&a); free(t); return NULL; }
    pthread_attr_destroy(&a);
    if (id) *id = (DWORD)(uintptr_t)t;
    return t;   /* no se libera: los hilos del runtime viven lo que el proceso */
}
HANDLE GetCurrentThread(void) { return &pseudo; }
HANDLE GetCurrentProcess(void) { return &pseudo; }
DWORD GetCurrentThreadId(void) { return (DWORD)syscall(SYS_gettid); }
BOOL SwitchToThread(void) { sched_yield(); return TRUE; }
BOOL DuplicateHandle(HANDLE sp, HANDLE s, HANDLE tp, HANDLE *t, DWORD acc, BOOL inh, DWORD opt) {
    (void)sp; (void)tp; (void)acc; (void)inh; (void)opt; *t = s; return TRUE;
}
BOOL GetThreadTimes(HANDLE t, FILETIME *c, FILETIME *e, FILETIME *k, FILETIME *u) {
    (void)t; memset(c, 0, sizeof *c); memset(e, 0, sizeof *e); memset(k, 0, sizeof *k); memset(u, 0, sizeof *u); return TRUE;
}
BOOL GetProcessTimes(HANDLE p, FILETIME *c, FILETIME *e, FILETIME *k, FILETIME *u) { return GetThreadTimes(p, c, e, k, u); }

HANDLE CreateEventA(void *sa, BOOL manual, BOOL initial, const char *name) {
    (void)sa; (void)name;
    HEvent *e = calloc(1, sizeof *e);
    e->kind = H_EVENT; e->manual = manual; e->set = initial;
    pthread_mutex_init(&e->m, NULL); cond_init(&e->c);
    return e;
}
BOOL SetEvent(HANDLE h) {
    HEvent *e = h;
    pthread_mutex_lock(&e->m); e->set = 1;
    if (e->manual) pthread_cond_broadcast(&e->c); else pthread_cond_signal(&e->c);
    pthread_mutex_unlock(&e->m);
    return TRUE;
}
BOOL ResetEvent(HANDLE h) { HEvent *e = h; pthread_mutex_lock(&e->m); e->set = 0; pthread_mutex_unlock(&e->m); return TRUE; }

DWORD WaitForSingleObject(HANDLE h, DWORD ms) {
    HObj *o = h;
    if (!o) return WAIT_TIMEOUT;
    struct timespec ts; if (ms != INFINITE) abs_deadline(&ts, ms);
    if (o->kind == H_EVENT) {
        HEvent *e = h; int r = 0;
        pthread_mutex_lock(&e->m);
        while (!e->set && r != ETIMEDOUT) r = ms == INFINITE ? pthread_cond_wait(&e->c, &e->m) : pthread_cond_timedwait(&e->c, &e->m, &ts);
        int ok = e->set; if (ok && !e->manual) e->set = 0;
        pthread_mutex_unlock(&e->m);
        return ok ? WAIT_OBJECT_0 : WAIT_TIMEOUT;
    }
    if (o->kind == H_THREAD) {
        HThread *t = h; int r = 0;
        pthread_mutex_lock(&t->m);
        while (!t->done && r != ETIMEDOUT) r = ms == INFINITE ? pthread_cond_wait(&t->c, &t->m) : pthread_cond_timedwait(&t->c, &t->m, &ts);
        int ok = t->done;
        pthread_mutex_unlock(&t->m);
        return ok ? WAIT_OBJECT_0 : WAIT_TIMEOUT;
    }
    return WAIT_TIMEOUT;
}
BOOL CloseHandle(HANDLE h) {
    HObj *o = h;
    if (!o || o->kind == H_PSEUDO || o->kind == H_THREAD) return TRUE;   /* hilos: sin liberar (ver CreateThread) */
    if (o->kind == H_MAPPING) close(((HMapping *)h)->fd);
    free(h);
    return TRUE;
}
void ExitProcess(UINT code) { fflush(NULL); _exit((int)code); }

/* ---------- secciones críticas, variables de condición, SRW ---------- */
static pthread_mutex_t lazy_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t *mtx(void **slot) {
    pthread_mutex_t *m = __atomic_load_n((pthread_mutex_t **)slot, __ATOMIC_ACQUIRE);
    if (m) return m;
    pthread_mutex_lock(&lazy_lock);
    if (!(m = *slot)) {
        m = malloc(sizeof *m);
        pthread_mutexattr_t a; pthread_mutexattr_init(&a); pthread_mutexattr_settype(&a, PTHREAD_MUTEX_RECURSIVE);
        pthread_mutex_init(m, &a); pthread_mutexattr_destroy(&a);
        __atomic_store_n((pthread_mutex_t **)slot, m, __ATOMIC_RELEASE);
    }
    pthread_mutex_unlock(&lazy_lock);
    return m;
}
static pthread_cond_t *cnd(void **slot) {
    pthread_cond_t *c = __atomic_load_n((pthread_cond_t **)slot, __ATOMIC_ACQUIRE);
    if (c) return c;
    pthread_mutex_lock(&lazy_lock);
    if (!(c = *slot)) { c = malloc(sizeof *c); cond_init(c); __atomic_store_n((pthread_cond_t **)slot, c, __ATOMIC_RELEASE); }
    pthread_mutex_unlock(&lazy_lock);
    return c;
}
void InitializeCriticalSection(CRITICAL_SECTION *cs) { cs->p = NULL; mtx(&cs->p); }
void DeleteCriticalSection(CRITICAL_SECTION *cs) { (void)cs; }
void EnterCriticalSection(CRITICAL_SECTION *cs) { pthread_mutex_lock(mtx(&cs->p)); }
void LeaveCriticalSection(CRITICAL_SECTION *cs) { pthread_mutex_unlock(mtx(&cs->p)); }
void InitializeConditionVariable(CONDITION_VARIABLE *cv) { cv->p = NULL; cnd(&cv->p); }
BOOL SleepConditionVariableCS(CONDITION_VARIABLE *cv, CRITICAL_SECTION *cs, DWORD ms) {
    if (ms == INFINITE) return pthread_cond_wait(cnd(&cv->p), mtx(&cs->p)) == 0;
    struct timespec ts; abs_deadline(&ts, ms);
    return pthread_cond_timedwait(cnd(&cv->p), mtx(&cs->p), &ts) == 0;
}
void WakeConditionVariable(CONDITION_VARIABLE *cv) { pthread_cond_signal(cnd(&cv->p)); }
void WakeAllConditionVariable(CONDITION_VARIABLE *cv) { pthread_cond_broadcast(cnd(&cv->p)); }
void AcquireSRWLockExclusive(SRWLOCK *l) { pthread_mutex_lock(mtx(&l->p)); }
void ReleaseSRWLockExclusive(SRWLOCK *l) { pthread_mutex_unlock(mtx(&l->p)); }

BOOL InitOnceExecuteOnce(INIT_ONCE *o, PINIT_ONCE_FN fn, PVOID p, PVOID *ctx) {
    static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
    if (__atomic_load_n(&o->p, __ATOMIC_ACQUIRE)) return TRUE;
    pthread_mutex_lock(&m);
    BOOL r = TRUE;
    if (!o->p) { r = fn(o, p, ctx); if (r) __atomic_store_n(&o->p, (void *)1, __ATOMIC_RELEASE); }
    pthread_mutex_unlock(&m);
    return r;
}

/* ---------- fibras: ucontext ---------- */
typedef struct Fiber { ucontext_t uc; LPFIBER_START_ROUTINE fn; LPVOID arg; void *stack; size_t size; } Fiber;
static __thread Fiber *cur_fiber;
static void fiber_entry(unsigned lo, unsigned hi) {
    Fiber *f = (Fiber *)(((uintptr_t)hi << 32) | lo);
    f->fn(f->arg);
    fprintf(stderr, "[compat] una fibra ha terminado\n");
    ExitProcess(3);
}
LPVOID CreateFiberEx(SIZE_T commit, SIZE_T reserve, DWORD fl, LPFIBER_START_ROUTINE fn, LPVOID arg) {
    (void)commit; (void)fl;
    Fiber *f = calloc(1, sizeof *f);
    f->fn = fn; f->arg = arg; f->size = reserve ? reserve : (1u << 20);
    f->stack = mmap(NULL, f->size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_STACK, -1, 0);
    if (f->stack == MAP_FAILED) { free(f); return NULL; }
    getcontext(&f->uc);
    f->uc.uc_stack.ss_sp = f->stack; f->uc.uc_stack.ss_size = f->size; f->uc.uc_link = NULL;
    uintptr_t a = (uintptr_t)f;
    makecontext(&f->uc, (void (*)(void))fiber_entry, 2, (unsigned)(a & 0xFFFFFFFFu), (unsigned)(a >> 32));
    return f;
}
LPVOID ConvertThreadToFiber(LPVOID arg) {
    Fiber *f = calloc(1, sizeof *f);
    f->arg = arg;
    cur_fiber = f;
    return f;
}
void SwitchToFiber(LPVOID fiber) {
    Fiber *from = cur_fiber, *to = fiber;
    if (from == to) return;
    cur_fiber = to;
    swapcontext(&from->uc, &to->uc);
}

/* ---------- grupo de hilos (decodificar texturas en paralelo) ---------- */
typedef struct { PTP_SIMPLE_CALLBACK cb; PVOID ctx; } Job;
static Job jobs[4096]; static unsigned jh, jt; static int pool_n;
static pthread_mutex_t jm = PTHREAD_MUTEX_INITIALIZER; static pthread_cond_t jc = PTHREAD_COND_INITIALIZER;
static void *pool_main(void *p) {
    (void)p;
    for (;;) {
        pthread_mutex_lock(&jm);
        while (jh == jt) pthread_cond_wait(&jc, &jm);
        Job j = jobs[jt++ % 4096];
        pthread_mutex_unlock(&jm);
        j.cb(NULL, j.ctx);
    }
    return NULL;
}
BOOL TrySubmitThreadpoolCallback(PTP_SIMPLE_CALLBACK cb, PVOID ctx, PTP_CALLBACK_ENVIRON env) {
    (void)env;
    pthread_mutex_lock(&jm);
    if (!pool_n) {
        long n = sysconf(_SC_NPROCESSORS_ONLN); if (n < 2) n = 2; if (n > 8) n = 8;
        for (pool_n = 0; pool_n < n; pool_n++) { pthread_t t; pthread_create(&t, NULL, pool_main, NULL); pthread_detach(t); }
    }
    if (jh - jt >= 4096) { pthread_mutex_unlock(&jm); return FALSE; }
    jobs[jh++ % 4096] = (Job){cb, ctx};
    pthread_cond_signal(&jc);
    pthread_mutex_unlock(&jm);
    return TRUE;
}
void GetSystemInfo(SYSTEM_INFO *si) {
    memset(si, 0, sizeof *si);
    si->dwPageSize = 4096; si->dwAllocationGranularity = 65536;
    si->dwNumberOfProcessors = (DWORD)sysconf(_SC_NPROCESSORS_ONLN);
}

/* ---------- memoria: mem_init de runtime.c ----------
   Reserva 4 GB (VirtualAlloc2 con placeholder) y pone vistas de secciones
   compartidas en direcciones fijas, algunas dos veces (espejos de la Wii):
   aquí, mmap PROT_NONE + memfd con MAP_FIXED. */
HANDLE CreateFileMappingA(HANDLE f, void *sa, DWORD prot, DWORD hi, DWORD lo, const char *name) {
    (void)f; (void)sa; (void)prot; (void)name;
    HMapping *m = calloc(1, sizeof *m);
    m->kind = H_MAPPING; m->size = ((size_t)hi << 32) | lo;
    m->fd = memfd_create("tvc-mem", MFD_CLOEXEC);
    if (m->fd < 0 || ftruncate(m->fd, (off_t)m->size)) { fprintf(stderr, "[compat] memfd: %s\n", strerror(errno)); free(m); return NULL; }
    return m;
}
static PVOID tvc_VirtualAlloc2(HANDLE p, PVOID base, SIZE_T size, ULONG type, ULONG prot, void *ext, ULONG n) {
    (void)p; (void)base; (void)type; (void)prot; (void)ext; (void)n;
    void *a = mmap(NULL, size, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    return a == MAP_FAILED ? NULL : a;
}
static PVOID tvc_MapViewOfFile3(HANDLE sec, HANDLE p, PVOID base, ULONG64 off, SIZE_T size, ULONG type, ULONG prot, void *ext, ULONG n) {
    (void)p; (void)type; (void)prot; (void)ext; (void)n;
    HMapping *m = sec;
    void *a = mmap(base, size, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED, m->fd, (off_t)off);
    return a == MAP_FAILED ? NULL : a;
}
BOOL VirtualFree(LPVOID addr, SIZE_T size, DWORD type) { (void)addr; (void)size; (void)type; return TRUE; }   /* partir el placeholder: nada */
BOOL VirtualProtect(LPVOID addr, SIZE_T size, DWORD prot, DWORD *old) { (void)addr; (void)size; (void)prot; if (old) *old = PAGE_READWRITE; return FALSE; }
PVOID AddVectoredExceptionHandler(ULONG first, PVECTORED_EXCEPTION_HANDLER h) { (void)first; (void)h; return (PVOID)1; }

/* ---------- bibliotecas ---------- */
DWORD tvc_XInputGetState(DWORD i, void *out);   /* sdl.c */
static int mod_kernelbase, mod_xinput;
HMODULE LoadLibraryA(const char *name) {
    if (!strcasecmp(name, "kernelbase.dll")) return &mod_kernelbase;
    if (!strncasecmp(name, "xinput", 6)) return &mod_xinput;
    if (!strcasecmp(name, "vulkan-1.dll")) return dlopen("libvulkan.so.1", RTLD_NOW | RTLD_LOCAL);
    return NULL;   /* avrt.dll, gdi32.dll…: el runtime sigue sin ellas */
}
HMODULE GetModuleHandleA(const char *name) { (void)name; return NULL; }
void *GetProcAddress(HMODULE m, const char *name) {
    if (!m) return NULL;
    if (m == &mod_kernelbase) {
        if (!strcmp(name, "VirtualAlloc2")) return (void *)tvc_VirtualAlloc2;
        if (!strcmp(name, "MapViewOfFile3")) return (void *)tvc_MapViewOfFile3;
        return NULL;
    }
    if (m == &mod_xinput) return !strcmp(name, "XInputGetState") ? (void *)tvc_XInputGetState : NULL;
    return dlsym(m, name);
}
