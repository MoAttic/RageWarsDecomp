#ifndef RESMGR_STREAM_H
#define RESMGR_STREAM_H
#include "Common/callback.h"
#include "Common/statepair.h"

extern void Stream_SetFloatPairToNegativeOne(float *firstValue, float *secondValue);

extern void StreamBufferFree(struct StreamBuffer *streamBuffer);

extern void Tsmos_SetIdleTimer(f32);
extern void Stream_DrainResourceWork(void);
#endif
