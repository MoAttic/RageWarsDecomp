#ifndef AI_DEVICES_MOVINGAI_LAYOUTS_H
#define AI_DEVICES_MOVINGAI_LAYOUTS_H
#include "types.h"

struct TriggeredMotionSoundOption {
    char pad0[0x34];
    s8 variant;
    char pad35[2];
    s8 kind;
};
#endif
