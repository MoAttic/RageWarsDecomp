#ifndef COMMON_FRAME_DIRECTION_H
#define COMMON_FRAME_DIRECTION_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/vector.h"


struct Frame;



extern void SetN64_SetFrameDirection(struct Frame *frame, CVector3 *directionStorage);


extern void SetN64_OnFrameComplete(void *schedule);

extern void SetN64_ClearFrameDirection(struct Frame *frame);


#endif
