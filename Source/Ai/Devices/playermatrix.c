#include "Ai/ai_functions.h"
#include "World/actor_motion_event.h"
#include "Game/builddirectionmatrix.h"
#include "Render/triggered_updatetriggeredmotion.h"
#include "Common/animationtriggerdefinition.h"
#include "types.h"
#include "Common/world.h"
#include "Engine/actor_state_bits.h"
#include "Render/playermatrix.h"
#include "Ai/Devices/Playermatrix/playermatrix.h"


/**
 * Builds an actor's model matrix from its pose, scale and position.
 * @behavior Composes roll from `state->pitch`, pitch from `state->yaw` and yaw from the actor's heading into the
 * actor's matrix, applies its scale, limits the actor's position vector to length 20000 (writing it back),
 * translates by it and swaps the up and forward axes.
 * @param object Actor whose matrix is written and whose position may be clamped.
 * @param state The actor's state record.
 */
void Device_BuildPlayerMatrix(void *object, void *state) {
    Player *player = object;
    ActorMotionState *motionState = state;
    f32 orientationMatrix[16];
    f32 *matrix;

    BuildRollMatrix(orientationMatrix, motionState->pitch);
    PitchMatrix(orientationMatrix, motionState->yaw);
    YawMatrix(orientationMatrix, player->heading);
    matrix = player->matrix;
    CopyMatrix(matrix, orientationMatrix);
    ScaleMatrixLocal(matrix, player->scale.x, player->scale.y, player->scale.z);
    Graphu64_LimitVectorLength(&player->pos.x, 20000.0f);
    TranslateMatrix(matrix, player->pos.x, player->pos.y, player->pos.z);
    SwapMatrixUpForward(matrix);
}

/**
 * Runs one frame of a triggered platform while its state bit is set.
 * @behavior With the bit clear, clears actor flags 0x10000 and 0x100 and returns. Otherwise sets flag 0x10000,
 * calls the current state's update callback, adds `progressScale * g_frameElapsedTime` to `progress`, runs
 * Triggered_UpdateTriggeredMotion and, unless `mode` is 4, Triggered_PositionPlatformRider.
 * @param mover Platform actor.
 * @param rider The actor's state record.
 * @hazard The definition pointer is not NULL checked.
 */
void PlayerMatrix_UpdateTriggeredMotion(Player *mover, ActorMotionState *rider) {
    ActorMotionResource *resource = mover->definition;
    CPlatformIntelligence *body = &resource->motion;

    if (Rumble_TestActorStateBit(&g_world, mover) == 0) {
        mover->actorParts[0].flags &= ~0x10000;
        mover->actorParts[0].flags &= ~0x100;
        return;
    }
    mover->actorParts[0].flags |= 0x10000;
    if (rider->ai.modeInfo != 0 && rider->ai.modeInfo->update != 0) {
        rider->ai.modeInfo->update(mover, rider);
    }
    rider->progress += body->progressScale * g_frameElapsedTime;
    Triggered_UpdateTriggeredMotion(mover, rider);
    if (rider->ai.mode != 4) {
        Triggered_PositionPlatformRider((void *)mover, (void *)rider);
    }
}

/**
 * Drops the open request of a mover whose definition does not keep it.
 * @behavior Clears bit 0x10000 of `*stateFlags` unless transition flag 0x40 is set.
 * @param actor Actor whose definition is read.
 * @param stateFlags First word of the actor's state record.
 */
void PlayerMatrix_ClearUnsupportedOpenFlag(void *actor, s32 *stateFlags) {
    if (!(((ActorMotionResource *)((LevelActor *)actor)->definition)->motion.transitionFlags & 0x40)) {
        *stateFlags &= 0xFFFEFFFF;
    }
}


/**
 * Starts a mover opening once its conditions have held for the open delay.
 * @behavior Conditions from the transition flags: 0x10 needs state flag 0x10000, 0x100 needs movement flag 0x40,
 * 0x400 needs that flag clear. When they hold and the state timer reaches `openThreshold`, requests state 1. When
 * they fail, zeroes the timer.
 * @param object Mover actor.
 * @param state The actor's state record.
 */
void PlayerMatrix_UpdateOpeningDelay(void *object, void *state) {
    Player *player = object;
    ActorMotionState *motionState = state;
    s32 transitionFlags;
    ActorMotionResource *resource;
    CPlatformIntelligence *motionDefinition;
    s32 transitionAllowed;
    s32 requiredStateFlag;

    resource = player->definition;
    motionDefinition = &resource->motion;
    transitionFlags = motionDefinition->transitionFlags;
    transitionAllowed = 1;
    if (transitionFlags & 0x10) {
        requiredStateFlag = motionState->ai.flags & 0x10000;
        transitionAllowed = (u32)0 < (u32)requiredStateFlag;
    }
    if ((transitionFlags & 0x100) && !(player->movementFlags & 0x40)) {
        transitionAllowed = 0;
    }
    if ((motionDefinition->transitionFlags & 0x400) && (player->movementFlags & 0x40)) {
        transitionAllowed = 0;
    }
    if (transitionAllowed != 0) {
        if (motionState->ai.modeTime >= motionDefinition->openThreshold) {
            Actor_RequestActorState(player, motionState, 1);
        }
    } else {
        motionState->ai.modeTime = 0.0f;
    }
}

/**
 * Fires a mover's open links and drops the open request unless the definition keeps it.
 * @behavior Dispatches links with event 0x10000, then clears bit 0x10000 of `*stateFlags` unless transition flag
 * 0x40 is set.
 * @param object Mover actor.
 * @param stateFlags First word of the actor's state record.
 */
void PlayerMatrix_DispatchOpenLinks(void *object, u32 *stateFlags) {
    Player *player = object;
    ActorMotionResource *resource;
    CPlatformIntelligence *motionDefinition;

    resource = player->definition;
    motionDefinition = &resource->motion;
    Link_DispatchActorLinks(player, 0x10000, player);
    if (!(motionDefinition->transitionFlags & 0x40)) {
        *stateFlags &= 0xFFFEFFFF;
    }
}

/**
 * Advances a mover's open fraction and switches it to the open state when complete.
 * @behavior Unless blocked (transition flag 0x10000 with movement flag 0x40 set, 0x4000 with it clear, or movement
 * flag 8), adds `g_frameElapsedTime / transitionTime` to `speed`. Requests state 2 once `speed` reaches
 * `k_motionOpenCompletionSpeed`. The value is not clamped.
 * @param object Mover actor.
 * @param state The actor's state record.
 * @hazard `transitionTime` is not checked for 0.
 */
void PlayerMatrix_AdvanceOpening(void *object, void *state) {
    Player *player = object;
    ActorMotionState *motionState = state;
    ActorMotionResource *resource;
    CPlatformIntelligence *motionDefinition;
    s32 transitionFlags;
    s32 progressAllowed;

    resource = player->definition;
    motionDefinition = &resource->motion;
    transitionFlags = motionDefinition->transitionFlags;
    progressAllowed = 1;
    if (transitionFlags & 0x10000) {
        progressAllowed = (u32)(player->movementFlags & 0x40) < (u32)progressAllowed;
    }
    if ((transitionFlags & 0x4000) && !(player->movementFlags & 0x40)) {
        progressAllowed = 0;
    }
    if (player->movementFlags & 8) {
        progressAllowed = 0;
    }
    if (progressAllowed != 0) {
        motionState->ai.speed = motionState->ai.speed + (g_frameElapsedTime / motionDefinition->transitionTime);
    }
    if (motionState->ai.speed >= k_motionOpenCompletionSpeed) {
        Actor_RequestActorState(player, motionState, 2);
    }
}

/**
 * Drops the close request of a mover whose definition does not keep it.
 * @behavior Clears bit 0x20000 of `*stateFlags` unless transition flag 0x80 is set.
 * @param actor Actor whose definition is read.
 * @param stateFlags First word of the actor's state record.
 */
void PlayerMatrix_ClearUnsupportedCloseFlag(void *actor, s32 *stateFlags) {
    if (!(((ActorMotionResource *)((LevelActor *)actor)->definition)->motion.transitionFlags & 0x80)) {
        *stateFlags &= 0xFFFDFFFF;
    }
}

/**
 * Starts a mover closing once its conditions have held for the close delay.
 * @behavior Conditions from the transition flags: 0x20 needs state flag 0x20000, 0x200 needs movement flag 0x40,
 * 0x800 needs that flag clear. When they hold and the state timer reaches `closeThreshold`, requests state 3. When
 * they fail, zeroes the timer.
 * @param object Mover actor.
 * @param state The actor's state record.
 */
void PlayerMatrix_UpdateClosingDelay(void *object, void *state) {
    Player *player = object;
    ActorMotionState *motionState = state;
    s32 transitionFlags;
    ActorMotionResource *resource;
    CPlatformIntelligence *motionDefinition;
    s32 transitionAllowed;
    s32 requiredCloseFlag;

    resource = player->definition;
    motionDefinition = &resource->motion;
    transitionFlags = motionDefinition->transitionFlags;
    transitionAllowed = 1;
    if (transitionFlags & 0x20) {
        requiredCloseFlag = motionState->ai.flags & 0x20000;
        transitionAllowed = (u32)0 < (u32)requiredCloseFlag;
    }
    if ((transitionFlags & 0x200) && !(player->movementFlags & 0x40)) {
        transitionAllowed = 0;
    }
    if ((motionDefinition->transitionFlags & 0x800) && (player->movementFlags & 0x40)) {
        transitionAllowed = 0;
    }
    if (transitionAllowed != 0) {
        if (motionState->ai.modeTime >= motionDefinition->closeThreshold) {
            Actor_RequestActorState(player, motionState, 3);
        }
    } else {
        motionState->ai.modeTime = 0.0f;
    }
}

/**
 * Fires a mover's close links and drops the close request unless the definition keeps it.
 * @behavior Dispatches links with event 0x20000, then clears bit 0x20000 of `*stateFlags` unless transition flag
 * 0x80 is set.
 * @param object Mover actor.
 * @param stateFlags First word of the actor's state record.
 */
void PlayerMatrix_DispatchCloseLinks(void *object, u32 *stateFlags) {
    Player *player = object;
    ActorMotionResource *resource;
    CPlatformIntelligence *motionDefinition;

    resource = player->definition;
    motionDefinition = &resource->motion;
    Link_DispatchActorLinks(player, 0x20000, player);
    if (!(motionDefinition->transitionFlags & 0x80)) {
        *stateFlags &= 0xFFFDFFFF;
    }
}

/**
 * Lowers a mover's open fraction and returns it to the rest state when closed.
 * @behavior Unless blocked (transition flag 0x20000 with movement flag 0x40 set, 0x8000 with it clear, or movement
 * flag 8), subtracts `g_frameElapsedTime / transitionTime` from `speed`. Requests state 0 once `speed` is 0 or
 * less. The value is not clamped.
 * @param object Mover actor.
 * @param state The actor's state record.
 * @hazard `transitionTime` is not checked for 0.
 */
void PlayerMatrix_AdvanceClosing(void *object, void *state) {
    Player *player = object;
    ActorMotionState *motionState = state;
    ActorMotionResource *resource;
    CPlatformIntelligence *motionDefinition;
    s32 transitionFlags;
    s32 progressAllowed;

    resource = player->definition;
    motionDefinition = &resource->motion;
    transitionFlags = motionDefinition->transitionFlags;
    progressAllowed = 1;
    if (transitionFlags & 0x20000) {
        progressAllowed = (u32)(player->movementFlags & 0x40) < (u32)progressAllowed;
    }
    if ((transitionFlags & 0x8000) && !(player->movementFlags & 0x40)) {
        progressAllowed = 0;
    }
    if (player->movementFlags & 8) {
        progressAllowed = 0;
    }
    if (progressAllowed != 0) {
        motionState->ai.speed = motionState->ai.speed - (g_frameElapsedTime / motionDefinition->transitionTime);
    }
    if (motionState->ai.speed <= 0.0f) {
        Actor_RequestActorState(player, motionState, 0);
    }
}

/**
 * Asks a mover to open.
 * @behavior Sets actor flags 0x2100, sets request bit 0x10000 in the state record and requests state 1.
 * @param actor Mover actor.
 * @param motionFlags The actor's state record, whose first word holds the request bits.
 */
void PlayerMatrix_RequestOpen(struct Shared_Actor *actor, int *motionFlags) {
    actor->weaponFlags |= 0x2100;
    *motionFlags |= 0x10000;
    Actor_RequestActorState(actor, motionFlags, 1);
}

/**
 * Asks a mover to close.
 * @behavior Sets actor flags 0x2100, sets request bit 0x20000 in the state record and requests state 3.
 * @param actor Mover actor.
 * @param motionFlags The actor's state record, whose first word holds the request bits.
 */
void PlayerMatrix_RequestClose(struct Shared_Actor *actor, int *motionFlags) {
    actor->weaponFlags |= 0x2100;
    *motionFlags |= 0x20000;
    Actor_RequestActorState(actor, motionFlags, 3);
}

/**
 * Switches a mover on.
 * @behavior Sets the actor's world state bit and actor flag 0x100.
 * @param actor Mover actor.
 */
void PlayerMatrix_ActivateMotion(struct Shared_Actor *actor) {
    Rumble_SetActorStateBit(&g_world, actor, 1);
    actor->weaponFlags |= 0x100;
}

/**
 * Sets the saved state bit of the actor an event targets.
 * @behavior Calls Scene_SetLevelActorStateBit with level `id`, actor index `key` and value 1.
 * @param event Actor motion event naming the target.
 * @hazard The level and actor indices are not range checked here.
 */
void PlayerMatrix_EnableEventActor(void *event) {
    struct Trigger *actorMotionEvent = event;
    Scene_SetLevelActorStateBit(&g_world, actorMotionEvent->owner, actorMotionEvent->actor, 1);
}

/**
 * Switches a mover off.
 * @behavior Clears the actor's world state bit and actor flag 0x100.
 * @param actor Mover actor.
 */
void PlayerMatrix_DeactivateMotion(struct Shared_Actor *actor) {
    Rumble_SetActorStateBit(&g_world, actor, 0);
    actor->weaponFlags &= ~0x100;
}

/**
 * Clears the saved state bit of the actor an event targets.
 * @behavior Calls Scene_SetLevelActorStateBit with level `id`, actor index `key` and value 0.
 * @param event Actor motion event naming the target.
 * @hazard The level and actor indices are not range checked here.
 */
void PlayerMatrix_DisableEventActor(void *event) {
    struct Trigger *actorMotionEvent = event;
    Scene_SetLevelActorStateBit(&g_world, actorMotionEvent->owner, actorMotionEvent->actor, 0);
}

/**
 * Sets an actor's presence flags.
 * @behavior Sets actor flags 0x2100.
 * @param object Actor to change.
 */
void PlayerMatrix_EnableCollisionFlags(void *object) {
    Player *player = object;
    player->actorParts[0].flags |= 0x2100;
}

/**
 * Records an open request and restarts the open timer without changing state.
 * @behavior Sets state flag 0x10000 and actor flags 0x2100 and zeroes `openTimer`.
 * @param actor Mover actor.
 * @param motionState The actor's state record.
 */
void PlayerMatrix_MarkOpenAndResetTimer(LevelActor *actor, ActorMotionState *motionState) {
    motionState->ai.flags = (s32) (motionState->ai.flags | 0x10000);
    actor->flags = (s32) (actor->flags | 0x2100);
    motionState->openTimer = 0;
}

/**
 * Records a close request without changing state.
 * @behavior Sets bit 0x20000 of `*flags` and actor flags 0x2100.
 * @param object Mover actor.
 * @param flags First word of the actor's state record.
 */
void PlayerMatrix_MarkCloseRequested(char *object, unsigned int *flags) {
    Player *actor = (void *)object;
    *flags |= 0x20000;
    actor->actorParts[0].flags |= 0x2100;
}


/**
 * Clears actor flag 0x2000.
 * @behavior Clears only that bit of the actor's flags word.
 * @param player Actor to change.
 * @return The updated flags word.
 */
s32 PlayerMatrix_ClearCollisionBit(void *player) {
    Player *actor = player;
    s32 updatedFlags;

    updatedFlags = actor->actorParts[0].flags & ~0x2000;
    actor->actorParts[0].flags = updatedFlags;
    return updatedFlags;
}

#if defined(VERSION_EU_X)
/* Zero word ending PlayerMatrix_ClearCollisionBit's object; no instruction reads it. */
unsigned int g_playerMatrixClearCollisionBitZeroTail[1] = {
    0x00000000,
};
#endif

#if defined(VERSION_US_REV1)
RestBytes4 g_playerMatrixClearCollisionBitZeroTailUsRevision = {
    { 0, 0, 0, 0 },
};
#endif
