#include "Common/obj.h"
#include "Common/actor_header.h"
#include "Engine/Instance/insthdr.h"
#include "Gregion/gregion.h"
#include "Gobjinst/gobjinst_buildtargetaimorientation.h"
#include "Plane/plane.h"
#include "Sound/player_movement_scalar_view.h"
#include "Cbarrel/barrel_spawnactoreffect.h"
#include "Engine/gregion.h"
#include "Engine/scene_drawopaqueactors.h"
#include "Engine/engine_address_symbols.h"

/* INSTHDR.CPP */

/* Returns a player's body lean on the ground: a controlled player on an accepted floor (Region_TestPolygonSlopeFlag) that
 * is not held (flag 1) nor in states 1 or 2 computes a tilt toward the floor normal from Region_GetNodeNormal_Insthdr by
 * three eighths of its slope (at most 25 degrees), which the body tilt from Gobjinst_BuildActorDirectionTilt then replaces,
 * and leans along its heading by three quarters of the ground slope ahead from CPlane_GetSlopeAngle (at most 25),
 * blending lean and tilt halfway through Graphu64_InterpolateQuaternionWithLinearFallback; other players take Gobjinst_BuildActorDirectionTilt's tilt, and
 * objects without a floor or held players get the identity. The sine is kept in g_turretAimSine. */

static inline s32 is_held(char *obj) {
    return (((LevelActor *)obj)->kind != 1) ? 0 : (((LevelActor *)(obj))->flags & 1);
}

/* Plays a sound effect for an actor at a position: snaps the position to the nearest registered emitter
 * in g_navigationGraph when there is one, draws a random direction and (except for sound 0xBD7) scales it to a
 * velocity of 409.6, then starts the sound through SetN64_SpawnModelEffect on g_modelEffectPool with the actor's id and
 * the given volume. */










struct CNavData_t; extern s32 Portal_FindNearestPointIndex(struct CNavData_t *pointSet, void *point);








/* Callers write the lean through a pointer (the MIPS hidden result pointer); a native host cannot call a
 * struct-returning function that way, so the host entry takes the pointer and the body stays by value. */
/**
 * Builds the rotation that tilts an actor to the ground slope.
 *
 * @behavior Returns the identity when the actor has no model, is held, has motion state bits 3 set, or is a
 *    player on a sloped polygon. A player actor otherwise measures the slope along its facing, clamps it at 25
 *    and scales it, builds a lean quaternion from it and returns the halfway blend with the direction tilt.
 *    Other actors return the direction tilt.
 * @param obj Actor to build for.
 * @return The ground rotation.
 */
CQuatern Insthdr_BuildActorGroundRotation(char *obj) {
    CVector3 normal;
    CVector3 up;
    CVector3 axis;
    CQuatern tilt;
    CQuatern lean;
    CQuatern result;
    Probe probe;
    f32 slope;
    f32 sine;
    f32 cosine;
    f32 angle;
    f32 half;
    char *self;

    if (((LevelActor *)(obj))->model != 0 && is_held(obj) == 0) {
        if (((LevelActor *)obj)->kind == 1) {
            self = obj;
            if (((LevelActor *)(obj))->motionState & 3) {
                goto identity;
            }
            if (((LevelActor *)(obj))->flags & 0x300000) {
                if (Region_TestPolygonSlopeFlag(((LevelActor *)(obj))->model) != 0) {
                    goto identity;
                }
                Region_GetNodeNormal(&normal, ((LevelActor *)(obj))->model);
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
                probe.dir = ((LevelActor *)(self))->floorDirection;
                probe.start.x = ((LevelActor *)(self))->position0.x;
                probe.start.y = ((LevelActor *)(self))->floorHeight;
                probe.start.z = ((LevelActor *)(self))->position0.z;
                slope = CPlane_GetSlopeAngle(&probe, ((LevelActor *)(obj))->position0.x, ((LevelActor *)(obj))->position0.z, ((LevelActor *)(obj))->position0.x - sine,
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
 * Plays a sound from the nearest graph point to a position.
 *
 * @behavior Finds the nearest navigation graph point and builds a request with the position and the actor's
 *    model as owner. It derives a direction from the point, scales it to a velocity unless the sound is 3031,
 *    and spawns the model effect with the sound and volume.
 * @param actor Actor that owns the sound.
 * @param pos Position of the sound.
 * @param sound Sound id.
 * @param volume Volume of the sound.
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
    request.owner = ((struct LevelActor *)actor)->model;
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
 * Reset three byte-sized fields.
 *
 * @behavior Sets byte 3 to -1 and bytes 1 and 2 to 0.
 * @param prop Instance bytes.
 */
void Insthdr_ResetInstanceRenderIndices(signed char *prop) {
    prop[3] = -1;
    prop[1] = 0;
    prop[2] = 0;
}

/**
 * Reads flag 0x20 of the actor's model.
 *
 * @behavior Returns the flag for an owner of kind 1 or 4 and zero for other kinds.
 * @param actorStorage Actor record.
 * @return The flag bit, or 0.
 */
s32 Insthdr_GetSharedModelFlag20(void *actorStorage)
{
    struct EffectOwnerObject *object = actorStorage;
    struct Model *model;
    s32 kind;

    model = (struct Model *)object->owner;
    kind = model->kind;
    if ((kind == 1) || (kind == 4)) {
        do { return model->flags & 0x20; } while (0);
    }
    return 0;
}

/**
 * Reads flag 0x40 of the actor's model.
 *
 * @behavior Returns the flag for an owner of kind 1 or 4 and zero for other kinds.
 * @param actorStorage Actor record.
 * @return The flag bit, or 0.
 */
s32 Insthdr_GetSharedModelFlag40(void *actorStorage)
{
    struct EffectOwnerObject *object = actorStorage;
    struct Model *model;
    s32 kind;

    model = (struct Model *)object->owner;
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
 * Reads property flag 1 of the actor's definition.
 *
 * @behavior Returns bit 1 of the flag word at offset 0x14 for a kind 1 definition and 0 otherwise.
 * @param other Actor record.
 * @return The flag bit, or 0.
 */
int Insthdr_GetModelPropertyFlag1(void *other) {
    Actor_u1 *actor = other;
    Resource_u1 *resource = actor->resource;
    unsigned int defaultResult = 0;
    if (resource->kind != 1) {
        return defaultResult;
    }
    if (defaultResult) {
        return resource->flags14 & 1;
    } else {
        return resource->flags14 & 1;
    }
}

/**
 * Reads property flag 2 of the actor's definition.
 *
 * @behavior Returns bit 2 of the flag word at offset 0x14 for a kind 1 definition and 0 otherwise.
 * @param actorStorage Actor record.
 * @return The flag bit, or 0.
 */
int Insthdr_GetModelPropertyFlag2(void *actorStorage) {
    Actor_u1 *actor = actorStorage;
    Resource_u1 *resource = actor->resource;
    unsigned int defaultResult = 0;
    if (resource->kind != 1) {
        return defaultResult;
    }
    if (defaultResult) {
        return resource->flags14 & 2;
    } else {
        return resource->flags14 & 2;
    }
}

/**
 * Reads flag 0x80 of the actor's model.
 *
 * @behavior Returns the flag for an owner of kind 1 or 4 and zero for other kinds.
 * @param actorStorage Actor record.
 * @return The flag bit, or 0.
 */
s32 Insthdr_GetSharedModelFlag80(void *actorStorage)
{
    struct EffectOwnerObject *object = actorStorage;
    struct Model *model;
    s32 kind;

    model = (struct Model *)object->owner;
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
 * Reads flag 0x100 of the actor's model.
 *
 * @behavior Returns the flag for an owner of kind 1 or 4 and zero for other kinds.
 * @param actorStorage Actor record.
 * @return The flag bit, or 0.
 */
s32 Insthdr_GetSharedModelFlag100(void *actorStorage)
{
    struct EffectOwnerObject *object = actorStorage;
    struct Model *model;
    s32 kind;

    model = (struct Model *)object->owner;
    kind = model->kind;
    if ((kind == 1) || (kind == 4)) {
        do { return model->flags & 0x100; } while (0);
    }
    return 0;
}

/**
 * Reads property flag 0x200 of the actor's definition.
 *
 * @behavior Returns bit 0x200 of the flag word at offset 0x14 for a kind 1 definition and 0 otherwise.
 * @param actorStorage Actor record.
 * @return The flag bit, or 0.
 */
int Insthdr_GetModelPropertyFlag200(void *actorStorage) {
    Actor_u1 *actor = actorStorage;
    Resource_u1 *resource = actor->resource;
    unsigned int defaultResult = 0;
    if (resource->kind != 1) {
        return defaultResult;
    }
    if (defaultResult) {
        return resource->flags14 & 0x200;
    } else {
        return resource->flags14 & 0x200;
    }
}

/**
 * Tests the territory flag of the actor's model.
 *
 * @behavior Returns flag 0x10 for an owner of kind 1 or 4 and zero for other kinds.
 * @param actorStorage Actor record.
 * @return The flag bit, or 0.
 */
s32 Insthdr_HasActorTerritory(void *actorStorage)
{
    struct EffectOwnerObject *object = actorStorage;
    struct Model *model;
    s32 kind;

    model = (struct Model *)object->owner;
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
 * Tests whether a kind 11 definition is enabled for the current mode.
 *
 * @behavior For definitions of kind 11 it returns the definition's flag 1 in local mode and 1 otherwise. Other
 *    kinds return 0.
 * @param actorStorage Actor record.
 * @return Nonzero when enabled.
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
 * Reads collision flag 1 of the actor's definition.
 *
 * @behavior Returns bit 1 of the collision flag word at offset 0x4C for a kind 1 definition and 0 otherwise.
 * @param actorStorage Actor record.
 * @return The flag bit, or 0.
 */
int Insthdr_GetModelCollisionFlag1(void *actorStorage) {
    Actor_u1 *actor = actorStorage;
    Resource_u1 *resource = actor->resource;
    unsigned int defaultResult = 0;
    if (resource->kind != 1) {
        return defaultResult;
    }
    if (defaultResult) {
        return resource->flags4C & 1;
    } else {
        return resource->flags4C & 1;
    }
}

/**
 * Tests whether an actor is inactive or has collision option 2.
 *
 * @behavior A kind 11 definition returns 1. A kind 1 definition returns 1 when the actor is inactive or has
 *    collision option 2. Other kinds return 0.
 * @param actor Actor to test.
 * @return 1 or 0.
 */
s32 Insthdr_IsInactiveOrCollisionOption2(LevelActor *actor) {
    void *definition = actor->definition;
    s32 actorKind = ((ModelBlend *)definition)->kind;

    if (actorKind != 1) {
        if (actorKind != 11) {
            goto ret0;
        }
        return 1;
    }
    {
        s32 result = 0;
        if (actor->active <= 0 || (((ModelBlend *)definition)->collisionOptions & 2)) {
            result = 1;
        }
        return result;
    }
    ret0:
    return 0;
}

/**
 * Tests whether an actor is inactive or has collision option 4.
 *
 * @behavior For a kind 1 definition it returns 1 when the actor is inactive or the definition has collision
 *    option 4. Other kinds return 0.
 * @param actor Actor to test.
 * @return 1 or 0.
 */
s32 Insthdr_IsInactiveOrCollisionOption4(void *actor) {
    ModelBlend *modelBlend;
    s32 result;

    modelBlend = ((LevelActor *)actor)->definition;
    if (modelBlend->kind == 1) {
        result = 0;
        if (((LevelActor *)actor)->active <= 0 || (modelBlend->collisionOptions & 4)) {
            result = 1;
        }
        return result;
    }
    return 0;
}

/**
 * Reads collision flag 8 of the actor's definition.
 *
 * @behavior Returns bit 8 of the collision flag word at offset 0x4C for a kind 1 definition and 0 otherwise.
 * @param actorStorage Actor record.
 * @return The flag bit, or 0.
 */
int Insthdr_GetModelCollisionFlag8(void *actorStorage) {
    Actor_u1 *actor = actorStorage;
    Resource_u1 *resource = actor->resource;
    unsigned int defaultResult = 0;
    if (resource->kind != 1) {
        return defaultResult;
    }
    if (defaultResult) {
        return resource->flags4C & 8;
    } else {
        return resource->flags4C & 8;
    }
}

/**
 * Tests whether an actor is inactive or has collision option 0x800.
 *
 * @behavior For a kind 1 definition it returns 1 when the actor is inactive or the definition has collision
 *    option 0x800. Other kinds return 0.
 * @param actor Actor to test.
 * @return 1 or 0.
 */
s32 Insthdr_IsInactiveOrCollisionOption800(LevelActor *actor) {
    ModelBlend *definition;
    s32 result;

    definition = actor->definition;
    if (definition->kind == 1) {
        result = 0;
        if (actor->active <= 0 || (definition->collisionOptions & 0x800)) {
            result = 1;
        }
        return result;
    }
    return 0;
}

/**
 * Reads collision flag 0x1000 of the actor's definition.
 *
 * @behavior Returns bit 0x1000 of the collision flag word at offset 0x4C for a kind 1 definition and 0
 *    otherwise.
 * @param actorStorage Actor record.
 * @return The flag bit, or 0.
 */
s32 Insthdr_GetModelCollisionFlag1000(void *actorStorage)
{
    Actor_u1 *actor = actorStorage;
    unsigned int defaultResult;
    Resource_u1 *actorDefinition;
    actorDefinition = actor->resource;
    defaultResult = 0;
    if ((actorDefinition->kind) != 1)
    {
        return defaultResult;
    }
    if (defaultResult)
    {
        return (actorDefinition->flags4C) & 0x1000;
    }
    else
    {
        return (actorDefinition->flags4C) & 0x1000;
    }
}

/**
 * Tests whether an actor is inactive or has collision option 0x10.
 *
 * @behavior For a kind 1 definition it returns 1 when the actor is inactive or the definition has collision
 *    option 0x10. Other kinds return 0.
 * @param actor Actor to test.
 * @return 1 or 0.
 */
s32 Insthdr_IsInactiveOrCollisionOption10(LevelActor *actor) {
    ModelBlend *definition;
    s32 result;

    definition = actor->definition;
    if (definition->kind == 1) {
        result = 0;
        if (actor->active <= 0 || (definition->collisionOptions & 0x10)) {
            result = 1;
        }
        return result;
    }
    return 0;
}

/**
 * Reads collision flag 0x20 of the actor's definition.
 *
 * @behavior Returns bit 0x20 of the collision flag word at offset 0x4C for a kind 1 definition and 0 otherwise.
 * @param actorStorage Actor record.
 * @return The flag bit, or 0.
 */
int Insthdr_GetModelCollisionFlag20(void *actorStorage) {
    Actor_u1 *actor = actorStorage;
    Resource_u1 *resource = actor->resource;
    unsigned int defaultResult = 0;
    if (resource->kind != 1) {
        return defaultResult;
    }
    if (defaultResult) {
        return resource->flags4C & 0x20;
    } else {
        return resource->flags4C & 0x20;
    }
}

/**
 * Reads collision flag 0x200 of the actor's definition.
 *
 * @behavior Returns bit 0x200 of the collision flag word at offset 0x4C for a kind 1 definition and 0
 *    otherwise.
 * @param actorStorage Actor record.
 * @return The flag bit, or 0.
 */
s32 Insthdr_GetModelCollisionFlag200(void *actorStorage)
{
    Actor_u1 *actor = actorStorage;
    Resource_u1 *actorDefinition;
    int typeOne;
    actorDefinition = actor->resource;
    typeOne = 1;
    if ((actorDefinition->kind) != typeOne)
    {
        return 0;
    }
    if (typeOne)
    {
        return (actorDefinition->flags4C) & 0x200;
    }
}

/**
 * Reads collision flag 0x400 of the actor's definition.
 *
 * @behavior Returns bit 0x400 of the collision flag word at offset 0x4C for a kind 1 definition and 0
 *    otherwise.
 * @param actorStorage Actor record.
 * @return The flag bit, or 0.
 */
int Insthdr_GetModelCollisionFlag400(void *actorStorage) {
    Actor_u1 *actor = actorStorage;
    Resource_u1 *resource = actor->resource;
    unsigned int defaultResult = 0;
    if (resource->kind != 1) {
        return defaultResult;
    }
    if (defaultResult) {
        return resource->flags4C & 0x400;
    } else {
        return resource->flags4C & 0x400;
    }
}

/**
 * Reads collision flag 0x2000 of the actor's definition.
 *
 * @behavior Returns bit 0x2000 of the collision flag word at offset 0x4C for a kind 1 definition and 0
 *    otherwise.
 * @param actorStorage Actor record.
 * @return The flag bit, or 0.
 */
s32 Insthdr_GetModelCollisionFlag2000(void *actorStorage)
{
    Actor_u1 *actor = actorStorage;
    Resource_u1 *modelDefinition;
    int propertyByteOffset;
    Resource_u1 *actorDefinition;
    actorDefinition = actor->resource;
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
    return (actorDefinition->flags4C) & 0x2000;
}

/**
 * Reads collision flag 0x4000 of the actor's definition.
 *
 * @behavior Returns bit 0x4000 of the collision flag word at offset 0x4C for a kind 1 definition and 0
 *    otherwise.
 * @param actorStorage Actor record.
 * @return The flag bit, or 0.
 */
int Insthdr_GetModelCollisionFlag4000(void *actorStorage) {
    Actor_u1 *actor = actorStorage;
    Resource_u1 *resource = actor->resource;
    unsigned int defaultResult = 0;
    if (resource->kind != 1) {
        return defaultResult;
    }
    if (defaultResult) {
        return resource->flags4C & 0x4000;
    } else {
        return resource->flags4C & 0x4000;
    }
}

/* INSTHDR_GETACTORSHADOWRADIUS.CPP */

/**
 * Return the vertical offset selected by the actor's current state.
 *
 * @behavior Selects the radius field of the definition by its kind and returns the default shadow radius for
 *    kinds that have none.
 * @param actor Actor to read.
 * @return The shadow radius.
 */
f32 InstHdr_GetActorShadowRadius(Actor_u1 *actor) {
    Resource_u1 *state;

    {
        s32 state_value = actor->resource->kind;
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
        return actor->resource->valueEC;
        sw_state_1:
        return actor->resource->value2C;
        sw_state_2:
        state = actor->resource;
        if (((CollisionShapeResource *)state)->mode == 0) {
            return g_inactiveCollisionShapeShadowRadius;
        }
        return ((CollisionShapeResource *)state)->height;
        sw_state_5:
        return actor->resource->radius;
        sw_state_8:
        state = actor->resource;
        if ((state->flags14 & 1) != 0) {
            return g_hiddenStaticObjectShadowRadius;
        }
        return state->radius;
        sw_state_default:
        return g_defaultActorShadowRadius;

    } while (0);
}

/**
 * Returns the height of an inactive actor.
 *
 * @behavior Kind 11 returns its inactive height, kinds 1 and 4 return the height at offset 0x34 and others
 *    return 0.
 * @param actor Actor to read.
 * @return The height.
 */
f32 InstHdr_GetInactiveActorHeight(Actor_u1 *actor) {
    Resource_u1 *resource = actor->resource;
    s32 kind = resource->kind;

    switch (kind) {
    case 11:
        return resource->valueF8;
    case 4:
    case 1:
        return resource->inactiveHeight;
    default:
        return 0.0f;
    }
}

/**
 * Returns the height offset of an actor's base.
 *
 * @behavior Kind 1 actors return their eye height. A kind 0 definition returns its base value and others return
 *    0.
 * @param actorStorage Actor record.
 * @return The offset.
 */
f32 InstHdr_GetActorBaseOffset(void *actorStorage) {
    Resource_u1 *nested;
    if (((LevelActor *)actorStorage)->kind == 1) {
        return ((LevelActor *)actorStorage)->eyeHeight;
    }
    nested = ((Actor_u1 *)actorStorage)->resource;
    if (nested->kind == 0) {
        return nested->baseOffset;
    }
    return 0.0f;
}

typedef struct MeasureObject MeasureObject;
#include "Engine/Instance/insthdr_layouts.h"

/**
 * Returns the reach of an actor.
 *
 * @behavior Reads the reach value from the definition by its kind. A player kind 11 actor that is redirected
 *    measures the redirect target instead. A kind 2 actor reads a packed value from its model resource.
 * @param object Actor to read.
 * @return The reach.
 */
f32 InstHdr_GetActorReach(MeasureObject *object) {
    MeasureDefinition *definition;
    top:
    definition = object->definition;
    switch (definition->kind) {
    case 11:
        if (object->kind == 1 && (object->flags & 0x300000) != 0 &&
            object->owner->redirect != 0) {
            object = object->owner->redirect;
            goto top;
        }
        return object->definition->valueF0;
    case 4:
    case 1:
        return definition->value2C;
    case 5:
        return definition->kindFiveReach;
    default:
        if (object->kind == 2) {
            return Menu_ExpandFloatHighWord(object->model->resource->packedValue);
        }
        return 0.0f;
    }
}



/**
 * Return a nested float field when the nested record type is one, else zero.
 *
 * @behavior Returns the value for kind 1 and 0 for other kinds.
 * @param object Actor record.
 * @return The value.
 */
float InstHdr_GetTypeOneResourceValue50(void *object) {
    Actor_u1 *actor = object;
    Resource_u1 *nested = actor->resource;
    if (nested->kind == 1) {
        return nested->typeOneValue;
    }
    return 0.0f;
}

/**
 * Return a nested float field when the nested record type is one, else zero.
 *
 * @behavior Returns the radius for kind 1 and 0 for other kinds.
 * @param object Actor record.
 * @return The radius.
 */
float InstHdr_GetActorTerritoryRadius(void *object) {
    Actor_u1 *actor = object;
    Resource_u1 *nested = actor->resource;
    if (nested->kind == 1) {
        return nested->value3C;
    }
    return 0.0f;
}

/**
 * Projects a position onto the ground of an actor's region.
 *
 * @behavior Copies the x and z of the position with a zero height through InstHdr_CopyActorPositionAndModel,
 *    then sets the height from the polygon at that point.
 * @param actor Actor whose region is used.
 * @param position Source position.
 * @param positionOut Receives the projected position.
 */
void InstHdr_ProjectPositionToActorGround(void *actor, void *position, void *positionOut) {
    CVector3 *source = position;
    CVector3 *output = positionOut;
    ActorSurfaceSampleVector t;
    s32 groundNode;

    t.a = source->x;
    t.b = 0;
    t.c = source->z;
    InstHdr_CopyActorPositionAndModel(actor, *(CVector3 *)&t, positionOut, &groundNode, 0, 0);
    output->y = Region_GetPolygonHeight((struct Node75 *)groundNode, output->x, output->z);
}

/**
 * Return the item value when the item kind is 1, else 0.
 *
 * @behavior Returns the value pointer as an integer for kind 1 and 0 otherwise.
 * @param actorStorage Instance record.
 * @return The value.
 */
int InstHdr_GetTypeOneItemValue(void *actorStorage) {
    struct InstanceItemValueView *item = actorStorage;
    if (item->kind == 1) {
        return (int)item->value;
    }
    return 0;
}

/**
 * Return the low three mode bits when the record type is one.
 *
 * @behavior Returns the low three bits of the motion state for kind 1 actors and 0 otherwise.
 * @param levelActor Actor record.
 * @return The motion state bits.
 */
int InstHdr_GetActorMotionState(void *levelActor) {
    LevelActor *actor = levelActor;
    if (actor->kind == 1) {
        return actor->motionState & 7;
    }
    return 0;
}

/**
 * Returns the ground height of an actor.
 *
 * @behavior Returns the ground y for kind 1 actors and the actor's own y otherwise.
 * @param actor Actor to read.
 * @param unusedFlag Unused.
 * @return The height.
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
 * Select one of two float fields according to the leading byte.
 *
 * @behavior Returns the ground y for kind 1 actors and the actor's own y otherwise.
 * @param object Actor to read.
 * @param mode Unused.
 * @return The height.
 */
float InstHdr_GetShadowGroundHeight(Shared_CollisionActor *object, s32 mode) {
    if (object->type != 1) {
        return object->y;
    }
    return object->groundY;
}

/**
 * Returns the item value when it is enabled.
 *
 * @behavior Returns the value pointer when the record has kind 1, a value and flags 1 or 2, and null otherwise.
 * @param item Instance record.
 * @return The value, or null.
 */
void *InstHdr_GetEnabledItemValue(struct InstanceItemValueView *item) {
    if (item->kind == 1 && item->value != 0 && (item->flags & 3) != 0) {
        return item->value;
    }
    return 0;
}

/* Barrel_ComputeTargetOffset writes this 0x3c-byte result. */
struct ActorTargetOffsetResult {
    CVector3 first, firstNormalized;
    f32 firstLength;
    CVector3 flat, flatNormalized;
    f32 flatLength, height;
};

/**
 * Returns the offset of an actor's aim target.
 *
 * @behavior For kind 1 actors it computes the target offset and copies its vector. Others get a zero vector.
 * @param player Actor record.
 * @param vector Receives the offset vector.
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
 * Returns the height of an actor's aim target.
 *
 * @behavior For kind 1 actors it computes the target offset and returns its height. Others return 0.
 * @param player Actor record.
 * @return The height.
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
 * Return the low three mode bits when the record type is one.
 *
 * @behavior Returns the low three bits of the motion state for kind 1 actors and 0 otherwise.
 * @param levelActor Actor record.
 * @return The motion flag bits.
 */
int InstHdr_GetActorMotionFlags(void *levelActor) {
    LevelActor *actor = levelActor;
    if (actor->kind == 1) {
        return actor->motionState & 7;
    }
    return 0;
}

/* Returns the float of the entry Scene_GetModelRecordByIndexPointer finds in g_world_AchieveUpdateresultsscreen for an object's
   key at 0x14, when the key's flag halfword at 2 has bit 0 set; zero otherwise. */

/**
 * Copies a position and the actor's model.
 *
 * @behavior Writes the position and the actor's model to the outputs. The two mode arguments are not used.
 * @param levelActor Actor whose model is copied.
 * @param t Position to copy.
 * @param positionOut Receives the position.
 * @param modelOut Receives the model.
 * @param positionMode Unused.
 * @param modelMode Unused.
 */
void InstHdr_CopyActorPositionAndModel(struct LevelActor *levelActor, CVector3 t, CVector3 *positionOut, s32 *modelOut, s32 positionMode, s32 modelMode) {
    char frameScratch[0x150];
    CVector3 *output = positionOut;
    *output = t;
    *modelOut = ((LevelActor *)levelActor)->model;
}

/**
 * Finds the model record of an actor.
 *
 * @behavior Returns the world's model record for the actor's model, or 0 without a model.
 * @param actorStorage Actor record.
 * @return The model record address, or 0.
 */
int InstHdr_FindActorModelEntry(void *actorStorage) {
    int actorModel = ((LevelActor *)actorStorage)->model;
    int result = 0;
    if (actorModel != 0) {
        result = (int)Scene_GetModelRecordByIndexPointer(&g_world, (void *)actorModel);
    }
    return result;
}

/**
 * Returns a scalar of the surface's model record.
 *
 * @behavior When the surface key has flag 1 it looks up the model record and returns its scalar. Otherwise it
 *    returns 0.
 * @param object Surface key view.
 * @return The scalar, or 0.
 */
f32 InstHdr_GetModelRecordValue20(struct Shared_PoseActor *object) {
    struct PlayerMovementScalarView *entry;

    if (object->surface != 0 && (object->surface->flags & 1)) {
        entry = Scene_GetModelRecordByIndexPointer(&g_world, object->surface);
        if (entry != 0) {
            return entry->scalar;
        }
    }
    return 0.0f;
}

/**
 * Return zero as the actor float value for callers that need no value.
 *
 * @behavior Always returns 0.0.
 * @return Zero.
 */
float InstHdr_ReturnUnusedActorFloat(void) {
    return 0.0f;
}

/**
 * Returns the distance from the actor's surface to the highest triangle vertex.
 *
 * @behavior Takes the highest height of the three vertices of the ground triangle and subtracts the actor's
 *    base surface height.
 * @param actor Actor with a ground triangle.
 * @return The offset.
 */
f32 InstHdr_GetActorTriangleTopOffset(void *actor) {
    f32 previousVertexHeight;
    f32 upperPairHeight;
    f32 highestVertexHeight;
    void *groundTriangle;
    groundTriangle = (((struct ActorSurfaceHeightView *) ((s8 *) actor))->groundTriangle);
    upperPairHeight = (((struct PaddedFloatView *) ((s8 *) ((struct Node75 *) ((s8 *) groundTriangle))->cur))->value);
    previousVertexHeight = (((struct PaddedFloatView *) ((s8 *) ((struct Node75 *) ((s8 *) groundTriangle))->prev))->value);
    if (!(previousVertexHeight <= upperPairHeight)) {
        upperPairHeight = previousVertexHeight;
    }
    highestVertexHeight = (((struct PaddedFloatView *) ((s8 *) ((struct Node75 *) ((s8 *) groundTriangle))->next))->value);
    if (!(upperPairHeight <= highestVertexHeight)) {
        highestVertexHeight = upperPairHeight;
    }
    return highestVertexHeight - (((struct ActorSurfaceHeightView *) ((s8 *) actor))->surfaceBaseHeight);
}

/**
 * Returns the distance from the actor's surface to the lowest triangle vertex.
 *
 * @behavior Takes the lowest height of the three vertices of the ground triangle and subtracts it from the
 *    actor's base surface height.
 * @param actor Actor with a ground triangle.
 * @return The offset.
 */
f32 InstHdr_GetActorTriangleBottomOffset(void *actor) {
    f32 previousVertexHeight;
    f32 lowerPairHeight;
    f32 lowestVertexHeight;
    void *groundTriangle;
    groundTriangle = (((struct ActorSurfaceHeightView *) ((s8 *) actor))->groundTriangle);
    lowerPairHeight = (((struct PaddedFloatView *) ((s8 *) ((struct Node75 *) ((s8 *) groundTriangle))->cur))->value);
    previousVertexHeight = (((struct PaddedFloatView *) ((s8 *) ((struct Node75 *) ((s8 *) groundTriangle))->prev))->value);
    if (!(lowerPairHeight <= previousVertexHeight)) {
        lowerPairHeight = previousVertexHeight;
    }
    lowestVertexHeight = (((struct PaddedFloatView *) ((s8 *) ((struct Node75 *) ((s8 *) groundTriangle))->next))->value);
    if (!(lowestVertexHeight <= lowerPairHeight)) {
        lowestVertexHeight = lowerPairHeight;
    }
    return (((struct ActorSurfaceHeightView *) ((s8 *) actor))->surfaceBaseHeight) - lowestVertexHeight;
}

/**
 * Tests flag 1 of a kind 1 actor.
 *
 * @behavior Returns 0 for other kinds, otherwise bit 1 of the actor flags.
 * @param actorStorage Actor record.
 * @return The flag bit, or 0.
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
 * @behavior Kind 1 actors return their type. Others return the model id for their model index from the world.
 * @param prop Actor record.
 * @return The type id.
 */
int InstHdr_GetActorType(void *prop) {
    if (((LevelActor *)prop)->kind == 1) {
        return ((LevelActor *)prop)->type;
    }
    return Scene_GetModelIdAtIndex(&g_world, (u16)((LevelActor *)prop)->modelIndex);
}

/**
 * Return the selected record field, or negative one for another type.
 *
 * @behavior Returns the motion index for kind 1 actors and -1 otherwise.
 * @param record Actor record.
 * @return The motion index, or -1.
 */
int InstHdr_GetActorMotionIndex(void *record) {
    int result = -1;
    if (((LevelActor *)record)->kind == 1) {
        result = ((LevelActor *)record)->motionIndex;
    }
    return result;
}

/**
 * Return zero without reading the owner passed by projectile contact handling.
 *
 * @behavior Always returns 0.
 * @param owner Unused.
 * @return Zero.
 */
int InstHdr_ReturnUnusedActorStatus(void *owner) {
    return 0;
}

/**
 * Return zero.
 *
 * @behavior Always returns 0.
 * @return Zero.
 */
int InstHdr_ReturnUnusedActorStatusAlternate(void) {
    return 0;
}

/**
 * Return the empty (zero) result for callers that need no value.
 *
 * @behavior Always returns 0.
 * @return Zero.
 */
int InstHdr_ReturnUnusedActorQuery(void) {
    return 0;
}

/**
 * Return whether this object is active for its current behavior class.
 *
 * @behavior Player controlled kind 1 actors cast one. Otherwise the definition kinds 1, 2, 5, 8 and 9 do and
 *    the rest do not.
 * @param actor Actor record.
 * @return 1 or 0.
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
 * Tests whether an actor has motion hooks that are enabled.
 *
 * @behavior Returns 0 unless the actor is kind 1 with flag 0x2000. It returns 0 when the hooks record has flag
 *    0x10000 and 1 otherwise.
 * @param actor Actor record.
 * @return 1 or 0.
 */
s32 InstHdr_HasEnabledMotionHooks(void *actor) {
    if (((LevelActor *)actor)->kind != 1) {
        return 0;
    }
    if (!(((LevelActor *)actor)->flags & 0x2000)) {
        return 0;
    }
    actor = ((ActorMotionState *)&((LevelActor *)actor)->behaviorFlags)->hooks;
    if (actor == 0) {
        goto ret1;
    }
    if (((ActorMotionHooks *)actor)->flags & 0x10000) {
        return 0;
    }
    ret1:
    return 1;
}

/* Reports whether an actor's current state counts as active: states 1 and 5 always do, and state 11 does for a live mirrored actor whose controller flag is set or for which Cinema_IsSequenceInWindow agrees. */

/**
 * Tests whether an actor's controller is active.
 *
 * @behavior Definition kinds 1 and 5 are always active. Kind 11 is active for a kind 1 player actor whose
 *    controller is enabled or during a cinema sequence. Other kinds are not.
 * @param actor Actor record.
 * @return 1 or 0.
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
        if (((Player *)((Shared_Actor *)actor)->entity)->controllerEnabled != 0 || Cinema_IsSequenceInWindow() != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

/**
 * Return bit two of the nested state word.
 *
 * @behavior Returns bit 2 of the definition flags.
 * @param object Actor record.
 * @return 1 or 0.
 */
unsigned int InstHdr_UsesGroundRotation(char *object) {
    return (((struct NavigationTrack *)((LevelActor *)object)->definition)->flags >> 2) & 1;
}

/**
 * Report whether the object pointed to equals one.
 *
 * @behavior Compares the definition kind with 1.
 * @param actor Actor record.
 * @return 1 or 0.
 */
int InstHdr_IsDefinitionKindOne(LevelActor *actor) {
    return actor->definition->kind == 1;
}

/**
 * Tests whether an actor uses the default definition handling.
 *
 * @behavior Returns 0 for definition kinds 1, 4, 9 and 11 and 1 for all others.
 * @param source Actor record.
 * @return 1 or 0.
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
