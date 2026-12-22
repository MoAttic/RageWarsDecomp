#include "Ai/ai_functions.h"
#include "World/actor_motion_event.h"
#include "Game/builddirectionmatrix.h"
#include "Render/triggered_updatetriggeredmotion.h"
#include "Engine/rumble_setactorstatebit.h"

s32 Rumble_TestActorStateBit(void *, void *);


/**
 * Builds the player's matrix from the roll, pitch and yaw, scales it by the player's scale, translates it to the position and swaps the up and forward axes.
 * @param object Player whose matrix is built.
 * @param state Motion state with the pitch and yaw.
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
 * Advances a triggered mover while its world state bit is set, running its step hook and motion update and positioning its rider.
 * @param mover Player moved by the motion.
 * @param rider Motion state with the hooks and progress.
 */
void PlayerMatrix_UpdateTriggeredMotion(Player *mover, ActorMotionState *rider) {
    ActorMotionResource *resource = mover->definition;
    ActorMotionDefinition *body = &resource->motion;

    if (Rumble_TestActorStateBit(&g_world, mover) == 0) {
        mover->weaponFlags &= ~0x10000;
        mover->weaponFlags &= ~0x100;
        return;
    }
    mover->weaponFlags |= 0x10000;
    if (rider->hooks != 0 && rider->hooks->onStep != 0) {
        rider->hooks->onStep(mover, rider);
    }
    rider->progress += body->progressScale * g_frameElapsedTime;
    Triggered_UpdateTriggeredMotion(mover, rider);
    if (rider->mode != 4) {
        Triggered_PositionPlatformRider((void *)mover, (void *)rider);
    }
}

/**
 * Clears flag 0x10000 of the state word unless the actor's motion supports the open flag 0x40.
 * @param actor Level actor whose definition is read.
 * @param stateFlags State flag word to change.
 */
void PlayerMatrix_ClearUnsupportedOpenFlag(void *actor, s32 *stateFlags) {
    if (!(((ActorMotionResource *)((LevelActor *)actor)->definition)->motion.transitionFlags & 0x40)) {
        *stateFlags &= 0xFFFEFFFF;
    }
}


/**
 * Requests the open state once the timer passes the open threshold and the transition flags allow it, otherwise resets the timer.
 * @param object Player whose definition and movement flags are read.
 * @param state Motion state with the timer and flags.
 */
void PlayerMatrix_UpdateOpeningDelay(void *object, void *state) {
    Player *player = object;
    ActorMotionState *motionState = state;
    s32 transitionFlags;
    ActorMotionResource *resource;
    ActorMotionDefinition *motionDefinition;
    s32 transitionAllowed;
    s32 requiredStateFlag;

    resource = player->definition;
    motionDefinition = &resource->motion;
    transitionFlags = motionDefinition->transitionFlags;
    transitionAllowed = 1;
    if (transitionFlags & 0x10) {
        requiredStateFlag = motionState->flags & 0x10000;
        transitionAllowed = (u32)0 < (u32)requiredStateFlag;
    }
    if ((transitionFlags & 0x100) && !(player->movementFlags & 0x40)) {
        transitionAllowed = 0;
    }
    if ((motionDefinition->transitionFlags & 0x400) && (player->movementFlags & 0x40)) {
        transitionAllowed = 0;
    }
    if (transitionAllowed != 0) {
        if (motionState->timer >= motionDefinition->openThreshold) {
            Actor_RequestActorState(player, motionState, 1);
        }
    } else {
        motionState->timer = 0.0f;
    }
}

/**
 * Dispatches the open links of the player and clears flag 0x10000 of the state unless the motion supports it.
 * @param object Player whose definition is read.
 * @param stateFlags State flag word to change.
 */
void PlayerMatrix_DispatchOpenLinks(void *object, u32 *stateFlags) {
    Player *player = object;
    ActorMotionResource *resource;
    ActorMotionDefinition *motionDefinition;

    resource = player->definition;
    motionDefinition = &resource->motion;
    Link_DispatchActorLinks(player, 0x10000, player);
    if (!(motionDefinition->transitionFlags & 0x40)) {
        *stateFlags &= 0xFFFEFFFF;
    }
}

/**
 * Advances the opening speed by the frame time over the transition time when allowed and requests state 2 when it is complete.
 * @param object Player whose definition and movement flags are read.
 * @param state Motion state whose speed is advanced.
 */
void PlayerMatrix_AdvanceOpening(void *object, void *state) {
    Player *player = object;
    ActorMotionState *motionState = state;
    ActorMotionResource *resource;
    ActorMotionDefinition *motionDefinition;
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
        motionState->speed = motionState->speed + (g_frameElapsedTime / motionDefinition->transitionTime);
    }
    if (motionState->speed >= k_motionOpenCompletionSpeed) {
        Actor_RequestActorState(player, motionState, 2);
    }
}

/**
 * Clears flag 0x20000 of the state word unless the actor's motion supports the close flag 0x80.
 * @param actor Level actor whose definition is read.
 * @param stateFlags State flag word to change.
 */
void PlayerMatrix_ClearUnsupportedCloseFlag(void *actor, s32 *stateFlags) {
    if (!(((ActorMotionResource *)((LevelActor *)actor)->definition)->motion.transitionFlags & 0x80)) {
        *stateFlags &= 0xFFFDFFFF;
    }
}

/**
 * Requests the close state once the timer passes the close threshold and the transition flags allow it, otherwise resets the timer.
 * @param object Player whose definition and movement flags are read.
 * @param state Motion state with the timer and flags.
 */
void PlayerMatrix_UpdateClosingDelay(void *object, void *state) {
    Player *player = object;
    ActorMotionState *motionState = state;
    s32 transitionFlags;
    ActorMotionResource *resource;
    ActorMotionDefinition *motionDefinition;
    s32 transitionAllowed;
    s32 requiredCloseFlag;

    resource = player->definition;
    motionDefinition = &resource->motion;
    transitionFlags = motionDefinition->transitionFlags;
    transitionAllowed = 1;
    if (transitionFlags & 0x20) {
        requiredCloseFlag = motionState->flags & 0x20000;
        transitionAllowed = (u32)0 < (u32)requiredCloseFlag;
    }
    if ((transitionFlags & 0x200) && !(player->movementFlags & 0x40)) {
        transitionAllowed = 0;
    }
    if ((motionDefinition->transitionFlags & 0x800) && (player->movementFlags & 0x40)) {
        transitionAllowed = 0;
    }
    if (transitionAllowed != 0) {
        if (motionState->timer >= motionDefinition->closeThreshold) {
            Actor_RequestActorState(player, motionState, 3);
        }
    } else {
        motionState->timer = 0.0f;
    }
}

/**
 * Dispatches the close links of the player and clears flag 0x20000 of the state unless the motion supports it.
 * @param object Player whose definition is read.
 * @param stateFlags State flag word to change.
 */
void PlayerMatrix_DispatchCloseLinks(void *object, u32 *stateFlags) {
    Player *player = object;
    ActorMotionResource *resource;
    ActorMotionDefinition *motionDefinition;

    resource = player->definition;
    motionDefinition = &resource->motion;
    Link_DispatchActorLinks(player, 0x20000, player);
    if (!(motionDefinition->transitionFlags & 0x80)) {
        *stateFlags &= 0xFFFDFFFF;
    }
}

/**
 * Lowers the closing speed by the frame time over the transition time when allowed and requests state 0 when it reaches zero.
 * @param object Player whose definition and movement flags are read.
 * @param state Motion state whose speed is lowered.
 */
void PlayerMatrix_AdvanceClosing(void *object, void *state) {
    Player *player = object;
    ActorMotionState *motionState = state;
    ActorMotionResource *resource;
    ActorMotionDefinition *motionDefinition;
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
        motionState->speed = motionState->speed - (g_frameElapsedTime / motionDefinition->transitionTime);
    }
    if (motionState->speed <= 0.0f) {
        Actor_RequestActorState(player, motionState, 0);
    }
}

/**
 * Sets the collision flags and the open request flag and requests state 1.
 * @param actor Actor to open.
 * @param motionFlags Motion flag word that receives the open request.
 */
void PlayerMatrix_RequestOpen(struct Shared_Actor *actor, int *motionFlags) {
    actor->weaponFlags |= 0x2100;
    *motionFlags |= 0x10000;
    Actor_RequestActorState(actor, motionFlags, 1);
}

/**
 * Sets the collision flags and the close request flag and requests state 3.
 * @param actor Actor to close.
 * @param motionFlags Motion flag word that receives the close request.
 */
void PlayerMatrix_RequestClose(struct Shared_Actor *actor, int *motionFlags) {
    actor->weaponFlags |= 0x2100;
    *motionFlags |= 0x20000;
    Actor_RequestActorState(actor, motionFlags, 3);
}

/**
 * Sets the actor's world state bit and flag 0x100.
 * @param actor Actor to activate.
 */
void PlayerMatrix_ActivateMotion(struct Shared_Actor *actor) {
    Rumble_SetActorStateBit(&g_world, actor, 1);
    actor->weaponFlags |= 0x100;
}

/**
 * Sets the world state bit of the event's actor.
 * @param event Actor motion event with the id and key.
 */
void PlayerMatrix_EnableEventActor(void *event) {
    ActorMotionEvent *actorMotionEvent = event;
    Scene_SetLevelActorStateBit(&g_world, actorMotionEvent->id, actorMotionEvent->key, 1);
}

/**
 * Clears the actor's world state bit and flag 0x100.
 * @param actor Actor to deactivate.
 */
void PlayerMatrix_DeactivateMotion(struct Shared_Actor *actor) {
    Rumble_SetActorStateBit(&g_world, actor, 0);
    actor->weaponFlags &= ~0x100;
}

/**
 * Clears the world state bit of the event's actor.
 * @param event Actor motion event with the id and key.
 */
void PlayerMatrix_DisableEventActor(void *event) {
    ActorMotionEvent *actorMotionEvent = event;
    Scene_SetLevelActorStateBit(&g_world, actorMotionEvent->id, actorMotionEvent->key, 0);
}

/**
 * Sets the matrix state flags 0x2100 of the player.
 * @param object Player to change.
 */
void PlayerMatrix_EnableCollisionFlags(void *object) {
    Player *player = object;
    player->weaponFlags |= 0x2100;
}

/**
 * Sets the open flag of the motion state and the collision flags of the actor and resets the open timer.
 * @param actor Level actor whose flags are set.
 * @param motionState Motion state whose flag is set and timer reset.
 */
void PlayerMatrix_MarkOpenAndResetTimer(LevelActor *actor, ActorMotionState *motionState) {
    motionState->flags = (s32) (motionState->flags | 0x10000);
    actor->flags = (s32) (actor->flags | 0x2100);
    motionState->openTimer = 0;
}

/**
 * Sets the close request flag in the word and the collision flags of the actor.
 * @param object Player to change.
 * @param flags Flag word that receives the close request.
 */
void PlayerMatrix_MarkCloseRequested(char *object, unsigned int *flags) {
    Player *actor = (void *)object;
    *flags |= 0x20000;
    actor->weaponFlags |= 0x2100;
}


/**
 * Clears the collision flag 0x2000 of the player.
 * @param player Player to change.
 * @return The updated weapon flags.
 */
s32 PlayerMatrix_ClearCollisionBit(void *player) {
    Player *actor = player;
    s32 updatedFlags;

    updatedFlags = actor->weaponFlags & ~0x2000;
    actor->weaponFlags = updatedFlags;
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
