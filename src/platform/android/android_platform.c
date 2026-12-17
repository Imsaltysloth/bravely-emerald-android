// Android start-up: the working directory, the game files, and logcat.
//
// The game reads app0/ (voxel, ui, ... assets) and writes userdata/ (saves, settings, logs) relative
// to the working directory (see __wrap_fopen in deck/deck_platform.c). On Android the files ship
// inside the APK, so the first start copies them into the app's private folder and chdir()s there.
#ifdef PLATFORM_ANDROID
#include <SDL2/SDL.h>
#include <SDL2/SDL_system.h>
#include <android/log.h>
#include <stdarg.h>
#include <ucontext.h>
#include <pthread.h>
#include <signal.h>
#include <dlfcn.h>
#include <unwind.h>
#include "platform/autosave.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define TAG "BravelyEmerald"


// ---- crash report -> userdata/crash.log and logcat ----------------------------------------------------
// Addresses are printed as module+offset so they can be looked up in the unstripped libmain.so.
struct BtState { char *out; size_t len; size_t cap; int n; };

static void BtAdd(struct BtState *st, const char *fmt, ...)
{
    va_list ap;
    int w;

    if (st->len >= st->cap) return;
    va_start(ap, fmt);
    w = vsnprintf(st->out + st->len, st->cap - st->len, fmt, ap);
    va_end(ap);
    if (w > 0) st->len += (size_t)w;
}

static void BtLine(struct BtState *st, const char *tag, uintptr_t pc)
{
    Dl_info di;

    if (dladdr((void *)pc, &di) && di.dli_fname != NULL)
        BtAdd(st, "  %s %s+0x%lx (%s)\n", tag, di.dli_fname, (unsigned long)(pc - (uintptr_t)di.dli_fbase),
              di.dli_sname ? di.dli_sname : "?");
    else
        BtAdd(st, "  %s 0x%lx\n", tag, (unsigned long)pc);
}

static _Unwind_Reason_Code BtStep(struct _Unwind_Context *ctx, void *arg)
{
    struct BtState *st = arg;
    uintptr_t pc = _Unwind_GetIP(ctx);

    if (pc != 0 && st->n < 40)
    {
        BtLine(st, "bt", pc);
        st->n++;
    }
    return st->n >= 40 ? _URC_END_OF_STACK : _URC_NO_REASON;
}

static void CrashHandler(int sig, siginfo_t *info, void *uc_)
{
    static char report[8192];
    struct BtState st = { report, 0, sizeof(report), 0 };
    ucontext_t *uc = uc_;
    int fd;

    BtAdd(&st, "CRASH signal %d code %d fault addr %p\n", sig, info->si_code, info->si_addr);
#ifdef __aarch64__
    BtLine(&st, "pc", (uintptr_t)uc->uc_mcontext.pc);
    BtLine(&st, "lr", (uintptr_t)uc->uc_mcontext.regs[30]);
    BtAdd(&st, "  sp 0x%lx\n", (unsigned long)uc->uc_mcontext.sp);
#endif
    _Unwind_Backtrace(BtStep, &st);
    fd = open("userdata/crash.log", O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd >= 0)
    {
        ssize_t r = write(fd, report, st.len);
        (void)r;
        close(fd);
    }
    __android_log_write(ANDROID_LOG_FATAL, TAG, report);
    signal(sig, SIG_DFL); // let Android write its normal tombstone as well
    raise(sig);
}

static void InstallCrashHandler(void)
{
    struct sigaction sa;
    static const int sigs[] = { SIGSEGV, SIGBUS, SIGABRT, SIGFPE, SIGILL };
    unsigned i;

    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = CrashHandler;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigemptyset(&sa.sa_mask);
    for (i = 0; i < sizeof(sigs) / sizeof(sigs[0]); i++)
        sigaction(sigs[i], &sa, NULL);
}

static void InstallAltStack(void)
{
    stack_t ss;

    ss.ss_sp = malloc(65536);
    ss.ss_size = 65536;
    ss.ss_flags = 0;
    if (ss.ss_sp != NULL)
        sigaltstack(&ss, NULL);
}

static int sLogPipe[2];

static void *LogThread(void *arg)
{
    char buf[1024];
    size_t len = 0;
    (void)arg;
    for (;;)
    {
        char c;
        ssize_t n = read(sLogPipe[0], &c, 1);
        if (n <= 0)
            break;
        if (c == '\n' || len == sizeof(buf) - 1)
        {
            buf[len] = '\0';
            __android_log_write(ANDROID_LOG_INFO, TAG, buf);
            len = 0;
        }
        else
        {
            buf[len++] = c;
        }
    }
    return NULL;
}

static void RedirectStdioToLogcat(void)
{
    pthread_t thread;

    setvbuf(stdout, NULL, _IOLBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
    if (pipe(sLogPipe) != 0)
        return;
    dup2(sLogPipe[1], STDOUT_FILENO);
    dup2(sLogPipe[1], STDERR_FILENO);
    if (pthread_create(&thread, NULL, LogThread, NULL) == 0)
        pthread_detach(thread);
}

static void MakeDirs(const char *path)
{
    char tmp[1024];
    size_t n = strlen(path);

    if (n >= sizeof(tmp))
        return;
    memcpy(tmp, path, n + 1);
    for (size_t i = 1; i < n; i++)
    {
        if (tmp[i] == '/')
        {
            tmp[i] = '\0';
            mkdir(tmp, 0775);
            tmp[i] = '/';
        }
    }
}

// Copies one file out of the APK's assets unless a same-sized copy is already there.
static int CopyAsset(const char *rel, const char *base, int force)
{
    char dst[1024];
    SDL_RWops *in = SDL_RWFromFile(rel, "rb"); // relative paths resolve against the APK assets
    int ok = 0;

    snprintf(dst, sizeof(dst), "%s/%s", base, rel);
    if (in == NULL)
        return 0;
    {
        Sint64 size = SDL_RWsize(in);
        struct stat st;

        if (!force && stat(dst, &st) == 0 && (Sint64)st.st_size == size)
        {
            SDL_RWclose(in);
            return 1;
        }
    }
    MakeDirs(dst);
    {
        FILE *out = fopen(dst, "wb");
        if (out != NULL)
        {
            char *buf = malloc(1 << 20);
            size_t n;
            ok = 1;
            while (buf != NULL && (n = SDL_RWread(in, buf, 1, 1 << 20)) > 0)
            {
                if (fwrite(buf, 1, n, out) != n)
                {
                    ok = 0;
                    break;
                }
            }
            free(buf);
            fclose(out);
        }
    }
    SDL_RWclose(in);
    return ok;
}

// Called first thing in main().

// SDL's AAudio driver (the default on Android) writes with a 1 ms timeout and returns at once, so its audio
// thread spins at 100% of a core. The OpenSL ES driver waits for the device. performance.txt can override it:
// "audio=aaudio" or "audio=android" (or "audio=openslES", the default).
// When Android is about to background the app, ask the game thread for a save and give it a moment.
static int BackgroundWatch(void *userdata, SDL_Event *e)
{
    (void)userdata;
    if (e->type == SDL_APP_WILLENTERBACKGROUND || e->type == SDL_APP_TERMINATING)
    {
        const unsigned int before = Autosave_DoneCount();
        int waited;

        Autosave_Request();
        for (waited = 0; waited < 40 && Autosave_DoneCount() == before; waited++)
            SDL_Delay(10);
    }
    return 1;
}

static void ChooseAudioDriver(const char *base)
{
    char path[1100], line[128], driver[32] = "openslES";
    int autosaveMinutes = 3; // default: every 3 minutes of idle overworld play, plus when the app is backgrounded
    FILE *f;

    snprintf(path, sizeof(path), "%s/performance.txt", base);
    f = fopen(path, "r");
    if (f != NULL)
    {
        while (fgets(line, sizeof(line), f) != NULL)
        {
            char val[32];
            int minutes;

            if (sscanf(line, "autosave=%d", &minutes) == 1)
                autosaveMinutes = minutes;
            if (sscanf(line, "audio=%31s", val) == 1)
            {
                if (strcmp(val, "aaudio") == 0) snprintf(driver, sizeof(driver), "AAudio");
                else if (strcmp(val, "android") == 0) snprintf(driver, sizeof(driver), "android");
                else if (strcmp(val, "opensles") == 0 || strcmp(val, "openslES") == 0) snprintf(driver, sizeof(driver), "openslES");
            }
        }
        fclose(f);
    }
    Autosave_SetIntervalMinutes(autosaveMinutes);
    SDL_AddEventWatch(BackgroundWatch, NULL);
    SDL_SetHint(SDL_HINT_AUDIODRIVER, driver);
    fprintf(stderr, "android: audio driver %s\n", driver);
}

int AndroidPlatform_Init(void)
{
    const char *base = SDL_AndroidGetExternalStoragePath();
    char root[1024];
    SDL_RWops *index;

    RedirectStdioToLogcat();
    InstallCrashHandler();
    InstallAltStack();
    if (base == NULL)
        base = SDL_AndroidGetInternalStoragePath();
    if (base != NULL)
        ChooseAudioDriver(base);
    if (base == NULL)
    {
        fprintf(stderr, "android: no storage folder\n");
        return 0;
    }
    snprintf(root, sizeof(root), "%s", base);
    {
        char sub[1100];
        snprintf(sub, sizeof(sub), "%s/userdata/x", root);
        MakeDirs(sub);
    }
    // assets_index.txt: one relative path per line, written by android/build.sh
    index = SDL_RWFromFile("assets_index.txt", "rb");
    if (index != NULL)
    {
        Sint64 size = SDL_RWsize(index);
        char *text = malloc((size_t)size + 1);
        int copied = 0, failed = 0;

        if (text != NULL && SDL_RWread(index, text, 1, (size_t)size) == (size_t)size)
        {
            char *line, *save = NULL;

            text[size] = '\0';
            for (line = strtok_r(text, "\r\n", &save); line != NULL; line = strtok_r(NULL, "\r\n", &save))
            {
                if (line[0] == '\0')
                    continue;
                if (CopyAsset(line, root, 0))
                    copied++;
                else
                    failed++;
            }
        }
        free(text);
        SDL_RWclose(index);
        fprintf(stderr, "android: %d asset files ready, %d failed, in %s\n", copied, failed, root);
    }
    else
    {
        fprintf(stderr, "android: assets_index.txt missing from the APK\n");
    }
    {
        // first start: default settings (only when the player has none yet)
        char dst[1100];
        struct stat st;

        snprintf(dst, sizeof(dst), "%s/userdata/settings.txt", root);
        if (stat(dst, &st) != 0)
        {
            char src[1100];
            FILE *in;
            snprintf(src, sizeof(src), "%s/settings_seed.txt", root);
            in = fopen(src, "rb");
            if (in != NULL)
            {
                FILE *out = fopen(dst, "wb");
                char buf[512];
                size_t n;
                while (out != NULL && (n = fread(buf, 1, sizeof(buf), in)) > 0)
                    fwrite(buf, 1, n, out);
                if (out != NULL)
                    fclose(out);
                fclose(in);
            }
        }
    }
    if (chdir(root) != 0)
    {
        fprintf(stderr, "android: chdir(%s) failed\n", root);
        return 0;
    }
    return 1;
}
#endif

#ifdef PLATFORM_ANDROID
// SDL's own "main" thread has the default 1 MB stack. The game was written for a desktop main thread
// (8 MB), so SDL_main runs the real main (GameMain in sdl2.c) on a thread with a 64 MB stack.
extern int GameMain(int argc, char **argv);

struct GameMainArgs
{
    int argc;
    char **argv;
    int result;
};

static void *GameMainThread(void *p)
{
    struct GameMainArgs *a = p;

    InstallAltStack();
    a->result = GameMain(a->argc, a->argv);
    return NULL;
}

int SDL_main(int argc, char **argv)
{
    struct GameMainArgs args = { argc, argv, 1 };
    pthread_attr_t attr;
    pthread_t thread;

    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 64u << 20);
    SDL_SetHint(SDL_HINT_THREAD_STACK_SIZE, "8388608"); // the game's own worker threads
    if (pthread_create(&thread, &attr, GameMainThread, &args) != 0)
        return GameMain(argc, argv);
    pthread_join(thread, NULL);
    return args.result;
}
#endif
