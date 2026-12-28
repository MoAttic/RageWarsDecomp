#include "Common/packed_callback_symbols.h"
#include "Common/rec.h"
#include "Common/listheader.h"
#include "Render/movingai.h"
#include "Ai/Player/player_getammocapacity.h"
#include "Particle/ghot_dispatchattachmenteffects_data.h"
#include "Common/animationtriggerdefinition.h"
#include "Common/results.h"
#include "types.h"
#include "Common/world.h"
#include "Engine/actor_state_bits.h"
#include "Gobjinst/gobjinst_buildactortransform.h"
#include "Engine/Animpool/animpool_spawnsceneeffect.h"
#include "Engine/session.h"
#include "Menu/pak_load.h"
#include "Ai/Enemies/turretai.h"
#include "Ai/ai_functions.h"
#include "Common/model_render.h"
#include "Engine/gregion.h"
#include "Gobjinst/gobjinst_requestanimatedmodelvariant.h"
#include "Playerai/playerai__playerai.h"
#include "Track/track_drawtrackoverlay.h"
#include "Ai/Devices/Movingai/movingai.h"
#include "Gobjinst/player_drawtintedplayer_data.h"
#include "Rsp/random_direction_and_affine_math.h"

/**
 * Picks the random wait before a triggered spawner next fires.
 * @behavior Stores a random value between the definition's `intervalMinimum` and `intervalMaximum` in the state delay
 * (`speed`). When `g_gameSettings.local` is nonzero and the session option `sessionOptionResetMode` is `n >= 3`,
 * replaces it with `delay * k_triggerDelayPercentScale * (100 - (n - 2) * 25)`.
 * @param levelActor Actor whose definition is read.
 * @param actorMotionState The actor's state record.
 * @hazard An option value above 6 makes the percentage negative, and 2^32 is then added to it; 6 gives a delay
 * of 0.
 */
void MovingAI_ChooseTriggerDelay(void *levelActor, void *actorMotionState) {
    LevelActor *actor = levelActor;
    ActorMotionState *motion = actorMotionState;
    ActorActionDescriptor *resource;
    SpawnDefinition *base;
    Shared_Game *game;
    f32 result;
    s32 count;
    s32 delayPercent;
    f64 unsignedDelayPercent;
    f32 scaled;

    resource = (void *)actor->definition;
    base = &resource->info;
    result = Graphu64_RandomBetween(base->intervalMinimum, base->intervalMaximum);
    motion->ai.speed = result;
    game = &g_gameSettings;
    if (game->local != 0) {
        count = ((Shared_MenuData *)((char *)game - offsetof(Shared_MenuData, game)))->sessionOptionResetMode;
        if ((u32) count >= 3) {
            count -= 2;
            scaled = result * k_triggerDelayPercentScale;
            delayPercent = 100 - count * 25;
            unsignedDelayPercent = (f64) delayPercent;
            if (delayPercent < 0) {
                unsignedDelayPercent += (4294967296.0);
            }
            motion->ai.speed = scaled * (f32) unsignedDelayPercent;
        }
    }
}

/**
 * Fires a triggered spawner once its wait has elapsed and it is allowed to spawn.
 * @behavior Zeroes the state timer and returns when the generator `kind` is 0 and either id field is -1,
 * when the live spawn count (`motionState->animation`) equals the definition's `maxActive` limit, or when
 * definition flag 2 and actor flag 0x200 are both set. Returns without touching the timer when definition flag 1
 * is clear and `remainingCount` is not above 0. Otherwise requests state 1 once the timer reaches the delay
 * (`speed`).
 * @param actor Actor whose definition and flags are read.
 * @param motionState The actor's state record.
 */
void MovingAI_UpdateTriggerDelay(LevelActor *actor, ActorMotionState *motionState) {
    ActorActionDescriptor *definition;
    SpawnDefinition *triggerDefinition;
    s32 flags;
    s32 interactionGuard;

    definition = (void *)actor->definition;
    triggerDefinition = &definition->info;
    if (triggerDefinition->kind == 0) {
        if (triggerDefinition->id == -1) {
            motionState->ai.modeTime = 0.0f;
            return;
        }
        if (triggerDefinition->selector == -1) {
            motionState->ai.modeTime = 0.0f;
            return;
        }
    }
    if (motionState->animation == triggerDefinition->maxActive) {
        motionState->ai.modeTime = 0.0f;
        return;
    }
    flags = triggerDefinition->flags;
    if (!(flags & 1)) {
        if (motionState->remainingCount <= 0) {
            return;
        }
    }
    interactionGuard = flags & 2;
    if (interactionGuard != 0) {
        if (actor->flags & 0x200) {
            motionState->ai.modeTime = 0.0f;
            return;
        }
    }
    if (motionState->ai.modeTime >= motionState->ai.speed) {
        Actor_RequestActorState(actor, motionState, 1);
    }
}

/**
 * Returns an actor to state 0 once an animation cycle of its current state has finished.
 * @behavior Requests state 0 when the byte at offset 0xCB (`eventEnabled`, the finished cycle count) is nonzero.
 * @param actor Actor to change.
 * @param eventSource The actor's state record.
 */
void MovingAI_RequestInactiveOnEvent(void *actor, struct WeaponEventSource *eventSource) {
    if (eventSource->eventEnabled != 0) {
        Actor_RequestActorState(actor, eventSource, 0);
    }
}

/**
 * Reports whether an actor's saved state bit is set.
 * @behavior Reads the bit with Rumble_TestActorStateBit on `g_world`.
 * @param actor Address of the level actor.
 * @return 1 when the bit is set, otherwise 0.
 */
int MovingAI_IsActorStateActive(int actor) {
    return Rumble_TestActorStateBit(&g_world, actor) == 1;
}

/**
 * Sets an actor's saved state bit.
 * @behavior Calls Rumble_SetActorStateBit on `g_world` with value 1.
 * @param actor Level actor to mark.
 */
void MovingAI_SetActorStateActive(void *actor) {
    Rumble_SetActorStateBit(&g_world, actor, 1);
}


/* Spawns effect kind at an actor's position through SetN64_SpawnModelEffect in g_modelEffectPool's list: kind 0xBD7
   is skipped while both of g_gameSettings.counters's flags are set, and kind 0x1388 is offset by
   the variant byte at g_currentStagePreset when option g_gameControllerMode is 1 (skipped for variant 0); a spawned node
   has its word cleared, takes one charge from the owner and starts effect 0x11D at its own
   position through Barrel_SpawnActorEffect_Movingai. */




struct Context;



/**
 * Sets the saved state bit of the actor a trigger targets.
 * @behavior Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 1.
 * @param trigger Trigger naming the target level and actor.
 * @hazard The level and actor indices are not range checked here.
 */
void MovingAI_EnableTriggerActor(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 1);
}

/**
 * Clears an actor's saved state bit.
 * @behavior Calls Rumble_SetActorStateBit on `g_world` with value 0.
 * @param actor Level actor to unmark.
 */
void MovingAI_ClearActorStateActive(void *actor) {
    Rumble_SetActorStateBit(&g_world, actor, 0);
}

/**
 * Clears the saved state bit of the actor a trigger targets.
 * @behavior Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 0.
 * @param trigger Trigger naming the target level and actor.
 * @hazard The level and actor indices are not range checked here.
 */
void MovingAI_DisableTriggerActor(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 0);
}

/**
 * Spawns one model effect for a spawner and charges it against the spawner's budget.
 * @behavior Skips kind 3031 while CTF is on and a player carries the flag. In controller mode 1, kind 5000 becomes
 * `g_currentStagePreset->recorded + 5000`, and nothing spawns if that is 5000. Spawns through
 * SetN64_SpawnModelEffect with `owner->animation` as the live counter and the actor's `position1` as rotation. On
 * success it zeroes the new effect's state, decrements `owner->remainingCount` and spawns effect group 285 on it.
 * @param actor Spawning actor.
 * @param owner The spawner's state record.
 * @param params Spawn position (`v`) and effect owner (`owner`).
 * @param kind Model id to spawn.
 */
void MovingAI_SpawnConfiguredModelEffect(LevelActor *actor, ActorMotionState *owner, Params params, s32 kind) {
    SceneEffect *node;
    CGameStatus *settings;

    if (kind == 3031) {
        settings = &g_gameSettings.counters;
        if (settings->m_bCTFOn != 0 && settings->m_CTFPlayerWithFlag != 0) {
            return;
        }
    }
    if (kind == 5000 && g_gameSettings.controllerMode == 1) {
        kind = g_currentStagePreset->recorded + 5000;
        if (kind == 5000) {
            return;
        }
    }
    node = SetN64_SpawnModelEffect(&g_modelEffectPool, &owner->animation, kind,
                         actor->position1, *(CVector3 *)&params.v, params.owner, 0.0f);
    if (node != 0) {
        node->actor.collisionEnabled = 0;
        owner->remainingCount -= 1;
        Barrel_SpawnActorEffect(node, 285, *(Triple *)&node->actor.position0, 0);
    }
}

/**
 * Spawns one scene effect for a spawner and charges it against the spawner's budget.
 * @behavior Calls Animpool_SpawnSceneEffect with variant 0, the actor's `yaw` as scale, its `position1` as
 * direction and `spawnState->animation` as the live counter; decrements `remainingCount` when an effect results.
 * @param actor Spawning actor.
 * @param spawnState The spawner's state record.
 * @param spawnPosition Spawn position.
 * @param spawnColor Color (velocity) vector of the effect.
 * @param spawnOwner Owner word of the effect.
 * @param spawnId Effect model id.
 * @param definition Actor definition of the effect; null spawns nothing.
 */
void MovingAI_SpawnConfiguredSceneEffect(LevelActor *actor, ActorMotionState *spawnState, Triple spawnPosition, Triple spawnColor,
                   struct Node75 *spawnOwner, s32 spawnId, struct ActorDefinitionHeader *definition) {
    if (Animpool_SpawnSceneEffect(&g_sceneEffectPool, spawnId, 0, definition,
                      spawnOwner, *(CVector3 *)&spawnPosition,
                      actor->yaw,
                      actor->position1, *(CVector3 *)&spawnColor,
                      &spawnState->animation) != 0) {
        spawnState->remainingCount -= 1;
    }
}

/**
 * Spawns a particle group for a spawner and charges each particle against the spawner's budget.
 * @behavior Calls Particle_SpawnEffectGroup on the actor particle system with `spawnState->animation` as the live
 * counter, the actor's `position1` as inherited velocity and its rotation, then subtracts the returned count from
 * `remainingCount`.
 * @param actor Level actor that is the source and owner.
 * @param spawnState The spawner's state record.
 * @param effectPosition Spawn position.
 * @param spawnFlags Unused.
 * @param effectKind Effect group id.
 */
void MovingAI_SpawnSceneEffectAtPosition(void *actor, ActorMotionState *spawnState, Triple effectPosition,
                   s32 spawnFlags, s32 effectKind) {
    s32 result;

    result = Particle_SpawnEffectGroup((struct EffectSystem *)&g_actorParticleEffectSystem[0], actor, actor,
                           (s32 *)&spawnState->animation, 0, effectKind,
                           ((LevelActor *)actor)->position1,
                           ((LevelActor *)actor)->rotation,
                           *(CVector3 *)&effectPosition, 0, -1, 0);
    spawnState->remainingCount -= result;
}

/**
 * Gates the spawning of kind 2127; every other kind is always allowed.
 * @behavior For 2127, refuses when any actor in `g_spawnedActorList` has definition kind 4, or when any human
 * player holds ammo in slot 5.
 * @param actorKind Kind about to be spawned.
 * @return 1 when the spawn is allowed, otherwise 0.
 */
s32 MovingAI_CanSpawnActorKind(s32 actorKind) {
    SceneEffect *node;

    if (actorKind == 2127) {
        node = g_spawnedActorList.head;
        while (node != 0) {
            if (node->actor.definition->kind == 4) {
                return 0;
            }
            node = node->next;
        }
        return Playerai_CountLocalActivePlayers(&g_playerViewRenderContext) == 0;
    }
    return 1;
}

/**
 * Starts an animation of a given kind on a moving device from the beginning.
 * @behavior Sets the state record's `ai.modeLastFrame` to -1, zeroes `animationPlayed`, stores `animation`, requests a variant
 * of that animation kind (allowed during a blend) and advances the actor's root motion once.
 * @param actor Actor to animate.
 * @param motionState The actor's state record.
 * @param animation Animation kind.
 */
void MovingAI_RequestMotionAnimation(void *actor, ActorMotionState *motionState, s32 animation) {
    motionState->ai.modeLastFrame = -1;
    motionState->ai.animationPlayed = 0;
    motionState->animation = animation;
    Gobjinst_RequestAnimationKind(actor, animation, 1);
    Gobjinst_AdvanceActorRootMotion(actor);
}

/**
 * Installs the handlers and actor flags of a moving device.
 * @behavior Stores the moving state table and update entry, sets actor flags 0x01000000, 0x02000000 and 0x20000,
 * and also 0x10000000 when `g_gameSettings.local` is 0. For actor type 1107 during sequence request 111 it
 * installs `g_triggeredVariantDrawRomEntry` at offset 0x10C (`secondaryUpdate`, the draw slot).
 * @param actor Actor being initialized.
 * @param motionState The actor's state record.
 */
void MovingAI_InitializeMotionDispatch(LevelActor *actor, ActorMotionState *motionState) {
    s32 flags;
    s32 flags2;

    motionState->ai.modeTable = &g_movingMotionDispatchTable;
    motionState->ai.advance = &g_movingCallbackRomEntry;
    flags = actor->flags;
    flags |= 0x01000000;
    flags |= 0x02000000;
    flags2 = flags | 0x20000;
    actor->flags = flags2;
    if (g_gameSettings.local == 0) {
        actor->flags = flags2 | 0x10000000;
    }
    if ((actor->type == 1107) && (Cinema_GetSequenceRequest() == 111)) {
        motionState->ai.draw = &g_triggeredVariantDrawRomEntry;
    }
}

/**
 * Initializes the health and charge of a device.
 * @behavior Copies the definition's health to the state record, requests state 0, sets `charge` and
 * `initialCharge` to `k_deviceInitialCharge`, and clears actor flags 0x2000 and 0x100 when the world state bit is
 * set.
 * @param actor Actor whose definition is read.
 * @param deviceState The actor's state record.
 * @hazard The definition pointer is not NULL checked.
 */
void MovingAI_InitializeDeviceHealth(LevelActor *actor, Dest *deviceState) {
    deviceState->definitionHealth = ((ActorHealthDefinition *)actor->definition)->health;
    Actor_RequestActorState(actor, deviceState, 0);
    deviceState->charge = k_deviceInitialCharge;
    deviceState->initialCharge = k_deviceInitialCharge;
    if (Rumble_TestActorStateBit(&g_world, actor) == 1) {
        actor->flags &= ~0x2000;
        actor->flags &= ~0x100;
    }
}

/**
 * Runs the update callback of the actor's current state.
 * @behavior Calls `callbackOwner->ai.modeInfo->update(callbackContext, callbackOwner)` when both pointers are set.
 * @param callbackContext Actor passed to the callback.
 * @param callbackOwner State record whose current state entry holds the callback.
 */
void MovingAI_InvokeOwnerCallback(void *callbackContext, ActorMotionState *callbackOwner) {
    InteractionModeInfo *obj = callbackOwner->ai.modeInfo;
    if (obj != 0) {
        void (*fn)(void *, void *) = obj->update;
        if (fn != 0) {
            ((void (*)(void *, ActorMotionState *))fn)(callbackContext, callbackOwner);
        }
    }
}

/**
 * Returns the definition health cached in a device's state record.
 * @behavior Reads `definitionHealth` without changing anything.
 * @param ownerActor Unused.
 * @param deviceState State record to read.
 * @return The value stored by MovingAI_InitializeDeviceHealth.
 */
int MovingAI_GetDeviceHealth(void *ownerActor, Dest *deviceState) {
    return deviceState->definitionHealth;
}

/**
 * Empty handler used where a device needs no health step.
 * @behavior Does nothing.
 */
void MovingAI_DeviceHealthNoOp(void) {
}




#if defined(VERSION_EU_X)
float k_movingaiFragment[3] = {
    6.2831855f, 0.2f, 0.2f,
};
#endif

#if defined(VERSION_DE)
void *k_MovingaiData[3] = {
    (void *)((char *)&g_triggeredVariantDrawRomEntry + 656), (void *)((char *)&g_triggeredVariantDrawRomEntry + 848), (void *)((char *)&g_triggeredVariantDrawRomEntry + 496),
};
#endif

#if defined(VERSION_US)
const unsigned int k_movingaiConstants[3] = {
    0x076D5F41, 0x6C706861, 0x54000020,
};
#endif

#if defined(VERSION_EU)
const unsigned int k_movingaiConstants[3] = {
    0x02421024, 0x1040002D, 0x24030058,
};
#endif

/**
 * Plays the animation a trigger names on its target and marks the target off.
 * @behavior Starts animation kind `trigger->trackArgument` through MovingAI_RequestMotionAnimation, sets actor
 * flags 0x2100, advances the root motion a second time and clears the actor's world state bit.
 * @param actor Target actor.
 * @param motionState The target's state record.
 * @param trigger Trigger whose argument selects the animation.
 */
void Triggered_StartTriggerAnimation(void *actor, void *motionState, Trigger *trigger) {
    MovingAI_RequestMotionAnimation(actor, motionState, trigger->trackArgument);
    ((LevelActor *)actor)->flags = ((LevelActor *)actor)->flags | 0x2100;
    Gobjinst_AdvanceActorRootMotion(actor);
    Rumble_SetActorStateBit(&g_world, actor, 0);
}

/**
 * Removes a triggered actor and records it as activated.
 * @behavior Clears actor flags 0x2000 and 0x100 and sets the actor's world state bit.
 * @param actor Actor to change.
 */
void Triggered_ClearCollisionAndActivate(LevelActor *actor) {
    s32 clearedFlags = actor->weaponFlags;
    clearedFlags &= ~0x2000;
    clearedFlags &= ~0x100;
    actor->weaponFlags = clearedFlags;
    Rumble_SetActorStateBit(&g_world, actor, 1);
}

/**
 * Sets the saved state bit of the actor a trigger targets.
 * @behavior Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 1.
 * @param trigger Trigger naming the target level and actor.
 * @hazard The level and actor indices are not range checked here.
 */
void Triggered_EnableTriggeredActorState(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 1);
}

/**
 * Makes an actor present and marks it off, flagging its state record while a cinematic sequence runs.
 * @behavior Sets actor flags 0x2100, sets bit 0x200 of `*sequenceFlags` when Cinema_IsSequenceInWindow is true,
 * advances the root motion and clears the actor's world state bit.
 * @param actor Actor to change.
 * @param sequenceFlags First word of the actor's state record.
 */
void Triggered_DeactivateForSequence(LevelActor *actor, s32 *sequenceFlags) {
    actor->weaponFlags |= 0x2100;
    if (Cinema_IsSequenceInWindow() != 0) {
        *sequenceFlags |= 0x200;
    }
    Gobjinst_AdvanceActorRootMotion(actor);
    Rumble_SetActorStateBit(&g_world, actor, 0);
}

/**
 * Clears the saved state bit of the actor a trigger targets.
 * @behavior Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 0.
 * @param trigger Trigger naming the target level and actor.
 * @hazard The level and actor indices are not range checked here.
 */
void Triggered_DisableTriggeredActorState(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 0);
}

/**
 * Requests an actor's track resources, makes the actor present and marks it off.
 * @behavior Calls Track_RequestTrackByIds for the actor, sets actor flags 0x2100 and clears its world state bit.
 * @param actor Track owner.
 * @param unusedContext Unused.
 * @param trackRequest Address of the track request ids.
 */
void Triggered_RequestTrackAndDeactivate(struct LevelActor *actor, s32 unusedContext, s32 trackRequest) {
    Track_RequestTrackByIds((s32)actor, (void *)trackRequest);
    actor->weaponFlags |= 0x2100;
    Rumble_SetActorStateBit(&g_world, actor, 0);
}

/**
 * Requests track resources that have no owning actor.
 * @behavior Calls Track_RequestTrackByIds with a NULL owner.
 * @param trackRequest Address of the track request ids.
 */
void Triggered_RequestTrackById(s32 trackRequest) {
    Track_RequestTrackByIds(0, (void *)trackRequest);
}

/**
 * Overwrites both paired selector bytes of an actor's definition with a trigger's argument.
 * @behavior Writes the low byte of `triggerRecord->trackArgument` to the definition's `first` (0x0E) and `second`
 * (0x10) bytes. The write changes the definition data, not a per-actor copy.
 * @param actor Actor whose definition is changed.
 * @param unusedContext Unused.
 * @param triggerRecord Trigger that supplies the byte.
 * @hazard The definition pointer is not NULL checked.
 */
void Triggered_SetPairedDefinitionBytes(LevelActor *actor, int unusedContext, Trigger *triggerRecord) {
    void *inner = actor->definition;
    ((ActorDefinitionHeader *)inner)->first = (s8)triggerRecord->trackArgument;
    inner = actor->definition;
    ((ActorDefinitionHeader *)inner)->second = (s8)triggerRecord->trackArgument;
}

/**
 * Draws every model variant of a multi-variant actor with its shadow.
 * @behavior For each index below the signed count at `modelCount`, requests that model variant; when it is available,
 * stores it in `info->first` and `info->second`, draws the shadow and draws the model with the actor's matrices, lighting
 * and render pass.
 * @param actor Level actor to draw.
 * @param renderContext Passed to the shadow draw.
 * @param info Draw settings, overwritten per variant.
 */
void Triggered_DrawAnimatedVariants(char *actor, void *renderContext, Rec *info) {
    int i;
    int linkedStateCount;
    void *child;

    linkedStateCount = (s8)((LevelActor *)actor)->modelCount;
    for (i = 0; i < linkedStateCount; i++) {
        child = Gobjinst_RequestAnimatedModelVariant(actor, i);
        if (child != 0) {
            info->first = child;
            info->second = child;
            GameObject_DrawActorShadow(actor, renderContext, info);
            Geometry_DrawModelResource(child, ((LevelActor *)actor)->animationMatrices, 1,
                &((LevelActor *)actor)->lighting[g_lightingBufferIndex], 0, ((LevelActor *)actor)->renderPass);
        }
    }
}


/* Advance triggered shaking and vertical motion, invalidating animation on a state change. */
/**
 * Runs the wait, shake, move and return stages of a triggered platform and records its vertical offset.
 * @behavior Stage (`motion->ai.action`) 0: if segment flags 0x400000 or 0x800000 are set, accumulates `triggerTime`
 * (with flag 0x04000000 only while `motionState` bit 0x40 holds, else after bit 0x20 first starts it) and at
 * `triggerDelay` picks stage 3 (flag 0x01000000), 1 (0x400000) or 4. Stage 3 sets random shake of up to 0.512 per
 * axis for more than 45 time units, then goes to 1 or 4. Stage 1 moves toward `-displacement` over `duration`
 * with cosine easing; at the end flag 0x02000000 clears actor flag 0x2000, otherwise it goes to stage 2 subject to
 * flags 0x08000000 and 0x10000000 and bit 0x40. Stage 2 moves back and returns to 0. Stage 4 moves and stays,
 * clearing actor flag 0x2000 if flag 0x02000000 is set. A stage change sets `motion->ai.modeLastFrame` to -1.
 * @param actor Platform actor with the definition segment and input bits.
 * @param motion The actor's state record; `shake` receives the offset.
 * @note The x and z shake values from stage 3 are never cleared here, so the platform keeps the last random
 * horizontal offset through the later stages.
 */
void Triggered_UpdateTriggeredMotion(LevelActor *actor, ActorMotionState *motion) {
    CPlatformIntelligence *segment;
    s32 oldState;
    s32 release;
    f32 shakeMin;
    f32 shakeMax;

    oldState = motion->ai.action;
    segment = &((struct NavigationTrack *)actor->definition)->segment;
    switch (oldState) {
    case 0:
        if (segment->transitionFlags & 0xC00000) {
            if (segment->transitionFlags & 0x04000000) {
                if (actor->motionState & 0x40) {
                    motion->triggerTime = motion->triggerTime + g_frameElapsedTime;
                } else {
                    motion->triggerTime = 0.0f;
                    break;
                }
            } else if (motion->triggerTime > 0.0f || (actor->motionState & 0x20)) {
                motion->triggerTime += g_frameElapsedTime;
            }
            if (motion->triggerTime >= segment->triggerDelay) {
                motion->ai.actionTime = 0.0f;
                if (segment->transitionFlags & 0x01000000) {
                    motion->ai.action = 3;
                } else if (segment->transitionFlags & 0x400000) {
                    motion->ai.action = 1;
                } else if (segment->transitionFlags & 0x800000) {
                    motion->ai.action = 4;
                }
            }
        }
        break;
    case 3:
        shakeMin = -0.512f;
        shakeMax = 0.512f;
        motion->shake.x = Graphu64_RandomBetween(shakeMin, shakeMax);
        motion->shake.y = Graphu64_RandomBetween(shakeMin, shakeMax);
        motion->shake.z = Graphu64_RandomBetween(shakeMin, shakeMax);
        motion->ai.actionTime += g_frameElapsedTime;
        if (45.0f < motion->ai.actionTime) {
            motion->ai.actionTime = 0.0f;
            if (segment->transitionFlags & 0x400000) {
                motion->ai.action = 1;
            } else if (segment->transitionFlags & 0x800000) {
                motion->ai.action = 4;
            }
        }
        break;
    case 1:
        if (motion->ai.actionTime < segment->duration) {
            motion->ai.actionTime += g_frameElapsedTime;
        } else if (segment->transitionFlags & 0x02000000) {
            actor->flags &= ~0x2000;
        } else {
            motion->ai.actionTime = segment->duration;
            if ((segment->transitionFlags & 0x08000000) && !(actor->motionState & 0x40)) {
                release = 0;
            } else {
                u32 flags = segment->transitionFlags;
                release = 1;
                if (flags & 0x10000000) {
                    release = ((u32)actor->motionState & 0x40) < release;
                }
            }
            if (release) {
                motion->ai.action = 2;
            }
        }
        if (segment->duration > 0.0f) {
            motion->shake.y = -segment->displacement * Defs_CosineEase(motion->ai.actionTime / segment->duration);
        } else {
            motion->shake.y = -segment->displacement;
        }
        break;
    case 2:
        if (motion->ai.actionTime > 0.0f) {
            motion->ai.actionTime -= g_frameElapsedTime;
        } else {
            motion->ai.action = 0;
            motion->triggerTime = 0.0f;
        }
        if (segment->duration > 0.0f) {
            motion->shake.y = -segment->displacement * Defs_CosineEase(motion->ai.actionTime / segment->duration);
        } else {
            motion->shake.y = -segment->displacement;
        }
        break;
    case 4:
        if (motion->ai.actionTime < segment->duration) {
            motion->ai.actionTime += g_frameElapsedTime;
        }
        if (segment->duration > 0.0f) {
            motion->shake.y = -segment->displacement * Defs_CosineEase(motion->ai.actionTime / segment->duration);
        } else {
            motion->shake.y = -segment->displacement;
        }
        if (segment->transitionFlags & 0x02000000) {
            actor->flags &= ~0x2000;
        }
        break;
    }
    if (oldState != motion->ai.action) {
        motion->ai.modeLastFrame = -1;
    }
}

/* Places a rider along its path for the frame: clamps the throttle to 0..1 (eased through Defs_CosineEase unless
 * the segment is linear), offsets its base by the segment's rise and circle point, moves the rider there through
 * Graphu64_InterpolateVector, adds a bob to its height (one wave or a sum of four detuned waves by the segment's
 * bob mode), applies its shake offsets, turns the actor by the segment's yaw mode (interpolated, constant spin
 * unless held, or constant spin) and, for free segments, snaps the actor to the ground through
 * Region_GetPolygonHeight and Region_SetNodeGroupHeight. */


/* Steers an actor along path nodes, blending direction, speed and orientation as it advances waypoints. */
/* The values Triggered_AdvancePathMotion loads by address:
 * 3.0 (float, k_triggeredMinArrivalRadius)
 * 10.24 (float constant)
 * 1.0 (float, k_triggeredBlendClampLimit)
 * 1.0 (float constant)
 * 1.0 (float, k_triggeredBlendCompleteThreshold)
 * 3.1415927 (float, k_triggeredBrakeEasePi)
 * 0.5 (float, k_triggeredBrakeFraction)
 * 0.3 (float, k_triggeredStopSpeedThreshold)
 * 15.0 (float, k_triggeredPauseDurationScale)
 * 1.0 (float, g_frameElapsedTime, a variable rather than a literal)
 * 1.0 (float, k_triggeredAccelEaseUnit)
 * 3.1415927 (float, k_triggeredAccelEasePi)
 * 0.5 (float, k_triggeredAccelBlendHalf)
 * 2.670354 (float, k_triggeredStartEaseAngle)
 * 0.5 (float constant)
 * 1.0 (float, k_triggeredStartEaseOffset)
 * 0.017453294 (float constant)
 * 0.017453294 (float, k_triggeredHeadingSmoothDegToRad)
 * 0.1 (float constant)
 * 0.017453294 (float, k_triggeredSecondaryBlendDegToRad)
 * 0.017453294 (float constant)
 * 0.1 (float, k_triggeredSecondarySmoothFactor)
 * 0.017453294 (float, k_triggeredTertiaryBlendDegToRad)
 * 0.017453294 (float, k_triggeredTertiarySmoothDegToRad)
 * 0.1 (float constant)
 */


/* Chooses the option label from the signed kind byte and, for the default
 * kind, the paired variant byte. The caller's context is never read. */
#include "Ai/Devices/movingai_layouts.h"




/**
 * Computes a platform's position and facing for this frame from its progress along its motion segment.
 * @behavior Clamps `rider->ai.speed` to 0..1 (cosine eased unless `linear`), builds the end point from `base` plus
 * `rise` and, if `radial`, a `radius`/`heading` circle offset, and interpolates into `rider->ai.carried`. Adds a height
 * bob (`bobMode` 0: one sine; 1: four detuned sines) and the shake offsets. `yawMode` 0 sets the yaw from the
 * progress; 2, and 1 unless path option 0x400 is set, spins it by `yaw / 15` per call. When `radial` is 0 it
 * also sets the height of the region node group from the offset.
 * @param actor Platform actor whose yaw and region height are written.
 * @param rider The actor's state record; `carried` receives the position.
 */
void Triggered_PositionPlatformRider(LevelActor *actor, ActorMotionState *rider) {
    CVector3 point;
    CPlatformIntelligence *segment;
    f32 t;
    f32 phase;
    f32 amp;
    CVector3 *base;
    LevelActor *owner;
    t = rider->ai.speed;
    segment = (CPlatformIntelligence *)(&((struct NavigationTrack *)actor->definition)->segment);
    if (t < 0.0f) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }
    if (segment->linear == 0) {
        t = Defs_CosineEase(t);
    }
    owner = actor;
    point = rider->ai.startPosition;
    base = &rider->ai.startPosition;
    point.y += segment->rise;
    if (segment->radial != 0) {
        point.x += segment->radius * Gu_Sinf(segment->heading);
        point.z += segment->radius * Math_Cosf(segment->heading);
    }
    Graphu64_InterpolateVector(&rider->ai.carried, t, base, &point);
    switch (segment->bobMode) {
    case 0:
        rider->ai.carried.y += segment->bob * Gu_Sinf(rider->progress);
        break;
    case 1:
        phase = rider->progress;
        amp = 0.25f;
        rider->ai.carried.y += segment->bob * (Gu_Sinf(phase) * amp);
        rider->ai.carried.y += segment->bob * (Gu_Sinf(phase * 1.1f) * amp);
        rider->ai.carried.y += segment->bob * (Gu_Sinf(phase * 1.2f) * amp);
        rider->ai.carried.y += segment->bob * (Gu_Sinf(phase * 1.3f) * amp);
        break;
    }
    rider->ai.carried.x += rider->shake.x;
    rider->ai.carried.y += rider->shake.y;
    rider->ai.carried.z += rider->shake.z;
    switch (segment->yawMode) {
    case 0:
        owner->yaw = rider->ai.startYaw + t * ((rider->ai.startYaw + segment->yaw) - rider->ai.startYaw);
        break;
    case 1:
        if (rider->ai.modeFlags & 0x400) {
            break;
        }
    case 2:
        owner->yaw += segment->yaw * 0.06666667f;
        break;
    }
    if (segment->radial == 0) {
        Region_SetNodeGroupHeight((u16 *)owner->region, Region_GetPolygonHeight(owner->region,owner->position0.x, owner->position0.z) + rider->ai.carried.y - owner->position0.y);
    }
}

struct Cursor;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x40, 0x44, 0x48, 0x4c, 0x50, 0x54, 0x58, 0x68, 0x6c], gap at: 0x5c. */
/**
 * Steers a path-following actor toward its route point, blending direction, speed and angles, and computes its
 * next position.
 * @behavior Within 10.24 times the target's arrival radius (at least 3), advances the route cursor, saves the
 * current direction and angles as blend origins and returns. Otherwise blends the direction (curved when next
 * point flag 2 is set) and normalizes it. With point flag 1 the actor brakes, pauses for `pauseDuration * 15` and
 * accelerates again; without it the speed eases toward `targetSpeed`. actor `motionState` bit 8 forces speed 0. Writes
 * `motion.ai.carried` (position plus direction, speed and frame time). Point flag 8 sets the yaw toward its heading,
 * else the actor turns toward `motion.ai.carried`; flags 4 and 0x10 drive the two other angles.
 * @param actor Path actor; only its yaw is written here directly or through the turn helper.
 * @param pathState Path interpolation state of the actor.
 * @hazard The route cursor's point pointers are not NULL checked.
 * @note Angle interpolation toward the point's degrees values does not wrap the difference.
 */
void Triggered_AdvancePathMotion(LevelActor *actor, PathMotionInterpolationState *pathState) {
    CVector3 initial;
    CVector3 vec0;
    CVector3 vec1;
    f32 advancedBlend;
    f32 remainingPause;
    f32 previousBlend;
    f32 unusedPathInterpolationOne;
    f32 previousDirectionY;
    f32 previousDirectionZ;
    f32 pauseOrDirectionZ;
    f32 currentHeading;
    f32 currentSecondaryAngle;
    f32 currentTertiaryAngle;
    f32 blendRate;
    f32 targetDistance;
    f32 unusedPathInterpolationTwo;
    f32 segmentDirectionY;
    f32 segmentDirectionZ;
    f32 arg0_2;
    f32 initialHeading;
    f32 initialSecondaryAngle;
    f32 initialTertiaryAngle;
    f32 arrivalRadius;
    f32 movementSpeed;
    u16 half;
    PathMotionWaypoint *segmentNode;
    void *pathCursor;
    PathMotionWaypoint *targetNode;
    pathCursor = (void *) &pathState->motion.ai.routeMode;
    targetNode = Playerai_GetRouteCursorPoint(pathCursor);
    initial = targetNode->pos;
    Graphu64_SubtractVectors(&vec0, &initial, &actor->position0);
    segmentNode = Playerai_GetRouteCursorNextPoint(pathCursor);
    targetDistance = Gu_Sqrtf(vec0.x * vec0.x + vec0.y * vec0.y + vec0.z * vec0.z);
    arrivalRadius = targetNode->arrivalRadius;
    blendRate = segmentNode->directionBlendRate;
    if (arrivalRadius < 3.0f) {
        arrivalRadius = 3.0f;
    }
    if (targetDistance <= arrivalRadius * 10.24f) {
        pathState->directionBlend = 0.0f;
        segmentNode->flags.half = (u16) (segmentNode->flags.half & 0x7FFF);
        Playerai_AdvanceRouteCursor(pathCursor);
        pathState->previousDirection.x = (f32) pathState->direction.x;
        pathState->previousDirection.y = (f32) pathState->direction.y;
        pathState->previousDirection.z = (f32) pathState->direction.z;
        pathState->initialSecondaryAngle = (f32) pathState->motion.yaw;
        arg0_2 = actor->yaw;
        pathState->initialTertiaryAngle = (f32) pathState->motion.pitch;
        pathState->initialHeading = (f32) arg0_2;
        return;
    }
    if (segmentNode->flags.half & 2) {
        previousBlend = pathState->directionBlend;
        if (previousBlend <= 0.0f) {
            pathState->directionBlend = blendRate;
        } else {
            advancedBlend = previousBlend + blendRate;
            pathState->directionBlend = advancedBlend;
            if (advancedBlend > 1.0f) {
                pathState->directionBlend = 1.0f;
            }
        }
        if (segmentNode == targetNode) {
            Graphu64_SubtractVectors(&vec1, &segmentNode->pos, &actor->position0);
        } else {
            Graphu64_SubtractVectors(&vec1, &targetNode->pos, &segmentNode->pos);
        }
        Graphu64_NormalizeVec3(&vec1);
        ;
        vec1.x = pathState->previousDirection.x + pathState->directionBlend * (vec1.x - pathState->previousDirection.x);
        segmentDirectionY = pathState->previousDirection.y;
        vec1.y = segmentDirectionY + pathState->directionBlend * (vec1.y - segmentDirectionY);
        segmentDirectionZ = pathState->previousDirection.z;
        vec1.z = segmentDirectionZ + pathState->directionBlend * (vec1.z - segmentDirectionZ);
        Graphu64_NormalizeVec3(&vec1);
        if (pathState->directionBlend >= 1.0f) {
            goto block_17;
        }
    } else {
        Graphu64_NormalizeVec3(&vec0);
        ;
        vec1.x = pathState->previousDirection.x + blendRate * (vec0.x - pathState->previousDirection.x);
        previousDirectionY = pathState->previousDirection.y;
        vec1.y = previousDirectionY + blendRate * (vec0.y - previousDirectionY);
        previousDirectionZ = pathState->previousDirection.z;
        vec1.z = previousDirectionZ + blendRate * (vec0.z - previousDirectionZ);
        Graphu64_NormalizeVec3(&vec1);
        block_17:
        pathState->previousDirection.x = vec1.x;
        pathState->previousDirection.y = vec1.y;
        pathState->previousDirection.z = vec1.z;
    }
    pathState->direction.x = vec1.x;
    pathState->direction.y = vec1.y;
    pathState->direction.z = vec1.z;
    half = segmentNode->flags.half;
    if (half & 1) {
        if (pathState->movementSpeed > 0.0f && !(half & 0x8000)) {
            movementSpeed = pathState->movementSpeed + (Math_Cosf((1.0f - segmentNode->speedCurvePhase) * 3.1415927f) + 1.0f)
                * (-pathState->movementSpeed * 0.5f);
            if (movementSpeed <= 0.3f) {
                pathState->pauseRemaining = (f32) (segmentNode->pauseDuration * 15.0f);
                movementSpeed = 0.0f;
                segmentNode->flags.half = (u16) (segmentNode->flags.half | 0x8000);
            }
        } else {
            pauseOrDirectionZ = pathState->pauseRemaining;
            movementSpeed = 0.0f;
            if (pauseOrDirectionZ > 0.0f) {
                remainingPause = pauseOrDirectionZ - g_frameElapsedTime;
                pathState->pauseRemaining = remainingPause;
                if (remainingPause <= 0.0f) {
                    pathState->pauseRemaining = 0.0f;
                }
            } else if (pauseOrDirectionZ == 0.0f) {
                movementSpeed = pathState->movementSpeed + (Math_Cosf((1.0f - segmentNode->speedCurvePhase) * 3.1415927f) + 1.0f)
                    * ((segmentNode->targetSpeed - pathState->movementSpeed) * 0.5f);
            }
        }
    } else {
        movementSpeed = pathState->movementSpeed + (Math_Cosf(2.670354f) + 1.0f) * ((segmentNode->targetSpeed - pathState->movementSpeed) * 0.5f);
    }
    if (actor->motionState & 8) {
        movementSpeed = 0.0f;
    }
    pathState->movementSpeed = movementSpeed;
    pathState->motion.ai.carried.x = (f32) (actor->position0.x + vec1.x * movementSpeed * g_frameElapsedTime);
    pathState->motion.ai.carried.y = (f32) (actor->position0.y + vec1.y * movementSpeed * g_frameElapsedTime);
    pauseOrDirectionZ = vec1.z;
    pathState->motion.ai.carried.z = (f32) (actor->position0.z + pauseOrDirectionZ * movementSpeed * g_frameElapsedTime);
    if (segmentNode->flags.half & 8) {
        if ((segmentNode->flags.word & 0x420000) == 0x420000) {
            initialHeading = pathState->initialHeading;
            actor->yaw = (f32) (initialHeading + pathState->directionBlend * (segmentNode->headingDegrees * 0.017453294f - initialHeading));
        } else {
            currentHeading = actor->yaw;
            actor->yaw = (f32) (currentHeading + (segmentNode->headingDegrees * 0.017453294f - currentHeading) * 0.1f);
        }
    } else {
        Barrel_ApplyClampedTurn(actor, (s32) pathState, 10.0f, Barrel_GetSignedAngleToPoint(actor, pathState->motion.ai.carried));
    }
    if (segmentNode->flags.half & 4) {
        if ((segmentNode->flags.word & 0x220000) == 0x220000) {
            initialSecondaryAngle = pathState->initialSecondaryAngle;
            pathState->motion.yaw =
                (f32) (initialSecondaryAngle + pathState->directionBlend * (segmentNode->secondaryAngleDegrees * 0.017453294f - initialSecondaryAngle));
        } else {
            currentSecondaryAngle = pathState->motion.yaw;
            pathState->motion.yaw = (f32) (currentSecondaryAngle + (segmentNode->secondaryAngleDegrees * 0.017453294f - currentSecondaryAngle) * 0.1f);
        }
    }
    if (segmentNode->flags.half & 0x10) {
        if ((segmentNode->flags.word & 0x820000) == 0x820000) {
            initialTertiaryAngle = pathState->initialTertiaryAngle;
            pathState->motion.pitch =
                (f32) (initialTertiaryAngle + pathState->directionBlend * (segmentNode->tertiaryAngleDegrees * 0.017453294f - initialTertiaryAngle));
            return;
        }
        currentTertiaryAngle = pathState->motion.pitch;
        pathState->motion.pitch = (f32) (currentTertiaryAngle + (segmentNode->tertiaryAngleDegrees * 0.017453294f - currentTertiaryAngle) * 0.1f);
    }
}

/**
 * Empty handler used where a platform needs no extra rider step.
 * @behavior Does nothing.
 * @param platform Unused.
 * @param player Unused.
 */
void Triggered_PathMotionNoOp(u8 *platform, void *player) {
}

/**
 * Chooses the sound of a triggered motion from its stage and mode.
 * @behavior Reads the stage `motion.ai.action` (offset 0x37) and mode `motion.ai.mode` (offset 0x34) of the option record.
 * @param context Unused.
 * @param option The actor's state record viewed as sound options.
 * @return For stage 0: 21110 when the mode is 1 or 3, else 21100. Stages 1 and 2: 21140. Stage 3: 21120. Stage 4:
 * 21130. Any other stage: 21100.
 */
s32 Triggered_SelectMotionSound(void *context, struct TriggeredMotionSoundOption *option) {
    s32 result;
    switch (option->motion.ai.action) {
    case 3:
        return 21120;
    case 1:
    case 2:
        return 21140;
    case 0:
        result = 21100;
        switch (option->motion.ai.mode) {
        case 0:
        case 2:
            return 21100;
        case 1:
        case 3:
            return 21110;
        }
        break;
    default:
        return 21100;
    case 4:
        return 21130;
    }
    return result;
}

/**
 * Callback that reads an actor's state bit and ignores it.
 * @behavior Calls Rumble_TestActorStateBit and discards the result; it changes nothing.
 * @param actorHandle Address of the level actor.
 */
void Triggered_TestActorStateCallback(int actorHandle) {
    Rumble_TestActorStateBit(&g_world, (void *)actorHandle);
}

/**
 * Initializes the state record of a triggered motion actor.
 * @behavior Installs the triggered state table and the update and transform entries, zeroes the yaw, pitch,
 * counters and `openTimer`, sets `speed` to the definition speed and `progress` to that speed times
 * `k_triggeredInitialMotionScale`, and clears actor flag 0x2000 when motion definition flag 4 is set.
 * @param object Actor whose definition is read.
 * @param state The actor's state record.
 */
void Triggered_InitializeMotionState(void *object, void *state)
{
    Player *actor = object;
    ActorMotionState *motionState = state;
    f32 motionScale;
    f32 value;
    f32 scaled;
    ActorMotionResource *motionResource;
    CPlatformIntelligence *motionDefinition;

    motionResource = actor->definition;
    motionScale = k_triggeredInitialMotionScale;
    motionState->ai.modeTable = &g_triggeredMotionDispatchTable;
    motionState->ai.advance = &g_triggeredUpdateRomEntry;
    motionState->ai.calculateOrientation = &g_triggeredTransformRomEntry;
    motionState->yaw = 0;
    motionState->pitch = 0;
    motionDefinition = &motionResource->motion;
    value = motionDefinition->speed;
    motionState->animation = 0;
    motionState->remainingCount = 0;
    motionState->taken = 0;
    motionState->clearedShakeWord = 0;
    motionState->ai.speed = value;
    scaled = motionDefinition->speed;
    motionState->clearedWords[0] = 0;
    motionState->clearedWords[1] = 0;
    scaled = scaled * motionScale;
    motionState->clearedWords[2] = 0;
    motionState->clearedWords[3] = 0;
    motionState->clearedWord168 = 0;
    motionState->openTimer = 0;
    motionState->progress = scaled;
    if (motionResource->motion.flags & 4) {
        actor->actorParts[0].flags = actor->actorParts[0].flags & ~0x2000;
    }
}

/**
 * Returns a triggered motion actor to rest.
 * @behavior Sets `ai.action` (stage) to 0 and requests state 0. When `routeMode` is 1 it sets `destination` to `start`
 * and requests state 4. Clears actor flag 0x100 when the world state bit is clear.
 * @param object Actor to reset.
 * @param state The actor's state record.
 */
void Triggered_ResetMotionState(void *object, void *state) {
    Player *player = object;
    ActorMotionState *motionState = state;
    motionState->ai.action = 0;
    Actor_RequestActorState(player, motionState, 0);
    if (motionState->ai.routeMode == 1) {
        motionState->ai.destination = motionState->ai.start;
        Actor_RequestActorState(player, motionState, 4);
    }
    if (Rumble_TestActorStateBit(&g_world, player) == 0) {
        player->actorParts[0].flags &= ~0x100;
    }
}

/* Retained data for this translation unit. */

const float k_movingAiUnit[1] = {
    1.0f,
};

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
float k_triggerDelayPercentScale = 0.00999999978f;
#endif

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
float k_triggeredInitialMotionScale = 6.28318596f;
#endif
