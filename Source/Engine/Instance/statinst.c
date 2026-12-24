#include "Engine/Instance/Statinst/statinst_initplacedprop.h"
#include "Engine/Instance/Statinst/statinst.h"
#include "Statinst/statinst_acquiregeometry.h"
#include "Engine/Instance/Statinst/statinst_drawgeometryvariant.h"
#include "Common/propgeometry.h"
#include "Engine/cache.h"
#include "Cache/cache.h"

/* STATINST_INITIALIZEPLACEDPROP.CPP */

/**
 * Takes the next resource serial number for a placed prop.
 *
 * @behavior Increments g_staticObjectResourceSerial and resets it to 0x380000 when it reaches 0x3FFFFF.
 * @return The new serial number.
 */
static inline s32 advancePropKey(void) {
    s32 next;

    next = g_staticObjectResourceSerial + 1;
    g_staticObjectResourceSerial = next;
    if (next == 0x3FFFFF) {
        g_staticObjectResourceSerial = 0x380000;
    }
    return g_staticObjectResourceSerial;
}

/**
 * Initializes a static instance from a packed placed prop record that positions it on the level grid.
 *
 * @behavior Resets the render state, caches the definition's squared radius and builds the placement matrix from the grid cell, height (times 5.12), axis mirrors, quarter turn and scale. Sets the bounds and surface type, links the path segment, takes a new resource serial and marks vertex colors stale.
 * @param prop Instance to fill.
 * @param record Packed record; placement bits 0-1 select the quarter turn, 0x10 mirrors x and 0x20 mirrors z.
 * @param owner Model directory key stored on the instance.
 * @param segments Base of the 32-byte path segment records; segment index 0xFFFF links none.
 * @param spacing World units per grid cell.
 * @note Flag 0x40 gives a cube of half-size 102.4 and the default surface type; otherwise the bounds are the six extents times 10.24 with a 0.5 margin and the record's value is the surface type.
 * @note DE builds add flags 0x50 to actor types 9 and 10.
 */
void Statinst_InitializePlacedProp(ObjA *prop, PackedPlacedPropDefinition *record, s32 owner, char *segments, f32 spacing) {
    char matrix[64];
    CVector3 position;
    StaticModelAnimationDescriptor *model;
    f32 turn;
    f32 x;
    f32 z;

    Insthdr_ResetInstanceRenderIndices(prop);
    prop->state = 0;
    prop->id = record->id;
    prop->owner = owner;
    prop->geometryIndex = -1;
    prop->geometryKey = 0;
    prop->geometrySize = 0;
    prop->geometryResource = 0;
    turn = 0.0f;
    prop->descriptor = Scene_GetActorDefinition(&g_world, record->model);
    prop->fade = 16;
    prop->timer = 0;
    model = prop->descriptor;
    model->radiusSquared = model->radius * model->radius;
    x = record->cellX * spacing;
    position.x = x;
    if (record->placement & 0x10) {
        position.x = -x;
    }
    z = record->cellZ * spacing;
    position.z = z;
    if (record->placement & 0x20) {
        position.z = -z;
    }
    position.y = record->height * 5.119999886f;
    switch (record->placement & 3) {
    case 0:
        turn = 0.0f;
        break;
    case 1:
        turn = 1.570796490f;
        break;
    case 2:
        turn = 3.141592979f;
        break;
    case 3:
        turn = 4.712389469f;
        break;
    }
    prop->flagsD8 = record->flags;
    BuildYawMatrix(matrix, turn);
    ScaleMatrixLocal(matrix, record->scale, record->scale, record->scale);
    TranslateMatrix(matrix, position.x, position.y, position.z);
    SwapMatrixUpForward(matrix);
    if (prop->flagsD8 & 0x40) {
        prop->bounds.min.x = position.x - 102.3999939f;
        prop->bounds.min.y = position.y - 102.3999939f;
        prop->bounds.min.z = position.z - 102.3999939f;
        prop->bounds.max.x = position.x + 102.3999939f;
        prop->bounds.max.y = position.y + 102.3999939f;
        prop->bounds.max.z = position.z + 102.3999939f;
        prop->surfaceType = ((struct MemoryUsageStats *)&g_defaultCameraSurfaceType)->value;
    } else {
        prop->bounds.min.x = position.x + record->extents[0] * 10.23999977f - 0.5f;
        prop->bounds.min.y = position.y + record->extents[2] * 10.23999977f - 0.5f;
        prop->bounds.min.z = position.z + record->extents[4] * 10.23999977f - 0.5f;
        prop->bounds.max.x = position.x + record->extents[1] * 10.23999977f + 0.5f;
        prop->bounds.max.y = position.y + record->extents[3] * 10.23999977f + 0.5f;
        prop->bounds.max.z = position.z + record->extents[5] * 10.23999977f + 0.5f;
        prop->surfaceType = record->value;
    }
    CopyMatrix(prop->matrix, matrix);
    Graphu64_ConvertMatrixToFixed(matrix, &prop->transform);
    prop->position = position;
    if (record->segment == 0xFFFF) {
        prop->segment = 0;
    } else {
        prop->segment = segments + record->segment * 32;
    }
    prop->flagsD0 = advancePropKey() << 10;
    prop->colorFrame = (u8)g_gameFrameCounter - 1;
#if defined(VERSION_DE)
    if ((u32)(InstHdr_GetActorType(prop) - 9) < 2) {
        prop->flagsD8 |= 0x50;
    }
#endif
}

/* STATINST_INITPLACEDPROP.CPP */

/**
 * Takes the next resource serial number for a prop placed from a full record.
 *
 * @behavior Increments g_staticObjectResourceSerial and resets it to 0x380000 when it reaches 0x3FFFFF.
 * @return The new serial number.
 */
static inline s32 advancePropKey_statinst_initplacedprop(void) {
    s32 next;

    next = g_staticObjectResourceSerial + 1;
    g_staticObjectResourceSerial = next;
    if (next == 0x3FFFFF) {
        g_staticObjectResourceSerial = 0x380000;
    }
    return g_staticObjectResourceSerial;
}

/**
 * Initializes a static instance from a placed prop record with a full position, scale and rotation.
 *
 * @behavior Resets the render state, caches the definition's squared radius and builds the placement matrix from the normalized quaternion (bytes over 127), scale and position. Sets the bounds and surface type, links the path segment, takes a new resource serial and marks vertex colors stale.
 * @param prop Instance to fill.
 * @param record Placed prop record; its extents are the high halves of floats.
 * @param owner Model directory key stored on the instance.
 * @param segments Base of the 32-byte path segment records; segment index 0xFFFF links none.
 * @note Flag 0x40 gives a cube of half-size 102.4 and the default surface type; otherwise the bounds are the extents around the position with a 0.5 margin and the record's value is the surface type.
 * @note DE builds add flags 0x50 to actor types 9 and 10.
 */
void Statinst_InitPlacedProp(ObjA *prop, PlacedPropRecord *record, s32 owner, char *segments) {
    f32 rotation[4];
    char matrix[64];
    StaticModelAnimationDescriptor *model;

    Insthdr_ResetInstanceRenderIndices(prop);
    prop->state = 0;
    prop->id = record->id;
    prop->owner = owner;
    prop->geometryIndex = -1;
    prop->geometryKey = 0;
    prop->geometrySize = 0;
    prop->geometryResource = 0;
    prop->descriptor = Scene_GetActorDefinition(&g_world, record->model);
    prop->fade = 16;
    prop->timer = 0;
    model = prop->descriptor;
    model->radiusSquared = model->radius * model->radius;
    prop->flagsD8 = record->flags;
    rotation[0] = record->rotation[0] * 0.007874016f;
    rotation[1] = record->rotation[1] * 0.007874016f;
    rotation[2] = record->rotation[2] * 0.007874016f;
    rotation[3] = record->rotation[3] * 0.007874016f;
    Graphu64_NormalizeQuaternion(rotation);
    MatrixFromQuaternion(rotation, matrix);
    ScaleMatrixLocal(matrix, record->scale.x, record->scale.y, record->scale.z);
    TranslateMatrix(matrix, record->position.x, record->position.y, record->position.z);
    SwapMatrixUpForward(matrix);
    if (prop->flagsD8 & 0x40) {
        do { (prop->bounds.min).x = (record->position).x - (102.399994f); (prop->bounds.min).y = (record->position).y - (102.399994f); (prop->bounds.min).z = (record->position).z - (102.399994f); } while (0);
        do { (prop->bounds.max).x = (record->position).x + (102.399994f); (prop->bounds.max).y = (record->position).y + (102.399994f); (prop->bounds.max).z = (record->position).z + (102.399994f); } while (0);
        prop->surfaceType = g_defaultCameraSurfaceType;
    } else {
        prop->bounds.min.x = RW_BITS_TO_FLOAT(record->extents[0]) + record->position.x - 0.5f;
        prop->bounds.min.y = RW_BITS_TO_FLOAT(record->extents[1]) + record->position.y - 0.5f;
        prop->bounds.min.z = RW_BITS_TO_FLOAT(record->extents[2]) + record->position.z - 0.5f;
        prop->bounds.max.x = RW_BITS_TO_FLOAT(record->extents[3]) + record->position.x + 0.5f;
        prop->bounds.max.y = RW_BITS_TO_FLOAT(record->extents[4]) + record->position.y + 0.5f;
        prop->bounds.max.z = RW_BITS_TO_FLOAT(record->extents[5]) + record->position.z + 0.5f;
        prop->surfaceType = record->value;
    }
    CopyMatrix(prop->matrix, matrix);
    Graphu64_ConvertMatrixToFixed(matrix, &prop->transform);
    prop->position = record->position;
    if (record->segment == 0xFFFF) {
        prop->segment = 0;
    } else {
        prop->segment = segments + record->segment * 32;
    }
    prop->flagsD0 = advancePropKey_statinst_initplacedprop() << 10;
    prop->colorFrame = (u8)g_gameFrameCounter - 1;
#if defined(VERSION_DE)
    if ((u32)(InstHdr_GetActorType(prop) - 9) < 2) {
        prop->flagsD8 |= 0x50;
    }
#endif
}

/* STATINST.CPP */

/**
 * Picks the near or far model key of a descriptor for a squared camera distance.
 *
 * @behavior Reads the descriptor only.
 * @param descriptor Model descriptor with both keys and the distance period.
 * @param timer Squared distance to the camera, as stored on the instance.
 * @return key2 when timer is at least twice the period, otherwise key.
 */
static inline int select_key(StaticModelAnimationDescriptor *descriptor, u32 timer) {
    int key;
    if (timer >= (u32)(descriptor->period * 2)) {
        key = descriptor->key2;
    } else {
        key = descriptor->key;
    }
    return key;
}

/**
 * Steps a static instance's distance fade and reports whether it is still to be drawn.
 *
 * @behavior Stores the squared camera distance in the instance timer and selects the near or far model key. With no key it lowers the fade by one, or clears it when flag 0x200 is set; with a key it raises the fade by one up to 8, or sets 8 when flag 0x200 is set. It sets flag 4 while stepping and clears it on the instant fade-in.
 * @param prop Static instance.
 * @param cameraAddress Address of the gameplay camera.
 * @return 0 when there is no key and the fade is already zero or is cleared at once, otherwise 1.
 */
s32 Statinst_UpdateDistanceFade(void *prop, s32 cameraAddress) {
    ObjA *owner = prop;
    GameplayCamera *camera = (void *)cameraAddress;
    CVector3 cameraOffset;
    f32 distanceSquared;
    f32 threshold;
    s32 unsignedDistanceSquared;
    s8 nextFade;
    s32 selectedResourceKey;
    u16 flagsD8Value;
    u16 updatedRenderFlags;
    u8 next_timer;
    StaticModelAnimationDescriptor *descriptor;

    Graphu64_SubtractVectors(&cameraOffset, &camera->position,
        &owner->position);
    distanceSquared = cameraOffset.x * cameraOffset.x + cameraOffset.y * cameraOffset.y + cameraOffset.z * cameraOffset.z;
    threshold = g_staticObjectFadeThresholdAndAlpha[0];
    if (!(threshold <= distanceSquared)) {
        unsignedDistanceSquared = (s32)distanceSquared;
    } else {
        unsignedDistanceSquared = (s32)(distanceSquared - threshold) | 0x80000000;
    }
    descriptor = owner->descriptor;
    owner->timer = unsignedDistanceSquared;
    if ((u32)unsignedDistanceSquared >= (u32)(descriptor->period * 2)) {
        selectedResourceKey = descriptor->key2;
    } else {
        selectedResourceKey = descriptor->key;
    }

    if (selectedResourceKey == -1) {
        if (owner->fade <= 0) {
            owner->fade = 0;
            owner->flagsD8 =
                owner->flagsD8 | 4;
            return 0;
        }
        flagsD8Value = owner->flagsD8;
        if (flagsD8Value & 0x200) {
            owner->flagsD8 = flagsD8Value | 4;
            owner->fade = 0;
            return 0;
        }
        nextFade = (u8)owner->fade - 1;
        owner->fade = nextFade;
        if (nextFade < 0) {
            owner->fade = 0;
        }
        updatedRenderFlags = owner->flagsD8 | 4;
        goto block_20;
    } else if (owner->fade < 8) {
        next_timer = (u8)owner->fade + 1;
        if (owner->flagsD8 & 0x200) {
            owner->fade = 8;
            owner->flagsD8 =
                owner->flagsD8 & 0xFFFB;
        } else {
            owner->fade =
                next_timer;
            updatedRenderFlags = owner->flagsD8 | 4;
            block_20:
            owner->flagsD8 = updatedRenderFlags;
        }
    } else {
        owner->fade = 8;
    }
    return 1;
}

/**
 * Draws a static instance with the model variant and alpha given by its distance fade.
 *
 * @behavior Skips flag 0x40 instances and faded-out ones with no key. It acquires the variant and its lit model, animates the vertex colors once per frame, draws at once with alpha fade times 32 while fading or queues it when opaque, records the frame and restores the model fill globals.
 * @param owner Static instance.
 * @param camera Not read.
 * @note With no key and a remaining fade it draws the near model while fading out.
 */
void Statinst_DrawDistanceFadedModel(ObjA *owner, void *camera) {
    StaticModelAnimationDescriptor *descriptor;
    s32 remaining;
    s32 key;
    void *instance;
    CachedResource *resource;
    LitModelResourceHeader *header;
    char *data;
    f32 alpha;

    if (owner->flagsD8 & 0x40) {
        return;
    }
    descriptor = owner->descriptor;
    remaining = descriptor->argument;
    key = select_key(descriptor, owner->timer);
    if (key == -1) {
        if (owner->fade <= 0) {
            return;
        }
        g_menuModelFillEnabled = 1;
        g_menuModelFillColor[3] = owner->fade << 5;
        { StaticModelAnimationDescriptor **slot = &owner->descriptor; key = (*slot)->key; }
    } else {
        if (owner->fade < 8) {
            g_menuModelFillEnabled = 1;
            alpha = owner->fade << 5;
        } else {
            alpha = g_staticObjectFadeThresholdAndAlpha[1];
            g_menuModelFillEnabled = 0;
        }
        g_menuModelFillColor[3] = alpha;
    }
    instance = Statinst_AcquireGeometry(owner, key);
    if (instance != 0) {
        resource = Cache_RequestPairedResource(0, owner->flagsD0 | g_litGeometryResourceKeyFlags, instance, (CachedResource *)(s32)owner->block, 8, owner, &g_Statinst_BuildLitGeometryResourceAddress,
            s_staticLitGeometryResourceTag, 0);
        if (resource != 0) {
            Cache_MarkResourceInUse(0, resource);
            header = (LitModelResourceHeader *)resource->data;
            if (header->layout == 1) {
                char *object = (char *)header + header->objectOffset;
                char *colors = (char *)header + header->vertexColorOffset;

                if (owner->colorFrame != (u8)g_gameFrameCounter) {
                    Link_AnimateVertexColors(object, colors);
                }
                data = object;
            } else {
                data = (char *)&header->vertexColorOffset;
            }
            if (g_menuModelFillEnabled != 0) {
                Geometry_DrawModelResource(instance, &owner->transform, 0, 0, data, remaining);
            } else {
                Geometry_QueueModelInstance(instance, &owner->transform, 0, 0, data, remaining);
            }
            Cache_UnlockResource(0, resource);
        }
        Cache_UnlockResource(0, instance);
        owner->colorFrame = (u8)g_gameFrameCounter;
    }
    g_menuModelFillEnabled = 0;
    g_menuModelFillColor[3] = g_staticObjectOpaqueAlpha;
}

/**
 * Draws a static instance with its near model, without distance fading.
 *
 * @behavior Skips flag 0x40 instances. It acquires the near variant and its lit model, animates the vertex colors once per frame, draws at once when the model fill mode is on or else queues the instance, releases both resources and records the frame.
 * @param owner Static instance.
 * @param camera Not read.
 */
void Statinst_DrawModel(ObjA *owner, void *camera) {
    s32 remaining;
    void *instance;
    CachedResource *resource;
    LitModelResourceHeader *header;
    char *data;

    if (owner->flagsD8 & 0x40) {
        return;
    }
    remaining = owner->descriptor->argument;
    instance = Statinst_AcquireGeometry(owner, owner->descriptor->key);
    if (instance == 0) {
        return;
    }
    resource = Cache_RequestPairedResource(0, owner->flagsD0 | g_litGeometryResourceKeyFlags, instance, (CachedResource *)(s32)owner->block, 8, owner, &g_Statinst_BuildLitGeometryResourceAddress,
        s_staticLitGeometryResourceTag, 0);
    if (resource != 0) {
        Cache_MarkResourceInUse(0, resource);
        header = (LitModelResourceHeader *)resource->data;
        if (header->layout == 1) {
            char *object = (char *)header + header->objectOffset;
            char *colors = (char *)header + header->vertexColorOffset;

            if (owner->colorFrame != (u8)g_gameFrameCounter) {
                Link_AnimateVertexColors(object, colors);
            }
            data = object;
        } else {
            data = (char *)&header->vertexColorOffset;
        }
        if (g_menuModelFillEnabled != 0) {
            Geometry_DrawModelResource(instance, &owner->transform, 0, 0, data, remaining);
        } else {
            Geometry_QueueModelInstance(instance, &owner->transform, 0, 0, data, remaining);
        }
        Cache_UnlockResource(0, resource);
    }
    Cache_UnlockResource(0, instance);
    owner->colorFrame = (u8)g_gameFrameCounter;
}

/**
 * Delivers the contact effects attached to a static instance's model.
 *
 * @behavior Requests the model directory and its attachment table (section 3), and for each selected attachment transforms its offset by the instance matrix and delivers a contact effect of the attachment's type there. Releases both resources.
 * @param object Static instance.
 * @param all Nonzero to deliver every attachment; zero delivers only type 8.
 */
void Statinst_DispatchAttachmentEvents(void *object, s32 all) {
    s32 **model;
    s32 **table;
    s32 *header;
    Attachment *attachment;
    Attachment *entries;
    Triple position;
    s32 name;
    s32 size;
    s32 count;
    s32 i;

    model = Cache_RequestResource(0, ((ObjA *)object)->owner, ((ObjA *)object)->owner, 24, 4, 0, 0,
        &g_statObjectIndexText, 0);
    if (model == 0) {
        return;
    }
    name = SetN64_LocatePackSection(*model, ((ObjA *)object)->owner, 3, &size);
#if defined(VERSION_DE)
    table = Cache_RequestResource(0, name, name, size, 0, 0, 0, s_staticObjectResourceTag, 0);
#elif defined(VERSION_EU)
    table = Cache_RequestResource(0, name, name, size, 0, 0, 0, s_staticInstanceResourceTag, 0);
#elif defined(VERSION_EU_X)
    table = Cache_RequestResource(0, name, name, size, 0, 0, 0, s_staticModelResourceTag, 0);
#elif defined(VERSION_US)
    table = Cache_RequestResource(0, name, name, size, 0, 0, 0, s_staticGeometryResourceTag, 0);
#else
    table = Cache_RequestResource(0, name, name, size, 0, 0, 0, s_staticPropResourceTag, 0);
#endif
    if (table != 0) {
        header = *table;
        count = header[1];
        entries = (Attachment *)(header + 2);
        for (i = 0; i < count; i++) {
            attachment = &entries[i];
            if (all != 0 || attachment->type == 8) {
                Graphu64_TransformPoint(((ObjA *)object)->matrix, &attachment->offset, &position);
                Events_DeliverContactEffect(object, object, attachment->type, -1, *(CVector3 *)&position, *(ContactEffectStyle *)&attachment->params);
            }
        }
        Cache_UnlockResource(0, table);
    }
    Cache_UnlockResource(0, model);
}



/* STATINST_ACQUIREGEOMETRY.CPP */

/**
 * Gets a referenced model geometry resource for one variant of a static instance.
 *
 * @behavior A held resource is locked and returned whatever the index. Otherwise a new variant index is resolved through the model index directory and cached on the instance as key and size, then that geometry is requested from the cache.
 * @param owner Static instance with its directory key and variant cache.
 * @param index Variant index, wrapped by the directory's entry count.
 * @return The geometry resource, or null when none is selected or it is not available. The caller MUST unlock it.
 * @note A failed directory request leaves the previously selected variant in place, and that one is requested.
 */
void *Statinst_AcquireGeometry(ResourceOwner *owner,s32 index) {
    void **block;
    void *allocation;
    s32 key;
    void *table;
    s32 *entries;
    if (owner->instance.geometryResource != 0) {
        Cache_LockResource(0,owner->instance.geometryResource);
        return owner->instance.geometryResource;
    }
    if (index != owner->instance.geometryIndex) {
        block = Cache_RequestResource(0,owner->instance.owner,owner->instance.owner,24,0,0,0,g_statObjectIndexText,1);
        if (block != 0) {
            key = SetN64_GetDirectoryEntry(*block,owner->instance.owner,1);
            Cache_ReleaseResource(0,block);
            allocation = Cache_RequestWordCountedResource(0,&table,key,s_statModelsIndexText,1);
            if (allocation != 0) {
                entries = table;
                owner->instance.geometryKey = SetN64_LocatePackSection(table,key,index % *entries,&owner->instance.geometrySize);
                owner->instance.geometryIndex = index;
                Cache_ReleaseResource(0,allocation);
            }
        }
    }
    if (owner->instance.geometryKey != 0) {
        return Cache_RequestResource(0,owner->instance.geometryKey,owner->instance.geometryKey,owner->instance.geometrySize,0,0,g_Geometry_ExpandBasicModelAddressDe,s_statModelText,0);
    } else { return 0; }
}

/* STATINST_DRAWGEOMETRYVARIANT.CPP */

/**
 * Finds the position of a placed prop instance in a level's instance list.
 *
 * @behavior Walks the 232-byte records of section 0 of the pack and compares addresses.
 * @param wanted Instance address to find.
 * @param key Address of the pack holding the list.
 * @return The zero-based index, or -1 when the address is not a record of the list.
 */
int Statinst_FindPlacedPropIndex(void *wanted,int key) {
    int result=-1; int i,count,offset; char *entries;
    LevelNode *h=SetN64_GetPackSection(key,0);
    count=h->count; entries=(char *)h->records;
    i=0; if(count>0) {offset=i; do {if(entries+offset!=wanted) {i++;offset+=232;} else {result=i;break;}}while(i<count);}return result;}
/**
 * Requests the geometry and lit model of a static instance so they are resident.
 *
 * @behavior Skips flag 0x40 instances. It acquires the variant named by the instance type byte, unlocks its material resources, requests the paired lit model and releases both.
 * @param owner Static instance.
 * @param camera Not read.
 */
void Statinst_RegisterGeometryResources(void *owner, void *camera) {
    struct ObjA *o = (struct ObjA *) owner;
    void *geometryResource;
    CachedResource *ret2;

    if (!(o->flagsD8 & 0x40)) {
        geometryResource = Statinst_AcquireGeometry(owner, o->type);
        if (geometryResource != 0) {
            Geometry_UnlockMaterialResources((void **) geometryResource);
            ret2 = Cache_RequestPairedResource(0, o->flagsD0 | g_litGeometryResourceKeyFlags, geometryResource, (CachedResource *)o->block, 8, owner, &g_Statinst_BuildLitGeometryResourceAddress, s_staticLitGeometryResourceTag, 0);
            if (ret2 != 0) {
                Cache_UnlockResource(0, (s32)ret2);
            }
            Cache_UnlockResource(0, (s32) geometryResource);
        }
    }
}

/**
 * Gets the material variation argument of a static instance's model descriptor.
 *
 * @behavior Reads the instance flags and descriptor only.
 * @param object Static instance.
 * @return The descriptor's argument, or 0 when flag 0x40 hides the instance.
 */
int Statinst_GetPropModelIndex(struct ObjA *object) {
    if (object->flagsD8 & 0x40) {
        return 0;
    }
    return object->descriptor->argument;
}

/**
 * Gets the near model variant index of a static instance.
 *
 * @behavior Reads the descriptor only.
 * @param object Static instance.
 * @return The descriptor's near key; -1 means no model.
 */
s32 Statinst_GetPropGeometryIndex(struct ObjA *object) {
    void *linked = object->descriptor;
    return ((StaticModelAnimationDescriptor *)linked)->key;
}

/**
 * Draws a static instance the way the current game mode requires.
 *
 * @behavior Draws the plain near model when g_gameSettings.local is nonzero and the distance-faded model otherwise.
 * @param owner Static instance.
 * @param camera Passed on; neither draw path reads it.
 */
void Statinst_DrawForGameMode(void *owner, void *camera) {
    if (g_gameSettings.local != 0) {
        Statinst_DrawModel(owner, camera);
        return;
    }
    Statinst_DrawDistanceFadedModel(owner, camera);
}

/**
 * Keeps the lit model of a static instance that was not drawn this frame fresh in the cache.
 *
 * @behavior When flag 0x40 is clear and the instance's color frame differs from the game frame, touches the lit resource by its key.
 * @param resourceBinding Static instance.
 */
void Statinst_RefreshResourceUsage(void *resourceBinding) {
    struct ObjA *binding = resourceBinding;
    if (!(binding->flagsD8 & 0x40) && (binding->colorFrame != (u8)g_gameFrameCounter)) {
        Cache_TouchResourceByKey(0, binding->flagsD0 | g_litGeometryResourceKeyFlags);
    }
}

/**
 * Appends every resource a static instance needs for one variant to a resource list.
 *
 * @behavior Acquires the variant geometry, stores it on the instance and in the list, appends its material resources and then the paired lit model, requested without waiting, when it is available.
 * @param prop Static instance.
 * @param model Material variation passed to the material collection.
 * @param geometryVariant Model variant index.
 * @param nextResource Next free slot of the output list; MUST have room for all entries.
 * @return The next free slot, unchanged when no geometry is available.
 */
s32 *Statinst_CollectPropResources(void *prop, s32 model, s32 geometryVariant, s32 *nextResource) {
    struct ObjA *o = (struct ObjA *) prop;
    void *geometryResource;
    s32 *resourceCursor;
    CachedResource *ret2;

    resourceCursor = nextResource;
    geometryResource = Statinst_AcquireGeometry(prop, geometryVariant);
    if (geometryResource != 0) {
        o->geometryResource = geometryResource;
        *resourceCursor = (s32) geometryResource;
        resourceCursor = Geometry_CollectMaterialResources(geometryResource, model, resourceCursor + 1);
        ret2 = Cache_RequestPairedResource(0, o->flagsD0 | g_litGeometryResourceKeyFlags, geometryResource, (CachedResource *)o->block, 8, prop, &g_Statinst_BuildLitGeometryResourceAddress, s_staticLitGeometryResourceTag, 1);
        if (ret2 != 0) {
            *resourceCursor = (s32)ret2;
            resourceCursor += 1;
        }
    }
    return resourceCursor;
}

/**
 * Takes the next placed-object resource serial number.
 *
 * @behavior Increments g_staticObjectResourceSerial and resets it to 0x380000 when it reaches 0x3FFFFF.
 * @return The new serial number.
 */
int Statinst_AdvanceResourceKey(void) {
    int nextResourceKey;

    nextResourceKey = g_staticObjectResourceSerial + 1;
    g_staticObjectResourceSerial = nextResourceKey;
    if (nextResourceKey == 0x3FFFFF) {
        g_staticObjectResourceSerial = 0x380000;
    }
    return g_staticObjectResourceSerial;
}

/**
 * Builds the lit model for a static instance when the cache loads the paired resource.
 *
 * @behavior Lights the source geometry with the instance's cached lit block, bounds and transform and installs the result as the first resource of the pair.
 * @param wanted Static instance that owns the request.
 * @param resourcePair Pair whose first entry points at the source geometry.
 */
void Statinst_BuildLitGeometryResource(void *wanted, s32 **resourcePair)
{
    struct ObjA *binding = wanted;
    s32 sourceGeometry;
    sourceGeometry = *(*resourcePair);
    Cache_ReplaceResourcePairFirst(0, resourcePair, Lighting_BuildLitModel(sourceGeometry, *(s32 *)binding->block, (u8 *)&binding->bounds, (s32)&binding->transform, 0, wanted));
}

/**
 * Draws one chosen model variant of a static instance.
 *
 * @behavior Acquires the variant and its lit model, animates the vertex colors once per frame, draws at once when the model fill mode is on or else queues the instance, releases both resources and records the frame.
 * @param owner Static instance.
 * @param drawContext Not read.
 * @param remaining Material pass passed to the geometry draw.
 * @param key Model variant index.
 */
void Statinst_DrawGeometryVariant(struct ObjA *owner, s32 drawContext, s32 remaining, s32 key) {
    void *instance;
    CachedResource *resource;
    LitModelResourceHeader *header;
    char *data;

    instance = Statinst_AcquireGeometry(owner, key);
    if (instance == 0) {
        return;
    }
    resource = Cache_RequestPairedResource(0, owner->flagsD0 | g_litGeometryResourceKeyFlags, instance, (CachedResource *)(s32)owner->block, 8, owner, &g_Statinst_BuildLitGeometryResourceAddress,
        s_staticLitGeometryResourceTag, 0);
    if (resource != 0) {
        Cache_MarkResourceInUse(0, (s32)resource);
        header = (LitModelResourceHeader *)resource->data;
        if (header->layout == 1) {
            char *object = (char *)header + header->objectOffset;
            char *colors = (char *)header + header->vertexColorOffset;

            if (owner->colorFrame != (u8)g_gameFrameCounter) {
                Link_AnimateVertexColors(object, colors);
            }
            data = object;
        } else {
            data = (char *)&header->vertexColorOffset;
        }
        if (g_menuModelFillEnabled != 0) {
            Geometry_DrawModelResource(instance, &owner->transform, 0, 0, data, remaining);
        } else {
            Geometry_QueueModelInstance(instance, &owner->transform, 0, 0, data, remaining);
        }
        Cache_UnlockResource(0, (s32)resource);
    }
    Cache_UnlockResource(0, (s32)instance);
    owner->colorFrame = (u8)g_gameFrameCounter;
}

/**
 * Picks an actor's near or far model variant by its distance value.
 *
 * @behavior Reads the actor and its definition only.
 * @param object Level actor.
 * @return The near value while resourceState is below twice the threshold, otherwise the far value.
 */
int Statinst_SelectDistanceVariant(void *object) {
    LevelActor *actor = object;
    StaticModelAnimationDescriptor *nested = (StaticModelAnimationDescriptor *)actor->definition;
    if ((u32)actor->resourceState <
        nested->period * 2) {
        return nested->key;
    }
    return nested->key2;
}

/**
 * Picks an actor's model variant for the current game mode.
 *
 * @behavior Reads g_gameSettings.local, the actor and its definition.
 * @param actor Level actor.
 * @return The near value in local mode or while resourceState is below twice the threshold, otherwise the far value.
 */
s8 Statinst_SelectGameModeVariant(LevelActor *actor) {
    void *definition;

    if (g_gameSettings.local != 0) {
        return ((StaticModelAnimationDescriptor *)actor->definition)->key;
    }
    definition = actor->definition;
    if ((u32)actor->resourceState < ((StaticModelAnimationDescriptor *)definition)->period * 2) {
        return ((StaticModelAnimationDescriptor *)definition)->key;
    }
    return ((StaticModelAnimationDescriptor *)definition)->key2;
}

/* STATINST_UPDATEDISTANCEFADE_DATA.CPP */





/* G_STATOBJECTINDEXTEXT.CPP */

const char g_statObjectIndexText[] = "stat object index"
#if defined(VERSION_EU_X)
"\000\000"
#endif
;

/* STATINST_DISPATCHATTACHMENTEVENTS_DATA.CPP */

#if !(defined(VERSION_US_REV1))

#endif

#if defined(VERSION_US_REV1)

#endif

/* S_STATMODELSINDEXTEXT.CPP */


#if defined(VERSION_US_REV1)

#endif

/* G_STATMODELTEXT.CPP */

#if !(defined(VERSION_US_REV1))

#endif


/* Retained data for this translation unit. */

const char s_staticInstanceLitVerticesTag[13] = "lit vertices\000";

const float g_Statinst_UpdateDistanceFadeConstants[1] = {
    2.1474836e+09f,
};

const float g_Statinst_DrawDistanceFadedModelConstants[2] = {
    255.0f, 255.0f,
};
#if !(defined(VERSION_US_REV1))
const char g_staticEventsText[14] =
    "static events\000";
#endif
#if defined(VERSION_US_REV1)
const char s_staticEventsTagUsRev1[14] = "static events";
#endif
#if defined(VERSION_US_REV1)
const char g_statModelsIndexText[] = "stat models index"
"\000\000"
;
#endif
#if !(defined(VERSION_US_REV1))
const char g_statModelText[11] =
    "stat model\000";
#endif
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US)
const char s_statModelsIndexText[18] =
    "stat models index\000";
#endif
#if defined(VERSION_US_REV1)
const char s_statModelText[11] =
    "stat model";
#endif
