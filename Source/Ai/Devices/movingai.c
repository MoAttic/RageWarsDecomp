#include "Common/packed_callback_symbols.h"
#include "Common/shared_voidcallback.h"
#include "Common/listheader.h"
#include "Render/movingai.h"
#include "Ai/Player/player_getammocapacity.h"
#include "Particle/ghot_dispatchattachmenteffects_data.h"
#include "Common/animationtriggerdefinition.h"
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
 * Picks a random trigger delay between the definition's minimum and maximum, shortened by the session option in local play.
 * @param levelActor Level actor whose trigger definition is read.
 * @param actorMotionState Motion state that receives the delay in its speed.
 * @behavior A trigger waits a random time between its limits, and the wait is shorter when the session option shortens it in local play.
 */
void MovingAI_ChooseTriggerDelay(void *levelActor, void *actorMotionState) {
    LevelActor *actor = levelActor;
    ActorMotionState *motion = actorMotionState;
    AnimationTriggerResource *resource;
    AnimationTriggerDefinition *base;
    Shared_Game *game;
    f32 result;
    s32 count;
    s32 delayPercent;
    f64 unsignedDelayPercent;
    f32 scaled;

    resource = (void *)actor->definition;
    base = &resource->trigger;
    result = Graphu64_RandomBetween(base->delayMinimum, base->delayMaximum);
    motion->speed = result;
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
            motion->speed = scaled * (f32) unsignedDelayPercent;
        }
    }
}

/**
 * Requests state 1 once the trigger timer reaches the delay, resetting the timer while the trigger is disabled, blocked or already playing.
 * @param actor Level actor with the trigger definition.
 * @param motionState Motion state with the timer and delay.
 * @behavior The trigger activates once its wait is over, and the wait restarts while the trigger is disabled, blocked or already playing.
 */
void MovingAI_UpdateTriggerDelay(LevelActor *actor, ActorMotionState *motionState) {
    AnimationTriggerResource *definition;
    AnimationTriggerDefinition *triggerDefinition;
    s32 flags;
    s32 interactionGuard;

    definition = (void *)actor->definition;
    triggerDefinition = &definition->trigger;
    if (triggerDefinition->enabled == 0) {
        if (triggerDefinition->firstAnimation == -1) {
            motionState->timer = 0.0f;
            return;
        }
        if (triggerDefinition->secondAnimation == -1) {
            motionState->timer = 0.0f;
            return;
        }
    }
    if (motionState->animation == triggerDefinition->animation) {
        motionState->timer = 0.0f;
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
            motionState->timer = 0.0f;
            return;
        }
    }
    if (motionState->timer >= motionState->speed) {
        Actor_RequestActorState(actor, motionState, 1);
    }
}

/**
 * Requests state 0 when the event source is enabled.
 * @param actor Actor to change.
 * @param eventSource Weapon event source whose enabled flag is read.
 * @behavior An enabled event source switches the actor off.
 */
void MovingAI_RequestInactiveOnEvent(void *actor, struct WeaponEventSource *eventSource) {
    if (eventSource->eventEnabled != 0) {
        Actor_RequestActorState(actor, eventSource, 0);
    }
}

/**
 * Reports whether the actor's world state bit is set.
 * @param actor Actor to test.
 * @return 1 when the bit is set, otherwise 0.
 * @behavior A nonzero result means the actor is switched on in the world.
 */
int MovingAI_IsActorStateActive(int actor) {
    return Rumble_TestActorStateBit(&g_world, actor) == 1;
}

/**
 * Sets the actor's world state bit.
 * @param actor Actor to change.
 * @behavior The actor is switched on in the world.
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
 * Sets the world state bit of the trigger's actor.
 * @param trigger Trigger with the owner and actor.
 * @behavior The actor the trigger controls is switched on.
 */
void MovingAI_EnableTriggerActor(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 1);
}

/**
 * Clears the actor's world state bit.
 * @param actor Actor to change.
 * @behavior The actor is switched off in the world.
 */
void MovingAI_ClearActorStateActive(void *actor) {
    Rumble_SetActorStateBit(&g_world, actor, 0);
}

/**
 * Clears the world state bit of the trigger's actor.
 * @param trigger Trigger with the owner and actor.
 * @behavior The actor the trigger controls is switched off.
 */
void MovingAI_DisableTriggerActor(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 0);
}

/**
 * Spawns a model effect of a kind at the actor, skipping a blocked flag kind and mapping kind 5000 to the stage reward, and lowers the remaining count.
 * @param actor Level actor that supplies the position.
 * @param owner Motion state whose remaining count is lowered.
 * @param params Spawn parameters with the vector and value.
 * @param kind Effect kind to spawn.
 * @behavior A model effect appears at the actor, unless its kind is blocked by a flag.
 */
void MovingAI_SpawnConfiguredModelEffect(LevelActor *actor, ActorMotionState *owner, Params params, s32 kind) {
    SpawnDispatchActor *node;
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
                         actor->position1, *(CVector3 *)&params.v, params.w, 0.0f);
    if (node != 0) {
        node->state = 0;
        owner->remainingCount -= 1;
        Barrel_SpawnActorEffect(node, 285, node->position, 0);
    }
}

/**
 * Spawns a scene effect and lowers the remaining count on success.
 * @param actor Level actor that supplies the yaw and position.
 * @param spawnState Motion state whose remaining count is lowered.
 * @param spawnPosition Spawn position.
 * @param spawnColor Spawn color or velocity vector.
 * @param spawnOwner Owner passed to the spawn.
 * @param spawnId Effect id.
 * @param spawnCount Effect count.
 * @behavior A scene effect appears, and the count of effects left to spawn drops when it does.
 */
void MovingAI_SpawnConfiguredSceneEffect(LevelActor *actor, ActorMotionState *spawnState, Triple spawnPosition, Triple spawnColor,
                   s32 spawnOwner, s32 spawnId, s32 spawnCount) {
    if (Animpool_SpawnSceneEffect(&g_sceneEffectPool, spawnId, 0, spawnCount,
                      spawnOwner, *(CVector3 *)&spawnPosition,
                      actor->yaw,
                      actor->position1, *(CVector3 *)&spawnColor,
                      &spawnState->animation) != 0) {
        spawnState->remainingCount -= 1;
    }
}

/**
 * Spawns a particle effect group at a position and lowers the remaining count by the number spawned.
 * @param actor Actor that supplies the position and rotation.
 * @param spawnState Motion state whose remaining count is lowered.
 * @param effectPosition Spawn position.
 * @param spawnFlags Spawn flags, unused.
 * @param effectKind Effect group kind.
 * @behavior A group of particle effects appears at a position, and the count of effects left to spawn drops by the number that appeared.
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
 * Reports whether an actor kind may be spawned, where kind 2127 needs no existing kind 4 actor and no local active player.
 * @param actorKind Actor kind to test.
 * @return 1 when it may be spawned, otherwise 0.
 * @behavior A nonzero result means a new actor of the kind may appear, and one special kind needs the level free of its twin and of local players.
 */
s32 MovingAI_CanSpawnActorKind(s32 actorKind) {
    SpawnDispatchActor *node;

    if (actorKind == 2127) {
        node = g_spawnedActorList.head;
        while (node != 0) {
            if (*node->definition == 4) {
                return 0;
            }
            node = node->next;
        }
        return Playerai_CountLocalActivePlayers(&g_playerViewRenderContext) == 0;
    }
    return 1;
}

/**
 * Resets the motion action, stores the animation, requests it and advances the actor's root motion.
 * @param actor Actor to animate.
 * @param motionState Motion state that receives the animation.
 * @param animation Animation id.
 * @behavior The actor plays the animation from its start and its root motion moves on with it.
 */
void MovingAI_RequestMotionAnimation(void *actor, ActorMotionState *motionState, s32 animation) {
    motionState->action = -1;
    motionState->actionPending = 0;
    motionState->animation = animation;
    Gobjinst_RequestAnimationKind(actor, animation, 1);
    Gobjinst_AdvanceActorRootMotion(actor);
}

/**
 * Installs the motion dispatch table and update entry and sets the actor flags, with a secondary update for type 1107 in sequence 111.
 * @param actor Level actor whose flags are set.
 * @param motionState Motion state to initialize.
 * @behavior A moving device gets its motion handlers and its flags, and one special device type also gets a secondary update.
 */
void MovingAI_InitializeMotionDispatch(LevelActor *actor, ActorMotionState *motionState) {
    s32 flags;
    s32 flags2;

    motionState->table = &g_movingMotionDispatchTable;
    motionState->update = &g_movingCallbackRomEntry;
    flags = actor->flags;
    flags |= 0x01000000;
    flags |= 0x02000000;
    flags2 = flags | 0x20000;
    actor->flags = flags2;
    if (g_gameSettings.local == 0) {
        actor->flags = flags2 | 0x10000000;
    }
    if ((actor->type == 1107) && (Cinema_GetSequenceRequest() == 111)) {
        motionState->secondaryUpdate = &g_triggeredVariantDrawRomEntry;
    }
}

/**
 * Stores the definition health in the device state, requests state 0, sets the initial charge and clears the actor flags when it is active.
 * @param actor Level actor whose definition is read.
 * @param deviceState Device state that receives the health and charge.
 * @behavior A device starts with the health of its definition, idle and charged.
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
 * Calls the owner hook's callback when one is set.
 * @param callbackContext Context passed to the callback.
 * @param callbackOwner Callback owner holding the hook.
 * @behavior An owner with a callback gets it called, and an owner without one is unaffected.
 */
void MovingAI_InvokeOwnerCallback(void *callbackContext, Shared_CallbackOwner *callbackOwner) {
    Shared_CallbackHook *obj = callbackOwner->hook;
    if (obj != 0) {
        Shared_VoidCallback fn = obj->callback;
        if (fn != 0) {
            ((void (*)(void *, Shared_CallbackOwner *))fn)(callbackContext, callbackOwner);
        }
    }
}

/**
 * Returns the definition health stored in the device state.
 * @param ownerActor Owner actor, unused.
 * @param deviceState Device state to read.
 * @return The stored health.
 * @behavior Callers learn the health the device was built with.
 */
int MovingAI_GetDeviceHealth(void *ownerActor, Dest *deviceState) {
    return deviceState->definitionHealth;
}

/**
 * Empty device health hook.
 * @behavior Does nothing, so a device health step that uses it has no effect.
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

/** For each of the object's child slots, attach the child to the record and spawn its effect. */


/**
 * Requests the trigger's animation, sets the collision flags, advances the root motion and clears the actor's world state bit.
 * @param actor Actor to animate.
 * @param motionState Motion state that receives the animation.
 * @param trigger Trigger with the track argument.
 * @behavior A fired trigger plays its animation, becomes solid and switches the actor off for the duration.
 */
void Triggered_StartTriggerAnimation(void *actor, void *motionState, Trigger *trigger) {
    MovingAI_RequestMotionAnimation(actor, motionState, trigger->trackArgument);
    ((LevelActor *)actor)->flags = ((LevelActor *)actor)->flags | 0x2100;
    Gobjinst_AdvanceActorRootMotion(actor);
    Rumble_SetActorStateBit(&g_world, actor, 0);
}

/**
 * Clears the actor's collision flags 0x2000 and 0x100 and sets its world state bit.
 * @param actor Actor to change.
 * @behavior The actor stops colliding and is switched on in the world.
 */
void Triggered_ClearCollisionAndActivate(Shared_Actor *actor) {
    s32 clearedFlags = actor->weaponFlags;
    clearedFlags &= ~0x2000;
    clearedFlags &= ~0x100;
    actor->weaponFlags = clearedFlags;
    Rumble_SetActorStateBit(&g_world, actor, 1);
}

/**
 * Sets the world state bit of the trigger's actor.
 * @param trigger Trigger with the owner and actor.
 * @behavior The actor the trigger controls is switched on.
 */
void Triggered_EnableTriggeredActorState(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 1);
}

/**
 * Sets the collision flags, marks the state flag in a sequence, advances the root motion and clears the world state bit.
 * @param actor Actor to change.
 * @param sequenceFlags Flag word that receives 0x200 during a sequence.
 * @behavior The actor becomes solid and is switched off, and its sequence is marked so it knows the actor stopped.
 */
void Triggered_DeactivateForSequence(Shared_Actor *actor, s32 *sequenceFlags) {
    actor->weaponFlags |= 0x2100;
    if (Cinema_IsSequenceInWindow() != 0) {
        *sequenceFlags |= 0x200;
    }
    Gobjinst_AdvanceActorRootMotion(actor);
    Rumble_SetActorStateBit(&g_world, actor, 0);
}

/**
 * Clears the world state bit of the trigger's actor.
 * @param trigger Trigger with the owner and actor.
 * @behavior The actor the trigger controls is switched off.
 */
void Triggered_DisableTriggeredActorState(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 0);
}

/**
 * Requests a track for the actor, sets its collision flags and clears its world state bit.
 * @param actor Actor to change.
 * @param unusedContext Context, unused.
 * @param trackRequest Track request passed on.
 * @behavior The actor starts a scripted track, becomes solid and is switched off.
 */
void Triggered_RequestTrackAndDeactivate(struct Shared_Actor *actor, s32 unusedContext, s32 trackRequest) {
    Track_RequestTrackByIds((s32)actor, (void *)trackRequest);
    actor->weaponFlags |= 0x2100;
    Rumble_SetActorStateBit(&g_world, actor, 0);
}

/**
 * Requests a track by id with no actor.
 * @param trackRequest Track request passed on.
 * @behavior A scripted track starts without any actor attached.
 */
void Triggered_RequestTrackById(s32 trackRequest) {
    Track_RequestTrackByIds(0, (void *)trackRequest);
}

/**
 * Copies the trigger's track argument byte into the first and second bytes of the actor definition.
 * @param actor Level actor whose definition is changed.
 * @param unusedContext Context, unused.
 * @param triggerRecord Trigger with the track argument.
 * @behavior The actor's definition takes the trigger's track byte twice, so both of its slots point at the same track.
 */
void Triggered_SetPairedDefinitionBytes(LevelActor *actor, int unusedContext, Trigger *triggerRecord) {
    void *inner = actor->definition;
    ((ActorDefinitionHeader *)inner)->first = (s8)triggerRecord->trackArgument;
    inner = actor->definition;
    ((ActorDefinitionHeader *)inner)->second = (s8)triggerRecord->trackArgument;
}

/**
 * Draws the shadow and model of each of the actor's animated variants.
 * @param actor Actor whose variants are drawn.
 * @param renderContext Render context passed to the shadow draw.
 * @param info Draw info that holds the current variant.
 * @behavior Every animated variant of the actor appears with its shadow.
 */
void Triggered_DrawAnimatedVariants(char *actor, void *renderContext, Rec *info) {
    int i;
    int linkedStateCount;
    void *child;

    linkedStateCount = (s8)((LevelActor *)actor)->stateE7;
    for (i = 0; i < linkedStateCount; i++) {
        child = Gobjinst_RequestAnimatedModelVariant(actor, i);
        if (child != 0) {
            info->a = child;
            info->b = child;
            GameObject_DrawActorShadow(actor, renderContext, info);
            Geometry_DrawModelResource(child, ((LevelActor *)actor)->animationMatrices, 1,
                &((LevelActor *)actor)->lighting[g_lightingBufferIndex], 0, ((LevelActor *)actor)->renderPass);
        }
    }
}


/* Advance triggered shaking and vertical motion, invalidating animation on a state change. */
/**
 * Advances triggered shaking and vertical motion through its states, invalidating the animation on a state change.
 * @param actor Moving platform actor with the track segment and input flags.
 * @param motion Motion state with the state, timers and shake.
 * @behavior A triggered platform shakes, rises and settles through its stages, and its animation restarts at each change.
 */
void Triggered_UpdateTriggeredMotion(LevelActor *actor, ActorMotionState *motion) {
    CPlatformIntelligence *segment;
    s32 oldState;
    s32 release;
    f32 shakeMin;
    f32 shakeMax;

    oldState = motion->state;
    segment = &((struct NavigationTrack *)actor->definition)->segment;
    switch (oldState) {
    case 0:
        if (segment->flags & 0xC00000) {
            if (segment->flags & 0x04000000) {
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
                motion->elapsed = 0.0f;
                if (segment->flags & 0x01000000) {
                    motion->state = 3;
                } else if (segment->flags & 0x400000) {
                    motion->state = 1;
                } else if (segment->flags & 0x800000) {
                    motion->state = 4;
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
        motion->elapsed += g_frameElapsedTime;
        if (45.0f < motion->elapsed) {
            motion->elapsed = 0.0f;
            if (segment->flags & 0x400000) {
                motion->state = 1;
            } else if (segment->flags & 0x800000) {
                motion->state = 4;
            }
        }
        break;
    case 1:
        if (motion->elapsed < segment->duration) {
            motion->elapsed += g_frameElapsedTime;
        } else if (segment->flags & 0x02000000) {
            actor->flags &= ~0x2000;
        } else {
            motion->elapsed = segment->duration;
            if ((segment->flags & 0x08000000) && !(actor->motionState & 0x40)) {
                release = 0;
            } else {
                u32 flags = segment->flags;
                release = 1;
                if (flags & 0x10000000) {
                    release = ((u32)actor->motionState & 0x40) < release;
                }
            }
            if (release) {
                motion->state = 2;
            }
        }
        if (segment->duration > 0.0f) {
            motion->shake.y = -segment->displacement * Defs_CosineEase(motion->elapsed / segment->duration);
        } else {
            motion->shake.y = -segment->displacement;
        }
        break;
    case 2:
        if (motion->elapsed > 0.0f) {
            motion->elapsed -= g_frameElapsedTime;
        } else {
            motion->state = 0;
            motion->triggerTime = 0.0f;
        }
        if (segment->duration > 0.0f) {
            motion->shake.y = -segment->displacement * Defs_CosineEase(motion->elapsed / segment->duration);
        } else {
            motion->shake.y = -segment->displacement;
        }
        break;
    case 4:
        if (motion->elapsed < segment->duration) {
            motion->elapsed += g_frameElapsedTime;
        }
        if (segment->duration > 0.0f) {
            motion->shake.y = -segment->displacement * Defs_CosineEase(motion->elapsed / segment->duration);
        } else {
            motion->shake.y = -segment->displacement;
        }
        if (segment->flags & 0x02000000) {
            actor->flags &= ~0x2000;
        }
        break;
    }
    if (oldState != motion->state) {
        motion->action = -1;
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
 * Places the platform along its path for the frame, applying the rise, bob, shake and yaw of its segment.
 * @param actor Moving platform actor whose yaw and model height are set.
 * @param rider Motion state with the throttle, base and position.
 * @behavior The platform sits at its place along the path for the frame, with the rise, bob, shake and turn of its segment, and carries its rider.
 */
void Triggered_PositionPlatformRider(LevelActor *actor, ActorMotionState *rider) {
    CVector3 point;
    CPlatformIntelligence *segment;
    f32 t;
    f32 phase;
    f32 amp;
    CVector3 *base;
    LevelActor *owner;
    t = rider->speed;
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
    point = rider->base;
    base = &rider->base;
    point.y += segment->rise;
    if (segment->moving != 0) {
        point.x += segment->radius * Gu_Sinf(segment->angle);
        point.z += segment->radius * Math_Cosf(segment->angle);
    }
    Graphu64_InterpolateVector(&rider->carried, t, base, &point);
    switch (segment->bobMode) {
    case 0:
        rider->carried.y += segment->bob * Gu_Sinf(rider->progress);
        break;
    case 1:
        phase = rider->progress;
        amp = 0.25f;
        rider->carried.y += segment->bob * (Gu_Sinf(phase) * amp);
        rider->carried.y += segment->bob * (Gu_Sinf(phase * 1.1f) * amp);
        rider->carried.y += segment->bob * (Gu_Sinf(phase * 1.2f) * amp);
        rider->carried.y += segment->bob * (Gu_Sinf(phase * 1.3f) * amp);
        break;
    }
    rider->carried.x += rider->shake.x;
    rider->carried.y += rider->shake.y;
    rider->carried.z += rider->shake.z;
    switch (segment->yawMode) {
    case 0:
        owner->yaw = rider->baseYaw + t * ((rider->baseYaw + segment->yaw) - rider->baseYaw);
        break;
    case 1:
        if (rider->pathOptions & 0x400) {
            break;
        }
    case 2:
        owner->yaw += segment->yaw * 0.06666667f;
        break;
    }
    if (segment->moving == 0) {
        Region_SetNodeGroupHeight(owner->model, Region_GetPolygonHeight(owner->model, owner->position0.x, owner->position0.z) + rider->carried.y - owner->position0.y);
    }
}

struct Cursor;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x40, 0x44, 0x48, 0x4c, 0x50, 0x54, 0x58, 0x68, 0x6c], gap at: 0x5c. */
/**
 * Steers an actor along path nodes, blending direction, speed and orientation as it advances waypoints.
 * @param actor Path motion actor to move.
 * @param pathState Path interpolation state with the nodes and blend values.
 * @behavior An actor follows its path from waypoint to waypoint, with its heading and speed blending smoothly between them.
 */
void Triggered_AdvancePathMotion(LevelActor *actor, PathMotionInterpolationState *pathState) {
    Triple initial;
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
    pathCursor = (void *) &pathState->pathCursor;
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
        pathState->previousDirectionX = (f32) pathState->directionX;
        pathState->previousDirectionY = (f32) pathState->directionY;
        pathState->previousDirectionZ = (f32) pathState->directionZ;
        pathState->initialSecondaryAngle = (f32) pathState->secondaryAngle;
        arg0_2 = actor->yaw;
        pathState->initialTertiaryAngle = (f32) pathState->tertiaryAngle;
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
            Graphu64_SubtractVectors(&vec1, segmentNode, &actor->position0);
        } else {
            Graphu64_SubtractVectors(&vec1, targetNode, segmentNode);
        }
        Graphu64_NormalizeVec3(&vec1);
        ;
        vec1.x = pathState->previousDirectionX + pathState->directionBlend * (vec1.x - pathState->previousDirectionX);
        segmentDirectionY = pathState->previousDirectionY;
        vec1.y = segmentDirectionY + pathState->directionBlend * (vec1.y - segmentDirectionY);
        segmentDirectionZ = pathState->previousDirectionZ;
        vec1.z = segmentDirectionZ + pathState->directionBlend * (vec1.z - segmentDirectionZ);
        Graphu64_NormalizeVec3(&vec1);
        if (pathState->directionBlend >= 1.0f) {
            goto block_17;
        }
    } else {
        Graphu64_NormalizeVec3(&vec0);
        ;
        vec1.x = pathState->previousDirectionX + blendRate * (vec0.x - pathState->previousDirectionX);
        previousDirectionY = pathState->previousDirectionY;
        vec1.y = previousDirectionY + blendRate * (vec0.y - previousDirectionY);
        previousDirectionZ = pathState->previousDirectionZ;
        vec1.z = previousDirectionZ + blendRate * (vec0.z - previousDirectionZ);
        Graphu64_NormalizeVec3(&vec1);
        block_17:
        pathState->previousDirectionX = vec1.x;
        pathState->previousDirectionY = vec1.y;
        pathState->previousDirectionZ = vec1.z;
    }
    pathState->directionX = vec1.x;
    pathState->directionY = vec1.y;
    pathState->directionZ = vec1.z;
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
    pathState->nextPositionX = (f32) (actor->position0.x + vec1.x * movementSpeed * g_frameElapsedTime);
    pathState->nextPositionY = (f32) (actor->position0.y + vec1.y * movementSpeed * g_frameElapsedTime);
    pauseOrDirectionZ = vec1.z;
    pathState->nextPositionZ = (f32) (actor->position0.z + pauseOrDirectionZ * movementSpeed * g_frameElapsedTime);
    if (segmentNode->flags.half & 8) {
        if ((segmentNode->flags.word & 0x420000) == 0x420000) {
            initialHeading = pathState->initialHeading;
            actor->yaw = (f32) (initialHeading + pathState->directionBlend * (segmentNode->headingDegrees * 0.017453294f - initialHeading));
        } else {
            currentHeading = actor->yaw;
            actor->yaw = (f32) (currentHeading + (segmentNode->headingDegrees * 0.017453294f - currentHeading) * 0.1f);
        }
    } else {
        Barrel_ApplyClampedTurn(actor, (s32) pathState, 10.0f, Barrel_GetSignedAngleToPoint(actor, *(CVector3 *) &pathState->nextPositionX));
    }
    if (segmentNode->flags.half & 4) {
        if ((segmentNode->flags.word & 0x220000) == 0x220000) {
            initialSecondaryAngle = pathState->initialSecondaryAngle;
            pathState->secondaryAngle =
                (f32) (initialSecondaryAngle + pathState->directionBlend * (segmentNode->secondaryAngleDegrees * 0.017453294f - initialSecondaryAngle));
        } else {
            currentSecondaryAngle = pathState->secondaryAngle;
            pathState->secondaryAngle = (f32) (currentSecondaryAngle + (segmentNode->secondaryAngleDegrees * 0.017453294f - currentSecondaryAngle) * 0.1f);
        }
    }
    if (segmentNode->flags.half & 0x10) {
        if ((segmentNode->flags.word & 0x820000) == 0x820000) {
            initialTertiaryAngle = pathState->initialTertiaryAngle;
            pathState->tertiaryAngle =
                (f32) (initialTertiaryAngle + pathState->directionBlend * (segmentNode->tertiaryAngleDegrees * 0.017453294f - initialTertiaryAngle));
            return;
        }
        currentTertiaryAngle = (*pathState).tertiaryAngle;
        pathState->tertiaryAngle = (f32) (currentTertiaryAngle + (segmentNode->tertiaryAngleDegrees * 0.017453294f - currentTertiaryAngle) * 0.1f);
    }
}

/**
 * Empty supporting platform hook.
 * @param platform Platform, unused.
 * @param player Player, unused.
 * @behavior Does nothing, so a platform that uses it has no extra step for its rider.
 */
void Triggered_PathMotionNoOp(u8 *platform, void *player) {
}

/**
 * Chooses the motion sound id from the option's kind and variant.
 * @param context Caller context, unused.
 * @param option Sound option with the kind and variant.
 * @return The sound id.
 * @behavior The caller gets the sound that suits the motion's kind and variant.
 */
s32 Triggered_SelectMotionSound(void *context, struct TriggeredMotionSoundOption *option) {
    s32 result;
    switch (option->kind) {
    case 3:
        return 21120;
    case 1:
    case 2:
        return 21140;
    case 0:
        result = 21100;
        switch (option->variant) {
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
 * Tests the actor's world state bit and discards the result.
 * @param actorHandle Actor to test.
 * @behavior Does nothing visible, because the answer is thrown away.
 */
void Triggered_TestActorStateCallback(int actorHandle) {
    Rumble_TestActorStateBit(&g_world, (void *)actorHandle);
}

/**
 * Installs the triggered motion tables and initializes the motion state from the definition's speed.
 * @param object Player whose definition is read.
 * @param state Motion state to initialize.
 * @behavior A triggered motion gets its handlers and starts at the speed of its definition.
 */
void Triggered_InitializeMotionState(void *object, void *state)
{
    Player *actor = object;
    ActorMotionState *motionState = state;
    f32 motionScale;
    f32 value;
    f32 scaled;
    ActorMotionResource *motionResource;
    ActorMotionDefinition *motionDefinition;

    motionResource = actor->definition;
    motionScale = k_triggeredInitialMotionScale;
    motionState->table = &g_triggeredMotionDispatchTable;
    motionState->update = &g_triggeredUpdateRomEntry;
    motionState->transform = &g_triggeredTransformRomEntry;
    motionState->yaw = 0;
    motionState->pitch = 0;
    motionDefinition = &motionResource->motion;
    value = motionDefinition->speed;
    motionState->animation = 0;
    motionState->remainingCount = 0;
    motionState->reservedWord12C = 0;
    motionState->reservedWord130 = 0;
    motionState->speed = value;
    scaled = motionDefinition->speed;
    motionState->reservedWord140 = 0;
    motionState->reservedWord144 = 0;
    scaled = scaled * motionScale;
    motionState->reservedWord148 = 0;
    motionState->reservedWord14C = 0;
    motionState->reservedWord168 = 0;
    motionState->openTimer = 0;
    motionState->progress = scaled;
    if (motionResource->motion.flags & 4) {
        actor->weaponFlags = actor->weaponFlags & ~0x2000;
    }
}

/**
 * Resets the motion state to 0, requests state 0 and, for a route mode of 1, requests state 4 toward the start.
 * @param object Player to reset.
 * @param state Motion state to reset.
 * @behavior A triggered motion returns to rest, and a route mode of one sends the platform back toward its start.
 */
void Triggered_ResetMotionState(void *object, void *state) {
    Player *player = object;
    ActorMotionState *motionState = state;
    motionState->state = 0;
    Actor_RequestActorState(player, motionState, 0);
    if (motionState->routeMode == 1) {
        motionState->destination = motionState->start;
        Actor_RequestActorState(player, motionState, 4);
    }
    if (Rumble_TestActorStateBit(&g_world, player) == 0) {
        player->weaponFlags &= ~0x100;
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
