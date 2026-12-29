#include "Ai/player_layouts.h"
#include "Common/obj.h"
#include "Common/actor_header.h"
#include "Engine/Instance/insthdr.h"
#include "Gregion/gregion.h"
#include "Gobjinst/gobjinst_buildtargetaimorientation.h"
#include "Plane/plane.h"
#include "Anim/collision_ray.h"
#include "Cbarrel/barrel_spawnactoreffect.h"
#include "Engine/gregion.h"
#include "Engine/scene_drawopaqueactors.h"
#include "Engine/engine_address_symbols.h"
#include "Ai/Nav/portal.h"

/* INSTHDR.CPP */


/**
 * Reads the held flag of a player actor.
 *
 * @behavior Returns flag 0x1 for a kind 1 actor and 0 for any other. Writes nothing.
 * @param obj Actor record.
 * @return 1 when the held flag is set on a player actor, otherwise 0.
 */
static inline s32 is_held(char *obj) {
    return (((LevelActor *)obj)->kind != 1) ? 0 : (((LevelActor *)(obj))->flags & 1);
}


/* Callers write the lean through a pointer (the MIPS hidden result pointer); a native host cannot call a
 * struct-returning function that way, so the host entry takes the pointer and the body stays by value. */
/**
 * Builds the rotation that tilts an actor to the ground.
 *
 * @behavior Identity without a ground polygon, when held, for a player with motion state bits 3, or for a controlled player (flags 0x300000) on a wall polygon. A controlled player otherwise gets the halfway blend of the direction tilt and a lean of three quarters of the slope along its yaw. Others get the direction tilt. It writes g_turretAimSine.
 * @param obj Actor record.
 * @return The ground rotation quaternion.
 * @bug The slope from CPlane_GetSlopeAngle is in radians but is capped at 25.0, so the intended 25 degree limit on the lean never applies.
 * @note A tilt toward the floor normal is computed and then overwritten by the direction tilt.
 */
CQuatern Insthdr_BuildActorGroundRotation(char *obj) {
    CVector3 normal;
    CVector3 up;
    CVector3 axis;
    CQuatern tilt;
    CQuatern lean;
    CQuatern result;
    SurfaceHit probe;
    f32 slope;
    f32 sine;
    f32 cosine;
    f32 angle;
    f32 half;
    char *self;

    if (((LevelActor *)(obj))->region != 0 && is_held(obj) == 0) {
        if (((LevelActor *)obj)->kind == 1) {
            self = obj;
            if (((LevelActor *)(obj))->motionState & 3) {
                goto identity;
            }
            if (((LevelActor *)(obj))->flags & 0x300000) {
                if (Region_TestPolygonSlopeFlag((struct Triangle *)((LevelActor *)(obj))->region) != 0) {
                    goto identity;
                }
                Region_GetNodeNormal(&normal, ((LevelActor *)(obj))->region);
                up.x = 0.0f;
                up.y = 1.0f;
                up.z = 0.0f;
                Graphu64_CrossVectors(&axis, &up, &normal);
                Graphu64_NormalizeVec3(&axis);
                slope = Graphu64_ArcCos(up.x * normal.x + up.y * normal.y + up.z * normal.z);
                g_turretAimSine = Gu_Sinf(RW_MIN(slope, 0.43633235f) * 0.375f);
                tilt.x = axis.x * g_turretAimSine;
                tilt.y = axis.y * g_turretAimSine;
                tilt.z = axis.z * g_turretAimSine;
                tilt.w = Math_Cosf(RW_MIN(slope, 0.43633235f) * 0.375f);
                tilt = Gobjinst_BuildActorDirectionTilt(obj);
                sine = Gu_Sinf(((LevelActor *)(self))->yaw);
                cosine = Math_Cosf(((LevelActor *)(self))->yaw);
                probe.normal = ((LevelActor *)(self))->floorDirection;
                probe.vertices[0].x = ((LevelActor *)(self))->position0.x;
                probe.vertices[0].y = ((LevelActor *)(self))->floorHeight;
                probe.vertices[0].z = ((LevelActor *)(self))->position0.z;
                slope = CPlane_GetSlopeAngle((struct Plane *)&probe, ((LevelActor *)(obj))->position0.x, ((LevelActor *)(obj))->position0.z, ((LevelActor *)(obj))->position0.x - sine,
                    ((LevelActor *)(obj))->position0.z - cosine);
                slope = RW_MIN(slope, 25.0f) * 0.75f;
                half = 0.5f;
                angle = slope * half;
                g_turretAimSine = Gu_Sinf(angle);
                lean.y = 0.0f;
                lean.x = cosine * g_turretAimSine;
                lean.z = -sine * g_turretAimSine;
                lean.w = Math_Cosf(angle);
                Graphu64_InterpolateQuaternionWithLinearFallback(&result, half, &lean, &tilt);
                return result;
            }
        }
        return Gobjinst_BuildActorDirectionTilt(obj);
    }
    identity:
    tilt.x = tilt.y = tilt.z = 0.0f;
    tilt.w = 1.0f;
    return tilt;
}

/**
 * Spawns a model effect for an actor at the navigation graph point nearest a position.
 *
 * @behavior Finds the graph point nearest pos and spawns the effect there, or at pos when there is none, in g_modelEffectPool, owned by the actor's ground polygon. The velocity is a zero direction scaled by 409.6.
 * @param actor Actor record.
 * @param pos World position to search from.
 * @param sound Model id of the effect to spawn.
 * @param volume Initial lifetime of the effect in fifteenths of a second.
 * @bug For model id 3031 the velocity is passed to the spawn without having been set.
 */
void Insthdr_PlayActorGraphSound(void *actor, CVector3 pos, s32 sound, f32 volume) {
    CVector3 up;
    CVector3 dir;
    CVector3 velocity;
    CVector3 at;
    SoundRequest request;
    CVector3 *emitter;

    emitter = Portal_GetGraphPoint(&g_navigationGraph, Portal_FindNearestPointIndex(&g_navigationGraph, &pos));
    request.position = pos;
    at = request.position;
    request.owner = ((struct LevelActor *)actor)->region;
    if (emitter != 0) {
        at = *emitter;
    }
    up.x = 0.0f;
    up.y = g_actorAimBasisConstants[1];
    up.z = 0.0f;
    dir.x = dir.y = dir.z = up.x;
    Graphu64_NormalizeVec3(&dir);
    if (sound != 3031) {
        Graphu64_ScaleVector(&velocity, &dir, 409.59998f);
    }
    SetN64_SpawnModelEffect((intptr_t)&g_modelEffectPool, 0, sound, velocity, at, request.owner, volume);
}

/**
 * Resets the three render index bytes of an instance.
 *
 * @behavior Writes -1 to byte 3 and 0 to bytes 1 and 2.
 * @param prop Instance record of at least 4 bytes.
 */
void Insthdr_ResetInstanceRenderIndices(signed char *prop) {
    prop[3] = -1;
    prop[1] = 0;
    prop[2] = 0;
}

/**
 * Reads definition property flag 0x20 of an actor.
 *
 * @behavior Masks the flag word at definition offset 0x14 with 0x20 for a kind 1 or 4 definition. Writes nothing.
 * @param actorStorage Actor record with a non-null definition.
 * @return 0x20 when the bit is set, otherwise 0; 0 for other definition kinds.
 */
s32 Insthdr_GetSharedModelFlag20(void *actorStorage)
{
    struct EffectOwnerObject *object = actorStorage;
    ActorDefinitionHeader *model;
    s32 kind;

    model = (ActorDefinitionHeader *)object->owner;
    kind = model->kind;
    if ((kind == 1) || (kind == 4)) {
        do { return model->flags & 0x20; } while (0);
    }
    return 0;
}

/**
 * Reads definition property flag 0x40 of an actor.
 *
 * @behavior Masks the flag word at definition offset 0x14 with 0x40 for a kind 1 or 4 definition. Writes nothing.
 * @param actorStorage Actor record with a non-null definition.
 * @return 0x40 when the bit is set, otherwise 0; 0 for other definition kinds.
 */
s32 Insthdr_GetSharedModelFlag40(void *actorStorage)
{
    struct EffectOwnerObject *object = actorStorage;
    ActorDefinitionHeader *model;
    s32 kind;

    model = (ActorDefinitionHeader *)object->owner;
    kind = model->kind;
    if ((kind == 1) || (kind == 4)) {
        if (model) {
            return model->flags & 0x40;
        } else {
            return model->flags & 0x40;
        }
    }
    return 0;
}

/**
 * Reads definition property flag 0x1 of an actor.
 *
 * @behavior Masks the flag word at definition offset 0x14 with 0x1 for a kind 1 definition. Writes nothing.
 * @param other Actor record with a non-null definition.
 * @return 0x1 when the bit is set, otherwise 0; 0 for other definition kinds.
 */
int Insthdr_GetModelPropertyFlag1(void *other) {
    LevelActor *actor = other;
    ActorDefinitionHeader *resource = actor->definition;
    unsigned int defaultResult = 0;
    if (resource->kind != 1) {
        return defaultResult;
    }
    if (defaultResult) {
        return resource->flags & 1;
    } else {
        return resource->flags & 1;
    }
}

/**
 * Reads definition property flag 0x2 of an actor.
 *
 * @behavior Masks the flag word at definition offset 0x14 with 0x2 for a kind 1 definition. Writes nothing.
 * @param actorStorage Actor record with a non-null definition.
 * @return 0x2 when the bit is set, otherwise 0; 0 for other definition kinds.
 */
int Insthdr_GetModelPropertyFlag2(void *actorStorage) {
    LevelActor *actor = actorStorage;
    ActorDefinitionHeader *resource = actor->definition;
    unsigned int defaultResult = 0;
    if (resource->kind != 1) {
        return defaultResult;
    }
    if (defaultResult) {
        return resource->flags & 2;
    } else {
        return resource->flags & 2;
    }
}

/**
 * Reads definition property flag 0x80 of an actor.
 *
 * @behavior Masks the flag word at definition offset 0x14 with 0x80 for a kind 1 or 4 definition. Writes nothing.
 * @param actorStorage Actor record with a non-null definition.
 * @return 0x80 when the bit is set, otherwise 0; 0 for other definition kinds.
 */
s32 Insthdr_GetSharedModelFlag80(void *actorStorage)
{
    struct EffectOwnerObject *object = actorStorage;
    ActorDefinitionHeader *model;
    s32 kind;

    model = (ActorDefinitionHeader *)object->owner;
    kind = model->kind;
    if ((kind == 1) || (kind == 4)) {
        if (model) {
            return model->flags & 0x80;
        } else {
            return model->flags & 0x80;
        }
    }
    return 0;
}

/**
 * Reads definition property flag 0x100 of an actor.
 *
 * @behavior Masks the flag word at definition offset 0x14 with 0x100 for a kind 1 or 4 definition. Writes nothing.
 * @param actorStorage Actor record with a non-null definition.
 * @return 0x100 when the bit is set, otherwise 0; 0 for other definition kinds.
 */
s32 Insthdr_GetSharedModelFlag100(void *actorStorage)
{
    struct EffectOwnerObject *object = actorStorage;
    ActorDefinitionHeader *model;
    s32 kind;

    model = (ActorDefinitionHeader *)object->owner;
    kind = model->kind;
    if ((kind == 1) || (kind == 4)) {
        do { return model->flags & 0x100; } while (0);
    }
    return 0;
}

/**
 * Reads definition property flag 0x200 of an actor.
 *
 * @behavior Masks the flag word at definition offset 0x14 with 0x200 for a kind 1 definition. Writes nothing.
 * @param actorStorage Actor record with a non-null definition.
 * @return 0x200 when the bit is set, otherwise 0; 0 for other definition kinds.
 */
int Insthdr_GetModelPropertyFlag200(void *actorStorage) {
    LevelActor *actor = actorStorage;
    ActorDefinitionHeader *resource = actor->definition;
    unsigned int defaultResult = 0;
    if (resource->kind != 1) {
        return defaultResult;
    }
    if (defaultResult) {
        return resource->flags & 0x200;
    } else {
        return resource->flags & 0x200;
    }
}

/**
 * Reads territory flag 0x10 of an actor.
 *
 * @behavior Masks the flag word at definition offset 0x14 with 0x10 for a kind 1 or 4 definition. Writes nothing.
 * @param actorStorage Actor record with a non-null definition.
 * @return 0x10 when the bit is set, otherwise 0; 0 for other definition kinds.
 */
s32 Insthdr_HasActorTerritory(void *actorStorage)
{
    struct EffectOwnerObject *object = actorStorage;
    ActorDefinitionHeader *model;
    s32 kind;

    model = (ActorDefinitionHeader *)object->owner;
    kind = model->kind;
    if ((kind == 1) || (kind == 4)) {
        if (model) {
            return model->flags & 0x10;
        } else {
            return model->flags & 0x10;
        }
    }
    return 0;
}

/**
 * Tells whether a kind 11 actor is enabled for the current game mode.
 *
 * @behavior For a kind 11 definition it reads g_gameSettings.local and, when set, the definition's flag 0x1. Writes nothing.
 * @param actorStorage Actor record with a non-null definition.
 * @return For kind 11, flag 0x1 when the local setting is on and 1 when off; 0 for other kinds.
 */
s32 Insthdr_IsKindElevenEnabledForLocalMode(void *actorStorage) {
    void *actorDefinition;
    actorDefinition = (((struct LevelActor *) ((s8 *) actorStorage))->definition);
    if ((((struct ActorDefinitionHeader *) ((s8 *) actorDefinition))->kind) == 11) {
        if (g_gameSettings.local != 0) {
            return (((struct ActorDefinitionHeader *) ((s8 *) actorDefinition))->flags) & 1;
        }
        return 1;
    }
    return 0;
}

/**
 * Reads definition collision option 0x1 of an actor.
 *
 * @behavior Masks the collision option word at definition offset 0x4C with 0x1 for a kind 1 definition. Writes nothing.
 * @param actorStorage Actor record with a non-null definition.
 * @return 0x1 when the bit is set, otherwise 0; 0 for other definition kinds.
 */
int Insthdr_GetModelCollisionFlag1(void *actorStorage) {
    LevelActor *actor = actorStorage;
    ActorDefinitionHeader *resource = actor->definition;
    unsigned int defaultResult = 0;
    if (resource->kind != 1) {
        return defaultResult;
    }
    if (defaultResult) {
        return ((EnemyCollisionDefinition *)resource)->optionFlags & 1;
    } else {
        return ((EnemyCollisionDefinition *)resource)->optionFlags & 1;
    }
}

/**
 * Tells whether an actor is a kind 11, or a kind 1 that is inactive or has collision option 0x2.
 *
 * @behavior Reads the definition kind, the actor's active field and the collision options. Writes nothing.
 * @param actor Actor with a non-null definition.
 * @return 1 for a kind 11 definition, or a kind 1 definition with active at or below 0 or option 0x2; otherwise 0.
 */
s32 Insthdr_IsInactiveOrCollisionOption2(LevelActor *actor) {
    void *definition = actor->definition;
    s32 actorKind = ((struct NavigationTrack *)definition)->kind;

    if (actorKind != 1) {
        if (actorKind != 11) {
            goto ret0;
        }
        return 1;
    }
    {
        s32 result = 0;
        if (actor->active <= 0 || (((struct NavigationTrack *)definition)->segment.m_dwFlags & 2)) {
            result = 1;
        }
        return result;
    }
    ret0:
    return 0;
}

/**
 * Tells whether a kind 1 actor is inactive or has collision option 0x4.
 *
 * @behavior Reads the definition kind, the actor's active field and the collision options. Writes nothing.
 * @param actor Actor with a non-null definition.
 * @return 1 for a kind 1 definition with active at or below 0 or option 0x4 set; otherwise 0.
 */
s32 Insthdr_IsInactiveOrCollisionOption4(void *actor) {
    struct NavigationTrack *modelBlend;
    s32 result;

    modelBlend = ((LevelActor *)actor)->definition;
    if (modelBlend->kind == 1) {
        result = 0;
        if (((LevelActor *)actor)->active <= 0 || (modelBlend->segment.m_dwFlags & 4)) {
            result = 1;
        }
        return result;
    }
    return 0;
}

/**
 * Reads definition collision option 0x8 of an actor.
 *
 * @behavior Masks the collision option word at definition offset 0x4C with 0x8 for a kind 1 definition. Writes nothing.
 * @param actorStorage Actor record with a non-null definition.
 * @return 0x8 when the bit is set, otherwise 0; 0 for other definition kinds.
 */
int Insthdr_GetModelCollisionFlag8(void *actorStorage) {
    LevelActor *actor = actorStorage;
    ActorDefinitionHeader *resource = actor->definition;
    unsigned int defaultResult = 0;
    if (resource->kind != 1) {
        return defaultResult;
    }
    if (defaultResult) {
        return ((EnemyCollisionDefinition *)resource)->optionFlags & 8;
    } else {
        return ((EnemyCollisionDefinition *)resource)->optionFlags & 8;
    }
}

/**
 * Tells whether a kind 1 actor is inactive or has collision option 0x800.
 *
 * @behavior Reads the definition kind, the actor's active field and the collision options. Writes nothing.
 * @param actor Actor with a non-null definition.
 * @return 1 for a kind 1 definition with active at or below 0 or option 0x800 set; otherwise 0.
 */
s32 Insthdr_IsInactiveOrCollisionOption800(LevelActor *actor) {
    struct NavigationTrack *definition;
    s32 result;

    definition = actor->definition;
    if (definition->kind == 1) {
        result = 0;
        if (actor->active <= 0 || (definition->segment.m_dwFlags & 0x800)) {
            result = 1;
        }
        return result;
    }
    return 0;
}

/**
 * Reads definition collision option 0x1000 of an actor.
 *
 * @behavior Masks the collision option word at definition offset 0x4C with 0x1000 for a kind 1 definition. Writes nothing.
 * @param actorStorage Actor record with a non-null definition.
 * @return 0x1000 when the bit is set, otherwise 0; 0 for other definition kinds.
 */
s32 Insthdr_GetModelCollisionFlag1000(void *actorStorage)
{
    LevelActor *actor = actorStorage;
    unsigned int defaultResult;
    ActorDefinitionHeader *actorDefinition;
    actorDefinition = actor->definition;
    defaultResult = 0;
    if ((actorDefinition->kind) != 1)
    {
        return defaultResult;
    }
    if (defaultResult)
    {
        return ((EnemyCollisionDefinition *)actorDefinition)->optionFlags & 0x1000;
    }
    else
    {
        return ((EnemyCollisionDefinition *)actorDefinition)->optionFlags & 0x1000;
    }
}

/**
 * Tells whether a kind 1 actor is inactive or has collision option 0x10.
 *
 * @behavior Reads the definition kind, the actor's active field and the collision options. Writes nothing.
 * @param actor Actor with a non-null definition.
 * @return 1 for a kind 1 definition with active at or below 0 or option 0x10 set; otherwise 0.
 */
s32 Insthdr_IsInactiveOrCollisionOption10(LevelActor *actor) {
    struct NavigationTrack *definition;
    s32 result;

    definition = actor->definition;
    if (definition->kind == 1) {
        result = 0;
        if (actor->active <= 0 || (definition->segment.m_dwFlags & 0x10)) {
            result = 1;
        }
        return result;
    }
    return 0;
}

/**
 * Reads definition collision option 0x20 of an actor.
 *
 * @behavior Masks the collision option word at definition offset 0x4C with 0x20 for a kind 1 definition. Writes nothing.
 * @param actorStorage Actor record with a non-null definition.
 * @return 0x20 when the bit is set, otherwise 0; 0 for other definition kinds.
 */
int Insthdr_GetModelCollisionFlag20(void *actorStorage) {
    LevelActor *actor = actorStorage;
    ActorDefinitionHeader *resource = actor->definition;
    unsigned int defaultResult = 0;
    if (resource->kind != 1) {
        return defaultResult;
    }
    if (defaultResult) {
        return ((EnemyCollisionDefinition *)resource)->optionFlags & 0x20;
    } else {
        return ((EnemyCollisionDefinition *)resource)->optionFlags & 0x20;
    }
}

/**
 * Reads definition collision option 0x200 of an actor.
 *
 * @behavior Masks the collision option word at definition offset 0x4C with 0x200 for a kind 1 definition. Writes nothing.
 * @param actorStorage Actor record with a non-null definition.
 * @return 0x200 when the bit is set, otherwise 0; 0 for other definition kinds.
 */
s32 Insthdr_GetModelCollisionFlag200(void *actorStorage)
{
    LevelActor *actor = actorStorage;
    ActorDefinitionHeader *actorDefinition;
    int typeOne;
    actorDefinition = actor->definition;
    typeOne = 1;
    if ((actorDefinition->kind) != typeOne)
    {
        return 0;
    }
    if (typeOne)
    {
        return ((EnemyCollisionDefinition *)actorDefinition)->optionFlags & 0x200;
    }
}

/**
 * Reads definition collision option 0x400 of an actor.
 *
 * @behavior Masks the collision option word at definition offset 0x4C with 0x400 for a kind 1 definition. Writes nothing.
 * @param actorStorage Actor record with a non-null definition.
 * @return 0x400 when the bit is set, otherwise 0; 0 for other definition kinds.
 */
int Insthdr_GetModelCollisionFlag400(void *actorStorage) {
    LevelActor *actor = actorStorage;
    ActorDefinitionHeader *resource = actor->definition;
    unsigned int defaultResult = 0;
    if (resource->kind != 1) {
        return defaultResult;
    }
    if (defaultResult) {
        return ((EnemyCollisionDefinition *)resource)->optionFlags & 0x400;
    } else {
        return ((EnemyCollisionDefinition *)resource)->optionFlags & 0x400;
    }
}

/**
 * Reads definition collision option 0x2000 of an actor.
 *
 * @behavior Masks the collision option word at definition offset 0x4C with 0x2000 for a kind 1 definition. Writes nothing.
 * @param actorStorage Actor record with a non-null definition.
 * @return 0x2000 when the bit is set, otherwise 0; 0 for other definition kinds.
 */
s32 Insthdr_GetModelCollisionFlag2000(void *actorStorage)
{
    LevelActor *actor = actorStorage;
    ActorDefinitionHeader *modelDefinition;
    int propertyByteOffset;
    ActorDefinitionHeader *actorDefinition;
    actorDefinition = actor->definition;
    modelDefinition = actorDefinition;
    if ((modelDefinition->kind) != 1)
    {
        if (actorDefinition || propertyByteOffset)
        {
            return 0;
        }
        else
        {
            return 0;
        }
    }
    propertyByteOffset = 76;
    return ((EnemyCollisionDefinition *)actorDefinition)->optionFlags & 0x2000;
}

/**
 * Reads definition collision option 0x4000 of an actor.
 *
 * @behavior Masks the collision option word at definition offset 0x4C with 0x4000 for a kind 1 definition. Writes nothing.
 * @param actorStorage Actor record with a non-null definition.
 * @return 0x4000 when the bit is set, otherwise 0; 0 for other definition kinds.
 */
int Insthdr_GetModelCollisionFlag4000(void *actorStorage) {
    LevelActor *actor = actorStorage;
    ActorDefinitionHeader *resource = actor->definition;
    unsigned int defaultResult = 0;
    if (resource->kind != 1) {
        return defaultResult;
    }
    if (defaultResult) {
        return ((EnemyCollisionDefinition *)resource)->optionFlags & 0x4000;
    } else {
        return ((EnemyCollisionDefinition *)resource)->optionFlags & 0x4000;
    }
}

/* INSTHDR_GETACTORSHADOWRADIUS.CPP */

/**
 * Returns the shadow radius of an actor according to its definition kind.
 *
 * @behavior Kinds 11, 1 and 5 read a definition field. Kind 2 gives the shape height, or a constant when the shape mode is 0. Kind 8 gives its radius, or a constant when flag 0x1 is set. Writes nothing.
 * @param actor Actor with a non-null definition.
 * @return The radius in world units; g_defaultActorShadowRadius for other kinds.
 */
f32 InstHdr_GetActorShadowRadius(LevelActor *actor) {
    ActorDefinitionHeader *state;

    {
        s32 state_value = actor->definition->kind;
        s32 sw_state_value = state_value - 1;
        if ((unsigned int)sw_state_value > 10) {
            goto sw_state_default;
        }
        switch (sw_state_value) {
        case 0: goto sw_state_1;
        case 1: goto sw_state_2;
        case 2: goto sw_state_default;
        case 3: goto sw_state_default;
        case 4: goto sw_state_5;
        case 5: goto sw_state_default;
        case 6: goto sw_state_default;
        case 7: goto sw_state_8;
        case 8: goto sw_state_default;
        case 9: goto sw_state_default;
        case 10: goto sw_state_11;
        }
    }
    do {
        sw_state_11:
        return ((Character *)actor->definition)->collisionRadius;
        sw_state_1:
        return ((EnemyCollisionDefinition *)actor->definition)->shadowRadius;
        sw_state_2:
        state = actor->definition;
        if (((CollisionShapeResource *)state)->mode == 0) {
            return g_inactiveCollisionShapeShadowRadius;
        }
        return ((CollisionShapeResource *)state)->height;
        sw_state_5:
        return ((CylinderCollisionDefinition *)actor->definition)->collisionRadius;
        sw_state_8:
        state = actor->definition;
        if ((state->flags & 1) != 0) {
            return g_hiddenStaticObjectShadowRadius;
        }
        return ((CylinderCollisionDefinition *)state)->collisionRadius;
        sw_state_default:
        return g_defaultActorShadowRadius;

    } while (0);
}

/**
 * Returns the definition height used for an actor by interaction and inactivity code.
 *
 * @behavior Kind 11 reads its kind11InactiveHeight and kinds 1 and 4 read inactiveHeight. Writes nothing.
 * @param actor Actor with a non-null definition.
 * @return The height in world units, or 0 for other kinds.
 */
f32 InstHdr_GetInactiveActorHeight(LevelActor *actor) {
    ActorDefinitionHeader *resource = actor->definition;
    s32 kind = resource->kind;

    switch (kind) {
    case 11:
        return ((Character *)resource)->collisionDeadHeight;
    case 4:
    case 1:
        return ((EnemyCollisionDefinition *)resource)->inactiveHeight;
    default:
        return 0.0f;
    }
}

/**
 * Returns the height offset of an actor above its base.
 *
 * @behavior Reads the eye height of a kind 1 actor, else the base offset of a kind 0 definition. Writes nothing.
 * @param actorStorage Actor record.
 * @return The offset in world units, or 0.
 */
f32 InstHdr_GetActorBaseOffset(void *actorStorage) {
    ActorDefinitionHeader *nested;
    if (((LevelActor *)actorStorage)->kind == 1) {
        return ((LevelActor *)actorStorage)->eyeHeight;
    }
    nested = ((LevelActor *)actorStorage)->definition;
    if (nested->kind == 0) {
        return ((CylinderCollisionDefinition *)nested)->baseOffset;
    }
    return 0.0f;
}

typedef struct MeasureObject MeasureObject;
#include "Engine/Instance/insthdr_layouts.h"

/**
 * Returns the reach of an actor according to its definition kind.
 *
 * @behavior Kinds 11, 1, 4 and 5 read a definition field. A kind 11 controlled player actor with a mount is measured as the mount instead. Otherwise a kind 2 actor expands the packed half float of its model resource. Writes nothing.
 * @param object Actor record with a non-null definition.
 * @return The reach in world units, or 0.
 */
f32 InstHdr_GetActorReach(MeasureObject *object) {
    ActorDefinitionHeader *definition;
    top:
    definition = (ActorDefinitionHeader *)object->actor.definition;
    switch (definition->kind) {
    case 11:
        if (object->actor.kind == 1 && (object->actor.flags & 0x300000) != 0 &&
            ((Player *)object->actor.controller)->mount != 0) {
            object = (MeasureObject *)((Player *)object->actor.controller)->mount;
            goto top;
        }
        return ((Character *)object->actor.definition)->collisionWallRadius;
    case 4:
    case 1:
        return ((EnemyCollisionDefinition *)definition)->shadowRadius;
    case 5:
        return ((CylinderCollisionDefinition *)definition)->collisionRadius;
    default:
        if (object->actor.kind == 2) {
            return Menu_ExpandFloatHighWord(((MeasureModel *)object->actor.previousTrack.time)->resource->packedValue);
        }
        return 0.0f;
    }
}



/**
 * Returns the float at offset 0x50 of a kind 1 definition.
 *
 * @behavior Reads the definition kind and its typeOneValue field. Writes nothing.
 * @param object Actor with a non-null definition.
 * @return The field for kind 1, otherwise 0.
 */
float InstHdr_GetTypeOneResourceValue50(void *object) {
    LevelActor *actor = object;
    ActorDefinitionHeader *nested = actor->definition;
    if (nested->kind == 1) {
        return ((EnemyCollisionDefinition *)nested)->typeOneValue;
    }
    return 0.0f;
}

/**
 * Returns the territory radius of an actor.
 *
 * @behavior Reads territoryRadius of a kind 1 definition. Writes nothing.
 * @param object Actor with a non-null definition.
 * @return The radius for kind 1, otherwise 0.
 */
float InstHdr_GetActorTerritoryRadius(void *object) {
    LevelActor *actor = object;
    ActorDefinitionHeader *nested = actor->definition;
    if (nested->kind == 1) {
        return ((EnemyCollisionDefinition *)nested)->territoryRadius;
    }
    return 0.0f;
}

/**
 * Drops a position onto the plane of the actor's ground polygon.
 *
 * @behavior Writes x and z of the position to the output, then sets its y from the ground polygon at that point.
 * @param actor Actor whose ground polygon is used.
 * @param position Source CVector3.
 * @param positionOut Receives the projected CVector3.
 * @note Without a ground polygon the y is Region_GetPolygonHeight's missing-polygon value.
 */
void InstHdr_ProjectPositionToActorGround(void *actor, void *position, void *positionOut) {
    CVector3 *source = position;
    CVector3 *output = positionOut;
    ActorSurfaceSampleVector t;
    struct Node75 *groundNode;

    t.a = source->x;
    t.b = 0;
    t.c = source->z;
    InstHdr_CopyActorPositionAndModel(actor, *(CVector3 *)&t, positionOut, &groundNode, 0, 0);
    output->y = Region_GetPolygonHeight(groundNode, output->x, output->z);
}

/**
 * Returns the actor a kind 1 actor is attached to.
 *
 * @behavior Reads the attached pointer of a kind 1 record. Writes nothing.
 * @param actorStorage Actor record.
 * @return The attached actor for kind 1, otherwise 0.
 */
void *InstHdr_GetTypeOneItemValue(void *actorStorage) {
    Shared_CollisionActor *item = actorStorage;
    if (item->type == 1) {
        return item->attached;
    }
    return 0;
}

/**
 * Returns the motion state bits of a player actor.
 *
 * @behavior Reads the low three bits of motionState for a kind 1 actor. Writes nothing.
 * @param levelActor Actor record.
 * @return 0 to 7; 0 for other actor kinds.
 */
int InstHdr_GetActorMotionState(void *levelActor) {
    LevelActor *actor = levelActor;
    if (actor->kind == 1) {
        return actor->motionState & 7;
    }
    return 0;
}

/**
 * Returns the ground height under an actor.
 *
 * @behavior Reads groundY of a kind 1 actor and the actor's own y otherwise. Writes nothing.
 * @param actor Actor record.
 * @param unusedFlag Unused.
 * @return The world height.
 */
f32 InstHdr_GetActorGroundHeight(Shared_CollisionActor *actor, s32 unusedFlag)
{
    if ((actor->type) != 1)
    {
        if (actor)
        {
            return actor->y;
        }
        else
        {
            return actor->y;
        }
    }
    return actor->groundY;
}

/**
 * Returns the ground height used to place an actor's shadow.
 *
 * @behavior Reads groundY of a kind 1 actor and the actor's own y otherwise. Writes nothing.
 * @param object Actor record.
 * @param mode Unused.
 * @return The world height.
 */
float InstHdr_GetShadowGroundHeight(Shared_CollisionActor *object, s32 mode) {
    if (object->type != 1) {
        return object->y;
    }
    return object->groundY;
}

/**
 * Returns the actor a kind 1 actor is attached to, when its flags enable it.
 *
 * @behavior Reads the kind, attached pointer and flags of the record. Writes nothing.
 * @param item Actor record.
 * @return The attached actor for kind 1 with flag 0x1 or 0x2 set, otherwise null.
 */
void *InstHdr_GetEnabledItemValue(Shared_CollisionActor *item) {
    if (item->type == 1 && item->attached != 0 && (item->flags & 3) != 0) {
        return item->attached;
    }
    return 0;
}

/**
 * Offset of an actor from a target, written by Barrel_ComputeTargetOffset.
 * @behavior The record MUST be 0x3C bytes.
 */
struct ActorTargetOffsetResult {
    CVector3 first, firstNormalized; /* offset and its direction */
    f32 firstLength; /* offset length */
    CVector3 flat, flatNormalized; /* horizontal offset and its direction */
    f32 flatLength, height; /* horizontal length and height difference */
};

/**
 * Returns how far a player actor has moved from its motion state position.
 *
 * @behavior For a kind 1 actor it writes the actor position minus the position saved in its motion state. Others get a zero vector.
 * @param player Actor record; byte 0 is its kind.
 * @param vector Receives the CVector3 offset.
 */
void InstHdr_GetActorTargetOffset(u8 *player, void *vector) {
    struct ActorTargetOffsetResult offset;

    if (*player == 1) {
        Barrel_ComputeTargetOffset(player, (char *)&((LevelActor *)player)->behaviorFlags, (struct CAIMovementInfo *)&offset);
        *(CVector3 *)vector = offset.first;
        return;
    }
    *(s32 *)vector = 0;
    ((Triple *)vector)->y = 0;
    ((Triple *)vector)->z = 0;
}

/**
 * Returns how far a player actor has turned from its motion state heading.
 *
 * @behavior For a kind 1 actor it subtracts the value saved at offset 0x60 of the motion state from the actor heading. Writes nothing.
 * @param player Actor record; byte 0 is its kind.
 * @return The heading difference for kind 1, otherwise 0.
 * @note The name says height, but the value is a yaw difference; platform motion adds it to the rider yaw.
 */
f32 InstHdr_GetActorTargetHeight(u8 *player) {
    struct ActorTargetOffsetResult offset;
    if (*player == 1) {
        Barrel_ComputeTargetOffset(player, (char *)&((LevelActor *)player)->behaviorFlags, (struct CAIMovementInfo *)&offset);
        return offset.height;
    }
    return 0.0f;
}

/**
 * Returns the low motion state bits of a player actor.
 *
 * @behavior Reads the low three bits of motionState for a kind 1 actor. Writes nothing.
 * @param levelActor Actor record.
 * @return 0 to 7; 0 for other actor kinds.
 */
int InstHdr_GetActorMotionFlags(void *levelActor) {
    LevelActor *actor = levelActor;
    if (actor->kind == 1) {
        return actor->motionState & 7;
    }
    return 0;
}


/**
 * Returns a position together with the actor's ground polygon.
 *
 * @behavior Writes the position and the actor's ground polygon to the outputs.
 * @param levelActor Actor whose ground polygon is read.
 * @param t Position to copy.
 * @param positionOut Receives the position.
 * @param modelOut Receives the ground polygon pointer, or 0.
 * @param positionMode Unused.
 * @param modelMode Unused.
 */
void InstHdr_CopyActorPositionAndModel(struct LevelActor *levelActor, CVector3 t, CVector3 *positionOut, struct Node75 **modelOut, s32 positionMode, s32 modelMode) {
    char frameScratch[0x150];
    CVector3 *output = positionOut;
    *output = t;
    *modelOut = ((LevelActor *)levelActor)->region;
}

/**
 * Finds the world record of the ground polygon an actor stands on.
 *
 * @behavior Looks up the record indexed by the first halfword of the ground polygon in g_world. Writes nothing.
 * @param actorStorage Actor record.
 * @return The record address, or 0 without a ground polygon.
 */
struct RegionSet *InstHdr_FindActorModelEntry(void *actorStorage) {
    struct Node75 *region = ((LevelActor *)actorStorage)->region;
    struct RegionSet *result = 0;
    if (region != 0) {
        result = Scene_GetModelRecordByIndexPointer(&g_world, (u16 *)region);
    }
    return result;
}

/**
 * Returns the scalar of the world record under an actor.
 *
 * @behavior When the ground polygon has flag 0x1 it looks up its world record and reads the scalar at offset 0x20. Writes nothing.
 * @param object Actor whose surface is read.
 * @return The scalar, or 0 without a surface, flag or record.
 */
f32 InstHdr_GetModelRecordValue20(struct Shared_PoseActor *object) {
    struct RegionSet *entry;

    if (object->surface != 0 && (object->surface->flags & 1)) {
        entry = Scene_GetModelRecordByIndexPointer(&g_world, object->surface);
        if (entry != 0) {
            return entry->waterElevation;
        }
    }
    return 0.0f;
}

/**
 * Constant float stub for callers that need no value.
 *
 * @behavior Returns 0.0 and has no side effects.
 * @return Always 0.0.
 */
float InstHdr_ReturnUnusedActorFloat(void) {
    return 0.0f;
}

/**
 * Returns how far the highest vertex of the ground triangle is above the actor.
 *
 * @behavior Takes the highest of the three vertex heights and subtracts the actor y. Writes nothing.
 * @param actor Actor with a ground polygon.
 * @return Highest vertex height minus actor y.
 * @hazard A null ground polygon is dereferenced.
 */
f32 InstHdr_GetActorTriangleTopOffset(void *actor) {
    f32 previousVertexHeight;
    f32 upperPairHeight;
    f32 highestVertexHeight;
    u16 *groundTriangle;
    groundTriangle = (((Shared_CollisionActor *) actor)->collision);
    upperPairHeight = ((struct Node75 *) groundTriangle)->cur->y;
    previousVertexHeight = ((struct Node75 *) groundTriangle)->prev->y;
    if (!(previousVertexHeight <= upperPairHeight)) {
        upperPairHeight = previousVertexHeight;
    }
    highestVertexHeight = ((struct Node75 *) groundTriangle)->next->y;
    if (!(upperPairHeight <= highestVertexHeight)) {
        highestVertexHeight = upperPairHeight;
    }
    return highestVertexHeight - (((Shared_CollisionActor *) actor)->y);
}

/**
 * Returns how far the actor is above the lowest vertex of the ground triangle.
 *
 * @behavior Takes the lowest of the three vertex heights and subtracts it from the actor y. Writes nothing.
 * @param actor Actor with a ground polygon.
 * @return Actor y minus lowest vertex height.
 * @hazard A null ground polygon is dereferenced.
 */
f32 InstHdr_GetActorTriangleBottomOffset(void *actor) {
    f32 previousVertexHeight;
    f32 lowerPairHeight;
    f32 lowestVertexHeight;
    u16 *groundTriangle;
    groundTriangle = (((Shared_CollisionActor *) actor)->collision);
    lowerPairHeight = ((struct Node75 *) groundTriangle)->cur->y;
    previousVertexHeight = ((struct Node75 *) groundTriangle)->prev->y;
    if (!(lowerPairHeight <= previousVertexHeight)) {
        lowerPairHeight = previousVertexHeight;
    }
    lowestVertexHeight = ((struct Node75 *) groundTriangle)->next->y;
    if (!(lowestVertexHeight <= lowerPairHeight)) {
        lowestVertexHeight = lowerPairHeight;
    }
    return (((Shared_CollisionActor *) actor)->y) - lowestVertexHeight;
}

/**
 * Tells whether a player actor is held.
 *
 * @behavior Reads flag 0x1 of a kind 1 actor. Writes nothing.
 * @param actorStorage Actor record.
 * @return 1 when the flag is set on a kind 1 actor, otherwise 0.
 */
s32 InstHdr_HasTypeOneFlagOne(void *actorStorage)
{
    LevelActor *actor = actorStorage;
    int constantTrue;
    constantTrue = 1;
    if ((actor->kind) != 1)
    {
        if (constantTrue)
        {
            return 0;
        }
    }
    return (actor->flags) & 1;
}

/**
 * Returns the type id of an actor.
 *
 * @behavior Reads the type of a kind 1 actor, else looks up the model id at the actor's model index in g_world. Writes nothing.
 * @param prop Actor record.
 * @return The type or model id.
 */
int InstHdr_GetActorType(void *prop) {
    if (((LevelActor *)prop)->kind == 1) {
        return ((LevelActor *)prop)->type;
    }
    return Scene_GetModelIdAtIndex(&g_world, (u16)((LevelActor *)prop)->modelIndex);
}

/**
 * Returns the motion index of a player actor.
 *
 * @behavior Reads motionIndex of a kind 1 actor. Writes nothing.
 * @param record Actor record.
 * @return The motion index, or -1 for other actor kinds.
 */
int InstHdr_GetActorMotionIndex(void *record) {
    int result = -1;
    if (((LevelActor *)record)->kind == 1) {
        result = ((LevelActor *)record)->motionIndex;
    }
    return result;
}

/**
 * Constant status stub asked about a particle owner.
 *
 * @behavior Returns 0 without reading the owner.
 * @param owner Unused.
 * @return Always 0.
 */
int InstHdr_ReturnUnusedActorStatus(void *owner) {
    return 0;
}

/**
 * Second constant status stub.
 *
 * @behavior Returns 0 and has no side effects.
 * @return Always 0.
 */
int InstHdr_ReturnUnusedActorStatusAlternate(void) {
    return 0;
}

/**
 * Constant query stub for callers that need no value.
 *
 * @behavior Returns 0 and has no side effects.
 * @return Always 0.
 */
int InstHdr_ReturnUnusedActorQuery(void) {
    return 0;
}

/**
 * Tells whether an actor casts a shadow.
 *
 * @behavior A controlled player actor (kind 1 with flags 0x300000) casts one, as do definition kinds 1, 2, 5, 8 and 9. Writes nothing.
 * @param actor Actor with a non-null definition.
 * @return 1 when it casts a shadow, otherwise 0.
 */
s32 InstHdr_CanActorCastShadow(void *actor) {
    if (((LevelActor *)actor)->kind == 1) {
        if ((((LevelActor *)actor)->flags & 0x300000) != 0) {
            return 1;
        }
    }
    switch (((LevelActor *)actor)->definition->kind) {
    case 1:
    case 2:
    case 5:
    case 8:
    case 9:
        return 1;
    default:
        return 0;
    }
}

/**
 * Tells whether a player actor has motion hooks to run.
 *
 * @behavior Requires a kind 1 actor with flag 0x2000. A hooks record with flag 0x10000 disables them; a missing record does not. Writes nothing.
 * @param actor Actor record.
 * @return 1 when enabled, otherwise 0.
 */
s32 InstHdr_HasEnabledMotionHooks(void *actor) {
    if (((LevelActor *)actor)->kind != 1) {
        return 0;
    }
    if (!(((LevelActor *)actor)->flags & 0x2000)) {
        return 0;
    }
    actor = ((ActorMotionState *)&((LevelActor *)actor)->behaviorFlags)->ai.modeInfo;
    if (actor == 0) {
        goto ret1;
    }
    if (((InteractionModeInfo *)actor)->flags & 0x10000) {
        return 0;
    }
    ret1:
    return 1;
}


/**
 * Tells whether an actor currently counts as active by its definition kind.
 *
 * @behavior Kinds 1 and 5 always do. Kind 11 does for a controlled player actor whose controller is enabled or while a cinema sequence is in its time window. Writes nothing.
 * @param actor Actor record with a non-null definition.
 * @return 1 when active, otherwise 0.
 */
s32 InstHdr_IsActorControllerActive(char *actor)
{
    switch (((LevelActor *)actor)->definition->kind) {
    case 1:
    case 5:
        return 1;
    case 11:
        if (((LevelActor *)actor)->kind != 1) {
            return 0;
        }
        if (!(((LevelActor *)actor)->flags & 0x300000)) {
            return 0;
        }
        if (((Player *)((LevelActor *)actor)->entity)->controllerEnabled != 0 || Cinema_IsSequenceInWindow() != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

/**
 * Tells whether an actor's definition asks for ground rotation.
 *
 * @behavior Extracts bit 0x4 of the definition flags. Writes nothing.
 * @param object Actor with a non-null definition.
 * @return 1 when the bit is set, otherwise 0.
 */
unsigned int InstHdr_UsesGroundRotation(char *object) {
    return (((struct NavigationTrack *)((LevelActor *)object)->definition)->flags >> 2) & 1;
}

/**
 * Tells whether an actor's definition is of kind 1.
 *
 * @behavior Compares the definition kind with 1. Writes nothing.
 * @param actor Actor with a non-null definition.
 * @return 1 for kind 1, otherwise 0.
 */
int InstHdr_IsDefinitionKindOne(LevelActor *actor) {
    return actor->definition->kind == 1;
}

/**
 * Tells whether an actor's definition kind gets the default handling.
 *
 * @behavior Reads the definition kind. Writes nothing.
 * @param source Actor with a non-null definition.
 * @return 0 for definition kinds 1, 4, 9 and 11, otherwise 1.
 */
int InstHdr_UsesDefaultDefinitionHandling(LevelActor *source) {
    switch (source->definition->kind) {
    case 0: case 2: case 3: case 5: case 6: case 7: case 8: case 10: case 12: case 13: case 14:
    default:
        return 1;
    case 1: case 4: case 9: case 11:
        return 0;
    }
}

#if defined(VERSION_EU_X)
/* Zero word after the jump table; no instruction reads it. */

#endif

/* IS.CPP */



/* ACTOR_HEADER_DEFAULT_CONSTANTS_AND_FRAGMENTS.CPP */



#if defined(VERSION_US)
char s_ActorHeaderDefaultConstantsAndFragmentsAlTimeTText[8] =
    "alTimeT\000";
#endif

#if defined(VERSION_DE)
float k_ActorHeaderDefaultConstantsAndFragments[2] = {
    0.35f, 0.5f,
};
#endif

#if defined(VERSION_EU_X)
float k_ActorHeaderDefaultConstantsAndFragments[2] = {
    128.0f, 255.0f,
};
#endif

/* G_ACTORHEADERBYTERANGECONSTANTS.CPP */

#if defined(VERSION_US_REV1)
float g_actorHeaderByteRangeConstants[2] = {
    128.0f, 255.0f,
};
#endif

/* Retained data for this translation unit. */
#if defined(VERSION_EU_X)
const unsigned int k_instHdrUsesDefaultDefinitionHandlingZeroTail = 0x00000000;
#endif

const float g_Insthdr_PlayActorGraphSoundConstants[1] = {
    1.0f,
};

const float g_InstHdr_GetActorShadowRadiusConstantTail[3] = {
    256.0f, 81.92f, 61.44f,
};
