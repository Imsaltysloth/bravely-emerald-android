// 64-bit builds: fills in the 4-byte address words of script bytecode.
//
// The event / battle / AI / animation scripts are byte streams that hold 4-byte words, and some of
// those words are the addresses of other scripts, text or data. A 64-bit shared library cannot
// carry a 32-bit absolute address (the linker refuses R_AARCH64_ABS32), so asm/macros/ptr.inc
// (ptr32) writes a zero word and records "where" and "what" in the ptr32tab section. This runs once
// at startup, before any script is read, and stores the low 32 bits of each target. That is exact
// only when the target lives in the low 4 GB, which the Linux build gets from -no-pie and the
// Android build gets by loading the game library into a reserved low address range
// (src/platform/android/low_loader.c).
#ifdef PORT64
#include <stdint.h>
#include <stdio.h>
#include <string.h>

struct Ptr32Entry
{
    uint8_t *where;
    uint64_t what;
};

extern struct Ptr32Entry __start_ptr32tab[];
extern struct Ptr32Entry __stop_ptr32tab[];

int Port64_PatchScriptWords(void)
{
    int bad = 0;
    for (struct Ptr32Entry *e = __start_ptr32tab; e < __stop_ptr32tab; e++)
    {
        uint64_t v = e->what;
        // Fits as unsigned 32 bit, or as a small negative number (constants such as -1).
        if ((v >> 32) != 0 && (v >> 31) != 0x1FFFFFFFFull)
        {
            if (bad++ < 8)
                fprintf(stderr, "port64: script word target %p is above 4 GB\n", (void *)(uintptr_t)v);
            continue;
        }
        uint32_t w = (uint32_t)v;
        memcpy(e->where, &w, 4);
    }
    return bad;
}
#endif
