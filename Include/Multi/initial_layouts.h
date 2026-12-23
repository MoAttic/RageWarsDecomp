#ifndef MULTI_INITIAL_LAYOUTS_H
#define MULTI_INITIAL_LAYOUTS_H
#include "types.h"

#if (defined(VERSION_EU) || defined(VERSION_EU_X))
/**
 * Owner whose flags the game over timer reset changes.
 * @behavior The timer reset clears a flag bit of the owner through this layout.
 */
typedef struct FlagOwnerMultiResetPlayerGameOverTimer {
    char pad0[0x30];
    u32 flags;
} FlagOwnerMultiResetPlayerGameOverTimer;
/**
 * Holder of the game over timer owner.
 * @behavior The timer reset reaches its owner through this layout.
 */
typedef struct HolderMultiResetPlayerGameOverTimer {
    char pad0[0xC];
    FlagOwnerMultiResetPlayerGameOverTimer *owner;
} HolderMultiResetPlayerGameOverTimer;
#endif
#endif
