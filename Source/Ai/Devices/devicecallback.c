#include "Common/animationtriggerdefinition.h"
#include "Common/breakable_hits.h"
#include "Common/listheader.h"
#include "Ai/Devices/devicecallback.h"

/**
 * Fires the links and effects of a device that has been activated.
 * @behavior Clears actor flag 0x10000, dispatches links with event 0x40000, and clears flags 0x2000 and 0x100 when
 * the activation mode is 0. When `g_world.mode` is 4 it plays the definition sound at the actor unless it is -1,
 * spawns the effect kind unless it is -1 and plays the flagged effect masks once (emission flag 8).
 * @param actor Activated device actor.
 * @param responseContext State record whose first word takes the emission flags.
 * @hazard The definition pointer is not NULL checked.
 */
void Device_RespondToActivation(LevelActor *actor, void *responseContext) {
    Damage *activationRecord;

    activationRecord = &((Descriptor *)actor->definition)->damage;
    actor->flags = actor->flags & 0xFFFEFFFF;
    Link_DispatchActorLinks(actor, 0x40000, actor);
    if (activationRecord->goDeathAnimation == 0) {
        actor->flags &= ~0x2000;
        actor->flags &= ~0x100;
    }
    if (g_world.mode == 4) {
        if (activationRecord->goDeathSoundEffect.whole != -1) {
            SoundElement_PlaySoundAtPosition(activationRecord->goDeathSoundEffect.half.id, actor->position0, 0, -1);
        }
        if (activationRecord->goDeathParticleEffect != -1) {
            Barrel_SpawnActorEffect(actor, activationRecord->goDeathParticleEffect, *(Triple *)&actor->position0, 0);
        }
        Barrel_SpawnFlaggedEffects(actor, responseContext, 8, activationRecord->goDeathPickupsFlag1, activationRecord->goDeathPickupsFlag2);
    }
}

/**
 * Removes a device once an animation cycle of its state has finished, if its definition asks for it.
 * @behavior When the state record's `animationPlayed` (finished cycles) is nonzero and definition flag 0x20 is set,
 * clears actor flags 0x2000 and 0x100.
 * @param levelActor Level actor to change.
 * @param hitState The actor's state record.
 */
void Device_ClearCollisionFlagsOnHit(void *levelActor, void *hitState) {
    LevelActor *object = levelActor;
    BreakableDefinition *nested = (void *)object->definition;
    ActorMotionState *state = hitState;
    if (state->ai.animationPlayed != 0 &&
        (nested->flags & 0x20) != 0) {
        unsigned int flags = object->flags;
        flags &= ~0x2000;
        flags &= ~0x100;
        object->flags = flags;
    }
}

/**
 * Draws an actor's model with the part selected by its state record.
 * @behavior Sets the actor's `mask` to `1 << owner->motion.animation`. When `lookup->drawModel` is nonzero, queues one
 * model
 * instance with the current lighting buffer and `owner->motion.remainingCount`
 * as the last argument.
 * @param levelActor Actor being drawn.
 * @param spawnDispatchOwner The actor's state record.
 * @param modelLookup Draw settings with the draw flag and model.
 * @hazard The shift count `owner->motion.animation` is not range checked.
 */
void Device_DrawSpawnedModel(void *levelActor, void *spawnDispatchOwner, void *modelLookup) {
    LevelActor *actor = levelActor;
    SpawnDispatchOwner *owner = spawnDispatchOwner;
    Lookup *lookup = modelLookup;

    actor->mask = 1 << owner->motion.animation;
    if (lookup->drawModel != 0) {
        Geometry_QueueModelInstance(lookup->value, actor->animationMatrices, 1,
                        &actor->lighting[g_lightingBufferIndex], 0, owner->motion.remainingCount);
    }
}

/**
 * Switches a device to its active state and saves that in its state bit.
 * @behavior Requests state 1, then sets the actor's world state bit.
 * @param actor Actor to change.
 * @param requestContext The actor's state record.
 */
void Device_RequestAndSetActiveState(void *actor, void *requestContext) {
    Actor_RequestActorState(actor, requestContext, 1);
    Rumble_SetActorStateBit(&g_world, actor, 1);
}

/**
 * Sets the saved state bit of the actor a trigger targets.
 * @behavior Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 1.
 * @param trigger Trigger naming the target level and actor.
 * @hazard The level and actor indices are not range checked here.
 */
void Device_EnableTriggerActor(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 1);
}

/**
 * Extracts bit 0x200 of a hit's flags.
 * @behavior Reads the flags word at offset 0x0C of the hit record.
 * @param object Hit record to read.
 * @return 0x200 when the bit is set, otherwise 0.
 */
unsigned int Device_GetHitStateBit(void *object) {
    struct Hit *hit = object;
    return hit->flags & 0x200;
}

/**
 * Reports whether bit 0x200 of a hit's flags is clear.
 * @behavior Reads the flags word of the hit record without changing it.
 * @param hitRecord Hit record to read.
 * @return 1 when the bit is clear, otherwise 0.
 */
int Device_IsHitStateBitClear(Hit *hitRecord) {
    return ((hitRecord->flags >> 9) ^ 1) & 1;
}
