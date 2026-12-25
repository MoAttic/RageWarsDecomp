#include "Common/game_session.h"
#include "Common/rec.h"
#include "Common/breakable_hits.h"
#include "Common/animationtriggerdefinition.h"
#include "types.h"
#include "Common/world.h"
#include "Engine/actor_state_bits.h"
#if !(defined(VERSION_DE) || defined(VERSION_EU))
#endif
#if !(defined(VERSION_DE) || defined(VERSION_EU))
#endif

#if !(defined(VERSION_DE) || defined(VERSION_EU))
/* Applies a hit to a damageable object: when its descriptor takes the hit (flag 1 for hits
   without bit 0x200, flag 2 for hits with it) it lowers the health by the damage, not below
   zero, turns the remaining percentage into the damage stage with the lowest threshold above it to set
   the model and time and the stage byte, and runs Actor_RequestActorState_Damageai (kind 2 when the
   descriptor has flag 0x40, else 1) once the health reaches zero. */


/**
 * Applies a hit to a damageable object, picks its damage stage and requests the destroyed state at zero health.
 * @behavior Accepts a hit without flag 0x200 when damage flag 1 is set, and one with 0x200 when damage flag 2 is
 * set. It subtracts the damage from the health, floored at 0, and takes the stage with the lowest nonzero threshold
 * (below 100) above the remaining percentage, or stage 0 if none. It writes that stage's `model` byte to
 * `health->model` and `damageable->actor.team`, and its `time` byte to `health->time`. At zero health it requests state
 * 2 when damage flag 0x40 is set, else state 1. Compiled for the US, US rev 1 and EU X builds.
 * @param damageable Level actor whose definition holds the damage descriptor.
 * @param health The actor's state record.
 * @param hit Hit with the damage amount and flags.
 * @hazard `health->maxHealth` is not checked for 0 before the division.
 */
void DamageAI_ApplyHitEuropeanExtended(Damageable *damageable, Health *health, Hit *hit)
{
    s32 canHit = 0;
    s32 flags;
    s32 remaining;
    u8 percent;
    u8 best;
    s32 bestIndex;
    s32 i;
    s32 kind;
    Damage *damage;

    flags = ((Descriptor *)damageable->actor.definition)->damage.flags;
    damage = &((Descriptor *)damageable->actor.definition)->damage;
    bestIndex = canHit;
    if (flags & 1) {
        canHit = ((hit->flags >> 9) ^ 1) & 1;
    }
    if ((flags & 2) && (hit->flags & 0x200)) {
        canHit = 1;
    }
    if (canHit) {
        remaining = health->health - hit->damage;
        if (remaining < 0) {
            remaining = 0;
        }
        best = 100;
        health->health = remaining;
        percent = ((f32)remaining / (f32)health->maxHealth) * 100.0f;
        for (i = 0; i < 4; i++) {
            if (damage->threshold[i] < best && damage->threshold[i] != 0 &&
                percent < damage->threshold[i]) {
                best = damage->threshold[i];
                bestIndex = i;
            }
        }
        health->model = damage->model[bestIndex];
        health->time = damage->time[bestIndex];
        damageable->actor.team = damage->model[bestIndex];
        if (health->health == 0) {
            kind = 1;
            if (((Descriptor *)damageable->actor.definition)->damage.flags & 0x40) {
                kind = 2;
            }
            Actor_RequestActorState(damageable, health, kind);
        }
    }
}
#endif

#if defined(VERSION_EU_X)
unsigned int k_damageaiFragment[2] = {
    0x43C00000, 0x3FC90FDC,
};
#endif

#if defined(VERSION_EU)
/* Applies a hit to a damageable object: when its descriptor takes the hit (flag 1 for hits
   without bit 0x200, flag 2 for hits with it) it lowers the health by the damage, not below
   zero, turns the remaining percentage into the damage stage with the lowest threshold above it to set
   the model and time and the stage byte, and runs Actor_RequestActorState_Damageai (kind 2 when the
   descriptor has flag 0x40, else 1) once the health reaches zero. */


/**
 * Applies a hit to a damageable object, picks its damage stage and requests the destroyed state at zero health.
 * @behavior Accepts a hit without flag 0x200 when damage flag 1 is set, and one with 0x200 when damage flag 2 is
 * set. It subtracts the damage from the health, floored at 0, and takes the stage with the lowest nonzero threshold
 * (below 100) above the remaining percentage, or stage 0 if none. It writes that stage's `model` byte to
 * `health->model` and `damageable->actor.team`, and its `time` byte to `health->time`. At zero health it requests state
 * 2 when damage flag 0x40 is set, else state 1. Compiled for the EU build.
 * @param damageable Level actor whose definition holds the damage descriptor.
 * @param health The actor's state record.
 * @param hit Hit with the damage amount and flags.
 * @hazard `health->maxHealth` is not checked for 0 before the division.
 */
void DamageAI_ApplyHitEuropean(Damageable *damageable, Health *health, Hit *hit)
{
    s32 canHit = 0;
    s32 flags;
    s32 remaining;
    u8 percent;
    u8 best;
    s32 bestIndex;
    s32 i;
    s32 kind;
    Damage *damage;

    flags = ((Descriptor *)damageable->actor.definition)->damage.flags;
    damage = &((Descriptor *)damageable->actor.definition)->damage;
    bestIndex = canHit;
    if (flags & 1) {
        canHit = ((hit->flags >> 9) ^ 1) & 1;
    }
    if ((flags & 2) && (hit->flags & 0x200)) {
        canHit = 1;
    }
    if (canHit) {
        remaining = health->health - hit->damage;
        if (remaining < 0) {
            remaining = 0;
        }
        best = 100;
        health->health = remaining;
        percent = ((f32)remaining / (f32)health->maxHealth) * 100.0f;
        for (i = 0; i < 4; i++) {
            if (damage->threshold[i] < best && damage->threshold[i] != 0 &&
                percent < damage->threshold[i]) {
                best = damage->threshold[i];
                bestIndex = i;
            }
        }
        health->model = damage->model[bestIndex];
        health->time = damage->time[bestIndex];
        damageable->actor.team = damage->model[bestIndex];
        if (health->health == 0) {
            kind = 1;
            if (((Descriptor *)damageable->actor.definition)->damage.flags & 0x40) {
                kind = 2;
            }
            Actor_RequestActorState(damageable, health, kind);
        }
    }
}
#endif

#if defined(VERSION_DE)
/**
 * Applies a hit to a damageable object, picks its damage stage and requests the destroyed state at zero health.
 * @behavior Accepts a hit without flag 0x200 when damage flag 1 is set, and one with 0x200 when damage flag 2 is
 * set. It subtracts the damage from the health, floored at 0, and takes the stage with the lowest nonzero threshold
 * (below 100) above the remaining percentage, or stage 0 if none. It writes that stage's `model` byte to
 * `health->model` and `damageable->actor.team`, and its `time` byte to `health->time`. At zero health it requests state
 * 2 when damage flag 0x40 is set, else state 1. Compiled for the DE build.
 * @param damageable Level actor whose definition holds the damage descriptor.
 * @param health The actor's state record.
 * @param hit Hit with the damage amount and flags.
 * @hazard `health->maxHealth` is not checked for 0 before the division.
 */
void DamageAI_ApplyHitGerman(Damageable *damageable, Health *health, Hit *hit)
{
    s32 canHit = 0;
    s32 flags;
    s32 remaining;
    u8 percent;
    u8 best;
    s32 bestIndex;
    s32 i;
    s32 kind;
    Damage *damage;

    flags = ((Descriptor *)damageable->actor.definition)->damage.flags;
    damage = &((Descriptor *)damageable->actor.definition)->damage;
    bestIndex = canHit;
    if (flags & 1) {
        canHit = ((hit->flags >> 9) ^ 1) & 1;
    }
    if ((flags & 2) && (hit->flags & 0x200)) {
        canHit = 1;
    }
    if (canHit) {
        remaining = health->health - hit->damage;
        if (remaining < 0) {
            remaining = 0;
        }
        best = 100;
        health->health = remaining;
        percent = ((f32)remaining / (f32)health->maxHealth) * 100.0f;
        for (i = 0; i < 4; i++) {
            if (damage->threshold[i] < best && damage->threshold[i] != 0 &&
                percent < damage->threshold[i]) {
                best = damage->threshold[i];
                bestIndex = i;
            }
        }
        health->model = damage->model[bestIndex];
        health->time = damage->time[bestIndex];
        damageable->actor.team = damage->model[bestIndex];
        if (health->health == 0) {
            kind = 1;
            if (((Descriptor *)damageable->actor.definition)->damage.flags & 0x40) {
                kind = 2;
            }
            Actor_RequestActorState(damageable, health, kind);
        }
    }
}
#endif

#if defined(VERSION_DE)
void *k_DamageaiData[2] = {
    (void *)g_deviceDrawRomDamageEntry, (void *)g_deviceDrawRomDamageEntry,
};
#endif


struct LevelActor;

/**
 * Installs the handlers of a damageable actor and resets its draw selectors.
 * @behavior Stores the damage state table and the update, draw and hit entries in the state record, sets
 * `motion.animation` to 0 and copies the actor's `renderPass` to `motion.remainingCount`.
 * @param source Level actor whose render pass is copied.
 * @param dest The actor's state record.
 */
void DamageAI_InitializeDispatch(LevelActor *source, void *dest) {
    ((SpawnDispatchOwner *)dest)->motion.ai.modeTable = &g_damageDispatchTable;
    ((SpawnDispatchOwner *)dest)->motion.ai.advance = &g_damageUpdateRomEntry;
    ((SpawnDispatchOwner *)dest)->motion.ai.draw = &g_deviceDrawRomEntry;
    ((SpawnDispatchOwner *)dest)->motion.ai.decreaseHealth = &g_damageHitRomEntry;
    ((SpawnDispatchOwner *)dest)->motion.animation = 0;
    ((SpawnDispatchOwner *)dest)->motion.remainingCount = source->renderPass;
}

/**
 * Restores a damageable actor to the state saved in its world state bit.
 * @behavior Requests state 1 when the bit is set. Otherwise requests state 0 and sets actor flag 0x10000.
 * @param actor Actor to restore.
 * @param requestContext The actor's state record.
 */
void DamageAI_RequestCurrentActorState(LevelActor *actor, void *requestContext) {
    if (Rumble_TestActorStateBit(&g_world, actor) == 1) {
        Actor_RequestActorState(actor, requestContext, 1);
    } else {
        Actor_RequestActorState(actor, requestContext, 0);
        actor->flags |= 0x10000;
    }
}

/**
 * Runs the update callback of the actor's current state.
 * @behavior Calls `callbackOwner->ai.modeInfo->update(callbackContext, callbackOwner)` when both pointers are set.
 * @param callbackContext Actor passed to the callback.
 * @param callbackOwner State record whose current state entry holds the callback.
 */
void DamageAI_InvokeOwnerCallback(void *callbackContext, ActorMotionState *callbackOwner) {
    void *callbackHook = callbackOwner->ai.modeInfo;
    if (callbackHook != 0) {
        FuncPtr fn = ((InteractionModeInfo *)(callbackHook))->update;
        if (fn != 0) {
            ((void (*)(void *, ActorMotionState *))fn)(callbackContext, callbackOwner);
        }
    }
}

/**
 * Returns the actor definition's activation sound, with a default.
 * @behavior Reads the word at definition offset 0x24.
 * @param owner Actor whose definition is read.
 * @return That word when nonzero, otherwise 21300.
 * @hazard The definition pointer is not NULL checked.
 */
int DamageAI_GetActivationSound(void *owner) {
    int activationSound = ((Hold5324 *)((LevelActor *)owner)->definition)->r.sound;
    if (activationSound != 0) {
        return activationSound;
    }
    return 21300;
}

/**
 * Returns the activation mode from the actor's definition.
 * @behavior Reads `activationMode` at definition offset 0x2C.
 * @param actor Actor whose definition is read.
 * @return The mode word; DamageAI_ActivateActor treats 0 as "clear flags 0x2000 and 0x100".
 * @hazard The definition pointer is not NULL checked.
 */
int DamageAI_GetActivationMode(void *actor) {
    return ((Obj5324 *)actor)->holder->r.activationMode;
}

/**
 * Activates a damageable actor: saves its state bit, fires its links and plays its activation effects.
 * @behavior Sets the world state bit and dispatches links with event 0x40000. Clears actor flag 0x10000 when
 * `activationContext[1]` (health) is 0, and flags 0x2000 and 0x100 when the activation mode is 0. When
 * `g_world.mode` is 4 it plays the definition sound unless it is -1, spawns the effect kind unless it is -1, plays
 * the flagged effect masks once (emission flag 4) and recycles the actor's particles. Otherwise, or if the mode is
 * no longer 4 afterwards, it clears flag 0x100 and sets flag 0x08000000.
 * @param actor Actor to activate.
 * @param activationContext The actor's state record: word 0 takes the emission flags, word 1 is the health.
 */
void DamageAI_ActivateActor(Obj5324 *actor, s32 *activationContext) {
    s32 mode;
    Rec5324 *activationRecord;
    Shared_World *pFlag;

    activationRecord = &actor->holder->r;
    pFlag = &g_world;
    Rumble_SetActorStateBit(pFlag, actor, 1);
    Link_DispatchActorLinks(actor, 0x40000, actor);
    if (activationContext[1] == 0) {
        actor->flags = actor->flags & 0xFFFEFFFF;
    }
    if (activationRecord->activationMode == 0) {
        actor->flags &= ~0x2000;
        actor->flags &= ~0x100;
    }
    mode = pFlag->mode;
    if (mode == 4) {
        if (activationRecord->soundIdWord.whole != -1) {
            SoundElement_PlaySoundAtPosition(activationRecord->soundIdWord.half.id, actor->pos.v, 0, -1);
        }
        if (activationRecord->spawnEffectKind != -1) {
            Barrel_SpawnActorEffect(actor, activationRecord->spawnEffectKind, actor->pos.t, 0);
        }
        Barrel_SpawnFlaggedEffects(actor, activationContext, 4, activationRecord->primaryEffectMask, activationRecord->secondaryEffectMask);
        /* Fx_RecycleOwnerParticles unlinks the walker by the object's 32-bit identity;
         * the registry holds those identities as s32. */
        Fx_RecycleOwnerParticles(&g_gameSession.hud.actors, (s32)actor);
        if (pFlag->mode != mode) {
            goto block_10;
        }
    } else {
block_10:
        actor->flags = (actor->flags & ~0x100) | 0x08000000;
    }
}

/**
 * Removes a damageable actor once an animation cycle of its state has finished, if its definition asks for it.
 * @behavior When `hitState->ai.animationPlayed` (finished cycles) is nonzero and damage flag 4 is set, clears actor
 * flags 0x2000 and 0x100.
 * @param breakableHitContext Level actor, viewed as a hit context.
 * @param hitState The actor's state record.
 */
void DamageAI_ClearCollisionFlagsOnHit(BreakableHitContext *breakableHitContext, ActorMotionState *hitState) {
    char *nested = breakableHitContext->descriptor;
    if (hitState->ai.animationPlayed != 0 &&
        (((struct Descriptor *)nested)->damage.flags & 0x4) != 0) {
        unsigned int flags = breakableHitContext->flags;
        flags &= ~0x2000;
        flags &= ~0x100;
        breakableHitContext->flags = flags;
    }
}

/**
 * Returns the word at offset 0x40 of the actor's definition.
 * @behavior Reads and returns that word without changing anything.
 * @param object Actor whose definition is read.
 * @return The 32-bit value.
 * @hazard The definition pointer is not NULL checked.
 */
int DamageAI_GetDefinitionValue(void *object) {
    return ((struct Access_s32_40 *) ((LevelActor *) object)->definition)->field;
}
