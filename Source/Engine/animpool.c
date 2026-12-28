#include "Common/animation_pool.h"
#include "Scene/cache_allocateresourceat.h"
#include "Engine/scene_drawopaqueactors.h"
#include "Engine/scene_drawtransitioncoloroverlay.h"
#include "Engine/session.h"
#include "Engine/animpool.h"

/* ANIMPOOL.CPP */

struct Shared_World;

/**
 * Takes a free scene effect for a new spawn and counts its owner's reference.
 *
 * @behavior Returns null while g_world.visibilityEnabled is 0 and three or more effects are used. Otherwise moves
 *    the first free node to the front of the used list, stores ref in it and increments ref.
 * @param scene Effect pool.
 * @param ref Counter raised while the effect lives, or null.
 * @return The effect, or null when none may be used.
 */
static inline SceneEffect *take_effect(struct CAnimPool *scene, s32 *ref) {
    SceneEffect *effect;
    if (g_world.visibilityEnabled == 0 && (unsigned int)scene->UsedList.count >= 3) {
        return 0;
    }
    effect = scene->FreeList.head;
    if (effect != 0) {
        List_RemoveIntrusive(&scene->FreeList, effect);
        List_PrependIntrusive(&scene->UsedList, effect);
        effect->ref = ref;
        if (ref != 0) {
            *ref += 1;
        }
    }
    return effect;
}
/**
 * Spawns a scene effect from explicit values for the animation object path.
 *
 * @behavior Returns null when g_screenImageResourcesEnabled is 0, definition is null or the id cannot be resolved. A
 *    variant of -1 or 0 becomes the id's model id. Takes a pool node, initialises it as an actor and runs its type
 *    update.
 * @param scene Effect pool.
 * @param id Model index, or -1 to find it by the variant.
 * @param variant Model id.
 * @param definition Actor definition of the effect. Null spawns nothing.
 * @param owner Owner of the effect.
 * @param position World position.
 * @param scale Size of the effect.
 * @param direction Direction it faces.
 * @param color Color of the effect.
 * @param ref Counter raised while the effect lives, or null.
 * @return The effect, or null when it was not spawned.
 */
static inline SceneEffect *spawn_effect(struct CAnimPool *scene, s32 id, s32 variant, struct ActorDefinitionHeader *definition, struct Node75 *owner, CVector3 position,
                                   f32 scale, CVector3 direction, CVector3 color, s32 *ref) {
    SceneEffect *effect;
    if (g_screenImageResourcesEnabled == 0) {
        return 0;
    }
    if (definition == 0) {
        return 0;
    }
    if (id == -1) {
        id = Scene_FindModelIdIndex(&g_world, variant);
        if (id == -1) {
            return 0;
        }
    }
    if ((unsigned int)(variant + 1) < 2) {
        variant = Scene_GetModelIdAtIndex(&g_world, id);
    }
    effect = take_effect(scene, ref);
    if (effect == 0) {
        return 0;
    }
    Gobjinst_InitializeActor(effect, id, variant, g_defaultCameraSurfaceType, definition, -1, owner, scale, position, 0x80000, color, direction, 0);
    Gobjinst_DispatchActorTypeUpdate(effect);
    return effect;
}
/**
 * Spawns the effect of an animation object variant.
 *
 * @behavior Resolves the variant's effect id and requests its pack directory entry and first record. Takes the
 *    actor definition from the record, scales the color vector by the record's packed float factor, and spawns the
 *    effect. Both requested resources are unlocked afterwards.
 * @param scene Animation pool.
 * @param variant Model variant of the animation object.
 * @param owner Owner of the effect.
 * @param position Spawn position.
 * @param scale Effect scale.
 * @param direction Effect direction.
 * @param color Color vector, scaled by the record's factor before use.
 * @param ref Counted reference attached to the effect, or 0.
 * @return The effect, or 0 when the variant or a resource is missing or the spawn fails.
 */
SceneEffect *Animpool_SpawnAnimationObject(struct CAnimPool *scene, s32 variant, struct Node75 *owner,CVector3 position, f32 scale, CVector3 direction,
                      CVector3 color, s32 *ref) {
    SceneEffect *effect;
    s32 id;
    s32 key;
    void **descriptor;
    void **resource;
    CROMObjectInfo *record;
    struct ActorDefinitionHeader *definition;
    s32 size;
    s32 clip;
    effect = 0;
    id = Scene_FindModelIdIndex(&g_world, variant);
    if (id != -1) {
        key = SetN64_GetDirectoryEntry((s32)g_world.indexedDirectory, g_world.indexedBank, id);
        descriptor = Cache_RequestResource(0, key, key, 24, 0, 0, 0, &s_animObjectIndexText, 1);
        if (descriptor != 0) {
            clip = SetN64_LocatePackSection(*descriptor, key, 0, &size);
            resource = Cache_RequestResource(0, clip, clip, size, 0, 0, 0, &s_animObjectInfoText, 1);
            if (resource != 0) {
                record = SetN64_GetPackSection(*resource, 0);
                definition = Scene_GetActorDefinition(&g_world, record->variation);
                Graphu64_ScaleVector(&color, &color, Menu_ExpandFloatHighWord(record->unitScale));
                effect = spawn_effect(scene, id, variant, definition, owner, position, scale, direction, color, ref);
                Cache_UnlockResource(0, resource);
            }
            Cache_UnlockResource(0, descriptor);
        }
    }
    return effect;
}

/* ANIMPOOL_SPAWNDESCRIBEDSCENEEFFECT.CPP */

/**
 * Takes a free scene effect for a new spawn and counts its owner's reference.
 *
 * @behavior Returns null while g_world.visibilityEnabled is 0 and three or more effects are used. Otherwise moves
 *    the first free node to the front of the used list, stores ref in it and increments ref.
 * @param scene Effect pool.
 * @param ref Counter raised while the effect lives, or null.
 * @return The effect, or null when none may be used.
 */
static inline SceneEffect *take_effect_animpool_spawndescribedsceneeffect(struct CAnimPool *scene, s32 *ref) {
    SceneEffect *effect;

    if (g_world.visibilityEnabled == 0 && (unsigned int)scene->UsedList.count >= 3) {
        return 0;
    }
    effect = scene->FreeList.head;
    if (effect != 0) {
        List_RemoveIntrusive(&scene->FreeList, effect);
        List_PrependIntrusive(&scene->UsedList, effect);
        effect->ref = ref;
        if (ref != 0) {
            *ref += 1;
        }
    }
    return effect;
}

/**
 * Spawns a scene effect for a description record.
 *
 * @behavior Returns null when g_screenImageResourcesEnabled is 0, definition is null or the id cannot be resolved. A
 *    variant of -1 or 0 becomes the id's model id. Takes a pool node, initialises it as an actor and runs its type
 *    update.
 * @param scene Effect pool.
 * @param id Model index, or -1 to find it by the variant.
 * @param variant Model id.
 * @param definition Actor definition of the effect. Null spawns nothing.
 * @param owner Owner of the effect.
 * @param position World position.
 * @param scale Size of the effect.
 * @param direction Direction it faces.
 * @param color Color of the effect.
 * @param ref Counter raised while the effect lives, or null.
 * @return The effect, or null when it was not spawned.
 */
static inline SceneEffect *spawn_effect_animpool_spawndescribedsceneeffect(struct CAnimPool *scene, s32 id, s32 variant, struct ActorDefinitionHeader *definition, struct Node75 *owner,CVector3 position,
                                   f32 scale, CVector3 direction, CVector3 color, s32 *ref) {
    SceneEffect *effect;

    if (g_screenImageResourcesEnabled == 0) {
        return 0;
    }
    if (definition == 0) {
        return 0;
    }
    if (id == -1) {
        id = Scene_FindModelIdIndex(&g_world, variant);
        if (id == -1) {
            return 0;
        }
    }
    if ((unsigned int)(variant + 1) < 2) {
        variant = Scene_GetModelIdAtIndex(&g_world, id);
    }
    effect = take_effect_animpool_spawndescribedsceneeffect(scene, ref);
    if (effect == 0) {
        return 0;
    }
    Gobjinst_InitializeActor(effect, id, variant, g_defaultCameraSurfaceType, definition, -1, owner, scale, position, 0x80000, color, direction, 0);
    Gobjinst_DispatchActorTypeUpdate(effect);
    return effect;
}

/**
 * Spawns the effect a description record asks for.
 *
 * @behavior Spawns the effect as Animpool_SpawnSceneEffect does, taking the id, variant, definition, owner, position, scale, direction and color from the description and attaching no counted reference.
 * @param scene Animation pool.
 * @param desc Effect description record; only read.
 * @return The effect, or 0 when resources are off, the definition is null, the id is unresolved or no node is free.
 */
SceneEffect *Animpool_SpawnDescribedSceneEffect(struct CAnimPool *scene, EffectDesc *desc) {
    return spawn_effect_animpool_spawndescribedsceneeffect(scene, desc->actor.kind, desc->actor.type, desc->actor.definition, desc->actor.region,
                        desc->actor.position0, desc->actor.yaw, desc->actor.position1, desc->actor.scale, 0);
}

/**
 * Retires a spawned scene effect.
 *
 * @behavior Marks the effect inactive, decrements its counted reference when it has one, removes it from
 *    g_spawnedActorList (the used effects) and appends it to g_sceneEffectSpawnList (the free effects).
 * @param node Effect on the used list.
 * @return The new number of free effects.
 * @hazard The ref pointer is not cleared; releasing a node twice corrupts both lists and the count.
 */
s32 Animpool_ReleaseSceneEffect(struct SceneEffect *node) {
    s32 *counter;

    counter = node->ref;
    node->actor.active = 0;
    if (counter != 0) {
        *counter -= 1;
    }
    List_RemoveIntrusive(&g_spawnedActorList, node);
    return List_AppendIntrusive(&g_sceneEffectSpawnList, node);
}

/* ANIMPOOL_SPAWNSCENEEFFECT.CPP */

/**
 * Takes a free scene effect for a new spawn and counts its owner's reference.
 *
 * @behavior Returns null while g_world.visibilityEnabled is 0 and three or more effects are used. Otherwise moves
 *    the first free node to the front of the used list, stores ref in it and increments ref.
 * @param scene Effect pool.
 * @param ref Counter raised while the effect lives, or null.
 * @return The effect, or null when none may be used.
 */
static inline SceneEffect *take_effect_animpool_spawnsceneeffect(struct CAnimPool *scene, s32 *ref) {
    SceneEffect *effect;

    if (g_world.visibilityEnabled == 0 && (unsigned int)scene->UsedList.count >= 3) {
        return 0;
    }
    effect = scene->FreeList.head;
    if (effect != 0) {
        List_RemoveIntrusive(&scene->FreeList, effect);
        List_PrependIntrusive(&scene->UsedList, effect);
        effect->ref = ref;
        if (ref != 0) {
            *ref += 1;
        }
    }
    return effect;
}

struct Shared_World; struct LevelActor;

/**
 * Tests whether the bounds of an effect overlap a box.
 *
 * @behavior Returns 1 only when the bounds overlap the box strictly on all three axes. Changes nothing.
 * @param effect Effect whose actor bounds are read.
 * @param max Maximum corner of the box. The minimum corner lies in the three floats before it.
 * @return 1 when they overlap, otherwise 0.
 */
static inline s32 overlaps(SceneEffect *effect, f32 *max) {
    if (max[0] > effect->actor.bounds.min.x && max[-3] < effect->actor.bounds.max.x && max[2] > effect->actor.bounds.min.z &&
        max[-1] < effect->actor.bounds.max.z && max[1] > effect->actor.bounds.min.y && max[-2] < effect->actor.bounds.max.y) {
        return 1;
    }
    return 0;
}

/**
 * Spawns an effect in a scene.
 *
 * @behavior Returns 0 when screen image resources are off or the definition is null. A missing effect id is resolved from the variant, and a default variant from the id. It takes a node from the free list, always when visibility is on and otherwise while fewer than three effects are active, then initialises it as an actor with the given vectors and starts it.
 * @param scene Animation pool.
 * @param id Effect model index, or -1 to resolve it from the variant.
 * @param variant Model variant, or -1 or 0 to take the default of the id.
 * @param definition Actor definition of the effect, null spawns nothing.
 * @param owner Owner of the effect.
 * @param position Spawn position.
 * @param scale Effect scale.
 * @param direction Effect direction.
 * @param color Effect color vector.
 * @param ref Counted reference attached to the effect, or 0.
 * @return The effect, or 0.
 */
SceneEffect *Animpool_SpawnSceneEffect(struct CAnimPool *scene, s32 id, s32 variant, struct ActorDefinitionHeader *definition, struct Node75 *owner,CVector3 position, f32 scale,
                      CVector3 direction, CVector3 color, s32 *ref) {
    SceneEffect *effect;

    if (g_screenImageResourcesEnabled == 0 || definition == 0) {
        return 0;
    }
    if (id == -1) {
        id = Scene_FindModelIdIndex(&g_world, variant);
        if (id == -1) {
            return 0;
        }
    }
    if ((unsigned int)(variant + 1) < 2) {
        variant = Scene_GetModelIdAtIndex(&g_world, id);
    }
    effect = take_effect_animpool_spawnsceneeffect(scene, ref);
    if (effect == 0) {
        return 0;
    }
    Gobjinst_InitializeActor(effect, id, variant, g_defaultCameraSurfaceType, definition, -1, owner, scale, position, 0x80000, color, direction, 0);
    Gobjinst_DispatchActorTypeUpdate(effect);
    return effect;
}

/**
 * Culls the active scene effects against the camera volume.
 *
 * @behavior An effect whose bounds overlap g_cameraVolumeBounds is registered in the scene lists, and drops and
 *    clears its counted reference once it is inactive. Any other effect is marked inactive, loses actor flag 0x200,
 *    releases its reference and moves from the used list to the free list.
 * @param scene Animation pool holding the used list.
 * @param world World that receives the registered effects.
 * @note A culled effect keeps its ref pointer until the node is taken again.
 */
void Animpool_UpdateSceneEffects(struct CAnimPool *scene, struct Shared_World *world) {
    SceneEffect *effect;
    SceneEffect *next;
    f32 *max;

    effect = scene->UsedList.head;
    if (effect == 0) {
        return;
    }
    do {
        max = &g_cameraVolumeBounds.max;
    next_effect:
        next = effect->next;
        if (overlaps(effect, max)) {
            Scene_RegisterActorInSceneLists(world, &effect->actor);
            if (effect->ref != 0 && effect->actor.active == 0) {
                *effect->ref -= 1;
                effect->ref = 0;
            }
        } else {
            effect->actor.active = 0;
            effect->actor.flags &= ~0x200;
            if (effect->ref != 0) {
                *effect->ref -= 1;
            }
            List_RemoveIntrusive(&scene->UsedList, effect);
            List_AppendIntrusive(&scene->FreeList, effect);
        }
        effect = next;
    } while (0);
    if (effect != 0) {
        goto next_effect;
    }
}

/**
 * Takes a scene effect node from a pool without initialising it.
 *
 * @behavior Fails while visibility is off and three or more effects are in use. Otherwise it moves the first free
 *    effect to the front of the used list and attaches the counted reference, which it increments.
 * @param pool Animation pool.
 * @param referenceCount Counted reference to attach, or 0.
 * @return The effect, or 0 when none is available.
 * @note The caller MUST initialise the node's actor before the next scene effect update.
 */
void *Animpool_AcquireSceneEffect(struct CAnimPool *pool, s32 *referenceCount) {
    SceneEffect *acquiredEffect;

    if ((g_world.visibilityEnabled != 0) || ((u32)pool->UsedList.count < 3)) {
        acquiredEffect = pool->FreeList.head;
        if (acquiredEffect != 0) {
            List_RemoveIntrusive(&pool->FreeList, acquiredEffect);
            List_PrependIntrusive(&pool->UsedList, acquiredEffect);
            (acquiredEffect)->ref = referenceCount;
            if (referenceCount != 0) {
                *referenceCount += 1;
            }
        }
        return acquiredEffect;
    }
    return 0;
}

/* ANIMPOOL_RELEASEPOOLEDEFFECT.CPP */





/**
 * Returns a scene effect of an animation pool to its free list.
 *
 * @behavior Marks the effect inactive, drops its counted reference when it has one, and moves the effect from the used list to the free list.
 * @param animationPool Pool that owns the effect.
 * @param effectNode Effect on the pool's used list.
 * @hazard The ref pointer is not cleared; releasing a node twice corrupts both lists and the count.
 */
void AnimPool_ReleasePooledEffect(struct CAnimPool *animationPool, struct SceneEffect *effectNode) {
    s32 *referenceCount;

    referenceCount = effectNode->ref;
    effectNode->actor.active = 0;
    if (referenceCount != 0) {
        *referenceCount -= 1;
    }
    List_RemoveIntrusive(&animationPool->UsedList, effectNode);
    List_AppendIntrusive(&animationPool->FreeList, effectNode);
}

/* G_ANIMOBJECTINDEXTEXT.CPP */

#if !(defined(VERSION_US_REV1))
const char g_animObjectIndexText[18] =
    "anim object index\000";
#endif

#if defined(VERSION_US_REV1)
const char s_animObjectIndexText[18] = "anim object index";
#endif

/* G_ANIMOBJECTINFOTEXT.CPP */

#if defined(VERSION_EU)
const char g_animObjectInfoText[20] =
    "anim object info\000\102\000\010";
const unsigned int g_animationFramePrepareTag[2] = {
    0x00042403, 0x00621821,
};
#elif !(defined(VERSION_US_REV1))
const char g_animObjectInfoText[17] =
    "anim object info\000";
#endif

#if defined(VERSION_DE)
const float k_gastatePrepareAnimationFramesScales[2] = {
    1.0f, 0.1f,
};
#endif

#if defined(VERSION_US)
char s_GAnimobjectinfotextColorTText[11] =
    "ColorT\000\000\005\000\000";
#endif


#if defined(VERSION_EU_X)
char s_GAnimobjectinfotextEvelNameText[11] =
    "evel name\000\000";
#endif






#if defined(VERSION_US_REV1)
const char s_animObjectInfoText[17] =
    "anim object info";
#endif

/* XPRINTF.CPP */
#if defined(VERSION_US_REV1)
unsigned char g_xprintfBytes[3] = {
    0x65, 0x76, 0x65,
};
char s_nameText[8] = "l name";
#endif
