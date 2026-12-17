// Loads libmain.so (the game) into a reserved address range below 4 GB.
//
// The game's scripts hold 4-byte addresses (see docs/PORT64.md and src/platform/port64_patch.c), so
// the library that contains the script data must live in the low 4 GB. Android's dynamic loader
// places libraries wherever it likes, except when given a reserved range
// (android_dlopen_ext with ANDROID_DLEXT_RESERVED_ADDRESS), which is what this does.
#include <android/dlext.h>
#include <android/log.h>
#include <dlfcn.h>
#include <errno.h>
#include <jni.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>

#define TAG "BravelyEmerald"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, TAG, __VA_ARGS__)

static void *sHandle;

// Finds a free 256 MB range below 2 GB (the game packs pointers into signed 16/32-bit values, so bit 31 must stay clear): ask the kernel for each candidate address in turn and keep
// the first one it really gives us.
static void *ReserveLow(size_t size)
{
    uintptr_t addr;

    for (addr = 0x60000000u; addr >= 0x08000000u; addr -= 0x04000000u)
    {
        void *p = mmap((void *)addr, size, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
        if (p == MAP_FAILED)
            continue;
        if ((uintptr_t)p == addr && (uintptr_t)p + size <= 0x80000000ull)
            return p;
        munmap(p, size);
    }
    return NULL;
}

JNIEXPORT jstring JNICALL Java_org_bravely_emerald_MainActivity_nativeLoadGame(JNIEnv *env, jclass cls, jstring jpath)
{
    const char *path = (*env)->GetStringUTFChars(env, jpath, NULL);
    const size_t size = 256u << 20;
    char msg[512];
    void *region;
    android_dlextinfo info;
    uintptr_t where = 0;

    if (sHandle != NULL)
    {
        (*env)->ReleaseStringUTFChars(env, jpath, path);
        return NULL;
    }
    region = ReserveLow(size);
    if (region == NULL)
    {
        snprintf(msg, sizeof(msg), "no free address range below 4 GB (errno %d)", errno);
        LOGE("%s", msg);
        (*env)->ReleaseStringUTFChars(env, jpath, path);
        return (*env)->NewStringUTF(env, msg);
    }
    memset(&info, 0, sizeof(info));
    info.flags = ANDROID_DLEXT_RESERVED_ADDRESS;
    info.reserved_addr = region;
    info.reserved_size = size;
    sHandle = android_dlopen_ext(path, RTLD_NOW | RTLD_LOCAL, &info);
    if (sHandle == NULL)
    {
        snprintf(msg, sizeof(msg), "android_dlopen_ext(%s): %s", path, dlerror());
        LOGE("%s", msg);
        (*env)->ReleaseStringUTFChars(env, jpath, path);
        return (*env)->NewStringUTF(env, msg);
    }
    {
        void *sym = dlsym(sHandle, "SDL_main");
        where = (uintptr_t)sym;
        LOGI("libmain.so loaded in the reserved range %p-%p, SDL_main at %p", region, (char *)region + size, sym);
        if (sym == NULL || where >= 0x80000000ull)
        {
            snprintf(msg, sizeof(msg), "libmain.so is not in the low 2 GB (SDL_main at %p)", sym);
            LOGE("%s", msg);
            (*env)->ReleaseStringUTFChars(env, jpath, path);
            return (*env)->NewStringUTF(env, msg);
        }
    }
    (*env)->ReleaseStringUTFChars(env, jpath, path);
    return NULL;
}
