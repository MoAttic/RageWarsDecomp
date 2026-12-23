#include "Common/packed_callback_symbols.h"
#include "Common/breakable_hits.h"
#include "Engine/lists.h"
#include "Ai/Player/playerai_findtransientplayer.h"
#include "Ai/Player/player_getammocapacity.h"
#include "Engine/gregion.h"
#include "Engine/scene_drawtransitioncoloroverlay.h"
#include "Particle/ghot_dispatchattachmenteffects_data.h"
#include "Common/animationtriggerdefinition.h"
#include "types.h"
#include "Common/world.h"
#include "Engine/actor_state_bits.h"
#include "Engine/session.h"
#include "Engine/Animpool/animpool_spawnsceneeffect.h"

/* Dispatch configured object, particle, or weighted-choice spawns and update the owner count. */


struct Context;



/**
 * Returns the first spawn choice table, the ammo pickup choices.
 * @return Pointer to the first spawn choice.
 */
static __inline__ SpawnChoice *spawnTable0(void) {
    return g_spawnChoices;
}

/**
 * Returns the spawn choice table that starts at the second entry of the shared spawn choices.
 * @return Pointer to the table.
 */
static __inline__ SpawnChoice *spawnTable1(void) {
    return g_spawnChoices + 1;
}

/**
 * Returns the health spawn choice table.
 * @return Pointer to the table.
 */
static __inline__ SpawnChoice *spawnTable2(void) {
    return g_spawnHealthChoices;
}

/**
 * Returns the health spawn choice table used when visibility is enabled.
 * @return Pointer to the table.
 */
static __inline__ SpawnChoice *spawnTable3(void) {
    return g_spawnHealthChoicesVisible;
}

/**
 * Returns the spawn choice table that starts at entry 9 of the shared spawn choices.
 * @return Pointer to the table.
 */
static __inline__ SpawnChoice *spawnTable4(void) {
    return g_spawnChoices + 9;
}

/**
 * Returns the spawn choice table that starts at entry 13 of the shared spawn choices.
 * @return Pointer to the table.
 */
static __inline__ SpawnChoice *spawnTable5(void) {
    return g_spawnChoices + 13;
}

/**
 * Returns the spawn choice table that starts at entry 14 of the shared spawn choices.
 * @return Pointer to the table.
 */
static __inline__ SpawnChoice *spawnTable6(void) {
    return g_spawnChoices + 14;
}

/**
 * Returns the id of the player who holds the flag.
 * @return The capture the flag carrier value, nonzero when a flag is carried.
 */
static __inline__ s32 spawnBlocked(void) {
    return g_gameSettings.counters.m_CTFPlayerWithFlag;
}

/**
 * Reports whether a spawn id may be used, where id 2127 needs no existing kind 4 actor and no local active player.
 * @param id Spawn id to test.
 * @return 1 when the id is available, otherwise 0.
 */
static __inline__ s32 available(s32 id) {
    SpawnDispatchActor *actor;
    if (id == 2127) {
        actor = g_spawnedActorList.head;
        while (actor) {
            if (*actor->definition == 4) {
                return 0;
            }
            actor = actor->next;
        }
        return Playerai_CountLocalActivePlayers(&g_playerViewRenderContext) == 0;
    }
    return 1;
}

/**
 * Reports whether a spawn choice id may be used, where id 2127 needs no existing kind 4 actor and no local active player.
 * @param id Spawn choice id to test.
 * @return 1 when the choice is available, otherwise 0.
 */
static __inline__ s32 availableChoice(s32 id) {
    SpawnDispatchActor *actor;
    if (id != 2127) {
        id = 1;
        goto done;
    }
    actor = g_spawnedActorList.head;
    while (actor) {
        if (*actor->definition == 4) {
            return id = 0;
        }
        actor = actor->next;
    }
    return id = Playerai_CountLocalActivePlayers(&g_playerViewRenderContext) == 0;
done:
    return id;
}

/**
 * Returns the spawn id unchanged.
 * @param id Spawn id.
 * @return The same id.
 */
static __inline__ s32 copySpawnId(s32 id) {
    if (id < 0) {
        return id;
    }
    return id;
}

/**
 * Spawns a model effect for an id at a position, mapping id 5000 to the stage preset reward and skipping a blocked flag spawn.
 * @param object Spawn dispatch object with the rotation.
 * @param id Spawn id.
 * @param position Spawn position.
 * @param owner Spawn dispatch owner whose remaining count is lowered.
 * @param world World passed to the spawn.
 */
static __inline__ void spawn(SpawnDispatchObject *object, s32 id,
        CVector3 position, SpawnDispatchOwner *owner, void *world) {
    SpawnDispatchActor *actor;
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
    actor = SetN64_SpawnModelEffect(&g_modelEffectPool, &owner->spawn, id,
        object->rotation, position, (s32)world, 0);
    if (actor) {
        actor->state = 0;
        owner->remaining--;
        Barrel_SpawnActorEffect(actor, 285, actor->position, 0);
    }
}

/**
 * Spawns the selected model effect at a position, mapping id 5000 to the stage preset reward and skipping a blocked flag spawn.
 * @param object Spawn dispatch object with the rotation.
 * @param owner Spawn dispatch owner whose remaining count is lowered.
 * @param id Spawn id.
 * @param world World passed to the spawn.
 * @param position Spawn position.
 */
static __inline__ void spawnSelected(SpawnDispatchObject *object, SpawnDispatchOwner *owner, s32 id,
        void *world, CVector3 position) {
    SpawnDispatchActor *actor;
    if (id == 3031 && g_gameSettings.counters.m_bCTFOn && spawnBlocked()) {
        return;
    }
    if (id == 5000 && g_gameSettings.controllerMode == 1) {
        id = g_currentStagePreset->recorded + 5000;
        if (id == 5000) {
            return;
        }
    }
    actor = SetN64_SpawnModelEffect(&g_modelEffectPool, &owner->spawn, id,
        object->rotation, position, (s32)world, 0);
    if (actor) {
        actor->state = 0;
        owner->remaining--;
        Barrel_SpawnActorEffect(actor, 285, actor->position, 0);
    }
}

/**
 * Spawns a scene effect of the given type and lowers the owner's remaining count on success.
 * @param object Spawn dispatch object with the scale and rotation.
 * @param owner Spawn dispatch owner whose remaining count is lowered.
 * @param position Spawn position.
 * @param velocity Spawn velocity.
 * @param type Effect type.
 * @param entry Actor definition entry.
 * @param world World passed to the spawn.
 */
static __inline__ void spawnParticles(SpawnDispatchObject *object, SpawnDispatchOwner *owner,
        CVector3 position, CVector3 velocity, s32 type, s32 *entry, void *world) {
    if (Animpool_SpawnSceneEffect(&g_sceneEffectPool, type, 0, (s32)entry, (s32)world, position,
            object->scale, object->rotation, velocity, &owner->spawn)) {
        owner->remaining--;
    }
}

/**
 * Spawns a particle effect group and lowers the owner's remaining count by the number spawned.
 * @param object Spawn dispatch object with the rotation and motion.
 * @param owner Spawn dispatch owner whose remaining count is lowered.
 * @param position Spawn position.
 * @param count Number of particles in the group.
 */
static __inline__ void spawnGroup(SpawnDispatchObject *object, SpawnDispatchOwner *owner,
        CVector3 position, s32 count) {
    owner->remaining -= Particle_SpawnEffectGroup((EffectSystem *)g_actorParticleEffectSystem, object, object, &owner->spawn,
            0, count, object->rotation, object->motion, position, 0, -1, 0);
}


/* Words preceding the jump table. */
#if defined(VERSION_EU)
const u32 k_spawnaiConstants[2] = {
    0x00031880, 0x96230004,
};
#endif

/**
 * Spawns what the definition selects: a model, a particle effect, a particle group or a weighted pickup choice by ammo, health and flag tables.
 * @param object Spawn dispatch object with the definition, position and world.
 * @param owner Spawn dispatch owner that tracks the spawned count.
 * @behavior A spawner makes what its definition selects, which is a model, a particle effect, a particle group or a weapon pickup.
 */
void SpawnAI_DispatchSpawnChoice(SpawnDispatchObject *object, SpawnDispatchOwner *owner) {
    CVector3 position;
    CVector3 velocity;
    WeightedTable picker;
    WeightedTable otherPicker;
    void *world;
    SpawnDefinition *definition;
    s32 *entry;
    SpawnChoice *choice;
    SpawnDispatchActor *actor;
    s32 first, second;
    s32 third;
    s32 id;
    s32 context;
    f32 height;

    definition = &object->definition->spawn;
    position = object->position;
    world = object->world;
    if (world) {
        height = Region_GetPolygonHeight(world, object->position.x, object->position.z);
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
        if (((SpawnDispatchConfig *)&g_gameSettings)->enabled) {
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
 * Installs the spawn dispatch table and update entry and clears flag 0x2000 for type 1604 or definition flag 8.
 * @param levelActor Level actor whose flags are changed.
 * @param actorMotionState Motion state that receives the table and update.
 * @behavior A spawner actor gets its spawn handlers, and some types start non solid.
 */
void SpawnAI_InitializeActorDispatch(void *levelActor, void *actorMotionState) {
    LevelActor *actor = levelActor;
    ActorMotionState *state = actorMotionState;
    BreakableDefinition *inner = (BreakableDefinition *)actor->definition;

    state->table = &g_spawnActorDispatchTable;
    state->update = &g_spawnCallbackRomEntry;
    if ((actor->type == 1604) ||
        (inner->flags & 8)) {
        actor->flags &= ~0x2000;
    }
}

/**
 * Starts an eligible actor action with a random delay and the descriptor duration and requests state 0, clearing the pending flag when required.
 * @param actor Actor trigger view with the descriptor and flags.
 * @param action Action record that receives the delay, timer and duration.
 * @behavior An eligible spawner waits a random time before acting and then acts for the duration of its descriptor.
 */
void SpawnAI_InitializeActionDelay(LevelActor *actor, Action *action) {
    ActionInfo *info = &((ActorActionDescriptor *)actor->definition)->info;
    if ((info->flags & 0x10) && (g_gameSettings.local == 0 || g_gameSettings.mode1E != 1)) {
        actor->flags &= ~0x100;
        return;
    }
    action->delay = Graphu64_RandomBetween(k_spawnActionMinimumDelay, k_spawnActionMaximumDelay);
    action->timer = 0;
    action->duration = info->duration;
    if (actor->type == 1604 || (info->flags & 8)) actor->flags &= ~0x2000;
    Actor_RequestActorState(actor, action, 0);
    if (!(info->flags & 0x10) || g_gameSettings.mode1E == 1) return;
    actor->flags &= ~0x100;
}

/**
 * Calls the holder's callback when the actor's world state bit is set.
 * @param actor Actor to test.
 * @param callbackRecord Callback event with the holder.
 * @behavior An actor that is on tells its holder, and an actor that is off stays silent.
 */
void SpawnAI_InvokeActiveActorCallback(void *actor, ActorLinkCallbackEvent *callbackRecord) {
    CallbackHolder *holder;
    s32 different;

    different = Rumble_TestActorStateBit(&g_world, actor) != 1;
    if (different == 0) {
        holder = callbackRecord->holder;
        if ((holder != 0) && (holder->callback != 0)) {
            holder->callback(actor, callbackRecord);
        }
    }
}

const float k_spawnaiFloatConstants[2] = {
    45.0f, 6e+01f,
};
