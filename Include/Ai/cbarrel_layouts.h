#ifndef AI_CBARREL_LAYOUTS_H
#define AI_CBARREL_LAYOUTS_H
#include "types.h"
#include "Common/level_actor.h"
#include "Common/rec.h"

/**
 * A level actor with the counter of live effects laid over it.
 * @behavior Effect spawning reads the source through actor and counts activeCount down for turret objects.
 */
typedef struct CActor_t {
    union {
        LevelActor actor; /**< The actor record. */
        struct {
            u8 pad0[0x29C];
            s32 activeCount; /**< Live effects of the actor; each spawn takes one off, not below 0. */
        };
    };
} CActor_t;
/**
 * The actor whose controller is updated.
 * @behavior The controller update reads the actor's position, definition kind, yaw, flags and behaviour table.
 */
typedef struct SourceBarrelUpdateActorController {
    LevelActor actor; /**< The actor record. */
} SourceBarrelUpdateActorController;
/**
 * The controller state of an updated actor, with its hit delay and auxiliary words laid over it.
 * @behavior The controller update stores positions, height and elapsed time in motion and runs its update hook.
 */
typedef struct DestBarrelUpdateActorController {
    union {
        ActorMotionState motion; /**< The actor's motion state. */
        struct {
            u8 pad0[0xCD];
            u8 hitDelay; /**< Frames the controller stays frozen after a hit. */
            u8 padCE[0x2E];
            s32 *soundWords; /**< Sound words; a fourth word of -1 stops the looping sound. */
        };
    };
} DestBarrelUpdateActorController;
#endif
