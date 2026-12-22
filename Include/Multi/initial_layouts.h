#ifndef MULTI_INITIAL_LAYOUTS_H
#define MULTI_INITIAL_LAYOUTS_H
#include "types.h"

#if (defined(VERSION_EU) || defined(VERSION_EU_X))
typedef struct FlagOwnerMultiResetPlayerGameOverTimer {
    char pad0[0x30];
    u32 flags;
} FlagOwnerMultiResetPlayerGameOverTimer;
typedef struct HolderMultiResetPlayerGameOverTimer {
    char pad0[0xC];
    FlagOwnerMultiResetPlayerGameOverTimer *owner;
} HolderMultiResetPlayerGameOverTimer;
#endif
#endif
