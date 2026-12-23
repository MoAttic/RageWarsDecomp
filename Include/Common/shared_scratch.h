#ifndef COMMON_SHARED_SCRATCH_H
#define COMMON_SHARED_SCRATCH_H
#include "Common/sharedplayer.h"

typedef struct Shared_Scratch Shared_Scratch;
/**
 * @behavior Scratch buffer used by player movement code that is read either as five damage values or as a target vector.
 */
struct Shared_Scratch {
    union {
        struct {
            s32 damage[5]; /* +0x0: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
        } view0_0;
        struct {
            CVector3 to; /* +0x0: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
        } view0_1;
    } views0;
};

#endif
