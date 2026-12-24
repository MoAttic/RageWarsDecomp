#include "Ai/source.h"
#include "Actor/actor.h"
#include "Gobjinst/gameobject_loadmodel.h"
#include "Ui/XFiles/x_plus.h"
#include "Engine/gregion.h"
#include "Insthdr/insthdr_getactorshadowradius.h"
#include "Render/triggered_updatetriggeredmotion.h"
#include "Cbarrel/barrel_spawnflaggedeffects.h"
#include "Engine/defs.h"
#include "Gobjinst/gobjinst_buildactortransform.h"
#include "Ai/ai_address_labels.h"

/**
 * Seeds an actor record from its definition: clears its handles, copies the definition bytes into the source actor and sets the health scaled by the scene mask.
 * @param actor Actor record whose handles, health and levels are set.
 * @param def Actor definition, null for defaults.
 * @param position Spawn position, unused.
 * @param source Level actor that receives the render pass, team and spawn byte.
 * @behavior A new actor takes its look and values from its definition and starts without any handles.
 */
void Actor_ApplyActorDefinition(Dest *actor, void *def, CVector3 position, LevelActor *source) {
    s32 send;
    s32 first;
    s32 second;
    f32 pitch;
    f32 level;
    f32 level2;
    f64 wide;
    f32 scaled;
    s32 raw;

    send = 0;
    level = g_actorDefaultLevelPair;
    level2 = (&g_actorDefaultLevelPair)[1];
    first = 0;
    second = 0;
    actor->handle = -1;
    actor->pending = 0;
    actor->channel = -1;
    pitch = level;
    if (def != 0) {
        send = ((ActorDefinitionHeader *)def)->send;
        first = ((ActorDefinitionHeader *)def)->first;
        second = ((ActorDefinitionHeader *)def)->second;
        switch (((ActorDefinitionHeader *)def)->kind) {
        case 1:
            raw = ((ActorHealthDefinition *)def)->health;
            wide = raw;
            if (raw < 0) {
                wide += g_actorMovementKindUnsignedHealthBias;
            }
            level = ((MovementDescriptor *)def)->level;
            level2 = ((MovementDescriptor *)def)->secondaryLevel;
            pitch = wide;
            break;
        case 4:
            raw = ((ActorHealthDefinition *)def)->health;
            wide = raw;
            if (raw < 0) {
                wide += g_actorHealthKindUnsignedHealthBias;
            }
            pitch = wide;
            break;
        case 7:
            pitch = ((PickupHealthActorDefinition *)def)->health;
            break;
        }
        if (((ActorDefinitionHeader *)def)->kind == 1 || ((ActorDefinitionHeader *)def)->kind == 4) {
            switch (g_gameSettings.sceneMask) {
            case 8:
                scaled = pitch * g_actorSceneMaskHealthLimits;
                level2 = 0.0f;
                if (scaled < (&g_actorSceneMaskHealthLimits)[1]) {
                    scaled = (&g_actorSceneMaskHealthLimits)[1];
                }
                pitch = scaled;
                break;
            case 32:
                level2 = g_actorSceneMaskSecondaryLevel;
                pitch *= g_actorSceneMaskHealthScale;
                break;
            }
        }
    }
    source->renderPass = send;
    source->team = first;
    source->spawnSecond = second;
    actor->health = pitch;
    actor->level = (s32) level;
    actor->secondaryLevel = (s32) level2;
    actor->health <<= 8;
    actor->maxHealth = actor->health;
}

/* Builds an actor record from its source level actor: clears the record (keeping animation), applies the
 * definition, installs this version's two behaviour tables, seeds the position, height and scale copies,
 * the sentinel indices (-1) and the unit scales, clears the attach count and its flag bit, runs the
 * optional spawn callback, and sets the attach count when the source has bit 27 of its flags. */
typedef struct ActorSpawnCallbacks {
    void (*onSpawn)(LevelActor *, Dest *);
} ActorSpawnCallbacks;

/**
 * Builds an actor record from its source level actor: clears it, applies the definition, installs the behaviour tables and seeds positions, scales and indices.
 * @param source Level actor the record is built from.
 * @param actor Actor record to initialize.
 * @param callbacks Optional callbacks, its spawn hook runs after the record is built.
 * @behavior A spawned actor is built from its level entry, clean and ready with its definition and handlers.
 */
void Actor_InitSpawnedActor(LevelActor *source, Dest *actor, ActorSpawnCallbacks *callbacks) {
    void *saved;
    void *surface;
    f32 scale;
    s32 value;
    u32 bits;

    saved = actor->animation;
    XPlus_FillMemory(actor, 0, sizeof(Dest));
    actor->flags = 0x40;
    actor->animation = saved;
    Actor_ApplyActorDefinition(actor, source->definition, source->position0, source);
    actor->callback11C = &ACTOR_TABLE_A;
    actor->draw = &ACTOR_TABLE_B;
    actor->state = -1;
    actor->old_state = -1;
    actor->entry = NULL;
    actor->initialPosition = source->position0;
    actor->previousPosition = source->position0;
    actor->animationCount[0] = 0;
    actor->animationCount[1] = 0;
    actor->animationCount[2] = 0;
    actor->initialHeight = source->yaw;
    actor->cueTimer = 0;
    actor->clearedAnimationWords[0] = 0;
    actor->clearedAnimationWords[1] = 0;
    actor->clearedAnimationWords[2] = 0;
    actor->clearedAnimationWords[3] = 0;
    actor->clearedAnimationWords[4] = 0;
    actor->height8C = source->yaw;
    actor->height90 = source->position0.y;
    actor->height9C = source->yaw;
    actor->positionA0 = source->position0;
    actor->surfaceAC = (void *)source->model;
    actor->positionB0 = source->position0;
    surface = (void *)source->model;
    actor->surfaceBC = surface;
    if ((source->definition->gate & 4) && surface != NULL) {
        actor->positionB0.y = Region_GetPolygonHeight(surface, actor->positionB0.x, actor->positionB0.z);
    }
    scale = 1.0f;
    value = -1;
    actor->state_result = value;
    value = 20;
    actor->state13 = value;
    value = 0xFF;
    actor->state95 = value;
    bits = -1;
    actor->result = bits;
    actor->old_state = bits;
    actor->state14[0] = bits;
    actor->state14[1] = bits;
    actor->state14[2] = bits;
    actor->state14[3] = bits;
    actor->channel = bits;
    actor->state96 = bits;
    actor->count = 0;
    actor->clearedAfterLevels = 0;
    actor->reservedWordBeforeTail = 0;
    actor->clearedAfterTimer = 0;
    actor->state12 = 0;
    actor->clearedSpawnWords[0] = 0;
    actor->clearedSpawnWords[1] = 0;
    actor->clearedSpawnWords[2] = 0;
    actor->clearedSpawnWords[3] = 0;
    actor->pending = 0;
    actor->state94 = 0;
    actor->sound = NULL;
    actor->scale = scale;
    actor->entry_scale = scale;
    actor->flags &= ~1;
    actor->initialScale = scale;
    if (callbacks != NULL && callbacks->onSpawn != NULL) {
        callbacks->onSpawn(source, actor);
    }
    bits = 0x8000000;
    if (source->flags & bits) {
        actor->count = 1;
    }
}

struct CollisionInfo;



/**
 * Moves an actor with the platform it stands on by rotating its offset around the platform and applying the move with collision.
 * @param player Level actor standing on the platform.
 * @param motionContext Motion context, unused.
 * @behavior An actor standing on a moving platform is carried along with it, turning around the platform when it turns.
 */
void Actor_ApplySupportingPlatformMotion(LevelActor *player, void *motionContext) {
    CVector3 saved_velocity;
    CVector3 position;
    CVector3 transformed;
    MatrixF matrix;
    u8 *object;
    f32 amount;

    object = InstHdr_GetEnabledItemValue(player);
    if ((object != 0) && (((LevelActor *)object)->definition->kind == 2)) {
        position = player->position0;
        InstHdr_GetActorTargetOffset(object, &saved_velocity);
        if (!(player->motionState & 0x1000) || (saved_velocity.y > 0.0f)) {
            Graphu64_AddVec3(&position, &position, &saved_velocity);
        }
        saved_velocity = player->position1;
        player->position1.x = 0.0f;
        player->position1.y = 0.0f;
        player->position1.z = 0.0f;
        Graphu64_SubtractVectors(&transformed, &position, &((LevelActor *)object)->position0);
        amount = InstHdr_GetActorTargetHeight(object);
        BuildYawMatrix(&matrix, amount);
        Graphu64_TransformPoints(&matrix, &transformed, &transformed, 1);
        Graphu64_AddVec3(&transformed, &transformed, &((LevelActor *)object)->position0);
        Graphu64_SubtractVectors(&transformed, &transformed, &position);
        player->yaw += amount;
        Graphu64_AddVec3(&position, &position, &transformed);
        Unicol_MoveActorWithCollision(player, position, &g_supportingPlatformCollisionQuery);
        player->position1 = saved_velocity;
        if ((object[0] == 1) && (((LevelActor *)object)->definition->kind == 2)) {
            Triggered_PathMotionNoOp(object, player);
        }
    }
}

/**
 * Advances an actor's state entry: runs the state callback on a change, picks the animation, scales the frame time and counts finished cycles.
 * @param src Source actor whose animation state is read and set.
 * @param dst Actor state record with the current entry and counters.
 * @behavior An actor's state change runs its start routine and picks the animation, and the animation speed follows the frame time.
 */
void Actor_UpdateActorStateAnimation(Source110 *src, Dest *dst) {
    StateEntry *entry;
    StateCallback callback;
    f32 factor;

    entry = dst->entry;
    if (entry != 0) {
        if (dst->old_state != dst->state) {
            if (entry->scale >= 0.0f) {
                dst->entry_scale = entry->scale;
            }
            dst->old_entry_flags = dst->entry_flags;
            dst->entry_flags = entry->flags;
            src->state_changed = 0;
            callback = entry->callback;
            if (callback != 0) {
                if (Defs_IsAddressInCodeRanges(callback) != 0) {
                    callback = callback(src, dst);
                } else if (Defs_IsAddressInStaticRanges((u32)callback) != 0) {
                    callback = (StateCallback)Gobjinst_ChooseAvailableAnimationKind(src, callback, dst->state_result);
                }
                if (callback != 0) {
                    if (callback != (StateCallback)-1) {
                        dst->state_result = Gobjinst_ChooseAnimationVariant(src, (s32)callback, dst->state_result);
                        dst->result = (s16)callback;
                        if (src->current_state == dst->state_result) {
                            src->limit = 0.0f;
                        }
                    }
                    dst->count = 0;
                    dst->flags &= ~1U;
                }
            }
            dst->old_state = (u8)dst->state;
        } else if ((dst->state_result == -1) || (dst->result == -1)) {
            dst->count++;
            dst->flags |= 1;
        } else if (src->current_state == dst->state_result) {
            if (!(dst->flags & 1)) {
                s32 difference = src->counter - entry->threshold;
                double converted = difference;
                if (difference < 0) {
                    converted += g_actorAnimationUnsignedConversionBias;
                }
                if ((f32)converted <= src->limit) {
                    dst->count++;
                    dst->flags |= 1;
                }
            }
            if (src->state_changed != 0) {
                src->state_changed = 0;
                if (!(dst->flags & 1)) {
                    dst->count++;
                }
                dst->flags &= ~1U;
            }
        }

        if (dst->entry_flags & 0x10) {
            factor = dst->entry_scale;
        } else {
            factor = dst->scale * dst->entry_scale;
        }
        g_frameElapsedTime *= factor;
        Gobjinst_RequestAnimationIndex(src, dst->state_result, (dst->entry_flags >> 5) & 1);
        if ((dst->state_result != -1) && (src->previous_state != dst->state_result)) {
            dst->count = 0;
            dst->flags &= ~1U;
            src->state_changed = 0;
        }
        if (src->flags & 0x08000000) {
            dst->count++;
        }
    }
}



/**
 * Switches an actor to a state by looking up its entry in the state tables and running the entry's enter callback.
 * @param actor Source actor whose flags and velocity are updated.
 * @param stateController Actor state record that stores the state and entry.
 * @param action State id to switch to.
 * @return 1 when the state is now set, otherwise 0 when no entry matches.
 * @behavior An actor enters the requested state through its tables and runs that state's start routine.
 */
s32 Actor_RequestActorState(void *actor, void *stateController, s32 action) {
    struct ActorStateTable *node;
    StateEntry *entry;
    StateEntry *scan;
    s32 flags;

    if (g_world.mode == 2) {
        return 1;
    }
    if (g_world.mode == 4) {
        ((Source110 *)actor)->flags |= 0x100;
    }

    ((Dest *)stateController)->requestedState = ((Dest *)stateController)->state;
    ((Source110 *)actor)->animationChanged = 1;
    ((Source110 *)actor)->stateChanged = 1;
    if ((((Dest *)stateController)->entry != 0) && (((Dest *)stateController)->state == action)) {
        return 1;
    }

    node = ((Dest *)stateController)->table;
    entry = 0;
    ((Dest *)stateController)->state = action;
    ((Dest *)stateController)->stateTimer = 0;
    while (node != 0) {
        scan = node->entries;
        if (scan->id != -1) {
            while (scan->id != -1) {
                if (scan->id == action) {
                    entry = scan;
                    node = 0;
                    break;
                }
                scan = scan + 1;
            }
        }
        if (node != 0) {
            node = node->next;
        }
    }

    if (entry == 0) {
        return 0;
    }

    ((Dest *)stateController)->entry = entry;
    ((Source110 *)actor)->renderFlags &= 0x1F80007F;
    if ((((Source110 *)actor)->flags & 0x08000000) == 0) {
        ((Dest *)stateController)->count = 0;
        ((Dest *)stateController)->flags &= ~1U;
    }
    if (((Dest *)stateController)->sound != 0) {
        Barrel_StopActorLoopingSound(actor, stateController);
    }
    if (entry->enter.address != 0) {
        ((void (*)(struct Source110 *, struct Dest *))entry->enter.address)(actor, stateController);
    }
    flags = entry->flags;
    ((Dest *)stateController)->entry_flags = flags;
    if (flags & 4) {
        ((Source110 *)actor)->velocity.x = 0;
        ((Source110 *)actor)->velocity.y = 0;
        ((Source110 *)actor)->velocity.z = 0;
    }
    return ((Dest *)stateController)->state == action;
}



#if defined(VERSION_DE) || defined(VERSION_EU_X)
#if defined(VERSION_DE)
unsigned int k_actorZeroPad[1] = {
    0x00000000,
};
#endif
#if defined(VERSION_EU_X)
void *k_actorZeroPad[1] = {
    (void *)addrLow_Playerai_ApplyLinkedProjectileStatus_label2276,
};
#endif
#endif



#if defined(VERSION_EU) || defined(VERSION_US)
#if defined(VERSION_EU)
const unsigned int k_ActorZeroFill[1] = {
    0x00000000,
};
#endif
#if defined(VERSION_US)
unsigned int k_ActorZeroFill[1] = {
    0x00000000,
};
#endif
#endif

/* Retained data for this translation unit. */

const float g_Actor_ApplyActorDefinitionConstantWords[10] = {
    100.0f, 128.0f, 30.0f, 0.0f,
    30.0f, 0.0f, 0.5f, 1.0f,
    1.25f, 255.0f,
};

const double g_Actor_UpdateActorStateAnimationConstantWords[1] = {
    4294967296.0,
};
