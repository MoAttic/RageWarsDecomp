#include "Common/ai_behaviour_types.h"
#include "Behaviour/behaviour.h"
#include "Ai/Nav/targetfollow.h"
#if defined(VERSION_DE)
#include "Common/self.h"
#include "Ai/Player/scaled_updatetargetpitch.h"
#endif

#if !(defined(VERSION_DE) || defined(VERSION_EU))
/**
 * Resets the brain's handler index, behavior state and reset flag for target following.
 * @param actor Level actor whose controller owns the brain.
 * @behavior Following a target starts from a clean behavior state.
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
 * Resets the brain's state and behavior and clears its reset word.
 * @param object Actor whose brain is reset.
 * @behavior Following a target starts over from a clean behavior state.
 */
void Nav_ResetTargetFollowStateDe(void *object) {
    CloseAttackActor *actor = object;
    CloseAttackBrain *brain = actor->self->brain;
    brain->state = 0;
    Scaled_ResetBehaviorState(brain);
    brain->reset2FC = 0;
}
#endif

#if !(defined(VERSION_EU))
struct AiController;

/**
 * Follows the target's route node, steering along the route and running the behavior handler, or only the handler without a target.
 * @param actorObject Actor whose controller follows its target.
 * @behavior A computer player walks the route to its target and acts as it goes, and without a target it only acts.
 */
void Nav_UpdateTargetRouteFollow(void *actorObject)
{
    AiTarget *actor = actorObject;
    AiController *state;
    AiTarget *peer;
    AiController *peer_state;
    s32 value;

    state = actor->player->controller;
    peer = state->target;
    if (peer == 0) {
        Nav_RunBehaviorHandler(state);
        return;
    }
    peer_state = peer->player->controller;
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
 * Resets the controller's handler index, behavior state and reset flag.
 * @param pThis Target whose controller is reset.
 * @behavior Following a target starts over from a clean behavior state.
 */
void Nav_ResetTargetFollowStateEu(AiTarget *pThis) {
    AiController *controller = pThis->player->controller;
    controller->handlerIndex = 0;
    Scaled_ResetBehaviorState(controller);
    controller->behaviorResetFlag = 0;
}
#endif

#if defined(VERSION_EU)

/**
 * Follows the target's route node, steering along the route and running the behavior handler, or only the handler without a target.
 * @param pThis Target whose controller follows its target.
 * @behavior A computer player walks the route to its target and acts as it goes, and without a target it only acts.
 */
void Nav_UpdateTargetRouteFollowEu(AiTarget *pThis) {
    AiController *controller = pThis->player->controller;
    s32 current;
    if (controller->target == 0) {
        Nav_RunBehaviorHandler(controller);
    } else {
        current = controller->target->player->controller->current;
        if (current != controller->fallback) {
            controller->fallback = current;
        }
        Nav_SteerAlongRoute(controller);
        Nav_RunBehaviorHandler(controller);
        Nav_UpdatePlayerSteering(controller);
    }
}
#endif
