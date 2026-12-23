#include "Ai/Devices/Actionhit/actionhit.h"
#include "Common/game_session.h"
#include "Common/shared_voidcallback.h"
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
 * Applies the descriptor hit rule to a breakable, raising the hit event when the scaled count allows, then updates the contact response timer.
 * @param ctx Breakable hit context with the descriptor, hit counts and limits.
 * @param hit Motion state with the contact team, speed and timer.
 * @behavior A breakable object reacts to hits by its rule, raising its hit event when enough hits land.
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
            team = hit->contactTeam;
            if (ctx->teamIdFirst != team || ctx->teamIdSecond != team) {
                triggerResponse = 0;
            } else if (hit->actionPending != 0 && !(ctx->flags & 0x400)) {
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
    if ((rule->flags & 1) && hit->actionPending != 0) {
        f32 timeLimit = rule->limit;
        if (timeLimit == 0.0f || hit->speed < timeLimit) {
            if (hit->speed == 0.0f) {
                hit->timer = 0.0f;
            }
            hit->speed = timeLimit;
        }
    }
    if (hit->speed != 0.0f && hit->speed <= hit->timer) {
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
 * Destroys a breakable after a hit when it is forced or the scaled hit count reaches its limit for the hit's team, raising event 7.
 * @param breakableHitContext Breakable hit context with the descriptor, hit counts and limits.
 * @param hitState Hit state with the team and active flag.
 * @behavior A breakable object is destroyed once forced or once enough hits land.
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
        team = hitState->contactTeam;
        if (((BreakableHitContext *)(breakableHitContext))->teamIdFirst != team || ((BreakableHitContext *)(breakableHitContext))->teamIdSecond != team) {
            destroy = 0;
        } else if (hitState->actionPending != 0 && !(((BreakableHitContext *)(breakableHitContext))->flags & 0x400)) {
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
 * Installs the action enter dispatch table and enter entry in the dispatch state.
 * @param ownerActor Owner actor, unused.
 * @param dispatchState Dispatch state that receives the table and enter handler.
 * @behavior An action actor gets its enter handlers, so it reacts when it enters a state.
 */
void Action_SetEnterHandler(void *ownerActor, Dest *dispatchState) {
    dispatchState->table = &g_actionEnterDispatchTable;
    dispatchState->enter = &g_actionEnterRomEntry;
}

/**
 * Requests actor state 0 when its world state bit is set, otherwise state 1.
 * @param actor Actor to toggle.
 * @param requestContext State controller passed to the state request.
 * @behavior An actor that is on switches off, and one that is off switches on.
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
 * Calls the owner hook's callback when one is set.
 * @param callbackContext Context passed to the callback.
 * @param callbackOwner Callback owner holding the hook.
 * @behavior An owner with a callback gets it called, and an owner without one is unaffected.
 */
void Action_InvokeOwnerCallback(void *callbackContext, Shared_CallbackOwner *callbackOwner) {
    Shared_CallbackHook *obj = callbackOwner->hook;
    if (obj != 0) {
        Shared_VoidCallback fn = obj->callback;
        if (fn != 0) {
            ((void (*)(void *, Shared_CallbackOwner *))fn)(callbackContext, callbackOwner);
        }
    }
}

/**
 * Sets the actor's world state bit, dispatches its links, clears its motion speed and recycles its particles.
 * @param actor Actor to activate.
 * @param motionState Motion state whose speed is cleared.
 * @behavior An actor switches on, tells its links, stops moving and releases its particles.
 */
void Action_ActivateActorAndClearMotion(void *actor, ActorMotionState *motionState) {
    ResourceManagerState local;
    Shared_World *flag;

    local.active = 0;
    flag = &g_world;
    Rumble_SetActorStateBit(flag, actor, 1);
    Link_DispatchActorLinks(actor, 0x4000, actor);
    motionState->speed = 0;
    Fx_RecycleOwnerParticles(&g_gameSession.hud.actors, (s32)actor);
    if (flag->mode != 4) {
        Events_DispatchCallback(actor, actor, 6,
                      ((LevelActor *)actor)->position0, local);
        ((LevelActor *)actor)->flags |= 0x08000000;
    }
}

/**
 * Clears the breakable's world state bit, dispatches its deactivation links and recycles its particles.
 * @param breakableHitContext Breakable to deactivate.
 * @behavior A breakable switches off, tells its links and releases its particles.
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
 * Requests actor state 0.
 * @param actor Actor to change.
 * @param eventSource State controller passed to the state request.
 * @behavior The actor is asked to switch off.
 */
void Action_RequestInactiveState(void *actor, void *eventSource) {
    Actor_RequestActorState(actor, eventSource, 0); }

/**
 * Sets the world state bit of the trigger's actor.
 * @param trigger Trigger with the owner and actor.
 * @behavior The actor the trigger controls is switched on.
 */
void Action_EnableTriggerActor(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 1);
}

/**
 * Requests actor state 1.
 * @param actor Actor to change.
 * @param eventSource State controller passed to the state request.
 * @behavior The actor is asked to switch on.
 */
void Action_RequestActiveState(void *actor, void *eventSource) {
    Actor_RequestActorState(actor, eventSource, 1); }

/**
 * Clears the world state bit of the trigger's actor.
 * @param trigger Trigger with the owner and actor.
 * @behavior The actor the trigger controls is switched off.
 */
void Action_DisableTriggerActor(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 0);
}


/**
 * Reports whether the actor's world state bit is set.
 * @param actor Actor to test.
 * @return 1 when the bit is set, otherwise 0.
 * @behavior A nonzero result means the actor is switched on in the world.
 */
int Action_IsActorStateActive(int actor) {
    return Rumble_TestActorStateBit(&g_world, actor) == 1;
}

/**
 * Raises event 6 at the actor's position and sets its world state bit.
 * @param actor Actor that was activated.
 * @behavior Switching an actor on raises an event where it stands, and the actor counts as on.
 */
void Action_NotifyActorActivated(LevelActor *actor) {
    ResourceManagerState pair;

    pair.active = 0;
    Events_DispatchCallback(actor, actor, 6, actor->position0, pair);
    Rumble_SetActorStateBit(&g_world, actor, 1);
}

/**
 * Raises event 7 at the actor's position and clears its world state bit.
 * @param actor Actor that was deactivated.
 * @behavior Switching an actor off raises an event where it stands, and the actor counts as off.
 */
void Action_NotifyActorDeactivated(LevelActor *actor) {
    ResourceManagerState pair;

    pair.active = 0;
    Events_DispatchCallback(actor, actor, 7, actor->position0, pair);
    Rumble_SetActorStateBit(&g_world, actor, 0);
}

/**
 * Raises the motion speed to the value, restarting the timer from rest, when the value is zero or higher than the speed.
 * @param ownerActor Owner actor, unused.
 * @param object Motion state to change.
 * @param value Speed to apply.
 * @behavior The actor's motion speed rises to the given value, restarting from rest when needed.
 */
void Action_RaiseMotionSpeed(void *ownerActor, char *object, float value) {
    ActorMotionState *state = (void *)object;
    if (value == 0.0f || state->speed < value) {
        if (state->speed == 0.0f) {
            state->timer = 0.0f;
        }
        state->speed = value;
    }
}

/** Report whether the actor on the given cell is within the scaled trigger distance. */


/**
 * Reports whether the actor on the cell is within the scaled trigger range.
 * @param actor Trigger range view with the levels and ranges.
 * @param cell Cell with the position and open flag.
 * @param scale Scale applied to the level values.
 * @return 1 when in range, otherwise 0.
 * @behavior A nonzero result means the actor is close enough to set off the trigger at the given range scale.
 */
int Action_TestScaledTriggerRange(BreakableHitContext *actor, Cell *cell, float scale) {
    if (actor->forced == 1) {
        return 1;
    }
    if (actor->teamIdFirst == (signed char)cell->pos && actor->teamIdSecond == (signed char)cell->pos) {
        if (cell->open != 0 && !(actor->flags & 0x400)) {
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
