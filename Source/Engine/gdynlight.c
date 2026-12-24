#include "Render/rangenode.h"
#include "Engine/Cache/list.h"
#include "Engine/gdynlight.h"

/* GDYNLIGHT.CPP */

/**
 * Adds the direction and weight of the active dynamic lights near a point to a light estimate.
 *
 * @behavior Walks the active list of lightPool. For each enabled light whose Manhattan distance to position is
 *    below its falloff radius, it takes weight = (g_dynamicLightFalloffUnit - distance / falloff) *
 *    g_dynamicLightDirectionScale, adds the unit direction toward the light times weight into left and subtracts
 *    weight from remainingIntensity.
 * @param lightPool Dynamic light pool whose active list is walked. Not modified.
 * @param position World position that receives the light.
 * @param left Accumulated light direction. MUST be initialized by the caller; contributions are added to it.
 * @param remainingIntensity Intensity left to share. MUST be initialized by the caller; each weight is subtracted
 *    and the result is not clamped, so it MAY go negative.
 */
void Gdynlight_AccumulateLightDirections(struct CGameDynamicLight_t *lightPool, CVector3 position,
                   CVector3 *left, f32 *remainingIntensity) {
    CVector3 delta;
    f32 deltaZ;
    f32 deltaY;
    f32 falloffFraction;
    f32 directionWeight;
    f32 lightRadius;
    f32 absoluteDeltaX;
    f32 distanceXY;
    f32 distanceXYZ;
    CDLight *node;
    u16 *radius_ptr;

    node = lightPool->m_ActiveList.head;
    if (node != 0) {
        do {
            if (node->m_bEnabled != 0) {
                absoluteDeltaX = position.x - (f32)node->x;
                radius_ptr = &node->m_pROMLight->falloff;
                if (absoluteDeltaX < 0.0f) {
                    absoluteDeltaX = -absoluteDeltaX;
                }
                deltaY = position.y - (f32)node->y;
                if (deltaY < 0.0f) {
                    distanceXY = absoluteDeltaX - deltaY;
                } else {
                    distanceXY = absoluteDeltaX + deltaY;
                }
                deltaZ = position.z - (f32)node->z;
                if (deltaZ < 0.0f) {
                    distanceXYZ = distanceXY - deltaZ;
                } else {
                    distanceXYZ = distanceXY + deltaZ;
                }
                lightRadius = (f32)*radius_ptr;
                if (distanceXYZ < lightRadius) {
                    delta.x = (f32)node->x - position.x;
                    delta.y = (f32)node->y - position.y;
                    delta.z = (f32)node->z - position.z;
                    falloffFraction = g_dynamicLightFalloffUnit - (distanceXYZ / lightRadius);
                    Graphu64_NormalizeVec3(&delta);
                    directionWeight = falloffFraction * g_dynamicLightDirectionScale;
                    Graphu64_ScaleVector(&delta, &delta, directionWeight);
                    Graphu64_AddVec3(left, left, &delta);
                    *remainingIntensity -= directionWeight;
                }
            }
            node = node->m_pNext;
        } while (node != 0);
    }
}

/**
 * Allocates a dynamic light configured by one of the world's light records.
 *
 * @behavior Looks up light record index in g_world through Scene_GetStridedWorldRecord and passes it to
 *    Gdynlight_AllocateLightNode, which moves a light from the free list to the active list of the pool.
 * @param intrusiveList Address of the light pool.
 * @param index Index of the light record in the world. MUST be valid; it is not range checked.
 * @return The light, still disabled, or 0 when no free light is left.
 */
void *Gdynlight_AllocateWorldLight(s32 intrusiveList, s32 index) {
    return Gdynlight_AllocateLightNode(intrusiveList, Scene_GetStridedWorldRecord(&g_world, index));
}

/**
 * Takes a free dynamic light of a pool and binds a light record to it.
 *
 * @behavior Moves the head of the free list (the second list of the pool) to the front of the active list, stores
 *    radiusDescriptor as its ROM light record and clears its enabled flag. Changes nothing when the free list is
 *    empty.
 * @param listStorage Light pool: the active list followed by the free list.
 * @param radiusDescriptor Light record that gives the falloff radius. The light keeps the pointer, so it MUST
 *    outlive the light.
 * @return The light, or 0 when no free light is left.
 * @invariant The returned light is disabled; the caller MUST set its position and enabled flag before it takes
 *    effect.
 */
void *Gdynlight_AllocateLightNode(void *listStorage, void *radiusDescriptor) {
    IntrusiveList *intrusiveList = listStorage;
    CDLight *lightNode;

    lightNode = (intrusiveList)[1].head;
    if (lightNode != 0) {
        List_RemoveIntrusive(&(intrusiveList)[1], lightNode);
        List_PrependIntrusive(intrusiveList, lightNode);
        ((CDLight *)lightNode)->m_pROMLight = radiusDescriptor;
        ((CDLight *)lightNode)->m_bEnabled = 0;
    }
    return lightNode;
}

/**
 * Returns an active dynamic light to the free list of its pool.
 *
 * @behavior Clears the light's enabled flag, unlinks it from the active list and links it at the front of the free
 *    list.
 * @param a Light pool: the active list followed by the free list.
 * @param b Light to release. MUST be on the active list of the pool.
 * @hazard The list membership is not checked; releasing a light twice or releasing a null pointer corrupts the
 *    lists or faults.
 */
void Gdynlight_ReleaseLight(void *a, CDLight *b) {
    b->m_bEnabled = 0;
    List_RemoveIntrusive(a, b);
    List_PrependIntrusive(&((IntrusiveList *)a)[1], b);
}

/**
 * Starts a walk over a list of dynamic lights.
 *
 * @behavior Reads the head of the list. Changes nothing.
 * @param intrusiveList Light list, or a light pool, whose first member is its active list.
 * @return The address of the first light as an integer, or 0 for an empty list.
 */
int Gdynlight_GetFirstLight(IntrusiveList *intrusiveList) {
    return (int)intrusiveList->head;
}

/**
 * Advances a walk over a list of dynamic lights.
 *
 * @behavior Reads the next link of the current light. Changes nothing.
 * @param lightPool Not read.
 * @param rangeNode Current light; MUST NOT be null.
 * @return The address of the following light as an integer, or 0 at the end of the list.
 */
int Gdynlight_GetNextLight(void *lightPool, struct RangeNode *rangeNode) {
    CDLight *node = rangeNode;
    return (int)node->m_pNext;
}

const float g_dynamicLightDirectionConstants[2] = {
    1.0f, 0.4f,
};

#if defined(VERSION_US)
unsigned int g_dynamicLightNextTag[1] = {
    0x4E657874,
};
#endif
#if defined(VERSION_EU_X)
unsigned int g_dynamicLightTrailingWord[1] = {
    0x3F800000,
};
#endif
#if defined(VERSION_EU)
unsigned int g_dynamicLightTrailingWord[1] = {
    0x00031C00,
};
#endif
#if defined(VERSION_DE)
unsigned int g_dynamicLightTrailingWord[1] = {
    0x00268D74,
};
#endif

#if defined(VERSION_US_REV1)
unsigned int g_dynamicLightPoolWord[1] = {
    0x3F800000,
};
#endif
