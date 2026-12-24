#ifndef AI_DEVICES_MOVINGAI_LAYOUTS_H
#define AI_DEVICES_MOVINGAI_LAYOUTS_H
#include "types.h"
#include "Common/rec.h"

/**
 * Sound option of a triggered motion.
 * @behavior A triggered motion picks its sound from its stage (motion.state) and mode (motion.mode).
 */
struct TriggeredMotionSoundOption {
    ActorMotionState motion; /**< The actor's motion state. */
};
#endif
