#include "Engine/Instance/Simpinst/simpinst_drawgroundshadow.h"
#include "Simpinst/simpinst_drawgroundshadow.h"
#include "Engine/session.h"
#include "Particle/ghot_dispatchattachmenteffects_data.h"
#include "Particle/particle_releaseownerlistoneeffects.h"
#include "Geometry/geometry_drawblendparts.h"
#include "Engine/Instance/simpinst.h"
#include "World/barrel_spawnactoreffect_data.h"
#include "Common/runtime_declarations.h"
#include "Common/shared_particleinstance.h"
#include "Common/propgeometry.h"
#include "Cache/cache.h"

/* SIMPLE_DRAWCACHEDMODEL.CPP */


/**
 * Builds a runtime simple instance from its placement record.
 *
 * @behavior Sets state 3, the object type id, view bits, position (raised by 10.24), yaw from rotY, scale 0.35,
 *    height 0, bounds of maxRadius around the record position, the model key, an empty model resource, the definition
 *    (the default effect definition when variation is 0xFFFF), the room (null when region is 0xFFFF), flags with bit
 *    2 added, cleared scale time and frame delta, the placement id, the lighting of player model 0 and no cached
 *    list.
 * @param inst Instance to fill. Its type, material and matrices are not written here.
 * @param rec Placement record. position, maxRadius, rotY (127 units = pi radians) and the indices are read.
 * @param owner Model directory key of the record's object type, stored in animationKey.
 * @param segments Base of the 0x20-byte room records; region indexes it without a range check.
 */
void Simple_InitSimpleInstance(ObjB *inst, CROMSimpleInstance *rec, s32 owner, char *segments) {
    CVector3 v;
    inst->state = 3;
    inst->id = rec->type;
    inst->scene = rec->visBits;
    inst->position = rec->position;
    inst->position.y = inst->position.y + 10.24f;
    inst->angle = rec->rotY * (3.1415927f / 127.0f);
    inst->scale = 0.35f;
    inst->height = 0;
    inst->bounds.min.x = rec->position.x - rec->maxRadius;
    inst->bounds.min.y = rec->position.y - rec->maxRadius;
    inst->bounds.min.z = rec->position.z - rec->maxRadius;
    inst->bounds.max.x = rec->position.x + rec->maxRadius;
    inst->bounds.max.y = rec->position.y + rec->maxRadius;
    inst->bounds.max.z = rec->position.z + rec->maxRadius;
    inst->animationKey = owner;
    inst->loadedType = -1;
    inst->resource = 0;
    inst->resourceSize = 0;
    if (rec->variation == 0xFFFF) {
        inst->definition = &g_defaultEffectDefinition;
    } else {
        inst->definition = Scene_GetActorDefinition(&g_world, rec->variation);
    }
    if (rec->region == 0xFFFF) {
        inst->room = 0;
    } else {
        inst->room = segments + (rec->region << 5);
    }
    inst->flags = rec->flags | 2;
    inst->scaleTime = 0;
    inst->frameDelta = 0;
    inst->placementId = rec->id;
    v.x = inst->position.x;
    v.y = inst->position.y + Gobjinst_GetActorHeight(inst) * 0.5f;
    v.z = inst->position.z;
    inst->lights = g_playerModelLighting[0];
    inst->cached = 0;
}

/**
 * Draws a simple instance, recording its display list on the first draw and replaying it afterwards.
 *
 * @behavior Resets the material keys and texture cache state. With a cached list it appends a call to it.
 *    Otherwise it requests the model (returning if it is not available), records inline a skipped display list that
 *    draws the model unless the definition kind is 12 and spawns its view effect, calls that list and unlocks the
 *    model. Writes the instance matrix for the current lighting buffer and may shorten obj->position to length 20000.
 * @param obj Instance to draw; type selects the model variant.
 * @hazard cached points into the current frame's display list, so it MUST be cleared with
 *    Simpinst_ClearCachedResource before the buffer is reused.
 */
void Simple_DrawCachedModel(ObjB *obj) {
    MatrixF matrix;
    void **resource;
    Gfx *branch;

    Geometry_InvalidateMaterialKeys();
    TextLoad_ResetTextureCache();
    if (obj->cached != 0) {
        gSPDisplayList(g_displayListCursor++, (unsigned int)obj->cached);
        return;
    }
    resource = Simpinst_RequestModelVariant(obj, obj->type);
    if (resource == 0) {
        return;
    }
    obj->cached = g_displayListCursor;
    gSPBranchList(g_displayListCursor++, 0);
    if (obj->definition->kind == 8) {
        BuildYawMatrix(&matrix, g_world.elapsed);
    } else {
        BuildYawMatrix(&matrix, obj->angle);
    }
    ScaleMatrixLocal(&matrix, obj->scale, obj->scale, obj->scale);
    Graphu64_LimitVectorLength(&obj->position, 20000.0f);
    TranslateMatrix(&matrix, obj->position.x, obj->position.y + obj->height, obj->position.z);
    SwapMatrixUpForward(&matrix);
    Graphu64_ConvertMatrixToFixed(&matrix, &obj->matrices[g_lightingBufferIndex]);
    if (obj->definition->kind != 12) {
        Geometry_DrawModelResource(resource, &obj->matrices[g_lightingBufferIndex], 0, &obj->lights, 0, obj->material);
        Simpinst_SpawnModelEffect(obj, resource);
    }
    gSPEndDisplayList(g_displayListCursor++);
    gSPBranchList(obj->cached++, (unsigned int)g_displayListCursor);
    gSPDisplayList(g_displayListCursor++, (unsigned int)obj->cached);
    Cache_UnlockResource(0, resource);
}

/* SIMPINST_DRAWGROUNDSHADOW.CPP */


/**
 * Attaches the view-effect particle to a simple instance whose model asks for it.
 *
 * @behavior When the view effect is on and the model's first material record has flag 0x8000, spawns effect group
 *    148 from the actor particle system for the instance, raised by part of its height, and sizes the spawned
 *    particle from the actor's radius and height.
 * @param actor Simple instance; its position and effectPosition are read.
 * @param resource Loaded model resource; section 2 is inspected.
 */
void Simpinst_SpawnModelEffect(ObjB *actor, void **resource) {
    CVector3 position;
    CQuatern rotation;
    Shared_Particle *effect;
    f32 scale;
    s32 *node;

    if (Geometry_GetViewEffect() != 0) {
        rotation.x = rotation.y = rotation.z = 0.0f;
        rotation.w = g_simpleObjectViewEffectRotationAndHeight;
        node = SetN64_GetPackSection(*resource, 2);
        if ((*node != 0) &&
            (*((s32 *)SetN64_GetPackSection(SetN64_GetPackSection(node, 0), 0)) & 0x8000)) {
            position = actor->position;
            position.y += Gobjinst_GetActorHeight(actor) * *(&g_simpleObjectViewEffectRotationAndHeight + 1);
            Particle_SpawnEffectGroup((struct EffectSystem *)&g_actorParticleEffectSystem[0], actor, actor, 0, 0, 148,
                          actor->effectPosition, rotation, position, 0, -1, 0);
            effect = Particle_GetLastSpawnedEffect(&g_actorParticleEffectSystem[0]);
            if (effect != 0) {
                scale = g_simpleObjectViewEffectScale;
                effect->size.x = Gobjinst_GetActorRadius(actor) * scale;
                effect->size.y = Gobjinst_GetActorHeight(actor) * scale;
            }
        }
    }
}

/**
 * Draws the round ground shadow of an actor.
 *
 * @behavior Takes the smaller of half the shadow radius and that value minus a tenth of the height above groundY,
 *    clamped to 0, as size. Builds a ground-aligned matrix at ground level into the actor's matrix slot of the
 *    current lighting buffer and draws the intensity mask with alpha 150.
 * @param actor Actor that casts the shadow, with position, groundY and matrix storage.
 */
void Simpinst_DrawGroundShadow(void *actor) {
    f32 matrix[16];
    CVector3 position;
    CQuatern rotation;
    f32 ground;
    f32 height;
    f32 size;
    ground = ((Shared_CollisionActor *)actor)->groundY;
    height = ((Shared_CollisionActor *)actor)->y - ground;
    if (!(RW_MIN_LT(InstHdr_GetActorShadowRadius(actor) * 0.5f, InstHdr_GetActorShadowRadius(actor) * 0.5f - height * 0.1f) < 0.0f)) {
        size = RW_MIN_LT(InstHdr_GetActorShadowRadius(actor) * 0.5f, InstHdr_GetActorShadowRadius(actor) * 0.5f - height * 0.1f);
    } else {
        size = 0.0f;
    }
    rotation = Insthdr_BuildActorGroundRotation(actor);
    position.x = ((Shared_CollisionActor *)actor)->x;
    position.z = ((Shared_CollisionActor *)actor)->z;
    position.y = ground;
    Graphu64_LimitVectorLength(&position, 20000.0f);
    MatrixFromQuaternion(&rotation.x, matrix);
    ScaleMatrixLocal(matrix, size, 1.0f, size);
    TranslateMatrix(matrix, position.x, position.y, position.z);
    Graphu64_ConvertMatrixToFixed(matrix, (char *)actor + ((g_lightingBufferIndex << 6) + ((char *)&((LevelActor *)0)->bounds - (char *)0)));
    Geometry_DrawIntensityMask((char *)actor + ((g_lightingBufferIndex << 6) + ((char *)&((LevelActor *)0)->bounds - (char *)0)), 1, 150);
}

/**
 * Keeps the current model of a simple instance loaded and its materials marked in use.
 *
 * @behavior When type differs from loadedType it locates that variant in the model list and records resource, size
 *    and loadedType. It then requests the model from the cache and, when available, calls
 *    Geometry_RefreshMaterialResources on it and unlocks it.
 * @param staticObject Instance to refresh.
 */
void Simpinst_RefreshModelResourceUsage(ObjB *staticObject) {
    void *variantDirectory;
    void **resource;
    s32 key;
    s32 found;
    s32 index;

    index = staticObject->type;
    if (index != staticObject->loadedType) {
        resource = Cache_RequestResource(0, staticObject->animationKey,
            staticObject->animationKey, 24,
            0, 0, 0, &g_simpleObjectModelResourceTagData + 4, 1);
        if (resource != 0) {
            key = SetN64_GetDirectoryEntry(*resource, staticObject->animationKey, 1);
            Cache_ReleaseResource(0, resource);
            found = Cache_RequestWordCountedResource(0, &variantDirectory, key, g_simpModelsIndexText, 1);
            if (found != 0) {
                staticObject->resource = SetN64_LocatePackSection((s32)variantDirectory, key,
                    index % *(s32 *)variantDirectory,
                    &staticObject->resourceSize);
                staticObject->loadedType = index;
                Cache_ReleaseResource(0, (void *)found);
            }
        }
    }
    if (staticObject->resource != 0) {
        resource = Cache_RequestResource(0, staticObject->resource,
            staticObject->resource, staticObject->resourceSize,
            0, 0, &g_simpleModelResourceCallbackAddress, g_simpModelText, 0);
    } else {
        resource = 0;
    }
    if (resource != 0) {
        Geometry_RefreshMaterialResources(resource);
        Cache_UnlockResource(0, resource);
    }
}

/* SIMPINST.CPP */

struct ObjB;

/**
 * Keeps a simple instance's model and lit geometry resident for drawing.
 *
 * @behavior When type differs from loadedType it locates that variant and records resource, size and loadedType.
 *    When the model is available it unlocks its material resources, requests the paired lit geometry resource (built
 *    by Simpinst_BuildLitGeometryResource, held in block), and unlocks both.
 * @param object Instance to register.
 * @param camera Not read.
 */
void Simpinst_RegisterModelVariantResources(struct ObjB *object, s32 camera) {
    void *memory = object;
    ObjB *obj = memory;
    void *header;
    s32 *table;
    void **resource;
    void **found;
    CachedResource *block;
    s32 key;
    s32 index;
    index = obj->type;
    if (index != obj->loadedType) {
        resource = Cache_RequestResource(0, obj->animationKey, obj->animationKey, 24, 0, 0, 0, g_simpObjectIndexText, 1);
        if (resource != 0) {
            key = SetN64_GetDirectoryEntry(*resource, obj->animationKey, 1);
            Cache_ReleaseResource(0, resource);
            found = Cache_RequestWordCountedResource(0, &header, key, g_simpModelsIndexText, 1);
            if (found != 0) {
                table = header;
                obj->resource = SetN64_LocatePackSection(table, key, index % table[0], &obj->resourceSize);
                obj->loadedType = index;
                Cache_ReleaseResource(0, found);
            }
        }
    }
    if (obj->resource != 0) {
        resource = Cache_RequestResource(0, obj->resource, obj->resource, obj->resourceSize, 0, 0, &g_simpleModelResourceCallbackAddress, g_simpModelText, 0);
    } else {
        resource = 0;
    }
    if (resource != 0) {
        Geometry_UnlockMaterialResources(resource);
        block = Cache_RequestPairedResource(0, g_litGeometryResourceKeyFlags, (void *)resource, (CachedResource *)obj->block, 8, obj, &g_Simpinst_BuildLitGeometryResourceAddress, &s_litVerticesText, 0);
        if (block != 0) {
            Cache_UnlockResource(0, (void *)block);
        }
        Cache_UnlockResource(0, (void *)resource);
    }
}

/* BARREL_SPAWNACTOREFFECT_DATA.CPP */

/**
 * Forgets the display list recorded for a simple instance.
 *
 * @behavior Sets cached to null so the next draw records it again.
 * @param staticObject Simple instance.
 */
void Simpinst_ClearCachedResource(void *staticObject) {
    ((ObjB *)(staticObject))->cached = 0;
}

/**
 * Returns the rotation that lays an actor's frame on the ground.
 *
 * @behavior Forwards to Insthdr_BuildActorGroundRotation; changes nothing itself.
 * @param actor Actor to orient.
 * @return The ground-aligned rotation quaternion.
 */
CQuatern Simpinst_BuildGroundRotation(void *actor) {
    return Insthdr_BuildActorGroundRotation(actor);
}

/**
 * Advances a simple instance by one frame.
 *
 * @behavior Selects the model variant into type and copies the definition's material. Unless simple objects are
 *    paused, a kind 12 definition gets frameDelta = frame time * speed, any other with flag 0x10 grows its scale
 *    (clearing the flag when done), and scene takes the room's view bits, or g_defaultCameraSurfaceType without a
 *    room.
 * @param staticObject Simple instance.
 */
void Simpinst_UpdateModelAndScale(void *staticObject) {
    char *o = (char *) staticObject;
    f32 elapsedScaleTime;
    f32 threshold;
    f32 final_value;

    ((ObjB *)(o))->type = Simpinst_SelectModelVariant(staticObject);
    ((ObjB *)(o))->material = ((StaticModelAnimationDescriptor *)(((ObjB *)(o))->definition))->argument;

    if (g_gameSettings.simpleObjectsPaused == 0) {
        char *state = ((ObjB *)(o))->definition;
        if (*(s32 *)state == 12) {
            ((ObjB *)(o))->frameDelta = g_frameElapsedTime * ((StaticModelAnimationDescriptor *)(state))->speed;
        } else if (((ObjB *)(o))->flags & 0x10) {
            elapsedScaleTime = ((ObjB *)(o))->scaleTime + g_frameElapsedTime * g_simpleObjectScaleTransitionTiming;
            threshold = (&g_simpleObjectScaleTransitionTiming)[1];
            ((ObjB *)(o))->scaleTime = elapsedScaleTime;
            if (elapsedScaleTime < threshold) {
                ((ObjB *)(o))->scale = elapsedScaleTime * g_simpleObjectScaleTransitionFactor.value;
            } else {
                final_value = g_simpleObjectScaleTransitionTarget.value;
                ((ObjB *)(o))->flags &= 0xFFEF;
                ((ObjB *)(o))->scale = final_value;
            }
        }

        if (((ObjB *)(o))->room != 0) {
            ((ObjB *)(o))->scene = ((MenuRules *)(((ObjB *)(o))->room))->locked;
        } else {
            ((ObjB *)(o))->scene = g_defaultCameraSurfaceType;
        }
    }
}

/**
 * Grows a simple instance toward its final scale.
 *
 * @behavior While flag 0x10 is set, adds scaled frame time to scaleTime and sets scale proportionally; once the
 *    threshold is reached it sets the final scale and clears the flag. Otherwise changes nothing.
 * @param staticObject Simple instance.
 */
void Simpinst_UpdateScaleTransition(ObjB *staticObject) {
    f32 elapsedScaleTime;
    f32 threshold;
    f32 final_value;

    if (staticObject->flags & 0x10) {
        elapsedScaleTime = staticObject->scaleTime +
            g_frameElapsedTime * g_simpleObjectAlternateScaleTransitionTiming;
        threshold = (&g_simpleObjectAlternateScaleTransitionTiming)[1];
        staticObject->scaleTime = elapsedScaleTime;
        if (elapsedScaleTime < threshold) {
            staticObject->scale = elapsedScaleTime * g_simpleObjectAlternateScaleTransitionFactor;
            return;
        }
        final_value = g_simpleObjectAlternateScaleTransitionTarget;
        staticObject->flags &= 0xFFEF;
        staticObject->scale = final_value;
    }
}

/**
 * Computes how far a simple instance's animation advances this frame.
 *
 * @behavior Sets frameDelta to g_frameElapsedTime times the definition's speed.
 * @param staticObject Simple instance.
 */
void Simpinst_UpdateAnimationFrameDelta(ObjB *staticObject) {
    void *p = staticObject->definition;
    staticObject->frameDelta = (g_frameElapsedTime) * (((StaticModelAnimationDescriptor *)(p))->speed);
}

/**
 * Builds the world matrix of a simple instance for the current lighting buffer.
 *
 * @behavior Rotates by yaw (the world elapsed time for definition kind 8, else angle), scales uniformly,
 *    translates to the position raised by height, swaps the up and forward axes and stores the fixed-point matrix in
 *    matrices[g_lightingBufferIndex]. First shortens obj position to length 20000 if longer.
 * @param staticObject Simple instance.
 */
void Simpinst_BuildObjectTransform(void *staticObject) {
    char *o = (char *) staticObject;
    f32 matrix[16];

    if (*(s32 *)((ObjB *)o)->definition == 8) {
        BuildYawMatrix(matrix, g_world.elapsed);
    } else {
        BuildYawMatrix(matrix, ((ObjB *)o)->angle);
    }

    ScaleMatrixLocal(matrix, ((ObjB *)(o))->scale, ((ObjB *)(o))->scale, ((ObjB *)(o))->scale);

    Graphu64_LimitVectorLength(&((ObjB *)(o))->position.x, 20000.0f);

    TranslateMatrix((char *) matrix, ((ObjB *)(o))->position.x, ((ObjB *)(o))->position.y + ((ObjB *)(o))->height, ((ObjB *)(o))->position.z);

    SwapMatrixUpForward(matrix);

    Graphu64_ConvertMatrixToFixed(matrix, &((ObjB *)o)->matrices[g_lightingBufferIndex]);
}

/**
 * Obtains the model resource of a chosen variant of a simple instance.
 *
 * @behavior When the variant differs from loadedType it locates it (variant modulo the list count) in the
 *    instance's model list and records resource, size and loadedType. It then requests the resource from the cache.
 * @param staticObject Simple instance.
 * @param modelVariant Variant index; non-negative.
 * @return The locked model resource, which the caller MUST unlock, or 0 when it is not available.
 */
void **Simpinst_RequestModelVariant(void *staticObject, s32 modelVariant) {
    void *modelIndexResource;
    void **resource;
    s32 key;
    s32 found;

    if (modelVariant != ((ObjB *)(staticObject))->loadedType) {
        resource = Cache_RequestResource(0, ((ObjB *)(staticObject))->animationKey,
            ((ObjB *)(staticObject))->animationKey, 24,
            0, 0, 0, &g_simpleObjectModelResourceTagData + 4, 1);
        if (resource != 0) {
            key = SetN64_GetDirectoryEntry(*resource, ((ObjB *)(staticObject))->animationKey, 1);
            Cache_ReleaseResource(0, resource);
            found = Cache_RequestWordCountedResource(0, &modelIndexResource, key, g_simpModelsIndexText, 1);
            if (found != 0) {
                ((ObjB *)(staticObject))->resource = SetN64_LocatePackSection((s32)modelIndexResource, key,
                    modelVariant % *(s32 *)modelIndexResource,
                    &((ObjB *)(staticObject))->resourceSize);
                ((ObjB *)(staticObject))->loadedType = modelVariant;
                Cache_ReleaseResource(0, (void *)found);
            }
        }
    }
    if (((ObjB *)(staticObject))->resource != 0) {
        return Cache_RequestResource(0, ((ObjB *)(staticObject))->resource,
            ((ObjB *)(staticObject))->resource, ((ObjB *)(staticObject))->resourceSize,
            0, 0, &g_simpleModelResourceCallbackAddress, g_simpModelText, 0);
    }
    return 0;
}

/**
 * Chooses which model variant a simple instance shows.
 *
 * @behavior Reads the definition's variant and, for object type ids 1705 and 1706, overrides it from the game
 *    setting flags. Changes nothing.
 * @param staticObject Simple instance.
 * @return 0 for definition kind 12; for ids 1705 and 1706, 2 when flag 0x1000 is set, else 1 when flag 0x800 is
 *    set; otherwise the definition's variant.
 */
s32 Simpinst_SelectModelVariant(ObjB *staticObject) {
    void *obj;
    s32 value;
    s32 index;

    obj = staticObject->definition;
    if (*(s32 *)obj == 12) {
        return 0;
    }

    value = ((StaticModelAnimationDescriptor *)(obj))->key;
    index = Scene_GetModelIdAtIndex(&g_world, staticObject->id);
    if (index < 1707) {
        if (index < 1705) {
            return value;
        }
        if (g_gameSettings.flags & 0x800) {
            value = 1;
        }
        if (g_gameSettings.flags & 0x1000) {
            value = 2;
        }
    }
    return value;
}

/**
 * Cache builder callback that lights a simple instance's model geometry.
 *
 * @behavior Runs Lighting_BuildLitModel on the pair's source geometry with the instance's block data, bounds and
 *    current matrix, and replaces the pair's first resource with the result.
 * @param wanted Simple instance passed to the paired request.
 * @param resourcePair Resource pair whose first entry is read and replaced.
 */
void Simpinst_BuildLitGeometryResource(void *wanted, s32 **resourcePair) {
    s32 sourceGeometryResource;
    sourceGeometryResource = **resourcePair;
    Cache_ReplaceResourcePairFirst(0, resourcePair, Lighting_BuildLitModel(sourceGeometryResource, *((ObjB *)(wanted))->block, &((ObjB *)(wanted))->bounds, (s32)((char *)&((ObjB *)wanted)->matrices[g_lightingBufferIndex]), 0, wanted));
}

#if !(defined(VERSION_US_REV1))
const float g_simpleObjectScaleTransitionConstants[4] = {
    0.06666667f, 0.75f, 0.46666667f, 0.35f,
};
#endif

#if defined(VERSION_US_REV1)
const float g_simpleObjectScaleTransitionConstants[4] = {
    0.06666667f, 0.75f, 0.46666667f, 0.35f,
};
#endif

#if !(defined(VERSION_US_REV1))
const float g_simpleObjectAlternateScaleTransitionConstants[4] = {
    0.06666667f, 0.75f, 0.46666667f, 0.35f,
};
#endif

#if defined(VERSION_US_REV1)
const float g_simpleObjectAlternateScaleTransitionConstants[4] = {
    0.06666667f, 0.75f, 0.46666667f, 0.35f,
};
#endif

/* Keep this source unit's macros local to its body. */

/* SIMPINST_SPAWNMODELEFFECT_DATA.CPP */



/* G_SIMPOBJECTINDEXTEXT.CPP */


/* G_SIMPMODELSINDEXTEXT.CPP */


/* G_SIMPMODELTEXT.CPP */


/* S_LITVERTICESTEXT.CPP */


#if defined(VERSION_US_REV1)

#endif

/* Retained data for this translation unit. */

const float g_Simpinst_SpawnModelEffectConstants[3] = {
    1.0f, 0.5f, 0.1f,
};
#if defined(VERSION_US_REV1)
const char s_simpleObjectLitVerticesTagUsRev1[13] =
    "lit vertices";
#endif

const char g_simpObjectIndexText[18] = "simp object index";

const char g_simpModelsIndexText[18] = "simp models index";

const char g_simpModelText[11] = "simp model\000";
#if !(defined(VERSION_US_REV1))
const char s_litVerticesText[13] =
    "lit vertices\000";
#endif
