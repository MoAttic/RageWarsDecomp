#ifndef AI_DEVICES_ACTIONAI_LAYOUTS_H
#define AI_DEVICES_ACTIONAI_LAYOUTS_H
#include "types.h"

/**
 * Fade input of an action actor.
 * @behavior An action actor looks more or less see through by the strength stored here.
 */
struct ActionFadeInput {
    char pad0[0x40];
    f32 strength;
};
#endif
