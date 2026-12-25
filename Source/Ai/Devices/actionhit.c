#include "Ai/Devices/Actionhit/actionhit.h"
#include "Common/game_session.h"
#include "Common/rec.h"
#include "Common/listheader.h"
#include "Level/actionhit.h"
#include "Common/animationtriggerdefinition.h"
#include "types.h"
#include "Common/world.h"
#include "Engine/actor_state_bits.h"
#include "Engine/events.h"

typedef struct BreakableContactRule {
    u32 flags;
    f32 limit;
    s8 damageFactor;
    s8 damageScale;
} BreakableContactRule;

/**
 * Raises the object's "on" event when its animation reaches the point set in its definition, and runs the
 * delayed switch to state 1 that follows a finished animation cycle.
 * @behavior Unless the definition byte at 0x1C (`damageFactor`) is -1, the test passes when the actor's animation
 * count (0xE6) is 1. It also passes when both the current and next animation equal the state's chosen animation
 * (`contactTeam`, 0xCA) and either a cycle has finished (`animationPlayed`, 0xCB) with no blend running (actor flag
 * 0x400), or the animation time has reached `damageFactor / 127` of the frame count (the blend time and blend
 * frames while blending with fewer than 3 frames). On a pass it dispatches event 6 at the actor's position and sets
 * the world state bit. If definition flag 1 is set and `animationPlayed` is nonzero, it raises the state delay
 * (`speed`) to the definition value at 0x18, restarting the timer if the delay was 0; a value of 0 cancels the delay.
 * Finally requests state 1 when the delay is nonzero and the timer has reached it.
 * @param ctx The level actor, viewed as a hit context.
 * @param hit The actor's state record.
 * @note The threshold test is not latched: event 6 is dispatched on every call for which it passes.
 */
void Action_UpdateBreakableHit(BreakableHitContext *ctx, ActorMotionState *hit) {
    BreakableContactRule *rule = (BreakableContactRule *)(&((ActorDefinitionHeader *)ctx->descriptor)->flags);
    ResourceManagerState eventState;
    f32 damageScale;
    s32 triggerResponse;
    s8 team;
    if (rule->damageFactor != -1) {
        damageScale = rule->damageFactor * (1.0f / 127.0f);
        if (ctx->forced == 1) {
            triggerResponse = 1;
        } else {
            team = hit->ai.contactTeam;
            if (ctx->teamIdFirst != team || ctx->teamIdSecond != team) {
                triggerResponse = 0;
            } else if (hit->ai.animationPlayed != 0 && !(ctx->flags & 0x400)) {
                triggerResponse = 1;
            } else {
                if (ctx->hitCount < 3 && (ctx->flags & 0x400)) {
                    triggerResponse = ctx->flaggedHitCount * damageScale <= ctx->flaggedHitLimit;
                } else {
                    triggerResponse = ctx->hitCount * damageScale <= ctx->hitLimit;
                }
            }
        }
        if (triggerResponse) {
            eventState.active = 0;
            Events_DispatchCallback(ctx, ctx, 6, ctx->position, eventState);
            Rumble_SetActorStateBit(&g_world, ctx, 1);
        }
    }
    if ((rule->flags & 1) && hit->ai.animationPlayed != 0) {
        f32 timeLimit = rule->limit;
        if (timeLimit == 0.0f || hit->ai.speed < timeLimit) {
            if (hit->ai.speed == 0.0f) {
                hit->ai.modeTime = 0.0f;
            }
            hit->ai.speed = timeLimit;
        }
    }
    if (hit->ai.speed != 0.0f && hit->ai.speed <= hit->ai.modeTime) {
        Actor_RequestActorState(ctx, (ActorMotionState *)hit, 1);
    }
}

/* Destroys a breakable object after a hit: when its descriptor has a damage factor, scaled
   by k_breakableDamageScale, and the object is forced, or the hit's team byte matches both ids at
   0x108 and 0x10A and either the hit bypasses an object without flag 0x400 or the scaled count
   reaches its limit (the count against the flagged hit limit while flagged 0x400 below three hits,
   otherwise the hits against the plain hit limit), it raises event 7 at its position through Events_DispatchCallback and
   releases it through Rumble_SetActorStateBit_Actionhit. Written from its own assembly with the destroy decision as an
   if/else chain on a byte-sized damage factor. */


/**
 * Raises the object's "off" event when its animation reaches the point set in its definition.
 * @behavior Returns when the definition byte at 0x1D (`damageScale`) is -1. The test passes when the actor's
 * animation count (0xE6) is 1, or when both the current and next animation equal the state's chosen animation
 * (`contactTeam`) and either a cycle has finished (`animationPlayed`) with no blend running (actor flag 0x400), or the
 * animation time has reached `damageScale * k_breakableDamageScale` of the frame count (blend time against blend
 * frames while blending with fewer than 3 frames). On a pass it dispatches event 7 at the actor's position and
 * clears the world state bit.
 * @param breakableHitContext The level actor, viewed as a hit context.
 * @param hitState The actor's state record.
 */
void Action_ResolveBreakableHit(void *breakableHitContext, ActorMotionState *hitState) {
    ResourceManagerState local;
    s8 factor;
    f32 scale;
    s32 destroy;
    s8 team;

    factor = ((BreakableContactRule *)(&((ActorDefinitionHeader *)((BreakableHitContext *) breakableHitContext)->descriptor)->flags))->damageScale;
    if (factor == -1) {
        return;
    }
    scale = factor * k_breakableDamageScale;
    if (((BreakableHitContext *)(breakableHitContext))->forced == 1) {
        destroy = 1;
    } else {
        team = hitState->ai.contactTeam;
        if (((BreakableHitContext *)(breakableHitContext))->teamIdFirst != team || ((BreakableHitContext *)(breakableHitContext))->teamIdSecond != team) {
            destroy = 0;
        } else if (hitState->ai.animationPlayed != 0 && !(((BreakableHitContext *)(breakableHitContext))->flags & 0x400)) {
            destroy = 1;
        } else if (((BreakableHitContext *)(breakableHitContext))->hitCount < 3 && (((BreakableHitContext *)(breakableHitContext))->flags & 0x400)) {
            destroy = ((BreakableHitContext *)(breakableHitContext))->flaggedHitCount
                * scale <= ((BreakableHitContext *)(breakableHitContext))->flaggedHitLimit;
        } else {
            destroy = ((BreakableHitContext *)(breakableHitContext))->hitCount * scale <= ((BreakableHitContext *)(breakableHitContext))->hitLimit;
        }
    }
    if (destroy) {
        local.active = 0;
        Events_DispatchCallback(breakableHitContext, breakableHitContext, 7, ((BreakableHitContext *)(breakableHitContext))->position, local);
        Rumble_SetActorStateBit(&g_world, breakableHitContext, 0);
    }
}

/**
 * Installs the state table and enter handler of an action object.
 * @behavior Stores `g_actionEnterDispatchTable` in `table` and `g_actionEnterRomEntry` in `enter`.
 * @param ownerActor Unused.
 * @param dispatchState State record that receives both.
 */
void Action_SetEnterHandler(void *ownerActor, Dest *dispatchState) {
    dispatchState->table = &g_actionEnterDispatchTable;
    dispatchState->enter = &g_actionEnterRomEntry;
}

/**
 * Toggles an action object according to its saved state bit.
 * @behavior Requests state 0 when the world state bit is set, otherwise state 1. Does not write the bit itself.
 * @param actor Actor to toggle.
 * @param requestContext The actor's state record.
 */
void Action_ToggleActorState(void *actor, void *requestContext) {
    s32 different = Rumble_TestActorStateBit(&g_world, actor) != 1;

    if (different == 0) {
        Actor_RequestActorState(actor, requestContext, 0);
    } else {
        Actor_RequestActorState(actor, requestContext, 1);
    }
}

/**
 * Runs the update callback of the actor's current state.
 * @behavior Calls `callbackOwner->ai.modeInfo->update(callbackContext, callbackOwner)` when both pointers are set.
 * @param callbackContext Actor passed to the callback.
 * @param callbackOwner State record whose current state entry holds the callback.
 */
void Action_InvokeOwnerCallback(void *callbackContext, ActorMotionState *callbackOwner) {
    InteractionModeInfo *obj = callbackOwner->ai.modeInfo;
    if (obj != 0) {
        void (*fn)(void *, void *) = obj->update;
        if (fn != 0) {
            ((void (*)(void *, ActorMotionState *))fn)(callbackContext, callbackOwner);
        }
    }
}

/**
 * Switches an object on, fires its links and cancels any pending state delay.
 * @behavior Sets the world state bit, dispatches links with event 0x4000, zeroes the state record's delay (`speed`)
 * and recycles the actor's particles. When `g_world.mode` is not 4 it also dispatches event 6 at the actor's
 * position and sets actor flag 0x08000000.
 * @param actor Level actor to switch on.
 * @param motionState The actor's state record.
 * @hazard Only `active` of the event parameter pair is initialized; `count` is passed with stack contents.
 */
void Action_ActivateActorAndClearMotion(void *actor, ActorMotionState *motionState) {
    ResourceManagerState local;
    Shared_World *flag;

    local.active = 0;
    flag = &g_world;
    Rumble_SetActorStateBit(flag, actor, 1);
    Link_DispatchActorLinks(actor, 0x4000, actor);
    motionState->ai.speed = 0;
    Fx_RecycleOwnerParticles(&g_gameSession.hud.actors, (s32)actor);
    if (flag->mode != 4) {
        Events_DispatchCallback(actor, actor, 6,
                      ((LevelActor *)actor)->position0, local);
        ((LevelActor *)actor)->flags |= 0x08000000;
    }
}

/**
 * Switches an object off and fires its deactivation links.
 * @behavior Clears the world state bit, dispatches links with event 0x8000 and recycles the actor's particles. When
 * `g_world.mode` is not 4 it also dispatches event 7 at the actor's position and sets actor flag 0x08000000.
 * @param breakableHitContext Level actor to switch off.
 * @hazard Only `active` of the event parameter pair is initialized; `count` is passed with stack contents.
 */
void Action_DeactivateBreakable(BreakableHitContext *breakableHitContext) {
    ResourceManagerState local;
    Shared_World *flag;

    local.active = 0;
    flag = &g_world;
    Rumble_SetActorStateBit(flag, breakableHitContext, 0);
    Link_DispatchActorLinks(breakableHitContext, 0x8000, breakableHitContext);
    Fx_RecycleOwnerParticles(&g_gameSession.hud.actors, (s32)breakableHitContext);
    if (flag->mode != 4) {
        Events_DispatchCallback(breakableHitContext, breakableHitContext, 7,
                      breakableHitContext->position, local);
        breakableHitContext->flags |= 0x08000000;
    }
}

/**
 * Requests the inactive state.
 * @behavior Calls Actor_RequestActorState with state 0.
 * @param actor Actor to change.
 * @param eventSource The actor's state record.
 */
void Action_RequestInactiveState(void *actor, void *eventSource) {
    Actor_RequestActorState(actor, eventSource, 0); }

/**
 * Sets the saved state bit of the actor a trigger targets.
 * @behavior Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 1.
 * @param trigger Trigger naming the target level and actor.
 * @hazard The level and actor indices are not range checked here.
 */
void Action_EnableTriggerActor(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 1);
}

/**
 * Requests the active state.
 * @behavior Calls Actor_RequestActorState with state 1.
 * @param actor Actor to change.
 * @param eventSource The actor's state record.
 */
void Action_RequestActiveState(void *actor, void *eventSource) {
    Actor_RequestActorState(actor, eventSource, 1); }

/**
 * Clears the saved state bit of the actor a trigger targets.
 * @behavior Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 0.
 * @param trigger Trigger naming the target level and actor.
 * @hazard The level and actor indices are not range checked here.
 */
void Action_DisableTriggerActor(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 0);
}


/**
 * Reports whether an actor's saved state bit is set.
 * @behavior Reads the bit with Rumble_TestActorStateBit on `g_world`.
 * @param actor Address of the level actor.
 * @return 1 when the bit is set, otherwise 0.
 */
int Action_IsActorStateActive(int actor) {
    return Rumble_TestActorStateBit(&g_world, actor) == 1;
}

/**
 * Raises the activation event of an actor and records it as on.
 * @behavior Dispatches event 6 at the actor's position with the actor as source and target, then sets its world
 * state bit.
 * @param actor Actor that was activated.
 * @hazard Only `active` of the event parameter pair is initialized; `count` is passed with stack contents.
 */
void Action_NotifyActorActivated(LevelActor *actor) {
    ResourceManagerState pair;

    pair.active = 0;
    Events_DispatchCallback(actor, actor, 6, actor->position0, pair);
    Rumble_SetActorStateBit(&g_world, actor, 1);
}

/**
 * Raises the deactivation event of an actor and records it as off.
 * @behavior Dispatches event 7 at the actor's position with the actor as source and target, then clears its world
 * state bit.
 * @param actor Actor that was deactivated.
 * @hazard Only `active` of the event parameter pair is initialized; `count` is passed with stack contents.
 */
void Action_NotifyActorDeactivated(LevelActor *actor) {
    ResourceManagerState pair;

    pair.active = 0;
    Events_DispatchCallback(actor, actor, 7, actor->position0, pair);
    Rumble_SetActorStateBit(&g_world, actor, 0);
}

/**
 * Lengthens or cancels the delay of the current state.
 * @behavior When `value` is 0 or greater than the state record's delay (`speed`, 0x64), stores `value` there; if
 * the old delay was 0 it first zeroes the state timer. A smaller nonzero value changes nothing.
 * @param ownerActor Unused.
 * @param object State record to change.
 * @param value New delay in state timer units; 0 cancels the delay.
 */
void Action_RaiseMotionSpeed(void *ownerActor, char *object, float value) {
    ActorMotionState *state = (void *)object;
    if (value == 0.0f || state->ai.speed < value) {
        if (state->ai.speed == 0.0f) {
            state->ai.modeTime = 0.0f;
        }
        state->ai.speed = value;
    }
}

/**
 * Tests whether the actor's current animation has reached a given fraction of its length.
 * @behavior Passes when `actor->forced` (the animation count at 0xE6) is 1. Otherwise both the current and next
 * animation (`teamIdFirst`, `teamIdSecond`) must equal `cell->motion.ai.contactTeam` (the state's chosen animation), and
 * then either `cell->motion.ai.animationPlayed` (finished cycles)
 * is nonzero with no blend running (flag 0x400), or the scaled frame count is not above the animation time (blend
 * frames against blend time while blending with fewer than 3 frames).
 * @param actor The level actor, viewed as a hit context.
 * @param cell The actor's state record, viewed at offsets 0xCA and 0xCB.
 * @param scale Fraction of the frame count to reach.
 * @return 1 when the test passes, otherwise 0.
 */
int Action_TestScaledTriggerRange(BreakableHitContext *actor, Cell *cell, float scale) {
    if (actor->forced == 1) {
        return 1;
    }
    if (actor->teamIdFirst == (signed char)cell->motion.ai.contactTeam && actor->teamIdSecond == (signed char)cell->motion.ai.contactTeam) {
        if (cell->motion.ai.animationPlayed != 0 && !(actor->flags & 0x400)) {
            return 1;
        }
        if (actor->hitCount < 3 && (actor->flags & 0x400)) {
            if (actor->flaggedHitCount * scale <= actor->flaggedHitLimit) {
                return 1;
            }
            return 0;
        }
        if (actor->hitCount * scale <= actor->hitLimit) {
            return 1;
        }
    }
    return 0;
}

#if defined(VERSION_US)
const char s_PolycolOshVerteText[8] = "oshVerte";
#endif
