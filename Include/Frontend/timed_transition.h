#ifndef FRONTEND_TIMED_TRANSITION_H
#define FRONTEND_TIMED_TRANSITION_H
#include "Pr/ultratypes.h"
#include "types.h"

struct Tree;

#if defined(VERSION_EU_X)
int Frontend_WrapNodePairExtended(void);
#endif
s32 Frontend_UpdateTimedTransition(void);
s32 Frontend_CancelNodePairMenu(void);
s32 Frontend_DispatchNodePairMenuEvent(struct Tree *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);

#endif
