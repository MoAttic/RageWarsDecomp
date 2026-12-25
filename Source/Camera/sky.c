#include "Common/residentstate.h"
#include "Common/weapon_marker_and_profile_views.h"
#include "Common/frustum.h"
#include "Texture/textload_loadtextureframe.h"
#include "Texture/cartridge_dma_and_audio_timing_views.h"
#include "Engine/Cache/list.h"
#include "Gsky/sky.h"
#include "Engine/gregion.h"
#include "Engine/scene_drawopaqueactors.h"
#include "Textload/textload_readtextureanimationinfo.h"
#include "Anim/animation_frame.h"
#include "Cache/cache_allocateresourceat.h"

/**
 * Clips a five point fan against the view plane and draws it as a textured translucent fan at the effect object's depth.
 * @param object Sky effect object with the texture, descriptor and vertex buffers.
 * @param view Clip view giving the fan points and the clip plane.
 * @behavior A sky effect appears as a see through fan of one texture, cut off at the view plane so nothing draws behind the camera.
 */
void Sky_DrawClippedEffectFan(SkyLayerRuntime *object, GameplayCamera *view) {
    Shared_AnimInfo animation;
    CVector3 points[5];
    f32 red[5], green[5], blue[5], alpha[5];
    CVector3 triangle[3];
    CVector3 texcoord[3];
    f32 triRed[3], triGreen[3], triBlue[3], triAlpha[3];
    CVector3 edge0, edge1, normal;
    u8 center[3], rim[3];
    s32 below;
    void *resource;
    CROMSkyLayer *descriptor;
    s32 frameIndex, scaleS, scaleT;
    u8 *frame;
    f32 phase, fadeRange, fadeOffset;
    s32 format;
    s32 i, face, first, second, third;
    f32 scale, texturePeriod, wrapPeriod, distance, fade, depth, t;
    f32 maxS, minS, maxT, minT, shiftS, shiftT, factor;
    Vtx *vertex;

    resource = Textload_RequestTextureVariation(object->texture, -1);
    if (resource != 0) {
        Textload_ReadTextureAnimationInfo(resource, &animation);
        if (animation.count != 0) {
            descriptor = object->descriptor;
            frame = (u8 *)animation.frame;
            phase = object->phase / frame[1];
            scale = descriptor->textureScale * (object->textureScale * 768.0f);
            scaleS = (s32)((1 << frame[2]) * scale);
            scaleT = (s32)((1 << frame[3]) * scale);
            gDPPipeSync(g_displayListCursor++);
            frameIndex = (s32)phase % animation.count;
#if defined(VERSION_US_REV1)
            Textload_LoadTextureFrameTiles(object->texture, resource,
#else
            Textload_LoadTextureFrame(object->texture, resource,
#endif
                frameIndex, 0,
                scaleS, scaleT, 0, 0, 15);
            texturePeriod = 5120.0f;
            wrapPeriod = 10240.0f;
            frame = (u8 *)animation.frame;
            format = frame[0];
            switch (format) {
            case 2:
            default:
                Geometry_SetCombineMode(32);
                gDPSetEnvColor(g_displayListCursor++, descriptor->envRed, descriptor->envGreen, descriptor->envBlue, 255);
                center[0] = descriptor->red;
                center[1] = descriptor->green;
                center[2] = descriptor->blue;
                rim[0] = descriptor->red;
                rim[1] = descriptor->green;
                rim[2] = descriptor->blue;
                break;
            case 0: case 1:
                Geometry_SetCombineMode(33);
                center[0] = 255; center[1] = 255; center[2] = 255;
                rim[0] = 255; rim[1] = 255; rim[2] = 255;
                break;
            }
            below = 1;
            depth = object->depth;
            if (!(view->corners[0].y < (view->corners[1].y + view->corners[2].y + view->corners[3].y + view->corners[4].y) * 0.25f)) below = 0;
            distance = view->corners[0].y - depth;
            fade = descriptor->alpha;
            if (distance < 0.0f) distance = -distance;
            if (distance < descriptor->fadeDepth) {
                fadeOffset = distance - descriptor->fadeDepth * 0.25f;
                fadeRange = descriptor->fadeDepth * 0.75f;
                if (fadeOffset < 0.0f) fade = 0.0f;
                else fade = fadeOffset * fade / fadeRange;
            }
            fade *= object->throttle * object->opacity;
            for (i = 0; i < 5; i++) {
                points[i].x = view->corners[i].x;
                points[i].y = depth;
                points[i].z = view->corners[i].z;
                red[i] = i == 0 ? center[0] : rim[0];
                green[i] = i == 0 ? center[1] : rim[1];
                blue[i] = i == 0 ? center[2] : rim[2];
                alpha[i] = i == 0 ? fade : 0.0f;
            }
            for (i = 1; i < 5; i++) {
                t = Visdata_GetPlaneSegmentFraction(&view->clipPlanes[2].x, &points[0].x, &points[i].x);
                if (t >= 0.0f && t < 1.0f) {
                    points[i].x = points[0].x + t * (points[i].x - points[0].x);
                    points[i].z = points[0].z + t * (points[i].z - points[0].z);
                }
            }
            for (face = 0; face < 4; face++) {
                switch (face) {
                case 0:
                default: first = 0; second = 1; third = 3; break;
                case 1: first = 0; second = 3; third = 4; break;
                case 2: first = 0; second = 4; third = 2; break;
                case 3: first = 0; second = 2; third = 1; break;
                }
                triangle[0] = points[first];
                triangle[1] = points[second];
                triangle[2] = points[third];
                Graphu64_SubtractVectors(&edge0, &triangle[1], &triangle[0]);
                Graphu64_SubtractVectors(&edge1, &triangle[2], &triangle[1]);
                Graphu64_CrossVectors(&normal, &edge0, &edge1);
                if (normal.y <= 0.0f) {
                    if (below != 1) goto draw_face;
                } else {
                    if (below != 0) {
draw_face:
                        triRed[0] = red[first]; triRed[1] = red[second]; triRed[2] = red[third];
                        triGreen[0] = green[first]; triGreen[1] = green[second]; triGreen[2] = green[third];
                        triBlue[0] = blue[first]; triBlue[1] = blue[second]; triBlue[2] = blue[third];
                        triAlpha[0] = alpha[first]; triAlpha[1] = alpha[second]; triAlpha[2] = alpha[third];
                        texcoord[0] = points[first];
                        texcoord[1] = points[second];
                        texcoord[2] = points[third];
                        for (i = 0; i < 3; i++) {
                            texcoord[i].x -= triangle[0].x * 0.5f;
                            texcoord[i].z -= triangle[0].z * 0.5f;
                            texcoord[i].x += object->offsetS;
                            texcoord[i].z += object->offsetT;
                        }
                        maxS = texcoord[2].x;
                        if (!(texcoord[1].x <= maxS)) maxS = texcoord[1].x;
                        if (!(texcoord[0].x <= maxS)) maxS = texcoord[0].x;
                        minS = texcoord[2].x;
                        if (!(minS <= texcoord[1].x)) minS = texcoord[1].x;
                        if (!(minS <= texcoord[0].x)) minS = texcoord[0].x;
                        maxT = texcoord[2].z;
                        if (!(texcoord[1].z <= maxT)) maxT = texcoord[1].z;
                        if (!(texcoord[0].z <= maxT)) maxT = texcoord[0].z;
                        minT = texcoord[2].z;
                        if (!(minT <= texcoord[1].z)) minT = texcoord[1].z;
                        if (!(minT <= texcoord[0].z)) minT = texcoord[0].z;
                        if (wrapPeriod <= maxS) shiftS = (s32)(maxS / wrapPeriod) * -wrapPeriod;
                        else if (minS <= -wrapPeriod) shiftS = (s32)(minS / wrapPeriod) * wrapPeriod;
                        else shiftS = 0.0f;
                        if (wrapPeriod <= maxT) shiftT = (s32)(maxT / wrapPeriod) * -wrapPeriod;
                        else if (minT <= -wrapPeriod) shiftT = (s32)(minT / wrapPeriod) * wrapPeriod;
                        else shiftT = 0.0f;
                        for (i = 0; i < 3; i++) {
                            vertex = i + &object->vertices[g_lightingBufferIndex][face * 3];
                            vertex->v.flag = 0;
                            vertex->v.ob[0] = (s32)triangle[i].x;
                            vertex->v.ob[1] = (s32)triangle[i].y;
                            vertex->v.ob[2] = (s32)triangle[i].z;
                            factor = 16384.0f / texturePeriod;
                            vertex->v.tc[0] = (s32)((texcoord[i].x + shiftS) * factor);
                            vertex->v.tc[1] = (s32)((texcoord[i].z + shiftT) * factor);
                            vertex->v.cn[0] = (u32)triRed[i];
                            vertex->v.cn[1] = (u32)triGreen[i];
                            vertex->v.cn[2] = (u32)triBlue[i];
                            vertex->v.cn[3] = (u32)triAlpha[i];
                        }
                        gSPVertex(g_displayListCursor++, &object->vertices[g_lightingBufferIndex][face * 3], 3, 0);
                        gSP1Triangle(g_displayListCursor++, 0, 1, 2, 0);
                    }
                }
            }
        }
        Cache_UnlockResource(0, resource);
    }
}

/**
 * Takes the first free effect object of the scene and moves it to the active list.
 * @param scene Scene that owns the free and active effect lists.
 * @return The allocated effect object, or null when none is free.
 */
static inline SkyLayerRuntime *allocateSceneEffect(Scene *scene) {
    SkyLayerRuntime *object = (SkyLayerRuntime *)scene->freeObjects.head;
    if (object != 0) {
        List_RemoveIntrusive(&scene->freeObjects, object);
        List_AppendIntrusive(&scene->activeObjects, object);
    }
    return object;
}

/**
 * Fades one effect object up or down by its mask, advances its phase and scroll and sets its depth from the host.
 * @param object Effect object to update.
 * @param host Camera the effect follows.
 * @param mask Active effect mask of the current floor.
 * @param below Nonzero when the host is below the effect height.
 * @param hostDepth Depth offset used when the host is below the effect height.
 * @param limit Floor height used by effects with flag 2.
 * @return 1 once the effect has faded out, otherwise 0.
 */
static inline s32 updateSceneEffect(SkyLayerRuntime *object, GameplayCamera *host, u16 mask, s32 below, f32 hostDepth, f32 limit) {
    CROMSkyLayer *descriptor = object->descriptor;
    f32 value, step, depth, wrapPeriod, fadeStep;
    if (object->mask & mask) {
        value = object->throttle;
        fadeStep = descriptor->throttleRate * g_frameElapsedTime;
        value += fadeStep;
        if (1.0f < value) {
            value = 1.0f;
        }
        object->throttle = value;
    } else if (object->throttle == 0.0f) {
        return 1;
    } else {
        value = object->throttle - descriptor->throttleRate * g_frameElapsedTime;
        if (value < 0.0f) {
            value = 0.0f;
        }
        object->throttle = value;
    }
    object->phase = object->phase + g_frameElapsedTime * descriptor->phaseRate * object->phaseScale;
    step = g_frameElapsedTime * g_skyRotorSpinScale * descriptor->spinRate;
    value = object->offsetS + step * 1.536f;
    wrapPeriod = 20480.0f;
    object->offsetS = value;
    if (wrapPeriod < value) {
        object->offsetS = value - wrapPeriod;
    }
    value = object->offsetT + step * 3.072f;
    object->offsetT = value;
    if (wrapPeriod < value) {
        object->offsetT = value - wrapPeriod;
    }
    depth = descriptor->baseSpeed + object->trim;
    if (below && host->bobSuppressed == 0) {
        depth += hostDepth;
    } else if (descriptor->flags & 1) {
        depth += host->position.y * descriptor->hostScale;
    } else if (descriptor->flags & 2) {
        depth += limit;
    }
    object->depth = depth;
    return 0;
}

/**
 * Spawns an effect object for every enabled effect bit that has none, updates the active ones and frees those that faded out.
 * @param scene Scene that owns the effect lists and the active effect mask.
 * @param host Camera whose floor polygon selects the enabled effects.
 * @behavior Each enabled sky effect gets its own effect object, active ones advance, and objects that faded away are given back.
 */
void Sky_UpdateSceneEffects(Scene *scene, GameplayCamera *host) {
    CVector3 anchor;
    CVector3 probe;
    Shared_ReactionFlags *entry;
    CROMSkyLayer *descriptor;
    SkyLayerRuntime *object;
    SkyLayerRuntime *next;
    void *resource;
    f32 hostDepth, limit, fadeLimit, value;
    s32 below;
    s32 count;
    u16 mask;
    u32 bit;

    if (g_world.frozen != 0) {
        return;
    }
    resource = host->floorPoly;
    if (resource == 0) {
        return;
    }
    entry = Scene_GetModelRecordByIndexPointer(&g_world, resource);
    if (entry == 0) {
        return;
    }
    hostDepth = 0.0f;
    limit = Region_GetPolygonHeight(resource, host->floorSampleX, host->floorSampleZ);
    below = 0;
    if (entry->flags & 1) {
        Gsky_CopyObjectPosition(&anchor, host);
        fadeLimit = 0.5f;
        value = (entry->height - anchor.y) * fadeLimit;
        if (20.48f < value) {
            fadeLimit = 20.48f;
        } else {
            Gsky_CopyObjectPosition(&probe, host);
            fadeLimit = (entry->height - probe.y) * fadeLimit;
        }
        Gsky_CopyObjectPosition(&anchor, host);
        if (!(anchor.y < entry->height)) {
            below = 0;
        } else {
            below = 1;
        }
        hostDepth = entry->height - fadeLimit;
    }
    mask = entry->mask;
    count = g_skyLayerDescriptorCount;
    descriptor = (CROMSkyLayer *)g_skyLayerDescriptors;
    bit = 1;
    while (--count != -1) {
        if ((u16)(mask & bit) && descriptor->texture != 0 && !(scene->effectMask & bit)) {
            object = allocateSceneEffect(scene);
            if (object != 0) {
                object->descriptor = descriptor;
                object->mask = bit;
                Textload_LocateTextureResource(object->texture, descriptor->texture);
                object->offsetS = 0.0f;
                object->offsetT = 0.0f;
                object->throttle = 0.0f;
                object->phase = 0.0f;
                object->phaseScale = 1.0f;
                object->textureScale = 1.0f;
                object->trim = 0.0f;
                object->opacity = 1.0f;
                scene->effectMask |= bit;
            }
        }
        descriptor++;
        bit <<= 1;
    }
    if ((u16)mask == 0) {
        return;
    }
    object = scene->activeObjects.head;
    if (object == 0) {
        return;
    }
    do {
        next = object->next;
        if (updateSceneEffect(object, host, mask, below, hostDepth, limit)) {
            scene->effectMask &= ~object->mask;
            List_RemoveIntrusive(&scene->activeObjects, object);
            List_PrependIntrusive(&scene->freeObjects, object);
        }
        object = next;
    } while (object != 0);
}

/* Sorts and draws scene translucent objects in two groups around the view depth. */

/**
 * Sets the display list state for sky effects, then draws the active effects sorted into a near and a far group around the view depth.
 * @param scene Scene that owns the active effect objects.
 * @param view Clip view giving the depth and the hidden flag.
 * @behavior Sky effects are drawn from the far group to the near group around the view, so nearer ones cover farther ones.
 */
void Sky_DrawDepthSortedSceneEffects(Scene *scene, GameplayCamera *view) {
    SkyLayerRuntime *near[4];
    SkyLayerRuntime *far[4];
    SkyLayerRuntime *object;
    s32 nearCount;
    s32 farCount;
    s32 i;

    if (scene->activeObjects.count == 0 || view->monochrome != 0) {
        return;
    }
    gDPPipeSync(g_displayListCursor++);
    gSPMatrix(g_displayListCursor++, (u32)(((uintptr_t)&g_skyEffectProjectionMatrix)), G_MTX_LOAD);
    gMoveWd(g_displayListCursor++, G_MW_CLIP, 4, (u32)((2)));
    gMoveWd(g_displayListCursor++, G_MW_CLIP, 12, (u32)((2)));
    gMoveWd(g_displayListCursor++, G_MW_CLIP, 20, (u32)((0xFFFE)));
    gMoveWd(g_displayListCursor++, G_MW_CLIP, 28, (u32)((0xFFFE)));
    gSPGeometryMode(g_displayListCursor++, G_FOG, 0);
    gDPSetCycleType(g_displayListCursor++, G_CYC_1CYCLE);
    Geometry_SetModePreset(13);
    gSPGeometryMode(g_displayListCursor++, G_CULL_BACK | G_LIGHTING | G_TEXTURE_GEN, 0);
    gSPGeometryMode(g_displayListCursor++, 0, G_SHADE | G_SHADING_SMOOTH);
    gDPSetTexturePersp(g_displayListCursor++, G_TP_PERSP);
    gDPSetTextureFilter(g_displayListCursor++, G_TF_BILERP);
    nearCount = 0;
    farCount = 0;
    for (object = scene->activeObjects.head; object != 0; object = object->next) {
        if (object->depth > view->position.y) {
            near[nearCount++] = object;
        } else {
            far[farCount++] = object;
        }
    }
    PpDecom_QuickSortRecords((char *)near, nearCount, 4, Sky_CompareRotorSpeedsDescendingCallback, Sky_SwapEntryCallback);
    PpDecom_QuickSortRecords((char *)far, farCount, 4, Sky_CompareRotorSpeedsAscendingCallback, Sky_SwapEntryCallback);
    for (i = 0; i < nearCount; i++) {
        Sky_DrawClippedEffectFan(near[i], view);
    }
    for (i = 0; i < farCount; i++) {
        Sky_DrawClippedEffectFan(far[i], view);
    }
}

/**
 * Initializes a sky layer record from its definition.
 * @behavior MUST locate the texture named by the definition and MUST clear the scroll offsets, throttle and phase.
 * @param effect layer record to fill
 * @param definition layer definition; its first halfword is the texture id
 * @param mask effect mask bit of the layer
 * @param scale phase scale
 * @param offset0 texture scale
 * @param offset1 depth trim
 * @param offset2 opacity
 */
void Sky_InitializeEffect(Effect *effect, s16 *definition, s16 mask, f32 scale,
                   f32 offset0, f32 offset1, f32 offset2) {
    effect->layer.descriptor = (struct CROMSkyLayer *)definition;
    effect->layer.mask = mask;
    Textload_LocateTextureResource(effect->layer.texture, *definition);
    effect->layer.offsetS = 0;
    effect->layer.offsetT = 0;
    effect->layer.throttle = 0;
    effect->layer.phase = 0;
    effect->layer.phaseScale = scale;
    effect->layer.textureScale = offset0;
    effect->layer.trim = offset1;
    effect->layer.opacity = offset2;
}

/**
 * Advances one sky rotor.
 * @behavior MUST raise the throttle while the mask bit is held and lower it otherwise, then advance phase and scroll offsets, wrapping the offsets. MUST set the depth from the base depth plus boost, host height or fallback.
 * @param rotor rotor to update
 * @param mask active effect mask
 * @param fallback depth added for descriptors with flag 2
 * @param boosting nonzero to add the boost while bob is not suppressed
 * @param boost depth added when boosting
 * @param host camera that hosts the rotor
 * @return 1 once an inactive rotor has no throttle, otherwise 0.
 */
s32 Sky_UpdateRotor(Rotor *rotor, s32 mask, f32 fallback, s32 boosting, f32 boost, Host *host) {
    CROMSkyLayer *descriptor;
    f32 throttle;
    f32 value;
    f32 angle;
    f32 speed;
    f32 lowered;
    f32 zero;
    f32 wrap;

    descriptor = rotor->layer.descriptor;
    if (rotor->layer.mask & mask) {
        throttle = rotor->layer.throttle + descriptor->throttleRate * g_frameElapsedTime;
        if (g_skyRotorMaximumThrottle < throttle) {
            throttle = g_skyRotorMaximumThrottle;
        }
        rotor->layer.throttle = throttle;
    } else {
        zero = 0.0f;
        value = rotor->layer.throttle;
        if (value == zero) {
            return 1;
        }
        lowered = value - descriptor->throttleRate * g_frameElapsedTime;
        if (lowered < zero) {
            lowered = zero;
        }
        rotor->layer.throttle = lowered;
    }
    rotor->layer.phase += g_frameElapsedTime * descriptor->phaseRate * rotor->layer.phaseScale;
    value = g_frameElapsedTime * g_skyRotorSpinScale * descriptor->spinRate;
    angle = rotor->layer.offsetS + value * g_skyRotorAngleAScale;
    wrap = g_skyRotorAngleWrap;
    rotor->layer.offsetS = angle;
    if (wrap < angle) {
        rotor->layer.offsetS = angle - wrap;
    }
    angle = rotor->layer.offsetT + value * g_skyRotorAngleBScale;
    rotor->layer.offsetT = angle;
    if (wrap < angle) {
        rotor->layer.offsetT = angle - wrap;
    }
    speed = descriptor->baseSpeed + rotor->layer.trim;
    if (boosting != 0 && host->camera.bobSuppressed == 0) {
        speed += boost;
    } else if (descriptor->flags & 1) {
        speed += host->camera.position.y * descriptor->hostScale;
    } else if (descriptor->flags & 2) {
        speed += fallback;
    }
    rotor->layer.depth = speed;
    return 0;
}

/**
 * Takes the head of the scene's free effect list and appends it to the active list.
 * @param sceneOwner Scene that owns the free and active lists.
 * @return The allocated node, or null when none is free.
 * @behavior The scene hands out a free effect slot and counts it as active.
 */
void *Sky_AllocateEffectNode(struct Scene *sceneOwner) {
    void *head;

    head = sceneOwner->freeObjects.head;
    if (head != 0) {
        List_RemoveIntrusive(&sceneOwner->freeObjects, head);
        List_AppendIntrusive(&sceneOwner->activeObjects, head);
    }
    return head;
}

/**
 * Moves an effect node from the active list back to the front of the free list.
 * @param sceneAddress Address of the scene that owns the lists.
 * @param effectNode Effect node to release.
 * @behavior An effect slot stops being active and is free for the next effect.
 */
void Sky_ReleaseEffectNode(s32 sceneAddress, s32 effectNode) {
    List_RemoveIntrusive(&((struct Scene *)sceneAddress)->activeObjects, effectNode);
    List_PrependIntrusive(&((struct Scene *)sceneAddress)->freeObjects, effectNode);
}

/**
 * Swaps the two words pointed to by the entries.
 * @param leftEntry First word.
 * @param rightEntry Second word.
 * @behavior The two entries trade places, which a sort uses to reorder effects.
 */
void Sky_SwapEntries(int *leftEntry, int *rightEntry) {
    int savedEntry;

    savedEntry = *leftEntry;
    *leftEntry = *rightEntry;
    *rightEntry = savedEntry;
}

/**
 * Compares two effect entries by their depth for a descending sort.
 * @param leftEntry Pointer to the first entry pointer.
 * @param rightEntry Pointer to the second entry pointer.
 * @return -1 when the right value is lower than the left, otherwise 1.
 * @behavior A sort that uses this puts the effect with the greatest sort value first.
 */
s32 Sky_CompareRotorSpeedsDescending(void **leftEntry, void **rightEntry)
{
  f32 leftSortValue;
  int comparisonMagnitude;
  s32 comparisonResult;
  comparisonResult = 1;
  leftSortValue = ((Rotor *) (*leftEntry))->layer.depth;
  if ((((Rotor *) (*rightEntry))->layer.depth) < leftSortValue)
  {
    comparisonMagnitude = 1;
    comparisonResult = -comparisonMagnitude;
  }
  return comparisonResult;
}

/**
 * Compares two rotor pointers by their depth for an ascending sort.
 * @param first Pointer to the first rotor pointer.
 * @param second Pointer to the second rotor pointer.
 * @return -1 when the first depth is lower, otherwise 1.
 * @behavior A sort that uses this puts the rotor with the lowest depth first.
 */
int Sky_CompareRotorSpeeds(void *first, void *second) {
    Rotor *left = *(void **)first;
    Rotor *right = *(void **)second;
    int result = 1;
    if (left->layer.depth <
        right->layer.depth) {
        result = -1;
    }
    return result;
}

const float g_skyRotorUpdateConstants[4] = {
    1.0f, 1.536f, 2.048e+04f, 3.072f,
};
