// GPU time per frame via EXT_disjoint_timer_query, for the perf summary (Android/gl4es builds).
// The query calls go straight to the real GLES driver; they only bracket the frame's GPU work.
#include "deck_gpu_timer.h"

#if defined(USE_GL4ES)
#include <SDL2/SDL.h>
#include <string.h>

typedef void (*GenQueriesFn)(int, unsigned *);
typedef void (*QueryFn)(unsigned, unsigned);
typedef void (*EndQueryFn)(unsigned);
typedef void (*GetQObjFn)(unsigned, unsigned, unsigned *);
typedef void (*GetQObjU64Fn)(unsigned, unsigned, unsigned long long *);
typedef void (*GetIntFn)(unsigned, int *);

#define TIME_ELAPSED_EXT 0x88BF
#define GPU_DISJOINT_EXT 0x8FBB
#define QUERY_RESULT_AVAILABLE_EXT 0x8867
#define QUERY_RESULT_EXT 0x8866
#define RING 6

static GenQueriesFn pGen;
static QueryFn pBegin;
static EndQueryFn pEnd;
static GetQObjFn pGetU;
static GetQObjU64Fn pGetU64;
static GetIntFn pGetInt;
static unsigned sQ[RING];
static int sPending[RING];
static int sWrite, sOpen, sReady;
static double sSumMs, sMaxMs;
static int sCount;

static void Init(void)
{
    int exts = SDL_GL_ExtensionSupported("GL_EXT_disjoint_timer_query");

    sReady = -1;
    if (!exts)
        return;
    pGen = (GenQueriesFn)SDL_GL_GetProcAddress("glGenQueriesEXT");
    pBegin = (QueryFn)SDL_GL_GetProcAddress("glBeginQueryEXT");
    pEnd = (EndQueryFn)SDL_GL_GetProcAddress("glEndQueryEXT");
    pGetU = (GetQObjFn)SDL_GL_GetProcAddress("glGetQueryObjectuivEXT");
    pGetU64 = (GetQObjU64Fn)SDL_GL_GetProcAddress("glGetQueryObjectui64vEXT");
    pGetInt = (GetIntFn)SDL_GL_GetProcAddress("glGetIntegerv");
    if (pGen && pBegin && pEnd && pGetU && pGetU64 && pGetInt)
    {
        pGen(RING, sQ);
        sReady = 1;
    }
}

void DeckGpuTimer_FrameBegin(void)
{
    if (sReady == 0)
        Init();
    if (sReady != 1 || sPending[sWrite] || sOpen)
        return;
    pBegin(TIME_ELAPSED_EXT, sQ[sWrite]);
    sOpen = 1;
}

void DeckGpuTimer_FrameEnd(void)
{
    int i, disjoint = 0;

    if (sReady != 1)
        return;
    if (sOpen)
    {
        pEnd(TIME_ELAPSED_EXT);
        sPending[sWrite] = 1;
        sWrite = (sWrite + 1) % RING;
        sOpen = 0;
    }
    pGetInt(GPU_DISJOINT_EXT, &disjoint); // clears the flag
    for (i = 0; i < RING; i++)
    {
        unsigned avail = 0;
        unsigned long long ns = 0;

        if (!sPending[i])
            continue;
        pGetU(sQ[i], QUERY_RESULT_AVAILABLE_EXT, &avail);
        if (!avail)
            continue;
        pGetU64(sQ[i], QUERY_RESULT_EXT, &ns);
        sPending[i] = 0;
        if (!disjoint)
        {
            double ms = (double)ns / 1.0e6;
            sSumMs += ms;
            if (ms > sMaxMs)
                sMaxMs = ms;
            sCount++;
        }
    }
}

int DeckGpuTimer_Take(double *avgMs, double *maxMs)
{
    int n = sCount;

    if (sReady != 1)
        return -1;
    *avgMs = n ? sSumMs / n : 0.0;
    *maxMs = sMaxMs;
    sSumMs = sMaxMs = 0.0;
    sCount = 0;
    return n;
}
#else
void DeckGpuTimer_FrameBegin(void) {}
void DeckGpuTimer_FrameEnd(void) {}
int DeckGpuTimer_Take(double *avgMs, double *maxMs) { (void)avgMs; (void)maxMs; return -1; }
#endif
