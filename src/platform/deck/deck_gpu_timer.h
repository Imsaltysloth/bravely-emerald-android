#ifndef DECK_GPU_TIMER_H
#define DECK_GPU_TIMER_H
void DeckGpuTimer_FrameBegin(void);
void DeckGpuTimer_FrameEnd(void);
// Window average/max GPU ms per frame since the last call; returns the frame count, or -1 if unsupported.
int DeckGpuTimer_Take(double *avgMs, double *maxMs);
#endif
