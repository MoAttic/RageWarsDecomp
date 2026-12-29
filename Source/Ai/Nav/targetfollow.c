#include "Common/ai_behaviour_types.h"
#include "Behaviour/behaviour.h"
#include "Ai/Nav/targetfollow.h"
#include "Ai/Nav/player.h"
#if defined(VERSION_DE)
#include "Common/self.h"
#include "Ai/Player/scaled_updatetargetpitch.h"
#endif

#if !(defined(VERSION_DE) || defined(VERSION_EU))
/**
 * Enter routine of the target following state (builds other than DE and EU).
 * @behavior Zeroes handlerIndex, calls Scaled_ResetBehaviorState and then clears behaviorResetFlag.
 * @param actor Level actor view of the player whose AI controller is reset.
 */
void Nav_InitTargetFollowing(struct LevelActor *actor) {
    AiController *brain = (AiController *)((Player *)actor->controller)->controller;

    brain->handlerIndex = 0;
    Scaled_ResetBehaviorState(brain);
    brain->behaviorResetFlag = 0;
}
#endif

#if defined(VERSION_DE)

/**
 * DE build of the enter routine of the target following state.
 * @behavior Zeroes the handler index (0x220), calls Scaled_ResetBehaviorState and clears behaviorResetFlag (0x2FC).
 * @param object Player whose AI controller is reset.
 */
void Nav_ResetTargetFollowStateDe(void *object) {
    CloseAttackActor *actor = object;
    Brain *brain = (Brain *)actor->record.actorParts[0].linkedPlayer->controller;
    brain->state = 0;
    Scaled_ResetBehaviorState(brain);
    brain->behaviorResetFlag = 0;
}
#endif

#if !(defined(VERSION_EU))
struct AiController;

/**
 * Per frame update that follows the target through the navigation graph (all versions except EU).
 * @behavior Without a target only runs a handler step. Else records the target's current node as the destination
 * (fallback), follows the route, runs a handler step and steers.
 * @param actorObject Player view whose AI controller is updated.
 */
void Nav_UpdateTargetRouteFollow(void *actorObject)
{
    AiTarget *actor = actorObject;
    AiController *state;
    AiTarget *peer;
    AiController *peer_state;
    s32 value;

    state = actor->record.actorParts[0].linkedPlayer->controller;
    peer = state->target;
    if (peer == 0) {
        Nav_RunBehaviorHandler(state);
        return;
    }
    peer_state = peer->record.actorParts[0].linkedPlayer->controller;
    value = peer_state->current;
    if (value != state->fallback) {
        state->fallback = value;
    }
    Nav_SteerAlongRoute(state);
    Nav_RunBehaviorHandler(state);
    Nav_UpdatePlayerSteering(state);
}
#endif


#if defined(VERSION_EU)

/**
 * EU build of the enter routine of the target following state.
 * @behavior Zeroes handlerIndex, calls Scaled_ResetBehaviorState and then clears behaviorResetFlag.
 * @param pThis Player view whose AI controller is reset.
 */
void Nav_ResetTargetFollowStateEu(AiTarget *pThis) {
    AiController *controller = pThis->record.actorParts[0].linkedPlayer->controller;
    controller->handlerIndex = 0;
    Scaled_ResetBehaviorState(controller);
    controller->behaviorResetFlag = 0;
}
#endif

#if defined(VERSION_EU)

/**
 * EU build of the per frame update that follows the target through the navigation graph.
 * @behavior Without a target only runs a handler step. Else records the target's current node as the destination
 * (fallback), follows the route, runs a handler step and steers.
 * @param pThis Player view whose AI controller is updated.
 */
void Nav_UpdateTargetRouteFollowEu(AiTarget *pThis) {
    AiController *controller = pThis->record.actorParts[0].linkedPlayer->controller;
    s32 current;
    if (controller->target == 0) {
        Nav_RunBehaviorHandler(controller);
    } else {
        current = controller->target->record.actorParts[0].linkedPlayer->controller->current;
        if (current != controller->fallback) {
            controller->fallback = current;
        }
        Nav_SteerAlongRoute(controller);
        Nav_RunBehaviorHandler(controller);
        Nav_UpdatePlayerSteering(controller);
    }
}
#endif
