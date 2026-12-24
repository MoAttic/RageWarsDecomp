#ifndef AI_DEVICES_ACTIONAI_LAYOUTS_H
#define AI_DEVICES_ACTIONAI_LAYOUTS_H
#include "types.h"
#include "Common/rec.h"

/**
 * Fade input of an action actor.
 * @behavior An action actor looks more or less see through by the time stored in motion.timer.
 */
struct ActionFadeInput {
    ActorMotionState motion; /**< The actor's motion state. */
};
#endif
