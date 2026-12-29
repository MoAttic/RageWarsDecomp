#include "Common/packed_callback_symbols.h"
#include "Common/breakable_hits.h"
#include "Engine/lists.h"
#include "Ai/Player/playerai_findtransientplayer.h"
#include "Ai/Player/player_getammocapacity.h"
#include "Engine/gregion.h"
#include "Engine/scene_drawtransitioncoloroverlay.h"
#include "Particle/ghot_dispatchattachmenteffects_data.h"
#include "Common/animationtriggerdefinition.h"
#include "Common/results.h"
#include "Common/session_state.h"
#include "types.h"
#include "Common/world.h"
#include "Engine/actor_state_bits.h"
#include "Engine/session.h"
#include "Engine/Animpool/animpool_spawnsceneeffect.h"
#include "Ai/Devices/spawnai.h"

/* Dispatch configured object, particle, or weighted-choice spawns and update the owner count. */


struct Context;



/**
 * Returns the ammo pickup choice table.
 * @behavior Returns `g_spawnChoices`, the table filtered by ammo capacity when `g_gameSettings.local` is 0.
 * @return Pointer to the first entry of a table ended by id -1.
 */
static __inline__ SpawnChoice *spawnTable0(void) {
    return g_spawnChoices;
}

/**
 * Returns the unfiltered table for definition flag 0x20 when `g_gameSettings.local` is nonzero.
 * @behavior Returns `g_spawnChoices + 1`.
 * @return Pointer into the shared spawn choices.
 */
static __inline__ SpawnChoice *spawnTable1(void) {
    return g_spawnChoices + 1;
}

/**
 * Returns the default health pickup choice table.
 * @behavior Returns `g_spawnHealthChoices`.
 * @return Pointer to the table.
 */
static __inline__ SpawnChoice *spawnTable2(void) {
    return g_spawnHealthChoices;
}

/**
 * Returns the health pickup choice table used when `g_world.visibilityEnabled` is nonzero.
 * @behavior Returns `g_spawnHealthChoicesVisible`.
 * @return Pointer to the table.
 */
static __inline__ SpawnChoice *spawnTable3(void) {
    return g_spawnHealthChoicesVisible;
}

/**
 * Returns the unfiltered table for definition flag 0x40 when `g_gameSettings.local` is nonzero.
 * @behavior Returns `g_spawnChoices + 9`.
 * @return Pointer into the shared spawn choices.
 */
static __inline__ SpawnChoice *spawnTable4(void) {
    return g_spawnChoices + 9;
}

/**
 * Returns the table for definition flag 0x80 when `g_gameSettings.local` is 0.
 * @behavior Returns `g_spawnChoices + 13`.
 * @return Pointer into the shared spawn choices.
 */
static __inline__ SpawnChoice *spawnTable5(void) {
    return g_spawnChoices + 13;
}

/**
 * Returns the availability-filtered table for definition flag 0x80 when `g_gameSettings.local` is nonzero.
 * @behavior Returns `g_spawnChoices + 14`.
 * @return Pointer into the shared spawn choices.
 */
static __inline__ SpawnChoice *spawnTable6(void) {
    return g_spawnChoices + 14;
}

/**
 * Returns the flag carrier value that blocks spawning another flag.
 * @behavior Reads `g_gameSettings.counters.m_CTFPlayerWithFlag`.
 * @return Nonzero while a player carries the flag, otherwise 0.
 */
static __inline__ s32 spawnBlocked(void) {
    return g_gameSettings.counters.m_CTFPlayerWithFlag;
}

/**
 * Gates the spawning of id 2127; every other id is always allowed.
 * @behavior For 2127, refuses when any actor in `g_spawnedActorList` has definition kind 4, or when any human
 * player holds ammo in slot 5.
 * @param id Spawn id to test.
 * @return 1 when the spawn is allowed, otherwise 0.
 */
static __inline__ s32 available(s32 id) {
    SceneEffect *actor;
    if (id == 2127) {
        actor = g_spawnedActorList.head;
        while (actor) {
            if (actor->actor.definition->kind == 4) {
                return 0;
            }
            actor = actor->next;
        }
        return Playerai_CountLocalActivePlayers(&g_playerViewRenderContext) == 0;
    }
    return 1;
}

/**
 * Applies the id 2127 spawn restriction to a weighted choice entry.
 * @behavior For 2127, refuses when any actor in `g_spawnedActorList` has definition kind 4, or when any human
 * player holds ammo in slot 5. Other ids pass.
 * @param id Choice id to test.
 * @return 1 when the choice is allowed, otherwise 0.
 */
static __inline__ s32 availableChoice(s32 id) {
    SceneEffect *actor;
    if (id != 2127) {
        id = 1;
        goto done;
    }
    actor = g_spawnedActorList.head;
    while (actor) {
        if (actor->actor.definition->kind == 4) {
            return id = 0;
        }
        actor = actor->next;
    }
    return id = Playerai_CountLocalActivePlayers(&g_playerViewRenderContext) == 0;
done:
    return id;
}

/**
 * Identity copy of a spawn id.
 * @behavior Returns `id` on both sides of a sign test; it has no other effect.
 * @param id Spawn id.
 * @return `id` unchanged.
 */
static __inline__ s32 copySpawnId(s32 id) {
    if (id < 0) {
        return id;
    }
    return id;
}

/**
 * Spawns one model effect for a spawner and charges it against the spawner's budget.
 * @behavior Skips id 3031 while CTF is on and a player carries the flag. In controller mode 1, id 5000 becomes
 * `g_currentStagePreset->recorded + 5000`, and nothing spawns if that is 5000. On a successful
 * SetN64_SpawnModelEffect (with `owner->motion.animation` as the live counter) it zeroes the effect's state, decrements
 * `owner->motion.remainingCount` and spawns effect group 285 on it.
 * @param object Spawning actor, which supplies the rotation.
 * @param id Model id.
 * @param position Spawn position.
 * @param owner The spawner's state record.
 * @param world Ground polygon that owns the effect.
 */
static __inline__ void spawn(LevelActor *object, s32 id,
        CVector3 position, SpawnDispatchOwner *owner, struct Node75 *world) {
    SceneEffect *actor;
    id = copySpawnId(id);
    if (id == 3031 && g_gameSettings.counters.m_bCTFOn && spawnBlocked()) {
        return;
    }
    if (id == 5000 && g_gameSettings.controllerMode == 1) {
        id = g_currentStagePreset->recorded + 5000;
        if (id == 5000) {
            return;
        }
    }
    actor = SetN64_SpawnModelEffect(&g_modelEffectPool, &owner->motion.animation, id,
        object->position1, position, world, 0);
    if (actor) {
        actor->actor.collisionEnabled = 0;
        owner->motion.remainingCount--;
        Barrel_SpawnActorEffect(actor, 285, *(Triple *)&actor->actor.position0, 0);
    }
}

/**
 * Spawns the pickup chosen by the weighted draw and charges it against the spawner's budget.
 * @behavior Skips id 3031 while CTF is on and a player carries the flag. In controller mode 1, id 5000 becomes
 * `g_currentStagePreset->recorded + 5000`, and nothing spawns if that is 5000. On a successful spawn it zeroes the
 * effect's state, decrements `owner->motion.remainingCount` and spawns effect group 285 on it.
 * @param object Spawning actor, which supplies the rotation.
 * @param owner The spawner's state record.
 * @param id Chosen model id.
 * @param world Ground polygon that owns the effect.
 * @param position Spawn position.
 */
static __inline__ void spawnSelected(LevelActor *object, SpawnDispatchOwner *owner, s32 id,
        struct Node75 *world, CVector3 position) {
    SceneEffect *actor;
    if (id == 3031 && g_gameSettings.counters.m_bCTFOn && spawnBlocked()) {
        return;
    }
    if (id == 5000 && g_gameSettings.controllerMode == 1) {
        id = g_currentStagePreset->recorded + 5000;
        if (id == 5000) {
            return;
        }
    }
    actor = SetN64_SpawnModelEffect(&g_modelEffectPool, &owner->motion.animation, id,
        object->position1, position, world, 0);
    if (actor) {
        actor->actor.collisionEnabled = 0;
        owner->motion.remainingCount--;
        Barrel_SpawnActorEffect(actor, 285, *(Triple *)&actor->actor.position0, 0);
    }
}

/**
 * Spawns one scene effect for a spawner and charges it against the spawner's budget.
 * @behavior Calls Animpool_SpawnSceneEffect with the object's scale and rotation and `owner->motion.animation` as the
 * live
 * counter; decrements `owner->motion.remainingCount` when an effect results.
 * @param object Spawning actor.
 * @param owner The spawner's state record.
 * @param position Spawn position.
 * @param velocity Passed as the effect's color vector.
 * @param type Effect model id.
 * @param entry Actor definition of the effect.
 * @param world Passed as the effect owner word.
 */
static __inline__ void spawnParticles(LevelActor *object, SpawnDispatchOwner *owner,
        CVector3 position, CVector3 velocity, s32 type, s32 *entry, struct Node75 *world) {
    if (Animpool_SpawnSceneEffect(&g_sceneEffectPool, type, 0, (struct ActorDefinitionHeader *)entry, world, position,
            object->yaw, object->position1, velocity, &owner->motion.animation)) {
        owner->motion.remainingCount--;
    }
}

/**
 * Spawns a particle group for a spawner and charges each particle against the spawner's budget.
 * @behavior Calls Particle_SpawnEffectGroup with the object as source and owner and `owner->motion.animation` as the
 * live
 * counter, then subtracts the returned number from `owner->motion.remainingCount`.
 * @param object Spawning actor.
 * @param owner The spawner's state record.
 * @param position Spawn position.
 * @param count Effect group id, passed as the `kind` argument.
 */
static __inline__ void spawnGroup(LevelActor *object, SpawnDispatchOwner *owner,
        CVector3 position, s32 count) {
    owner->motion.remainingCount -= Particle_SpawnEffectGroup((EffectSystem *)g_actorParticleEffectSystem, object, object, &owner->motion.animation,
            0, count, object->position1, object->rotation, position, 0, -1, 0);
}


/* Words preceding the jump table. */
#if defined(VERSION_EU)
const u32 k_spawnaiConstants[2] = {
    0x00031880, 0x96230004,
};
#endif

/**
 * Spawns what a spawner's definition selects: a model, a scene effect, a particle group or a weighted pickup.
 * @behavior Raises the spawn height to the floor when the actor stands in a region. Kind 0 reads the definition named by
 * `selector`: type 8 spawns its model if id 2127 rules allow; types 1 to 7, 9 and 10 spawn a scene effect. Kind 1
 * spawns a particle group. Kind 2 draws up to three candidates for definition flags 0x20, 0x40 and 0x80: from fixed
 * tables when `g_gameSettings.local` is nonzero, else filtered by the first player's ammo room and health below
 * 25600. It then draws one with equal weight and spawns it. It does nothing with no candidate, no player, or
 * another kind.
 * @param object Spawner actor.
 * @param owner The spawner's state record.
 * @hazard `Lists_ChooseWeightedEntry` takes a modulus by the table's total weight without a zero check.
 */
void SpawnAI_DispatchSpawnChoice(LevelActor *object, SpawnDispatchOwner *owner) {
    CVector3 position;
    CVector3 velocity;
    WeightedTable picker;
    WeightedTable otherPicker;
    struct Node75 *world;
    SpawnDefinition *definition;
    s32 *entry;
    SpawnChoice *choice;
    SceneEffect *actor;
    s32 first, second;
    s32 third;
    s32 id;
    s32 context;
    f32 height;
    Shared_Game *settings;

    definition = &((ActorActionDescriptor *)object->definition)->info;
    position = object->position0;
    world = object->region;
    if (world) {
        height = Region_GetPolygonHeight(world, object->position0.x, object->position0.z);
        if (position.y < height) {
            position.y = height;
        }
    }
    switch (definition->kind) {
    case 0:
        entry = Scene_GetActorDefinition(&g_world, definition->selector);
        switch (*entry) {
        case 8:
            id = Scene_GetModelIdAtIndex(&g_world, definition->id);
            if (!available(id)) {
                return;
            }
            spawn(object, id, position, owner, world);
            return;
        case 1: case 2: case 3: case 4: case 5:
        case 6: case 7: case 9: case 10:
            velocity.x = definition->velocity.x;
            velocity.y = definition->velocity.y;
            velocity.z = definition->velocity.z;
            spawnParticles(object, owner, position, velocity, definition->id, entry, world);
            break;
        }
        return;
    case 1:
        spawnGroup(object, owner, position, definition->count);
        return;
    case 2:
        first = -1;
        second = -1;
        third = -1;
        settings = &g_gameSettings;
        if (settings->local) {
            if (definition->flags & 0x20) {
                first = (s16)Lists_ChooseWeightedEntry((s16 *)spawnTable1());
            }
            if (definition->flags & 0x40) {
                second = (s16)Lists_ChooseWeightedEntry((s16 *)spawnTable4());
            }
            if (definition->flags & 0x80) {
                Lists_ClearWeightedTable(&otherPicker);
                choice = spawnTable6();
                while (choice->id != -1) {
                    if (availableChoice(choice->id)) {
                        Lists_AppendWeightedEntry(&otherPicker, choice->id, choice->weight);
                    }
                    choice++;
                }
                third = (s16)Lists_ChooseWeightedTableEntry(&otherPicker);
            }
        } else {
            /* The game settings sit inside the menu data block; recover the block start from them so the settings address is built once. */
            context = Playerai_GetFirstPlayer((u8 *)&g_gameSettings - ((char *)&((Shared_MenuData *)0)->game - (char *)0));
            if (!context) {
                return;
            }
            if (definition->flags & 0x20) {
                Lists_ClearWeightedTable(&picker);
                choice = spawnTable0();
                while (choice->id != -1) {
                    if (Player_IsAmmoPickupBelowCapacity((void *)context, choice->id)) {
                        Lists_AppendWeightedEntry(&picker, choice->id, choice->weight);
                    }
                    choice++;
                }
                first = (s16)Lists_ChooseWeightedTableEntry(&picker);
            }
            if (definition->flags & 0x40) {
                Lists_ClearWeightedTable(&picker);
                choice = spawnTable2();
                if (g_world.visibilityEnabled) {
                    choice = spawnTable3();
                }
                while (choice->id != -1) {
                    if (Playerai_IsHealthBelowThreshold((void *)context, choice->id)) {
                        Lists_AppendWeightedEntry(&picker, choice->id, choice->weight);
                    }
                    choice++;
                }
                second = (s16)Lists_ChooseWeightedTableEntry(&picker);
            }
            if (definition->flags & 0x80) {
                third = (s16)Lists_ChooseWeightedEntry((s16 *)spawnTable5());
            }
        }
        Lists_ClearWeightedTable(&picker);
        if (first != -1) {
            Lists_AppendWeightedEntry(&picker, first, 100);
        }
        if (second != -1) {
            Lists_AppendWeightedEntry(&picker, second, 100);
        }
        if (third != -1) {
            Lists_AppendWeightedEntry(&picker, third, 100);
        }
        if (!picker.count) {
            return;
        }
        id = (s16)Lists_ChooseWeightedTableEntry(&picker);
        spawnSelected(object, owner, id, world, position);
        return;
    }
}

/**
 * Installs the handlers of a spawner actor.
 * @behavior Stores the spawn state table and update entry, and clears actor flag 0x2000 when the actor type is 1604
 * or definition flag 8 is set.
 * @param levelActor Actor being initialized.
 * @param actorMotionState The actor's state record.
 */
void SpawnAI_InitializeActorDispatch(void *levelActor, void *actorMotionState) {
    LevelActor *actor = levelActor;
    ActorMotionState *state = actorMotionState;
    BreakableDefinition *inner = (BreakableDefinition *)actor->definition;

    state->ai.modeTable = &g_spawnActorDispatchTable;
    state->ai.advance = &g_spawnCallbackRomEntry;
    if ((actor->type == 1604) ||
        (inner->flags & 8)) {
        actor->flags &= ~0x2000;
    }
}

/**
 * Arms a spawner with its first random delay and its spawn budget.
 * @behavior When definition flag 0x10 is set and `g_gameSettings.local` is 0 or `maxPlayers` is not 1, only clears
 * actor flag 0x100. Otherwise sets the delay to a random value between `k_spawnActionMinimumDelay` and
 * `k_spawnActionMaximumDelay`, zeroes the live count (`ai.modeTime`), sets the remaining spawn count (`finiteTotal`) from
 * the definition, clears actor flag 0x2000 for type 1604 or definition flag 8, and requests state 0.
 * @param actor Spawner actor.
 * @param action The actor's state record.
 * @note The final clear of flag 0x100 after the state request cannot be reached with unchanged settings, because
 * every flag 0x10 spawner that gets that far has `maxPlayers` equal to 1.
 */
void SpawnAI_InitializeActionDelay(LevelActor *actor, Action *action) {
    SpawnDefinition *info = &((ActorActionDescriptor *)actor->definition)->info;
    if ((info->flags & 0x10) && (g_gameSettings.local == 0 || g_gameSettings.maxPlayers != 1)) {
        actor->flags &= ~0x100;
        return;
    }
    action->motion.ai.speed = Graphu64_RandomBetween(k_spawnActionMinimumDelay, k_spawnActionMaximumDelay);
    action->motion.animation = 0;
    action->motion.remainingCount = info->finiteTotal;
    if (actor->type == 1604 || (info->flags & 8)) actor->flags &= ~0x2000;
    Actor_RequestActorState(actor, action, 0);
    if (!(info->flags & 0x10) || g_gameSettings.maxPlayers == 1) return;
    actor->flags &= ~0x100;
}

/**
 * Runs the current state's update callback only while the actor's state bit is set.
 * @behavior When the bit is set, calls `holder->hooks.update(actor, callbackRecord)` if both pointers are set.
 * @param actor Spawner actor.
 * @param callbackRecord The actor's state record; `holder` is its current state entry.
 */
void SpawnAI_InvokeActiveActorCallback(void *actor, ActorLinkCallbackEvent *callbackRecord) {
    CallbackHolder *holder;
    s32 different;

    different = Rumble_TestActorStateBit(&g_world, actor) != 1;
    if (different == 0) {
        holder = (CallbackHolder *)callbackRecord->motion.ai.modeInfo;
        if ((holder != 0) && (holder->hooks.update != 0)) {
            holder->hooks.update(actor, callbackRecord);
        }
    }
}

const float k_spawnaiFloatConstants[2] = {
    45.0f, 6e+01f,
};
