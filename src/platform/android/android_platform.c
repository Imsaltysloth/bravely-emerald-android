// Android start-up: the working directory, the game files, and logcat.
//
// The game reads app0/ (voxel, ui, ... assets) and writes userdata/ (saves, settings, logs) relative
// to the working directory (see __wrap_fopen in deck/deck_platform.c). On Android the files ship
// inside the APK, so the first start copies them into the app's private folder and chdir()s there.
#ifdef PLATFORM_ANDROID
#include <SDL2/SDL.h>
#include <SDL2/SDL_system.h>
#include <android/log.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define TAG "BravelyEmerald"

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
int AndroidPlatform_Init(void)
{
    const char *base = SDL_AndroidGetExternalStoragePath();
    char root[1024];
    SDL_RWops *index;

    RedirectStdioToLogcat();
    if (base == NULL)
        base = SDL_AndroidGetInternalStoragePath();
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
