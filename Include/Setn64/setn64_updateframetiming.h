#ifndef SETN64_SETN64_UPDATEFRAMETIMING_H
#define SETN64_SETN64_UPDATEFRAMETIMING_H
#include "Common/timing_world.h"
struct TimingWorld;
void SetN64_UpdateFrameTiming(struct TimingWorld *world);

void SetN64_DrawColorRectangle(void *session, u8 *color, s32 left, s32 top, s32 right, s32 bottom);
#endif
