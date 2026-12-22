#ifndef AI_PLAYER_LAYOUTS_H
#define AI_PLAYER_LAYOUTS_H
#include "types.h"

struct TravelTarget {
    u8 pad0[0x34];
    Position pos;
    f32 height;
    u8 pad44[0x1A];
    u8 duration;
};
#endif
