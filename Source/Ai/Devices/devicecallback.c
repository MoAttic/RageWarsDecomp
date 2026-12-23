#include "Common/animationtriggerdefinition.h"
#include "Common/breakable_hits.h"
#include "Common/listheader.h"

/**
 * Dispatches the actor's activation links and, in play mode, plays its activation sound and spawns its effects.
 * @param actor Activated device actor.
 * @param responseContext Context passed to the flagged effect spawn.
 * @behavior A device that switches on tells its links, and in play it also plays its sound and shows its effect.
 */
void Device_RespondToActivation(Obj54E0 *actor, void *responseContext) {
    Rec54E0 *activationRecord;

    activationRecord = &actor->holder->r;
    actor->flags = actor->flags & 0xFFFEFFFF;
    Link_DispatchActorLinks(actor, 0x40000, actor);
    if (activationRecord->activationMode == 0) {
        actor->flags &= ~0x2000;
        actor->flags &= ~0x100;
    }
    if (g_world.mode == 4) {
        if (activationRecord->soundIdWord.whole != -1) {
            SoundElement_PlaySoundAtPosition(activationRecord->soundIdWord.half.id, actor->pos.v, 0, -1);
        }
        if (activationRecord->spawnEffectKind != -1) {
            Barrel_SpawnActorEffect(actor, activationRecord->spawnEffectKind, actor->pos.t, 0);
        }
        Barrel_SpawnFlaggedEffects(actor, responseContext, 8, activationRecord->primaryEffectMask, activationRecord->secondaryEffectMask);
    }
}

/**
 * Clears the actor's collision flags 0x2000 and 0x100 when the hit state is active and the definition flag 0x20 is set.
 * @param levelActor Level actor to change.
 * @param hitState Breakable hit state view.
 * @behavior A hit that makes the device active also makes it non solid and hidden.
 */
void Device_ClearCollisionFlagsOnHit(void *levelActor, void *hitState) {
    LevelActor *object = levelActor;
    BreakableDefinition *nested = (void *)object->definition;
    ActorMotionState *state = hitState;
    if (state->actionPending != 0 &&
        (nested->flags & 0x20) != 0) {
        unsigned int flags = object->flags;
        flags &= ~0x2000;
        flags &= ~0x100;
        object->flags = flags;
    }
}

/**
 * Sets the actor's draw mask from the owner's spawn index and queues its model instance when the lookup allows drawing.
 * @param levelActor Level actor being drawn.
 * @param spawnDispatchOwner Spawn dispatch owner with the spawn index and remaining count.
 * @param modelLookup Lookup with the draw flag and the model.
 * @behavior A spawned model shows the variant its spawn index selects.
 */
void Device_DrawSpawnedModel(void *levelActor, void *spawnDispatchOwner, void *modelLookup) {
    LevelActor *actor = levelActor;
    SpawnDispatchOwner *owner = spawnDispatchOwner;
    Lookup *lookup = modelLookup;

    actor->mask = 1 << owner->spawn;
    if (lookup->drawModel != 0) {
        Geometry_QueueModelInstance(lookup->value, actor->animationMatrices, 1,
                        &actor->lighting[g_lightingBufferIndex], 0, owner->remaining);
    }
}

/**
 * Requests actor state 1 and sets the actor's world state bit.
 * @param actor Actor to change.
 * @param requestContext State controller passed to the state request.
 * @behavior The actor is asked to switch on and counts as on in the world.
 */
void Device_RequestAndSetActiveState(void *actor, void *requestContext) {
    Actor_RequestActorState(actor, requestContext, 1);
    Rumble_SetActorStateBit(&g_world, actor, 1);
}

/**
 * Sets the world state bit of the trigger's actor.
 * @param trigger Trigger with the owner and actor.
 * @behavior The actor the trigger controls is switched on.
 */
void Device_EnableTriggerActor(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 1);
}

/**
 * Returns the hit flag bit 0x200 that marks the object active.
 * @param object Hit record to read.
 * @return The masked bit, nonzero when set.
 * @behavior A nonzero result means a hit has marked the object active.
 */
unsigned int Device_GetHitStateBit(void *object) {
    struct Hit *hit = object;
    return hit->flags & 0x200;
}

/**
 * Reports whether the hit flag bit 0x200 is clear.
 * @param hitRecord Hit record to read.
 * @return 1 when the bit is clear, otherwise 0.
 * @behavior A nonzero result means no hit has marked the object active.
 */
int Device_IsHitStateBitClear(Hit *hitRecord) {
    return ((hitRecord->flags >> 9) ^ 1) & 1;
}
