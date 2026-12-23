#ifndef SOUND_PLAYER_MOVEMENT_SCALAR_VIEW_H
#define SOUND_PLAYER_MOVEMENT_SCALAR_VIEW_H
#include "types.h"
/**
 * Player movement scalar.
 * @behavior Sound code reads the movement scalar of the player through this layout.
 */
struct PlayerMovementScalarView {
    char pad0[0x20];
    f32 scalar;
};
#endif
