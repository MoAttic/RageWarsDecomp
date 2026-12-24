#include "Common/obj.h"
#include "Engine/Unicol/instcol.h"
#include "Engine/Unicol/plane.h"
#include "Engine/Unicol/PLTFMCOL.h"
#include "Game/builddirectionmatrix.h"
#include "Insthdr/insthdr_getactorshadowradius.h"
#include "Plane/ccollision_intersectfrontplanepoint.h"
#include "Engine/Instance/insthdr.h"

/* PLTFMCOL.CPP */

/**
 * Builds the eight world-space corners of a platform's collision shape, enlarged for the actor tested against it.
 *
 * @behavior Takes the extents from the shape in the platform definition: the radius for kind 1, else half the
 *    width and depth, grown by the attachment's radius, base offset and height. Turns the corners by the rest pitch,
 *    yaw and rotation and moves them to the platform position. Shape flag 1 puts corners 4 to 7 at the motion
 *    record's end height minus its height. Writes g_turretAimSine.
 * @param obj Platform actor.
 * @param corners Receives eight corners; 0 to 3 are the top face, 4 to 7 the bottom face.
 * @param floor Motion record; read only for a shape with flag 1.
 * @param attachment Address of the actor whose radius, height and base offset enlarge the box, or 0 for none.
 * @hazard corners MUST hold eight CVector3 elements.
 */
void CPlatformCollision_BuildWorldBounds(char *obj, CVector3 *corners, char *floor, s32 attachment) {
    f32 matrix[16];
    f32 rest[16];
    f32 turn[16];
    CQuatern yaw;
    CQuatern orient;
    CollisionShapeDefinition *shape;
    char *anim;
    f32 grow;
    f32 lift;
    f32 extra;
    f32 extentX;
    f32 extentZ;
    f32 height;
    f32 minX;
    f32 maxX;
    f32 minZ;
    f32 maxZ;
    f32 top;
    f32 bottom;
    f32 diff;
    f32 sine;
    f32 angle;

    anim = &((LevelActor *)obj)->behaviorFlags;
    shape = (CollisionShapeDefinition *)(&((LevelActor *)obj)->definition->flags);
    if (attachment != 0) {
        grow = Gobjinst_GetActorRadius(attachment);
        lift = Gobjinst_GetActorHeight(attachment);
        extra = InstHdr_GetActorBaseOffset(attachment);
    } else {
        lift = 0.0f;
        grow = 0.0f;
        extra = 0.0f;
    }
    diff = extra - lift;
    if (shape->kind != 1) {
        extentX = shape->halfWidth * 0.5f + grow * 0.5f;
        extentZ = shape->halfDepth * 0.5f + grow * 0.5f;
        height = shape->height + extra;
    } else {
        extentZ = shape->radius + grow;
        height = shape->height + extra;
        extentX = extentZ;
    }
    bottom = shape->center.y + diff;
    minX = shape->center.x - extentX;
    top = shape->center.y + height;
    maxZ = shape->center.z + extentZ;
    maxX = shape->center.x + extentX;
    minZ = shape->center.z - extentZ;
    corners[0].x = minX;
    corners[0].y = top;
    corners[0].z = maxZ;
    corners[1].x = maxX;
    corners[1].y = top;
    corners[1].z = maxZ;
    corners[2].x = maxX;
    corners[2].y = top;
    corners[2].z = minZ;
    corners[3].x = minX;
    corners[3].y = top;
    corners[3].z = minZ;
    corners[4].x = minX;
    corners[4].y = bottom;
    corners[4].z = maxZ;
    corners[5].x = maxX;
    corners[5].y = bottom;
    corners[5].z = maxZ;
    corners[6].x = maxX;
    corners[6].y = bottom;
    corners[6].z = minZ;
    corners[7].x = minX;
    corners[7].y = bottom;
    corners[7].z = minZ;
    BuildPitchMatrix(rest, ((Dest *)anim)->restPitch);
    sine = Gu_Sinf(((LevelActor *)obj)->yaw * 0.5f);
    yaw.x = 0.0f;
    yaw.y = sine;
    yaw.z = 0.0f;
    angle = ((LevelActor *)obj)->yaw * 0.5f;
    g_turretAimSine = sine;
    yaw.w = Math_Cosf(angle);
    MultiplyQuaternions(&orient, &yaw, &((LevelActor *)obj)->rotation);
    MatrixFromQuaternion(&orient, turn);
    Graphu64_MultiplyAffineMatrices(matrix, rest, turn);
    TranslateMatrix(matrix, ((LevelActor *)obj)->position0.x, ((LevelActor *)obj)->position0.y, ((LevelActor *)obj)->position0.z);
    Graphu64_TransformPoints(matrix, corners, corners, 8);
    if (shape->flags & 1) {
        bottom = ((ActorMotion *)floor)->end.y - ((ActorMotion *)floor)->height;
        lift = bottom;
        corners[4].y = bottom;
        corners[5].y = bottom;
        corners[6].y = bottom;
        corners[7].y = bottom;
    }
}

struct CCollisionInfo2_t;

/**
 * Makes a moving box platform push, crush or carry another actor.
 *
 * @behavior Moving up, a hit on the top face sweeps the actor onto the surface: a blocked sweep flags both,
 *    else it lifts the actor and sets carry flags. Moving down, a bottom face hit flags both. Moving sideways,
 *    a side face hit flags the platform and adds its movement to the actor's position1. Writes query and
 *    swaps g_collisionCurrentActor to a scratch record while lifting.
 * @param actor Motion record of the moving platform.
 * @param owner Platform actor.
 * @param bounds Box corners from CPlatformCollision_BuildWorldBounds.
 * @param query Surface record to fill with each face.
 * @param input Actor being pushed.
 */
void CPlatformCollision_PushActorFromBox(ActorCPlatformCollisionPushActorFromBox *actor, PlatformCollisionEntryOwner *owner, RayCornerBounds *bounds, SurfaceHit *query, CollisionProbe *input) {
    u8 collision[264];
    CVector3 next;
    f32 hit_y;
    f32 extent0;
    f32 extent1;
    f32 extent2;
    f32 extent3;
    void *saved_collision;
    s32 hit;

    if (actor->motion.velocity.y > 0.0f) {
        query->type = 3;
        Plane_BuildBoxFace0(query, bounds);
        if (CCollision_TestSegmentPolygon(actor, query, 0)) {
            saved_collision = g_collisionCurrentActor;
            g_collisionCurrentActor = collision;
            hit_y = CCollision_GetSurfaceHeight(query, input->actor.position0.x, input->actor.position0.z);
            input->actor.attached = owner;
            extent0 = InstHdr_GetActorReach(input);
            extent1 = Gobjinst_GetActorRadius(input);
            extent2 = Gobjinst_GetActorHeight(input);
            extent3 = InstHdr_GetActorBaseOffset(input);
            next.x = input->actor.position0.x;
            next.y = hit_y + g_platformCollisionHeightOffsets[0];
            next.z = input->actor.position0.z;
            if (Unicol_SweepActorMotion(input, input->actor.position0, next, &g_playerCollisionProbe,
                extent0, extent1, extent2, extent3)) {
                *(SurfaceHit *)&actor->motion.collisionState = *query;
                actor->motion.flags |= 8;
                input->actor.motionState |= 0x10;
            } else {
                input->actor.position0.y = next.y;
                if (input->actor.position1.y < 0.0f) input->actor.position1.y = 0.0f;
                {
                    s32 flags = actor->motion.flags;
                    actor->motion.flags = flags | 0x20;
                    if (input->actor.kind == 1 && (input->actor.flags & 0x300000))
                    actor->motion.flags = flags | 0x60;
                }
                input->actor.motionState = (input->actor.motionState & ~3) | 2;
            }
            g_collisionCurrentActor = saved_collision;
        }
    }
    if (actor->motion.velocity.y < 0.0f) {
        query->type = 2;
        Plane_BuildBoxFace1(query, bounds);
        if (CCollision_TestSegmentPolygon(actor, query, 1)) {
            actor->motion.flags |= 8;
            input->actor.motionState |= 0x10;
        }
    }
    if (actor->motion.velocity.x != 0.0f || actor->motion.velocity.z != 0.0f) {
        query->type = 3;
        Plane_BuildBoxFace2(query, bounds);
        hit = CCollision_TestSegmentPolygon(actor, query, 1);
        Plane_BuildBoxFace3(query, bounds);
        hit |= CCollision_TestSegmentPolygon(actor, query, 1);
        Plane_BuildBoxFace4(query, bounds);
        hit |= CCollision_TestSegmentPolygon(actor, query, 1);
        Plane_BuildBoxFace5(query, bounds);
        hit |= CCollision_TestSegmentPolygon(actor, query, 1);
        if (hit) {
            actor->motion.flags |= 8;
            Graphu64_AddVec3(&input->actor.position1,
                &input->actor.position1,
                &actor->motion.velocity);
        }
    }
}

/**
 * Makes a moving cylinder platform push, crush or carry another actor.
 *
 * @behavior The radius is the shape radius plus the actor's radius. Moving up, a top disk hit lifts the actor
 *    or, when the sweep is blocked, flags both. Moving down, a bottom disk hit flags both. Moving sideways, a
 *    wall hit between the top and bottom flags the platform and adds its movement to the actor's position1.
 *    Writes query and swaps g_collisionCurrentActor to a scratch record while lifting.
 * @param actor Motion record of the moving platform.
 * @param owner Platform actor.
 * @param bounds Box corners; only the faces and the top and bottom heights are used.
 * @param query Surface record to fill.
 * @param input Actor being pushed.
 */
void CPlatformCollision_PushActorFromCylinder(ActorCPlatformCollisionPushActorFromBox *actor, PlatformCollisionEntryOwner *owner, RayCornerBounds *bounds, SurfaceHit *query, CollisionProbe *input) {
    u8 collision[264];
    CVector3 next;
    f32 hit_y;
    f32 extent0;
    f32 extent1;
    f32 extent2;
    f32 extent3;
    f32 height;
    void *saved_collision;
    void *entry;
    void *owner_data;

    owner_data = &owner->actor.position0;
    entry = &owner->actor.definition->flags;
    height = ((CollisionShapeDefinition *)entry)->radius + Gobjinst_GetActorRadius(input);
    if (actor->motion.velocity.y > 0.0f) {
        query->type = 3;
        Plane_BuildBoxFace0(query, bounds);
        if (CCollision_TestSegmentDisk(actor, query, owner_data, height, 0)) {
            saved_collision = g_collisionCurrentActor;
            g_collisionCurrentActor = collision;
            hit_y = CCollision_GetSurfaceHeight(query, input->actor.position0.x, input->actor.position0.z);
            input->actor.attached = owner;
            extent0 = InstHdr_GetActorReach(input);
            extent1 = Gobjinst_GetActorRadius(input);
            extent2 = Gobjinst_GetActorHeight(input);
            extent3 = InstHdr_GetActorBaseOffset(input);
            next.x = input->actor.position0.x;
            next.y = hit_y + g_platformCollisionHeightOffsets[1];
            next.z = input->actor.position0.z;
            if (Unicol_SweepActorMotion(input, input->actor.position0, next, &g_playerCollisionProbe,
                extent0, extent1, extent2, extent3)) {
                *(SurfaceHit *)&actor->motion.collisionState = *query;
                actor->motion.flags |= 8;
                input->actor.motionState |= 0x10;
            } else {
                input->actor.position0.y = next.y;
                if (input->actor.position1.y < 0.0f) input->actor.position1.y = 0.0f;
                {
                    s32 flags = actor->motion.flags;
                    actor->motion.flags = flags | 0x20;
                    if (input->actor.kind == 1 && (input->actor.flags & 0x300000))
                    actor->motion.flags = flags | 0x60;
                }
                input->actor.motionState = (input->actor.motionState & ~3) | 2;
            }
            g_collisionCurrentActor = saved_collision;
        }
    }
    if (actor->motion.velocity.y < 0.0f) {
        query->type = 2;
        Plane_BuildBoxFace1(query, bounds);
        if (CCollision_TestSegmentDisk(actor, query, owner_data, height, 1)) {
            actor->motion.flags |= 8;
            input->actor.motionState |= 0x10;
        }
    }
    if (actor->motion.velocity.x != 0.0f || actor->motion.velocity.z != 0.0f) {
        query->type = 3;
        if (CCollision_TestRayCylinder(actor, owner_data, height,
            bounds->corners[0].y, bounds->corners[4].y,
            1, query, 1)) {
            actor->motion.flags |= 8;
            Graphu64_AddVec3(&input->actor.position1,
                &input->actor.position1,
                &actor->motion.velocity);
        }
    }
}

/**
 * Traces the movement of an actor against a platform's collision shape.
 *
 * @behavior Does nothing when the actor's collision settings are the first supporting query or are disabled.
 *    Otherwise builds the platform bounds enlarged by the actor and tests the actor's segment, per movement
 *    direction, against the cylinder wall and end disks (shape kind 1) or the box faces (kind 2). The tests
 *    record the nearest hit in the motion record. Other kinds are ignored.
 * @param actor Motion record of the moving actor.
 * @param owner Platform actor.
 */
void CPlatformCollision_TraceShape(ActorCPlatformCollisionTraceShape *actor, PlatformCollisionEntryOwner *owner) {
    SurfaceHit query;
    RayCornerBounds bounds;
    CollisionShapeDefinition *entry;

    entry = (CollisionShapeDefinition *)&owner->actor.definition->flags;
    if ((actor->motion.surface != (void *)&g_supportingPlatformCollisionQuery[0]) && (actor->motion.surface->InstanceBehavior != 0)) {
        f32 value;
        s32 *word;
        void *owner_data;

        CPlatformCollision_BuildWorldBounds(owner, &bounds, actor, actor->motion.actor);
        query.response = 0;
        query.kind = 2;
        query.category = 0;
        query.flags = 0;
        query.input = owner;
        query.index = -1;
        switch (entry->kind) {
        case 1:
            word = &query.type;
            owner_data = &owner->actor.position0;
            value = ((CollisionShapeDefinition *)&owner->actor.definition->flags)->radius + actor->motion.radius;
            if ((actor->motion.velocity.x != query.response) ||
                (actor->motion.velocity.z != query.response)) {
                *word = 3;
                CCollision_TestRayCylinder(actor, owner_data, value, bounds.corners[0].y,
                    bounds.corners[4].y, 1, word, 1);
            }
            if (actor->motion.velocity.y > 0.0f) {
                *word = 2;
                Plane_BuildBoxFace1(word, &bounds);
                CCollision_TestSegmentDisk(actor, word, owner_data, value, 1);
            }
            if (actor->motion.velocity.y < 0.0f) {
                *word = 9;
                Plane_BuildBoxFace0(word, &bounds);
                CCollision_TestSegmentDisk(actor, word, owner_data, value, 1);
                return;
            }
            break;
        case 2:
            {
                f32 movement;
                f32 zero;

                word = &query.type;
                movement = actor->motion.velocity.y;
                zero = query.response;
                if (zero < movement) {
                    *word = 2;
                    Plane_BuildBoxFace1(word, &bounds);
                    CCollision_TestSegmentPolygon(actor, word, 1);
                }
                if ((actor->motion.velocity.x != zero) || (actor->motion.velocity.z != zero)) {
                    *word = 3;
                    Plane_BuildBoxFace2(word, &bounds);
                    CCollision_TestSegmentPolygon(actor, word, 1);
                    Plane_BuildBoxFace3(word, &bounds);
                    CCollision_TestSegmentPolygon(actor, word, 1);
                    Plane_BuildBoxFace4(word, &bounds);
                    CCollision_TestSegmentPolygon(actor, word, 1);
                    Plane_BuildBoxFace5(word, &bounds);
                    CCollision_TestSegmentPolygon(actor, word, 1);
                }
                if (actor->motion.velocity.y < 0.0f) {
                    *word = 9;
                    Plane_BuildBoxFace0(word, &bounds);
                    CCollision_TestSegmentPolygon(actor, word, 1);
                }
                break;
            }
        }
    }
}

/**
 * Applies a moving platform to another actor in its way.
 *
 * @behavior Acts only when the platform's collision settings carry flag 0x40000. Temporarily replaces the
 *    motion's previous and position with the actor's position and that position minus the platform delta,
 *    builds the bounds, runs the cylinder or box push by shape kind, then restores both values.
 * @param actor Motion record of the moving platform.
 * @param input Actor that the platform may push or carry.
 */
void CPlatformCollision_ProcessRiderMotion(ActorCPlatformCollisionProcessRiderMotion *actor, struct SourceBarrelUpdateActorController *input) {
    CVector3 saved_previous;
    CVector3 saved_position;
    SurfaceHit query;
    RayCornerBounds bounds;
    PlatformCollisionEntryOwner *owner;
    CollisionShapeDefinition *entry;

    owner = actor->motion.actor;
    entry = (CollisionShapeDefinition *)&owner->actor.definition->flags;
    if (actor->motion.surface->dwFlags & 0x40000) {
        saved_previous = actor->motion.start;
        saved_position = actor->motion.end;
        actor->motion.start = ((LevelActor *)input)->position0;
        Graphu64_SubtractVectors(&actor->motion.end, &((LevelActor *)input)->position0, &actor->motion.velocity);
        query.response = 0;
        query.kind = 1;
        query.category = 0;
        query.flags = 0;
        query.input = input;
        query.index = -1;
        CPlatformCollision_BuildWorldBounds(owner, &bounds, actor, input);
        switch (entry->kind) {
        case 1:
            CPlatformCollision_PushActorFromCylinder(actor, owner, &bounds, &query, input);
            break;
        case 2:
            CPlatformCollision_PushActorFromBox(actor, owner, &bounds, &query, input);
            break;
        }
        actor->motion.start = saved_previous;
        actor->motion.end = saved_position;
    }
}

struct CCollisionInfo2_t;

/**
 * Lifts an actor onto a platform surface, or reports it as blocked.
 *
 * @behavior Sweeps the actor to the surface height at its x and z plus a clearance, under a scratch
 *    g_collisionCurrentActor. A blocked sweep saves the query, sets platform flag 8 and actor flag 0x10.
 *    Otherwise it moves the actor's y there, raises a negative floor to 0 and sets carry flags 0x20 (0x60 for
 *    a kind 1 actor with flags 0x300000) and contact state 2.
 * @param actor Motion record of the platform.
 * @param owner Platform stored as the actor's owner.
 * @param input Actor to lift.
 * @param query Surface plane to stand on.
 */
void CPlatformCollision_LiftActorToSurface(ActorCPlatformCollisionPushActorFromBox *actor, void *owner, InputCPlatformCollisionLiftActorToSurface *input, SurfaceHit *query) {
    u8 collision[264];
    CVector3 next;
    f32 hit_y;
    f32 extent0;
    f32 extent1;
    f32 extent2;
    f32 extent3;
    void *saved_collision;

    saved_collision = g_collisionCurrentActor;
    g_collisionCurrentActor = collision;
    hit_y = CCollision_GetSurfaceHeight(query, input->actor.position0.x, input->actor.position0.z);
    input->actor.attached = owner;
    extent0 = InstHdr_GetActorReach(input);
    extent1 = Gobjinst_GetActorRadius(input);
    extent2 = Gobjinst_GetActorHeight(input);
    extent3 = InstHdr_GetActorBaseOffset(input);
    next.x = input->actor.position0.x;
    next.y = hit_y + g_platformCollisionHeightClearance;
    next.z = input->actor.position0.z;
    if (Unicol_SweepActorMotion(input, input->actor.position0, next, &g_playerCollisionProbe,
        extent0, extent1, extent2, extent3)) {
        *(SurfaceHit *)&actor->motion.collisionState = *query;
        actor->motion.flags |= 8;
        input->actor.motionState |= 0x10;
    } else {
        input->actor.position0.y = next.y;
        if (input->actor.position1.y < 0.0f) input->actor.position1.y = 0.0f;
        {
            s32 flags = actor->motion.flags;
            actor->motion.flags = flags | 0x20;
            if (input->actor.kind == 1 && (input->actor.flags & 0x300000))
            actor->motion.flags = flags | 0x60;
        }
        input->actor.motionState = (input->actor.motionState & ~3) | 2;
    }
    g_collisionCurrentActor = saved_collision;
}

/* CPLATFORMCOLLISION_APPLYMOVEMENT.CPP */

/**
 * Flags a platform and the actor it is blocked by.
 *
 * @behavior Sets flag 8 in the platform motion record and flag 0x10 in the actor's state flags.
 * @param first Motion record of the platform.
 * @param second Actor.
 */
void CPlatformCollision_MarkBlocked(void *first, void *second) {
    ActorCPlatformCollisionPushActorFromBox *actor = first;
    InputCPlatformCollisionLiftActorToSurface *input = second;
    actor->motion.flags |= 8;
    input->actor.motionState |= 0x10;
}

/**
 * Carries an actor along with a platform.
 *
 * @behavior Sets flag 8 in the platform motion record and adds its movement to the actor's position1.
 * @param platformMotion Motion record of the platform.
 * @param levelActor Actor to move.
 */
void CPlatformCollision_ApplyMovement(void *platformMotion, void *levelActor) {
    ActorCPlatformCollisionPushActorFromBox *actor = platformMotion;
    LevelActor *target = levelActor;
    CVector3 *position = &target->position1;
    actor->motion.flags |= 8;
    Graphu64_AddVec3(position, position, &actor->motion.velocity);
}

/* CPLATFORMCOLLISION_PUSHACTORFROMBOX_DATA.CPP */

const float k_CplatformcollisionPushactorfrombox[3] = {
    0.4096f, 0.4096f, 0.4096f,
};

#if defined(VERSION_US)
char s_CplatformcollisionPushactorfromboxDwCheaText[12] =
    "\000\000\000\025m_dwChea";
#endif

/* NAVIGATION_CONSTANT_STORAGE_RETAINED_WORDS_EU_EU_X_US.CPP */

#if defined(VERSION_EU)
/**
 * Retained ROM words of this translation unit.
 * @behavior Keeps the bytes of the original image at their place; collision code does not read them.
 */
struct {
    u8 retainedInstructionWords[12]; /* ROM words kept for the byte match */
} g_navigationConstantStorageRetainedWords __attribute__((aligned(4))) = {
    { 0x06, 0x22, 0x00, 0x01, 0x00, 0x00, 0x88, 0x21, 0x02, 0x11, 0x10, 0x2A }
};
#endif
