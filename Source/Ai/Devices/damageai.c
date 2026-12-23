#include "Common/game_session.h"
#include "Common/shared_voidcallback.h"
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
 * Applies a hit to a damageable object, lowering its health and picking the damage stage, and requests the destroyed state at zero health.
 * @param damageable Damageable object with its damage descriptor and stage.
 * @param health Health record that is lowered and given the model and time.
 * @param hit Hit with the damage and flags.
 * @behavior A hit lowers a damageable object's health and moves it to the matching damage stage, and a spent object is destroyed.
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

    flags = damageable->desc->damage.flags;
    damage = &damageable->desc->damage;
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
        damageable->stage = damage->model[bestIndex];
        if (health->health == 0) {
            kind = 1;
            if (damageable->desc->damage.flags & 0x40) {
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
 * Applies a hit to a damageable object, lowering its health and picking the damage stage, and requests the destroyed state at zero health.
 * @param damageable Damageable object with its damage descriptor and stage.
 * @param health Health record that is lowered and given the model and time.
 * @param hit Hit with the damage and flags.
 * @behavior A hit lowers a damageable object's health and moves it to the matching damage stage, and a spent object is destroyed.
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

    flags = damageable->desc->damage.flags;
    damage = &damageable->desc->damage;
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
        damageable->stage = damage->model[bestIndex];
        if (health->health == 0) {
            kind = 1;
            if (damageable->desc->damage.flags & 0x40) {
                kind = 2;
            }
            Actor_RequestActorState(damageable, health, kind);
        }
    }
}
#endif

#if defined(VERSION_DE)
/**
 * Applies a hit to a damageable object, lowering its health and picking the damage stage, and requests the destroyed state at zero health.
 * @param damageable Damageable object with its damage descriptor and stage.
 * @param health Health record that is lowered and given the model and time.
 * @param hit Hit with the damage and flags.
 * @behavior A hit lowers a damageable object's health and moves it to the matching damage stage, and a spent object is destroyed.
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

    flags = damageable->desc->damage.flags;
    damage = &damageable->desc->damage;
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
        damageable->stage = damage->model[bestIndex];
        if (health->health == 0) {
            kind = 1;
            if (damageable->desc->damage.flags & 0x40) {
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


struct Owner;

/**
 * Installs the damage callbacks, update, draw and hit entries in the dispatch owner and copies the actor's render pass.
 * @param source Level actor whose render pass is copied.
 * @param dest Spawn dispatch owner to initialize.
 * @behavior A damageable actor gets its damage, update, draw and hit handlers and keeps its render pass.
 */
void DamageAI_InitializeDispatch(LevelActor *source, void *dest) {
    ((SpawnDispatchOwner *)dest)->callbacks = &g_damageDispatchTable;
    ((SpawnDispatchOwner *)dest)->update = &g_damageUpdateRomEntry;
    ((SpawnDispatchOwner *)dest)->draw = &g_deviceDrawRomEntry;
    ((SpawnDispatchOwner *)dest)->hit = &g_damageHitRomEntry;
    ((SpawnDispatchOwner *)dest)->spawn = 0;
    ((SpawnDispatchOwner *)dest)->remaining = source->renderPass;
}

/**
 * Requests actor state 1 when its world state bit is set, otherwise state 0 and sets flag 0x10000.
 * @param actor Actor to change.
 * @param requestContext State controller passed to the state request.
 * @behavior An actor that is on stays on, and one that is off goes idle and becomes solid.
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
 * Calls the owner hook's callback when one is set.
 * @param callbackContext Context passed to the callback.
 * @param callbackOwner Callback owner holding the hook.
 * @behavior An owner with a callback gets it called, and an owner without one is unaffected.
 */
void DamageAI_InvokeOwnerCallback(void *callbackContext, Shared_CallbackOwner *callbackOwner) {
    void *callbackHook = callbackOwner->hook;
    if (callbackHook != 0) {
        FuncPtr fn = ((Shared_CallbackHook *)(callbackHook))->callback;
        if (fn != 0) {
            ((void (*)(void *, Shared_CallbackOwner *))fn)(callbackContext, callbackOwner);
        }
    }
}

/**
 * Returns the activation sound of the owner's track record, or 21300 when it is zero.
 * @param owner Owner whose track record is read.
 * @return The activation sound id.
 * @behavior Callers learn which sound plays when the actor switches on, with a stock sound when none is set.
 */
int DamageAI_GetActivationSound(void *owner) {
    int activationSound = ((Hold5324 *)((struct Owner *)owner)->track)->r.sound;
    if (activationSound != 0) {
        return activationSound;
    }
    return 21300;
}

/**
 * Returns the activation mode of the actor's holder record.
 * @param actor Actor whose holder record is read.
 * @return The activation mode.
 * @behavior Callers learn how the actor switches on.
 */
int DamageAI_GetActivationMode(void *actor) {
    return ((Obj5324 *)actor)->holder->r.activationMode;
}

/**
 * Activates an actor: sets its world state bit, dispatches its links and, in play mode, plays its sound and spawns its effects.
 * @param actor Actor to activate.
 * @param activationContext Activation context, its second word clears flag 0x10000 when zero.
 * @behavior An actor switches on and tells its links, and in play it also plays its sound and shows its effect.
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
 * Clears the collision flags 0x2000 and 0x100 when the hit state is active and the descriptor damage flag 4 is set.
 * @param breakableHitContext Breakable context with the descriptor and flags.
 * @param hitState Breakable hit state view.
 * @behavior A hit that makes the actor active also makes it non solid and hidden.
 */
void DamageAI_ClearCollisionFlagsOnHit(BreakableHitContext *breakableHitContext, ActorMotionState *hitState) {
    char *nested = breakableHitContext->descriptor;
    if (hitState->actionPending != 0 &&
        (((struct Descriptor *)nested)->damage.flags & 0x4) != 0) {
        unsigned int flags = breakableHitContext->flags;
        flags &= ~0x2000;
        flags &= ~0x100;
        breakableHitContext->flags = flags;
    }
}

/**
 * Returns the field of the owner's track record.
 * @param object Owner whose track record is read.
 * @return The field value.
 * @behavior Callers read one value from the track record of the owner.
 */
int DamageAI_GetDefinitionValue(void *object) {
    return ((struct Access_s32_40 *) ((struct Owner *) object)->track)->field;
}
