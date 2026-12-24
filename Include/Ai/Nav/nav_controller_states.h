#ifndef AI_NAV_NAV_CONTROLLER_STATES_H
#define AI_NAV_NAV_CONTROLLER_STATES_H
#include "types.h"

struct CCollisionInfo2_t;

/**
 * One state of the navigation controller.
 * @behavior A navigation state is entered and updated through its two callbacks and carries its scale, threshold and flags.
 */
typedef struct NavControllerStateRecord {
    s32 id;
    void *enter;
    void *update;
    void *unusedHandler;
    u32 animation;
    f32 scale;
    s32 threshold;
    u32 flags;
} NavControllerStateRecord;

/**
 * The navigation handler directory, followed by the head of the controller state table and its first state.
 * @behavior Each of thirteen navigation states has twenty packed callbacks. The state table names no next table and its head words are zero in ROM.
 */
struct NavActorHandlerTable {
    u32 handlers[13][20];
    unsigned int *routeHandlers;
    u32 *states[13];
    struct CCollisionInfo2_t *collision;
    u32 directoryEnd;
    void *nextStateTable;
    u32 unusedTableWords[7];
    NavControllerStateRecord patrolState;
};
#endif
