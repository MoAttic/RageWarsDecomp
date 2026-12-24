#include "Common/runtime_declarations.h"
#include "Render/control_cycleactorsnapshotmode.h"
#include "Engine/Cache/list.h"
#include "Engine/scene_drawtransitioncoloroverlay.h"
#include "Ai/Nav/Patrol/patrol.h"
#include "Engine/rumble.h"
#include "Control/control_cycleactorsnapshotmode.h"
#include "Rsp/random_direction_and_affine_math.h"

/* RUMBLE.CPP */

/**
 * Measures the straight-line distance from a point to a rumble effect.
 *
 * @behavior Returns the Euclidean length of the offset from the node position. No side effects.
 * @param node Rumble effect with a position.
 * @param from Point to measure from, in world units.
 * @return The distance in world units.
 */
static inline f32 distanceToNode(RumbleSpatialEffectNode *node, CVector3 from) {
    f32 x = from.x - node->position.x;
    f32 y = from.y - node->position.y;
    f32 z = from.z - node->position.z;
    return Gu_Sqrtf(x * x + y * y + z * z);
}
/**
 * Totals the rumble strength a pool produces at a world position.
 *
 * @behavior With interrupts disabled it starts from the pool's base level and adds, per active node, a linear
 *    distance falloff (full at the centre or for a zero radius) times the node strength and both curve samples.
 *    During a transition or an in-window cinema sequence the total is 0 instead.
 * @param pool Rumble effect pool.
 * @param position Position to measure.
 * @return Rumble strength clamped to 0 through 1.
 */
f32 Rumble_GetSpatialEffectLevel(RumbleNodePool *pool, CVector3 position) {
    f32 value = pool->baseLevel;
    s32 mask = __osDisableInt();
    RumbleSpatialEffectNode *node;
    f32 distance, amount, first, second, limit;
    if (g_gameSettings.counters.transitionActive == 1 || Cinema_IsSequenceInWindow() != 0) {
        value = 0.0f;
    } else {
        node = pool->active.head;
        while (node != 0) {
            distance = distanceToNode(node, position);
            if (distance == 0.0f || node->radius == 0.0f) {
                amount = 1.0f;
            } else if (distance < node->radius) {
                amount = 1.0f - distance / node->radius;
            } else {
                amount = 0.0f;
            }
            amount *= node->strength;
            first = Control_SampleEffectCurve(&node->amplitudeCurve);
            second = Control_SampleEffectCurve(&node->lifetimeCurve);
            value += amount * first * second;
            node = node->next;
        }
    }
    __osRestoreInt(mask);
    limit = 1.0f;
    if (!(limit < value) && value < 0.0f) {
        return 0.0f;
    }
    return limit < value ? limit : value;
}


/**
 * Fills a rumble effect node and starts its amplitude and lifetime curve players.
 *
 * @behavior Stores the clip, position, radius, strength and owner slot, writes the node address into the owner
 *    slot when one is given, and initializes both curve players from the records the clip names.
 * @param node Node to fill.
 * @param key Clip whose mode and frames fields index the amplitude and lifetime curve records.
 * @param position World position.
 * @param radius Reach of the effect in world units.
 * @param strength Strength multiplier of the effect.
 * @param owner Slot that receives the node address, or null.
 */
static inline void init(RumbleEffectNode *node, Clip *key, CVector3 position, f32 radius, f32 strength, RumbleEffectNode **owner) {
    node->key = key;
    node->position = position;
    node->radius = radius;
    node->strength = strength;
    node->owner = owner;
    if (owner != 0) {
        *owner = node;
    }
    Control_InitializeCurvePlayer(&node->amplitudeHandle, Scene_GetEffectCurveRecord(&g_world, key->mode));
    Control_InitializeCurvePlayer(&node->lifetimeHandle, Scene_GetEffectCurveRecord(&g_world, key->frames));
}

/**
 * Gets the list that holds the running effects of a rumble pool.
 *
 * @behavior Returns the address of the pool's active list. No side effects.
 * @param pool Rumble node pool.
 * @return The active node list of the pool.
 */
static inline IntrusiveList *active_list(RumbleNodePool *pool) {
    return &pool->active;
}

/**
 * Sets up a rumble effect node with its placement, strength and curves.
 *
 * @behavior Stores the clip, position, radius, strength and owner slot, writes the node into the owner slot when
 *    one is given, and initializes the amplitude and lifetime curve players from the records the clip names.
 * @param effectNode Rumble effect node.
 * @param effectClip Clip whose mode and frames fields index the amplitude and lifetime curve records.
 * @param effectPosition Effect world position.
 * @param valueStart Effect radius in world units.
 * @param valueEnd Effect strength multiplier.
 * @param ownerSlot Slot that receives the node, or 0.
 */
void Rumble_InitEffectNode(RumbleEffectNode *effectNode, Clip *effectClip, CVector3 effectPosition,
                   f32 valueStart, f32 valueEnd, void **ownerSlot) {

    effectNode->key = effectClip;
    effectNode->position = effectPosition;
    effectNode->radius = valueStart;
    effectNode->strength = valueEnd;
    effectNode->owner = ownerSlot;
    if (ownerSlot != 0) {
        *ownerSlot = effectNode;
    }
    Control_InitializeCurvePlayer(&effectNode->amplitudeHandle,
                  (unsigned int)Scene_GetEffectCurveRecord(&g_world, effectClip->mode));
    Control_InitializeCurvePlayer(&effectNode->lifetimeHandle,
                  (unsigned int)Scene_GetEffectCurveRecord(&g_world, effectClip->frames));
}

/**
 * Nulls the external reference that tracks a rumble effect node.
 *
 * @behavior Writes 0 to the slot named by the node's owner field, when the field is set. The field itself is
 *    left unchanged.
 * @param object Rumble effect node.
 */
void Rumble_ClearEffectOwnerSlot(char *object) {
    struct RumbleEffectNode *node = (void *)object;
    struct RumbleEffectNode **target = node->owner;
    if (target != 0) {
        *target = 0;
    }
}

/**
 * Changes which external slot is cleared when a rumble effect node ends.
 *
 * @behavior Stores the slot address in the node's owner field. It does not write the slot itself.
 * @param effectNode Rumble effect node, MUST NOT be null.
 * @param ownerSlotAddress Address of the owner slot, or 0 to detach.
 */
void Rumble_SetEffectOwnerSlot(RumbleEffectNode *effectNode, int ownerSlotAddress) {
    RumbleEffectNode *record = effectNode;
    record->owner = (RumbleEffectNode **)ownerSlotAddress;
}

/**
 * Steps a rumble effect one frame and reports whether it has finished.
 *
 * @behavior Advances the amplitude curve player and, only when it has not ended, the lifetime curve player.
 * @param effectNode Rumble effect node.
 * @return 1 when either curve reports done, otherwise 0.
 */
s32 Rumble_TestEffectHandleCompletion(RumbleEffectNode *effectNode) {
    s32 result;

    result = 0;
    if (Control_AdvanceEffectCurve(&effectNode->amplitudeHandle) != 0) {
        result = 1;
    } else if (Control_AdvanceEffectCurve(&effectNode->lifetimeHandle) != 0) {
        result = 1;
    }
    return result;
}

/**
 * Measures the strength one rumble node produces at a position.
 *
 * @behavior Strength is full at the node centre or for a zero radius and falls linearly to 0 at the radius,
 *    scaled by the node strength and the current amplitude and lifetime curve samples. It is not clamped.
 * @param effectNode Rumble effect node.
 * @param positionXBits Bits of the x position as a float.
 * @param positionYBits Bits of the y position as a float.
 * @param positionZBits Bits of the z position as a float.
 * @return The strength at the position.
 */
f32 Rumble_EvaluateSpatialEffectNode(RumbleEffectNode *effectNode, u32 positionXBits, u32 positionYBits, u32 positionZBits) {
    f32 magnitude;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 limit;
    f32 factor;
    f32 first;

    dx = *(f32 *)&positionXBits - effectNode->position.x;
    dy = *(f32 *)&positionYBits - effectNode->position.y;
    dz = *(f32 *)&positionZBits - effectNode->position.z;
    magnitude = Gu_Sqrtf((dx * dx) + (dy * dy) + (dz * dz));
    if ((magnitude == 0.0f) || ((limit = effectNode->radius) == 0.0f)) {
        factor = g_spatialEffectCenterGain;
    } else {
        factor = 0.0f;
        if (magnitude < limit) {
            factor = g_spatialEffectFalloffUnitGain - (magnitude / limit);
        }
    }
    factor *= effectNode->strength;
    first = Control_SampleEffectCurve((SampledEffectCurveState *)&effectNode->amplitudeHandle);
    return factor * first * Control_SampleEffectCurve((SampledEffectCurveState *)&effectNode->lifetimeHandle);
}

/**
 * Builds a rumble effect pool over caller-provided node storage.
 *
 * @behavior With interrupts disabled, it initializes the free and active lists, appends every node to the free
 *    list and sets the pool's base level to 0.
 * @param effectPool Rumble effect pool.
 * @param nodeStorage Array of at least nodeCount RumbleEffectNode records that outlives the pool.
 * @param nodeCount Number of nodes.
 */
void Rumble_InitPoolNodes(RumbleNodePool *effectPool, void *nodeStorage, s32 nodeCount) {

    s32 i;
    RumbleEffectNode *p;
    u32 saved;

    p = nodeStorage;
    saved = __osDisableInt();
    List_InitializeIntrusive(effectPool, 0, 4);
    List_InitializeIntrusive(&(effectPool)->active, 0, 4);
    i = 0;
    if (nodeCount > 0) {
        do {
            List_AppendIntrusive(effectPool, p);
            i += 1;
            p++;
        } while (i < nodeCount);
    }
    (effectPool)->baseLevelWord = 0;
    __osRestoreInt(saved);
}

/**
 * Starts a rumble effect using a node from the pool's free list.
 *
 * @behavior With interrupts disabled, it moves the first free node to the active list, fills it with the clip,
 *    position, radius, strength and owner slot, writes the node into the slot and starts its two curves. Does
 *    nothing when no node is free; the owner slot is then left untouched.
 * @param pool Rumble effect pool.
 * @param key Clip that names the amplitude and lifetime curves.
 * @param position Effect world position.
 * @param radius Effect radius in world units.
 * @param strength Effect strength multiplier.
 * @param owner Slot that receives the node, or 0.
 * @return The node, or 0 when none is free.
 */
RumbleEffectNode *Rumble_AllocatePoolNode(RumbleNodePool *pool, Clip *key, CVector3 position, f32 radius, f32 strength, RumbleEffectNode **owner) {

    s32 mask;
    RumbleEffectNode *node;

    mask = __osDisableInt();
    node = pool->free.head;
    if (node != 0) {
        List_RemoveIntrusive(&pool->free, node);
        List_AppendIntrusive(&pool->active, node);
        init(node, key, position, radius, strength, owner);
    }
    __osRestoreInt(mask);
    return node;
}

/**
 * Advances every running rumble effect one frame and retires the finished ones.
 *
 * @behavior With interrupts disabled, it advances each active node's amplitude curve and, if that has not ended,
 *    its lifetime curve. A finished node has its owner slot cleared and moves from the active to the free list.
 * @param pool Rumble effect pool (RumbleNodePool).
 */
void Rumble_RecycleFinishedEffectNodes(void *pool) {

    RumbleEffectNode *node;
    RumbleEffectNode *next;
    s32 flag;
    u32 saved;
    RumbleEffectNode **inner;

    saved = __osDisableInt();
    for (node = (*active_list(pool)).head; node != 0; node = next) {
        next = node->next;
        flag = 0;
        if (Control_AdvanceEffectCurve(&node->amplitudeHandle) != 0 || Control_AdvanceEffectCurve(&node->lifetimeHandle) != 0) {
            flag = 1;
        }
        if (flag == 0) {
            continue;
        }
        inner = node->owner;
        if (inner != 0) {
            *inner = 0;
        }
        List_RemoveIntrusive(&(*active_list(pool)), node);
        List_AppendIntrusive(pool, node);
    }
    __osRestoreInt(saved);
}

/**
 * Cancels every running rumble effect of a pool.
 *
 * @behavior With interrupts disabled, it moves each active node to the free list and resets the pool's base
 *    level to 0.
 * @param effectPool Rumble effect pool.
 * @hazard Owner slots are not cleared, so they keep pointing at nodes that are free for reuse.
 */
void Rumble_FreeAllPoolNodes(RumbleNodePool *effectPool) {

    void *node;
    void *next;
    s32 saved;

    saved = __osDisableInt();
    node = ((RumbleNodePool *)effectPool)->active.head;
    if (node != 0) {
        do {
            next = ((RumbleEffectNode *)node)->next;
            List_RemoveIntrusive(&((RumbleNodePool *)effectPool)->active, node);
            List_AppendIntrusive(effectPool, node);
            node = next;
        } while (node != 0);
    }
    ((RumbleNodePool *)effectPool)->baseLevelWord = 0;
    __osRestoreInt(saved);
}


const float g_evaluateSpatialEffectNodeConstants[2] = {
    1.0f, 1.0f,
};




#if defined(VERSION_DE)
char s_RumbleNeConstrucText[12] =
    "ne__Construc";
#endif

/* SCENE_LOADLEVELRESOURCES_DATA.CPP */
#if defined(VERSION_US_REV1)
float g_levelRumbleScale[3] = {
    0.29257143f, 1.0f, 1.0f,
};
#endif
