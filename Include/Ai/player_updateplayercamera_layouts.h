#ifndef AI_PLAYER_UPDATEPLAYERCAMERA_LAYOUTS_H
#define AI_PLAYER_UPDATEPLAYERCAMERA_LAYOUTS_H
#include "types.h"

/**
 * A ground surface with its flags.
 * @behavior The player camera reads a surface's flags to learn what kind of ground the player stands on.
 */
typedef struct SurfaceView {
    u8 pad0[0x50];
    u32 flags;
} SurfaceView;
#endif
