#include "Common/level_actor.h"
#include "Engine/Unicol/Collide/ccollision_testoffsetpolygon.h"
#include "Polycol/polycol_tracegeometry.h"
#include "Polycol/cpolycollision_traceceilingtriangle.h"
#include "Engine/scene_drawopaqueactors.h"
#include "Sched/sky_postscreenmessage.h"
#include "Collide/ccollision_testsegmentdisk.h"
#include "Engine/Unicol/collide.h"

/* CCOLLISION_TRACEACTORMOTION.CPP */

/**
 * Advances a moving object's end point and velocity by one frame of gravity and air drag.
 *
 * @behavior Does nothing unless orientationActive is set and the scaled frame time is non-zero. Drag is the
 *    surface AirFriction scaled and capped by a maximum over the frame time; gravity applies only when candidateIndex
 *    is non-zero. The end point moves by the velocity plus half a step of acceleration, then the velocity
 *    (orientation) gains the acceleration.
 * @param motion Moving object; surface MUST be valid.
 */
void CCollision_IntegrateGravityAndDrag(ActorMotion *motion) {
    CVector3 acceleration;
    f32 limit;
    f32 drag;
    f32 gravity;
    f32 dt;
    f32 halfDt;
    CCollisionInfo2_t *surface;

    if (motion->orientationActive != 0) {
        dt = g_frameElapsedTime * g_collisionMotionTimeScale;
        surface = motion->surface;
        if (dt != 0.0f) {
            drag = surface->AirFriction;
            drag *= g_collisionMotionDragScale;
            limit = g_collisionMotionMaximumDrag / dt;
            if (!(drag <= limit)) {
                drag = limit;
            }
            gravity = 0.0f;
            if (motion->candidateIndex != 0) {
                gravity = surface->GravityAcceleration;
            }
            if (drag == 0.0f) {
                acceleration.x = 0.0f;
                acceleration.y = gravity;
                acceleration.z = 0.0f;
            } else {
                acceleration.x = -motion->orientation.x * drag;
                acceleration.y = -motion->orientation.y * drag + gravity;
                acceleration.z = -motion->orientation.z * drag;
            }
            halfDt = dt * g_collisionMotionHalfStepScale;
            motion->end.x += (motion->orientation.x + acceleration.x * halfDt) * dt;
            motion->end.y += (motion->orientation.y + acceleration.y * halfDt) * dt;
            motion->end.z += (motion->orientation.z + acceleration.z * halfDt) * dt;
            motion->orientation.x += acceleration.x * dt;
            motion->orientation.y += acceleration.y * dt;
            motion->orientation.z += acceleration.z * dt;
        }
    }
}

/**
 * Sweeps an object from its start to its end point and records the nearest contact.
 *
 * @behavior Resets the contact state and computes velocity, distance, a retreat-length direction and the sweep
 *    bounds. The surface flags select the tests: 0x200000 interactive actors, and for a non-zero distance 0x10000
 *    entity contacts, 0x4000 world elements and 0x80000 the ceiling triangle. Returns at once for a zero distance
 *    when actorFlags is 0.
 * @param object Moving object with start, end and surface set.
 * @return Non-zero when a contact was recorded in collisionState, otherwise 0.
 */
s32 CCollision_TraceActorMotion(ActorMotion *object) {
    u32 *flags = &object->surface->dwFlags;
    f32 magnitude;
    f32 minimumX;
    f32 maximumX;
    f32 minimumY;
    f32 maximumY;
    f32 minimumZ;
    f32 maximumZ;

    CPlane_ResetContact(&object->collisionState);
    Graphu64_SubtractVectors(&object->velocity,
        &object->end,
        &object->start);
    magnitude = Gu_Sqrtf(
        (object->velocity.x * object->velocity.x) +
        (object->velocity.y * object->velocity.y) +
        (object->velocity.z * object->velocity.z));
    object->distance = magnitude;
    if ((magnitude == 0.0f) && (object->actorFlags == 0)) {
        return 0;
    }

    if (object->distance != 0.0f) {
        Graphu64_ScaleVector(&object->direction,
            &object->velocity,
            g_collisionMotionRetreatDistance / object->distance);
    } else {
        object->direction = object->velocity;
    }

    minimumX = object->end.x;
    if (!(minimumX <= object->start.x)) {
        minimumX = object->start.x;
    }
    object->boundsMin.x = minimumX;
    maximumX = object->end.x;
    if (!(object->start.x <= maximumX)) {
        maximumX = object->start.x;
    }
    object->boundsMax.x = maximumX;

    minimumY = object->end.y;
    if (!(minimumY <= object->start.y)) {
        minimumY = object->start.y;
    }
    object->boundsMin.y = minimumY;
    maximumY = object->end.y;
    if (!(object->start.y <= maximumY)) {
        maximumY = object->start.y;
    }
    object->boundsMax.y = maximumY;

    minimumZ = object->end.z;
    if (!(minimumZ <= object->start.z)) {
        minimumZ = object->start.z;
    }
    object->boundsMin.z = minimumZ;
    maximumZ = object->end.z;
    if (!(object->start.z <= maximumZ)) {
        maximumZ = object->start.z;
    }
    object->boundsMax.z = maximumZ;

    object->horizontalBounds[0] = object->boundsMin.x;
    object->horizontalBounds[2] = object->boundsMax.x;
    object->horizontalBounds[3] = object->boundsMax.z;
    object->horizontalBounds[1] = object->boundsMin.z;

    if (*flags & 0x200000) {
        CInstanceCollision_TraceInteractiveActors(object);
    }
    if (object->distance != 0.0f) {
        if (*flags & 0x10000) {
            InstCol_ProcessEntityContacts(object);
        }
        if (*flags & 0x4000) {
            CPolyCollision_TraceWorldElements(object);
        }
        if (*flags & 0x80000) {
            CPolyCollision_TraceCeilingTriangle(object);
        }
    }
    return object->collisionState != 0;
}

/* CCOLLISION_INTERSECTSEGMENTBOX.CPP */

/**
 * Resolves the recorded contact into the next position and velocity of a moving object.
 *
 * @behavior Without a contact does nothing. Otherwise normalizes the normal and retreats the contact point along
 *    the sweep, steps up low ledges when grounded in contact state 3, counts down the horizontal or vertical bounce
 *    ticks (zeroing that velocity when spent), then by mode stops, slides, bounces, blends or passes through,
 *    updating position and projectedOrientation. Pass-through may toggle flags 0x1000 or 0x4000.
 * @param actorStorage ActorMotion that CCollision_TraceActorMotion filled.
 * @return 1 when the caller should trace again from the new position (a step up or a continuing response), 0 when
 *    there was no contact or the object stopped.
 * @note Mode 6 becomes 2 (slide) when grounded and 3 (bounce) otherwise; a weak slow bounce becomes 1 (stop) or 2.
 */
s32 CCollision_ApplyMotionResponse(void *actorStorage) {
    ActorMotion *a = actorStorage;
    CVector3 remaining;
    CVector3 slide;
    CVector3 bounce;
    CVector3 reflection;
    CVector3 projected;
    CVector3 gravity;
    CVector3 rotation;
    CCollisionInfo2_t *settings;
    CVector3 *delta;
    f32 step, highest, d, scale, damping, fraction;
    s32 i, active, type, timer;
    settings=a->surface;
    if (a->collisionState!=0) {
        Graphu64_NormalizeVec3(&a->normal.x);
        step=k_collisionRetreatStepBase_de*g_collisionRetreatStepScale;
        a->position=a->end;
        a->projectedOrientation=a->orientation;
        if (step<=a->distance && a->mode!=7) {
            f32 adjusted=a->blend-step/a->distance;
            a->blend=adjusted;
            Graphu64_InterpolateVector(&a->interpolated,adjusted,&a->start,&a->end);
        }
        if(a->grounded!=0 && a->collisionState==3) {
            highest=a->contacts[0].y;
            i=1;
            while(i<a->contactCount) { f32 point=a->contacts[i].y; if(!(highest<=point)) point=highest; highest=point; i++; }
            d=highest-a->start.y;
            if(0.0f<d && d<=g_collisionMaximumStepHeight) {
                a->interpolated=a->start; a->position=a->end; a->projectedOrientation=a->orientation;
                a->blend=0.0f;
                d+=g_collisionStepHeightClearance;
                a->interpolated.y+=d;
                a->position.y+=d;
                return 1;
            }
        }
        type=a->mode;
        if(type==6) { if(a->grounded==0)a->mode=3;else a->mode=2; }
        type=a->mode;
        if(type==3 && settings->BounceReturnEnergy<g_collisionMinimumBounceEnergy && a->distance<g_collisionMinimumBounceDistance) {
            s32 response=1;
            if(!(a->velocity.x*a->velocity.x+a->velocity.z*a->velocity.z<g_collisionMinimumSlideSpeedSquared))response=2;
            a->mode=response;
        }
        type=a->collisionState;
        if(type>=3)goto planar;
        if(type<=0)goto planar;
        {
            timer=a->verticalTicks;
            if(timer!=0){a->verticalTicks=timer-1;goto vertical;}
            goto zero_vertical;
        }
        planar:
        timer=a->horizontalTicks;
        if(timer!=0)a->horizontalTicks=timer-1;
        vertical:
        if(a->verticalTicks==0){
            zero_vertical:
            a->velocity.y=0.0f;
        }
        if(a->horizontalTicks==0){a->velocity.x=a->velocity.z=0.0f;} timer=a->horizontalTicks; active=0; if(timer!=0 || a->verticalTicks!=0)active=1;
        switch(a->mode) {
        case 7:
            if(a->orientationActive!=0)a->projectedOrientation=a->orientation;
            if(active!=0)a->position=a->end;
            if(a->transitionActive!=0) {
                if(a->collisionState==5){a->flags^=0x1000;CCollision_UpdateMaterialFlags(a,&a->collisionState);}
                if(a->collisionState==6){a->flags^=0x4000;CCollision_UpdateMaterialFlags(a,&a->collisionState);}
            }
            return 1;
        case 1: case 8:
            if(a->orientationActive!=0){a->projectedOrientation.x=0.0f;a->projectedOrientation.y=0.0f;a->projectedOrientation.z=0.0f;}
            if(active!=0)a->position=a->interpolated;
            return 0;
        case 3: {
                f32 remainingFraction;
                if(a->orientationActive!=0) {
                    Graphu64_ReflectVector(&rotation,&a->orientation,&a->normal,settings->BounceReturnEnergy);
                    a->projectedOrientation=rotation;
                    damping=a->damping;
                    Graphu64_ScaleVector(&a->projectedOrientation,&a->projectedOrientation,g_collisionBounceOrientationDampingBase-damping);
                }
                if(active==0)return 1;
                remainingFraction=a->blend;
                scale=g_collisionBounceRemainingFractionBase;
                remainingFraction=scale-remainingFraction;
                Graphu64_ScaleVector(&remaining,&a->velocity,remainingFraction);
                delta=&slide;
                Graphu64_ReflectVector(delta,&remaining,&a->normal,settings->BounceReturnEnergy);
                Graphu64_ScaleVector(delta,delta,scale-a->damping);
                Graphu64_AddVec3(&a->position,&a->interpolated,delta);
                return 1;
            }
        case 2: {
                f32 remainingFraction;
                if(a->orientationActive!=0) {
                    Graphu64_ProjectVectorOntoPlane(&rotation,&a->orientation,&a->normal);
                    a->projectedOrientation=rotation;
                    damping=a->damping;
                    Graphu64_ScaleVector(&a->projectedOrientation,&a->projectedOrientation,g_collisionSlideOrientationDampingBase-damping);
                }
                if(active==0)return 1;
                remainingFraction=a->blend;
                scale=g_collisionSlideRemainingFractionBase;
                remainingFraction=scale-remainingFraction;
                Graphu64_ScaleVector(&remaining,&a->velocity,remainingFraction);
                Graphu64_ProjectVectorOntoPlane(&bounce,&remaining,&a->normal);
                Graphu64_ScaleVector(&bounce,&bounce,scale-a->damping);
                Graphu64_AddVec3(&a->position,&a->interpolated,&bounce);
                Graphu64_ScaleVector(&gravity,&a->normal,k_collisionSurfaceOffsetScales[0]*g_collisionSurfaceGravityScale);
                Graphu64_AddVec3(&a->position,&a->position,&gravity);
                return 1;

            }
        case 4:
            if(a->orientationActive!=0) {rotation=Graphu64_ProjectVectorPreservingLength(&a->orientation,&a->normal);a->projectedOrientation=rotation;}
            if(active==0)return 1;
            fraction=a->blend;
            Graphu64_ScaleVector(&remaining,&a->velocity,g_collisionPreservedSlideFractionBase-fraction);
            bounce=Graphu64_ProjectVectorPreservingLength(&remaining,&a->normal);
            Graphu64_AddVec3(&a->position,&a->interpolated,&bounce);
            Graphu64_ScaleVector(&gravity,&a->normal,k_collisionSurfaceOffsetScales[0]*g_collisionSurfaceGravityScale);
            Graphu64_AddVec3(&a->position,&a->position,&gravity);
            return 1;

        case 5: {
                f32 remainingFraction;
                if(a->orientationActive!=0) {
                    Graphu64_ProjectVectorOntoPlane(&reflection,&a->orientation,&a->normal);
                    projected=Graphu64_ProjectVectorPreservingLength(&a->orientation,&a->normal);
                    Graphu64_InterpolateVector(&a->projectedOrientation,0.25f,&reflection,&projected);
                    damping=a->damping;
                    Graphu64_ScaleVector(&a->projectedOrientation,&a->projectedOrientation,g_collisionBlendedSlideDampingBase-damping);
                }
                if(active==0)return 1;
                remainingFraction=a->blend;
                scale=g_collisionBlendedSlideFractionBase;
                remainingFraction=scale-remainingFraction;
                Graphu64_ScaleVector(&remaining,&a->velocity,remainingFraction);
                Graphu64_ProjectVectorOntoPlane(&reflection,&remaining,&a->normal);
                projected=Graphu64_ProjectVectorPreservingLength(&remaining,&a->normal);
                Graphu64_InterpolateVector(&bounce,0.25f,&reflection,&projected);
                Graphu64_ScaleVector(&bounce,&bounce,scale-a->damping);
                Graphu64_AddVec3(&a->position,&a->interpolated,&bounce);
                Graphu64_ScaleVector(&gravity,&a->normal,k_collisionSurfaceOffsetScales[0]*g_collisionSurfaceGravityScale);
                Graphu64_AddVec3(&a->position,&a->position,&gravity);
                return 1;

            }
        case 6: default: return 0;
        }
    }
    return 0;
}

/**
 * Finds where a ray segment meets an axis-aligned box.
 *
 * @behavior A start inside the box gives parameter 0. Otherwise each axis on which start and end differ yields the
 *    parameter of the face it approaches, and the first one below the nearest hit fraction whose point lies within the other two
 *    extents is returned.
 * @param ray Ray with start, end, velocity (end minus start) and the current nearest fraction.
 * @param box Box to test.
 * @param out Receives the parameter of the hit; unwritten on a miss.
 * @return 1 when hit, otherwise 0.
 * @bug Negative parameters are not rejected, so a face behind the start can be reported as a hit.
 */
s32 CCollision_IntersectSegmentBox(Ray *ray, Box *box, f32 *out) {
    CVector3 hit;
    CVector3 *start;
    CVector3 *end;
    f32 t;

    start = &ray->motion.start;
    end = &ray->motion.end;
    if (box->max.x >= start->x && box->max.y >= start->y && box->max.z >= start->z && box->min.x <= start->x &&
        box->min.y <= start->y && box->min.z <= start->z) {
        *out = 0.0f;
        return 1;
    }
    if (start->x != end->x) {
        if (start->x < end->x) {
            t = (box->min.x - start->x) / (end->x - start->x);
        } else {
            t = (start->x - box->max.x) / (start->x - end->x);
        }
        if (t < ray->motion.blend) {
            hit.y = start->y + t * ray->motion.velocity.y;
            hit.z = start->z + t * ray->motion.velocity.z;
            if (box->min.y <= hit.y && hit.y <= box->max.y && box->min.z <= hit.z && hit.z <= box->max.z) {
                *out = t;
                return 1;
            }
        }
    }
    if (start->y != end->y) {
        if (start->y < end->y) {
            t = (box->min.y - start->y) / (end->y - start->y);
        } else {
            t = (start->y - box->max.y) / (start->y - end->y);
        }
        if (t < ray->motion.blend) {
            hit.x = start->x + t * ray->motion.velocity.x;
            hit.z = start->z + t * ray->motion.velocity.z;
            if (box->min.x <= hit.x && hit.x <= box->max.x && box->min.z <= hit.z && hit.z <= box->max.z) {
                *out = t;
                return 1;
            }
        }
    }
    if (start->z != end->z) {
        if (start->z < end->z) {
            t = (box->min.z - start->z) / (end->z - start->z);
        } else {
            t = (start->z - box->max.z) / (start->z - end->z);
        }
        if (t < ray->motion.blend) {
            hit.x = start->x + t * ray->motion.velocity.x;
            hit.y = start->y + t * ray->motion.velocity.y;
            if (box->min.x <= hit.x && hit.x <= box->max.x && box->min.y <= hit.y && hit.y <= box->max.y) {
                *out = t;
                return 1;
            }
        }
    }
    return 0;
}

/**
 * Finds where a ray segment meets a rectangle in the horizontal x-z plane.
 *
 * @behavior A start inside the rectangle gives parameter 0. Otherwise it tries the x edge facing the start and
 *    then the z edge, returning the first parameter below the nearest hit fraction whose point lies within the other extent.
 * @param ray Ray with start, end, velocity and the current nearest fraction.
 * @param rect Rectangle packed as min x, min z, max x, max z.
 * @param t Receives the parameter of the hit; unwritten on a miss.
 * @return 1 when hit, otherwise 0.
 * @bug Negative parameters are not rejected, so an edge behind the start can be reported as a hit.
 */
s32 CCollision_IntersectSegmentRectangle(Ray *ray, CQuatern *rect, f32 *t) {
    CVector3 *start;
    CVector3 *end;
    f32 a;
    f32 b;
    f32 param;
    CVector3 hit;

    start = &ray->motion.start;
    end = &ray->motion.end;
    if (rect->z >= start->x && rect->w >= start->z && rect->x <= start->x && rect->y <= start->z) {
        *t = 0.0f;
        return 1;
    }
    a = start->x;
    b = end->x;
    if (a != b) {
        if (a < b) {
            param = (rect->x - a) / (b - a);
        } else {
            param = (a - rect->z) / (a - b);
        }
        if (param < ray->motion.blend) {
            hit.z = start->z + param * ray->motion.velocity.z;
            if (rect->y <= hit.z && hit.z <= rect->w) {
                *t = param;
                return 1;
            }
        }
    }
    a = start->z;
    b = end->z;
    if (a == b) {
        return 0;
    }
    if (a < b) {
        param = (rect->y - a) / (b - a);
    } else {
        param = (a - rect->w) / (a - b);
    }
    if (!(param < ray->motion.blend)) {
        return 0;
    }
    hit.x = start->x + param * ray->motion.velocity.x;
    if (rect->x <= hit.x && hit.x <= rect->z) {
        *t = param;
        return 1;
    }
    return 0;
}



/* CCOLLISION_TESTOFFSETPOLYGON.CPP */

/**
 * Decides whether a swept-sphere polygon hit may replace the nearest one.
 *
 * @behavior A hit at or behind the start passes only if the polygon is not kind 7 or type 5 or 6 and lies within
 *    the slack; every hit MUST also be nearer than the current one. Changes nothing.
 * @param ray Sweep with its slack factor and nearest hit.
 * @param poly Candidate hit with its parameter.
 * @return 1 when the hit is acceptable, otherwise 0.
 */
static inline s32 accepts(CapsuleSweep *ray, Polygon *poly) {
    if (poly->t <= 0.0f) {
        if (poly->kind == 7) {
            return 0;
        }
        if ((u32)(poly->type - 5) < 2) {
            return 0;
        }
        if (poly->t * ray->distance < -(g_collisionSlackThreshold * g_collisionSlackThresholdFactors_de[0])) {
            return 0;
        }
    }
    if (poly->t >= ray->nearest.t) {
        return 0;
    }
    return 1;
}

/**
 * Tests a swept sphere against the face of a polygon.
 *
 * @behavior With an offset, shifts the segment by the offset minus the normal times radius; with none the segment
 *    is unshifted. It intersects the segment with the front of the plane, applies the acceptance rules and requires
 *    the point to be near the polygon within radius, then writes the hit on the unshifted ray to poly and, with keep,
 *    copies poly into the nearest hit.
 * @param ray Sweep with start, end and nearest hit.
 * @param offset Additional shift, or null.
 * @param radius Sphere radius.
 * @param poly Polygon to test; its t and hit fields are written.
 * @param keep Non-zero to record the hit as the nearest.
 * @return 1 when hit, otherwise 0.
 */
s32 CCollision_TestOffsetPolygon(CapsuleSweep *ray, CVector3 *offset, f32 radius, Polygon *poly, s32 keep) {
    CVector3 start;
    CVector3 end;
    CVector3 shift;
    CVector3 hit;

    if (offset != 0) {
        Graphu64_ScaleVector(&shift, &poly->normal, -radius);
        Graphu64_AddVec3(&shift, &shift, offset);
    } else {
        shift.x = 0.0f;
        shift.y = 0.0f;
        shift.z = 0.0f;
    }
    Graphu64_AddVec3(&start, &ray->start, &shift);
    Graphu64_AddVec3(&end, &ray->end, &shift);
    if (CCollision_IntersectFrontPlaneFraction(poly, &start, &end, &poly->t) == 0) {
        return 0;
    }
    if (accepts(ray, poly) == 0) {
        return 0;
    }
    Graphu64_InterpolateVector(&hit, poly->t, &start, &end);
    if (Plane_TestPointNearPolygon(poly, &hit, radius) == 0) {
        return 0;
    }
    Graphu64_InterpolateVector(&poly->hit, poly->t, &ray->start, &ray->end);
    if (keep != 0) {
        ray->nearest = *poly;
    }
    return 1;
}

/* CCOLLISION_TESTRAYCYLINDER.CPP */

/**
 * Decides whether a cylinder hit may replace the nearest one.
 *
 * @behavior A hit at or behind the start passes only if the polygon is not kind 7 or type 5 or 6 and lies within
 *    the slack; every hit MUST also be nearer than the current one. Changes nothing.
 * @param ray Ray with its slack factor and nearest hit.
 * @param poly Candidate hit with its parameter.
 * @return 1 when the hit is acceptable, otherwise 0.
 */
static inline s32 accepts_ccollision_testraycylinder(RayCCollisionTestRayCylinder *ray, PolygonCCollisionTestRayCylinder *poly) {
    if (poly->t <= 0.0f) {
        if (poly->kind == 7) {
            return 0;
        }
        if ((u32)(poly->type - 5) < 2) {
            return 0;
        }
        if (poly->t * ray->distance < -(g_collisionSlackThreshold * g_collisionSlackThresholdFactors_de[2])) {
            return 0;
        }
    }
    if (poly->t >= ray->nearest.t) {
        return 0;
    }
    return 1;
}

/**
 * Tests a ray against a vertical cylinder.
 *
 * @behavior Rejects a center behind the ray, a ray with no horizontal direction and a pass outside the radius. It
 *    writes the entry parameter and hit point into poly, applies the acceptance rules and, with clip, rejects hits
 *    above top or below bottom. With keep it records a horizontal, unnormalized normal away from the axis and copies
 *    poly into the nearest hit.
 * @param ray Ray to test.
 * @param center Point on the cylinder axis; only x and z are read.
 * @param radius Cylinder radius.
 * @param top Upper height, used when clip is set.
 * @param bottom Lower height, used when clip is set.
 * @param clip Non-zero to limit hits to the top and bottom.
 * @param poly Contact record that receives the hit; written even on some misses.
 * @param keep Non-zero to record the hit as the nearest.
 * @return 1 when hit, otherwise 0.
 */
s32 CCollision_TestRayCylinder(RayCCollisionTestRayCylinder *ray, CVector3 *center, f32 radius, f32 top, f32 bottom, s32 clip, PolygonCCollisionTestRayCylinder *poly, s32 keep) {
    CVector3 delta;
    CVector3 dir;
    CVector3 perp;
    f32 len;
    f32 inv;
    f32 along;
    f32 disc;

    delta.x = center->x - ray->start.x;
    delta.z = center->z - ray->start.z;
    if (delta.x * ray->velocity.x + delta.z * ray->velocity.z < 0.0f) {
        return 0;
    }
    len = Gu_Sqrtf(ray->velocity.x * ray->velocity.x + ray->velocity.z * ray->velocity.z);
    if (len == 0.0f) {
        return 0;
    }
    inv = g_collisionSlackThresholdFactors_de[1] / len;
    dir.x = ray->velocity.x * inv;
    dir.z = ray->velocity.z * inv;
    along = delta.x * dir.x + delta.z * dir.z;
    perp.x = delta.x - dir.x * along;
    perp.z = delta.z - dir.z * along;
    disc = radius * radius - (perp.x * perp.x + perp.z * perp.z);
    if (!(disc > 0.0f)) {
        return 0;
    }
    poly->t = (along - Gu_Sqrtf(disc)) * inv;
    if (accepts_ccollision_testraycylinder(ray, poly) != 0) {
        Graphu64_InterpolateVector(&poly->hit, poly->t, &ray->start, &ray->end);
        if (clip != 0 && (poly->hit.y > top || poly->hit.y < bottom)) {
            return 0;
        }
        if (keep != 0) {
            poly->vertexCount = 1;
            poly->vertices[0] = poly->hit;
            poly->normal.x = poly->vertices[0].x - center->x;
            poly->normal.y = 0.0f;
            poly->normal.z = poly->vertices[0].z - center->z;
            ray->nearest = *poly;
        }
        return 1;
    }
    return 0;
}

/**
 * Publishes the contact of a finished trace into the current collision result.
 *
 * @behavior By contact type, types 1-4, 7 and 8 record the contacted instance, its value and point (type 8 also a
 *    block and value), type 5 records the secondary instance value and type 9 the third instance slot; type 6 and
 *    others record none. It then always stores the contact vectors, type and contact value through
 *    g_collisionCurrentActor.
 * @param contactInput Trace state holding the contact.
 * @hazard Types 7, 8 and 9 read the contacted instance without a null check.
 */
void CCollision_StoreContactResult(Input *contactInput) {
    {
        s32 type = contactInput->motion.collisionState;
        s32 sw_type_value = type - 1;
        if ((unsigned int)sw_type_value > 8) {
            goto sw_type_default;
        }
        switch (sw_type_value) {
        case 0: goto sw_type_1;
        case 1: goto sw_type_1;
        case 2: goto sw_type_1;
        case 3: goto sw_type_1;
        case 4: goto sw_type_2;
        case 5: goto sw_type_6;
        case 6: goto sw_type_3;
        case 7: goto sw_type_4;
        case 8: goto sw_type_5;
        }
    }
    do {
        sw_type_1:
        g_collisionCurrentActor->instance0 = contactInput->motion.specialCandidate;
        if (contactInput->motion.specialCandidate != 0) {
            g_collisionCurrentActor->instanceValue4 = contactInput->motion.specialCandidate->model;
        } else {
            g_collisionCurrentActor->instanceValue4 = 0;
        }
        g_collisionCurrentActor->vec8 = contactInput->motion.interpolated;
        g_collisionCurrentActor->value = -1;
        break;
        sw_type_2:
        if (contactInput->motion.specialCandidate != 0) {
            g_collisionCurrentActor->instanceValueC4 = contactInput->motion.specialCandidate->model;
        } else {
            g_collisionCurrentActor->instanceValueC4 = 0;
        }
        g_collisionCurrentActor->vecC8 = contactInput->motion.interpolated;
        g_collisionCurrentActor->contactAuxValue = contactInput->motion.material;
        break;
        sw_type_3:
        g_collisionCurrentActor->instance0 = contactInput->motion.specialCandidate;
        g_collisionCurrentActor->instanceValue4 = contactInput->motion.specialCandidate->model;
        g_collisionCurrentActor->vec8 = contactInput->motion.interpolated;
        g_collisionCurrentActor->value = -1;
        break;
        sw_type_4:
        g_collisionCurrentActor->instance0 = contactInput->motion.specialCandidate;
        g_collisionCurrentActor->instanceValue4 = contactInput->motion.specialCandidate->model;
        g_collisionCurrentActor->vec8 = contactInput->motion.interpolated;
        g_collisionCurrentActor->value = contactInput->motion.contactIndex;
        g_collisionCurrentActor->block18 = contactInput->motion.contactPart;
        break;
        sw_type_5:
        g_collisionCurrentActor->instance88 = contactInput->motion.specialCandidate;
        g_collisionCurrentActor->instanceValue8C = contactInput->motion.specialCandidate->model;
        g_collisionCurrentActor->vec90 = contactInput->motion.interpolated;
        break;
        sw_type_6:
        sw_type_7:
        sw_type_8:
        sw_type_9:
        break;

        sw_type_default:;
    } while (0);
    g_collisionCurrentActor->vecF0 = contactInput->motion.normal;
    g_collisionCurrentActor->vecE4 = contactInput->motion.interpolated;
    g_collisionCurrentActor->typeFC = contactInput->motion.collisionState;
    g_collisionCurrentActor->contactValue = contactInput->motion.contactFlags;
}

/**
 * Sets the sweep extents of a moving object from an actor's dimensions.
 *
 * @behavior Stores low, count, high and extra in consecutive extent fields and, as the last extent, the larger of
 *    low and high plus g_collisionCylinderRangeMargin.
 * @param range ActorMotion viewed as a sweep range.
 * @param low Actor reach.
 * @param count Raw word stored in the radius field; callers pass the actor radius as a float.
 * @param high Actor height.
 * @param extra Base offset, stored as the bottom extent.
 * @hazard The declaration callers see types the third argument as f32 while this definition takes s32; only the
 *    raw bits make the stored radius correct.
 */
void CCollision_SetSweepRange(struct Range *range, f32 low, s32 count, f32 high, f32 extra) {
    f32 larger;

    range->count = count;
    range->low = low;
    range->high = high;
    range->extra = extra;
    larger = high;
    if (!(low <= high)) {
        larger = low;
    }
    range->limit = larger + g_collisionCylinderRangeMargin;
}

/**
 * Gives a moving object the same sweep extent in every direction.
 *
 * @behavior Sets bottom to 0 and the reach, radius, height and last extents to extent.
 * @param actorMotion Moving object.
 * @param extent Extent in world units.
 */
void CCollision_SetUniformSweepExtent(void *actorMotion, float extent) {
    ActorMotion *motion = actorMotion;
    motion->bottom = 0.0f;
    motion->sweepExtentFirst = extent;
    motion->radius = extent;
    motion->height = extent;
    motion->sweepExtentLast = extent;
}

/* CCOLLISION_TESTSEGMENTPOLYGON.CPP */

struct Polygon;

/**
 * Decides whether a segment polygon hit may replace the nearest one.
 *
 * @behavior A hit at or behind the start passes only if the polygon is not kind 7 or type 5 or 6 and lies within
 *    the slack; every hit MUST also be nearer than the current one. Changes nothing.
 * @param ray Sweep with its slack factor and nearest hit.
 * @param poly Candidate hit with its parameter.
 * @return 1 when the hit is acceptable, otherwise 0.
 */
static inline s32 accepts_ccollision_testsegmentpolygon(CapsuleSweep *ray, PolygonCCollisionTestSegmentPolygon *poly) {
    if (poly->t <= 0.0f) {
        if (poly->kind == 7) {
            return 0;
        }
        if ((u32)(poly->type - 5) < 2) {
            return 0;
        }
        if (poly->t * ray->distance < -(g_collisionSlackThreshold * g_collisionSegmentPolygonSlackFactor)) {
            return 0;
        }
    }
    if (poly->t >= ray->nearest.t) {
        return 0;
    }
    return 1;
}

struct Query;

/**
 * Makes a motion segment follow a ground surface and applies ground friction to its velocity.
 *
 * @behavior Samples the surface height at the start and end, raises the end height by an offset, then shortens the
 *    horizontal step so the new slope length matches the flat length and sets the end height on that line. Scales the
 *    velocity by 1 - GroundFriction (0 when friction exceeds 1). A zero length only sets the end height and skips
 *    friction.
 * @param segment ActorMotion viewed as a segment; its end point and velocity are modified.
 * @param query Surface hit with the ground point and normal.
 */
void CCollision_ProjectSegmentOntoSurface(CollisionSegmentSurface *segment, struct Query *query) {
    f32 start;
    f32 span;
    f32 flat;
    f32 total;
    f32 dx;
    f32 dy;
    f32 share;
    f32 limit;
    f32 nx;
    void *target;
    f32 fade;
    void *node;

    start = CCollision_GetSurfaceHeight(query, segment->motion.start.x, segment->motion.start.z);
    span = (CCollision_GetSurfaceHeight(query, segment->motion.end.x, segment->motion.end.z) + (k_collisionSurfaceOffsetScales[1] * 10.24f)) - start;
    dx = segment->motion.end.x - segment->motion.start.x;
    dy = segment->motion.end.z - segment->motion.start.z;
    flat = (dx * dx) + (dy * dy);
    total = flat + (span * span);
    if (total == 0.0f) {
        segment->motion.end.y = start;
        return;
    }
    share = Gu_Sqrtf(flat / total);
    node = &segment->motion.orientation;
    nx = segment->motion.start.x + (share * (segment->motion.end.x - segment->motion.start.x));
    segment->motion.end.y = start + (share * span);
    segment->motion.end.x = nx;
    segment->motion.end.z = segment->motion.start.z + (share * (segment->motion.end.z - segment->motion.start.z));
    limit = segment->motion.surface->GroundFriction;
    target = node;
    if (1.0f < limit) {
        fade = 0.0f;
    } else {
        fade = 1.0f - limit;
    }
    Graphu64_ScaleVector(target, node, fade);
}

/**
 * Forgets the stored contact normal of a trace state.
 *
 * @behavior Forwards to CCollision_ClearContactNormal.
 * @param contactInput Trace state.
 */
void CCollision_ResetContactNormal(void *contactInput) {
    CCollision_ClearContactNormal(contactInput);
}

/**
 * Zeroes the stored contact normal of a trace state.
 *
 * @behavior Sets the three rememberedNormal components to 0.
 * @param contactStorage Trace state.
 */
void CCollision_ClearContactNormal(void *contactStorage) {
    struct Input *input = contactStorage;
    input->motion.rememberedNormal.x = 0.0f;
    input->motion.rememberedNormal.y = 0.0f;
    input->motion.rememberedNormal.z = 0.0f;
}

/**
 * Tests whether a polygon faces exactly the same way as the stored contact.
 *
 * @behavior Compares the three normal components for exact equality. Changes nothing.
 * @param input Trace state with the stored contact normal.
 * @param polygon Polygon to compare.
 * @return 1 when all components are equal, otherwise 0.
 */
s32 CCollision_HasMatchingNormal(struct Input *input, PolygonCCollisionTestSegmentPolygon *polygon) {
    s32 same;

    same = 0;
    if ((input->motion.rememberedNormal.x == polygon->normal.x) &&
        (input->motion.rememberedNormal.y == polygon->normal.y) &&
        (input->motion.rememberedNormal.z == polygon->normal.z)) {
        same = 1;
    }
    return same;
}

/**
 * Remembers a polygon's normal as the contact normal.
 *
 * @behavior Copies the normal into the trace state's rememberedNormal.
 * @param contactStorage Trace state.
 * @param polygonStorage Polygon record.
 */
void CCollision_CopyPolygonNormal(void *contactStorage, void *polygonStorage) {
    struct Polygon *polygon = polygonStorage;
    struct Input *contact = contactStorage;
    contact->motion.rememberedNormal = polygon->normal;
}

/**
 * Tests a segment against the front face of a polygon.
 *
 * @behavior Intersects the segment with the plane, applies the acceptance rules, interpolates the hit point into
 *    poly and requires it to lie inside the polygon. With keep, copies poly into the nearest hit.
 * @param ray Sweep with start, end and nearest hit.
 * @param poly Polygon to test; its t and hit fields are written.
 * @param keep Non-zero to record the hit.
 * @return 1 when hit, otherwise 0.
 */
s32 CCollision_TestSegmentPolygon(CapsuleSweep *ray, PolygonCCollisionTestSegmentPolygon *poly, s32 keep) {
    if (CCollision_IntersectFrontPlaneFraction(poly, &ray->start, &ray->end, &poly->t) == 0) {
        return 0;
    }
    if (accepts_ccollision_testsegmentpolygon(ray, poly) == 0) {
        return 0;
    }
    Graphu64_InterpolateVector(&poly->hit, poly->t, &ray->start, &ray->end);
    if (CCollision_IsPointInsidePolygon(poly, &poly->hit) == 0) {
        return 0;
    }
    if (keep != 0) {
        ray->nearest = *poly;
    }
    return 1;
}

/* CCOLLISION_TESTSEGMENTDISK.CPP */

/**
 * Decides whether a disk hit may replace the nearest one.
 *
 * @behavior A hit at or behind the start passes only if the polygon is not kind 7 or type 5 or 6 and lies within
 *    the slack; every hit MUST also be nearer than the current one. Changes nothing.
 * @param ray Sweep with its slack factor and nearest hit.
 * @param poly Candidate hit with its parameter.
 * @return 1 when the hit is acceptable, otherwise 0.
 */
static inline s32 accepts_ccollision_testsegmentdisk(CapsuleSweep *ray, PolygonCCollisionTestSegmentPolygon *poly) {
    if (poly->t <= 0.0f) {
        if (poly->kind == 7) {
            return 0;
        }
        if ((u32)(poly->type - 5) < 2) {
            return 0;
        }
        if (poly->t * ray->distance < -(g_collisionSlackThreshold * g_collisionSegmentDiskSlackFactor)) {
            return 0;
        }
    }
    if (poly->t >= ray->nearest.t) {
        return 0;
    }
    return 1;
}

/**
 * Tests a segment against a horizontal disk lying on a plane.
 *
 * @behavior Intersects the segment with the front of poly's plane, applies the acceptance rules and requires the
 *    hit to be within radius of point in x and z. With keep, copies poly into the nearest hit.
 * @param ray Sweep with start, end and nearest hit.
 * @param poly Polygon record that holds the plane; its t and hit fields are written.
 * @param point Disk center.
 * @param radius Disk radius.
 * @param keep Non-zero to record the hit.
 * @return 1 when hit, otherwise 0.
 */
s32 CCollision_TestSegmentDisk(CapsuleSweep *ray, PolygonCCollisionTestSegmentPolygon *poly, CVector3 *point, f32 radius, s32 keep) {
    if (CCollision_IntersectFrontPlaneFraction(poly, &ray->start, &ray->end, &poly->t) == 0) {
        return 0;
    }
    if (accepts_ccollision_testsegmentdisk(ray, poly) == 0) {
        return 0;
    }
    Graphu64_InterpolateVector(&poly->hit, poly->t, &ray->start, &ray->end);
    if (CCollision_IsPointInsideDisk(poly, point, radius, &poly->hit) == 0) {
        return 0;
    }
    if (keep != 0) {
        ray->nearest = *poly;
    }
    return 1;
}

/**
 * Empties the contact fields of the current collision result.
 *
 * @behavior Zeroes instance0, instance88, contactFlags9C, contactFlagsB0, instanceValueC4, typeFC and contactValue
 *    through g_collisionCurrentActor.
 * @param collisionWork Not read.
 */
void CCollision_ClearResultFlags(void *collisionWork)
{
  g_collisionCurrentActor->contactValue = (g_collisionCurrentActor->typeFC = (g_collisionCurrentActor->instanceValueC4 = (g_collisionCurrentActor->contactFlagsB0 = (g_collisionCurrentActor->contactFlags9C = (s32)(g_collisionCurrentActor->instance88 = (g_collisionCurrentActor->instance0 = 0))))));
}

/**
 * Records which special surface class a contact hit.
 *
 * @behavior Clears motion flags 0xE00, then sets 0x200 for contact flag 0x20000000, else 0x400 for 0x40000000,
 *    else 0x800 when the sign bit is set.
 * @param motion Moving object.
 * @param contact Contact result whose flags are read.
 */
void CCollision_UpdateSurfaceResponseFlags(ActorMotion *motion, MotionContactResult *contact) {
    s32 contactFlags;
    s32 clearedFlags;

    clearedFlags = motion->flags & ~0xE00;
    motion->flags = clearedFlags;
    contactFlags = contact->flags;
    if (contactFlags & 0x20000000) {
        motion->flags = clearedFlags | 0x200;
        return;
    }
    if (contactFlags & 0x40000000) {
        motion->flags = clearedFlags | 0x400;
        return;
    }
    if (contactFlags < 0) {
        motion->flags = clearedFlags | 0x800;
    }
}

/**
 * Updates a moving object's material state from a contact material.
 *
 * @behavior Clears flag 0x2000 when 0x1000 is set and always clears 0x38000. When any of flags 0x7000 is set,
 *    material 8 sets 0x10000 and material 7 sets 0x8000.
 * @param motion Moving object.
 * @param contact Contact record whose material is read.
 */
void CCollision_UpdateMaterialFlags(ActorMotion *motion, MotionContactResult *contact) {
    s32 material;
    s32 currentMotionFlags;
    s32 flags;
    s32 baseMotionFlags;

    flags = motion->flags;
    if (flags & 0x1000) {
        motion->flags = flags & ~0x2000;
    }
    currentMotionFlags = motion->flags;
    baseMotionFlags = currentMotionFlags & 0xFFFC7FFF;
    motion->flags = baseMotionFlags;
    if (currentMotionFlags & 0x7000) {
        material = contact->material;
        switch (material) {
        case 8:
            motion->flags = baseMotionFlags | 0x10000;
            return;
        case 7:
            motion->flags = baseMotionFlags | 0x8000;
            break;
        }
    }
}

/**
 * Updates a moving object's material state from a model surface.
 *
 * @behavior Clears flag 0x2000 when 0x1000 is set and clears 0x38000. When any of flags 0x7000 is set and the
 *    model record exists, collision flag 0x400000 sets 0x8000, otherwise material flag 0x80 sets 0x10000.
 * @param motionStorage Collision move frame holding the motion flags.
 * @param surfaceKey Model index pointer passed to Scene_GetModelRecordByIndexPointer.
 */
void CCollision_UpdateModelSurfaceFlags(void *motionStorage, u16 *surfaceKey)
{
    char *o = (char *) motionStorage;
    s32 initialMotionFlags;
    s32 currentMotionFlags;
    s32 updatedMotionFlags;
    void *surfaceRecord;
    initialMotionFlags = ((Shared_CollisionMoveFrame *)o)->motionFlags;
    if (initialMotionFlags & 0x1000)
    {
        ((Shared_CollisionMoveFrame *)o)->motionFlags = initialMotionFlags & (~0x2000);
    }
    currentMotionFlags = ((Shared_CollisionMoveFrame *)o)->motionFlags;
    ((Shared_CollisionMoveFrame *)o)->motionFlags = currentMotionFlags & 0xFFFC7FFF;
    if (currentMotionFlags & 0x7000)
    {
        surfaceRecord = Scene_GetModelRecordByIndexPointer(&g_world, surfaceKey);
        if (surfaceRecord != 0)
        {
            if ((((ModelBlend *)surfaceRecord)->collisionFlags) & 0x400000)
            {
                ;
                ((Shared_CollisionMoveFrame *)o)->motionFlags = (((Shared_CollisionMoveFrame *)o)->motionFlags) | 0x8000;
            }
            else
            if ((((ModelBlend *)surfaceRecord)->materialFlags) & 0x80)
            {
                updatedMotionFlags = (((Shared_CollisionMoveFrame *)o)->motionFlags) | 0x10000;
                ((Shared_CollisionMoveFrame *)o)->motionFlags = updatedMotionFlags;
            }
        }
    }
}

/**
 * Tests whether a box contact would beat the nearest one.
 *
 * @behavior A contact at or behind the start is rejected when it is kind 7, type 5 or 6 or beyond the slack.
 *    Otherwise compares its parameter with the nearest. Changes nothing.
 * @param ray Ray with its slack factor and nearest hit.
 * @param polygon Candidate contact.
 * @return 1 when it is nearer than the nearest hit, otherwise 0.
 */
s32 CCollision_IsNearerContact(BoxContactRay *ray, BoxContactPolygon *polygon) {
    f32 hitT;
    s32 isNearer;

    hitT = polygon->t;
    if (hitT <= 0.0f) {
        if (polygon->kind == 7) {
            return 0;
        }
        if ((u32) (polygon->type - 5) < 2) {
            return 0;
        }
        if ((hitT * ray->slack) < -(g_collisionSlackThreshold * g_collisionContactSlackFactor)) {
            return 0;
        }
    }
    isNearer = 0;
    {
        f32 b = polygon->t;
        if (!(ray->nearest.t <= b)) {
            isNearer = 1;
        }
    }
    return isNearer;
}

/* COLLIDE.CPP */

/**
 * Sets up the collision system for use.
 *
 * @behavior Points g_collisionCurrentActor at g_currentActorInstance and applies g_collisionSetupTableResource.
 */
void CCollision_Initialize(void) {
    g_collisionCurrentActor = &g_currentActorInstance;
    CCollision_ApplySetupTable(g_collisionSetupTableResource);
}

/**
 * Clears the current collision result before a new use.
 *
 * @behavior Zeroes its reserved words and sets the collision counter to -1, through g_collisionCurrentActor.
 */
void CCollision_ResetResult(void) {
    Reusable *record = g_collisionCurrentActor;
    record->reservedWord = 0;
    record->collisionCounter = -1;
    record->reservedWord2 = 0;
    record->reservedWord3 = 0;
    record->reservedWord4 = 0;
    record->reservedWord5 = 0;
    record->reservedWord6 = 0;
}

/**
 * Loads the per-kind collision behaviour settings from a setup table.
 *
 * @behavior For each row until one with a null info pointer, resets the current collision result (counter -1) and
 *    copies flags, the three behaviours, gravity, bounce energy and the ground, air and water friction into the row's
 *    collision info.
 * @param setupTable Rows terminated by a null m_pCollInfo. g_collisionCurrentActor MUST be set.
 */
void CCollision_ApplySetupTable(CCollisionSetup_t *setupTable)
{
    CCollisionSetup_t *setup = setupTable;
    s32 counter = -1;

    if (setup->m_pCollInfo != 0) {
        do {
            CCollisionInfo2_t *info = setup->m_pCollInfo;

            ((Reusable *)g_collisionCurrentActor)->reservedWord = 0;
            ((Reusable *)g_collisionCurrentActor)->collisionCounter = counter;
            ((Reusable *)g_collisionCurrentActor)->reservedWord2 = 0;
            ((Reusable *)g_collisionCurrentActor)->reservedWord3 = 0;
            ((Reusable *)g_collisionCurrentActor)->reservedWord4 = 0;
            ((Reusable *)g_collisionCurrentActor)->reservedWord5 = 0;
            ((Reusable *)g_collisionCurrentActor)->reservedWord6 = 0;

            info->dwFlags = setup->m_dwFlags;
            info->InstanceBehavior = setup->m_InstanceBehavior;
            info->WallBehavior = setup->m_WallBehavior;
            info->GroundBehavior = setup->m_GroundBehavior;
            info->GravityAcceleration = setup->m_GravityAcceleration;
            info->BounceReturnEnergy = setup->m_BounceReturnEnergy;
            info->GroundFriction = setup->m_GroundFriction;
            info->AirFriction = setup->m_AirFriction;
            info->WaterFriction = setup->m_WaterFriction;
            setup += 1;
        } while (setup->m_pCollInfo != 0);
    }
}

/* CCOLLISION_INTEGRATEGRAVITYANDDRAG_DATA.CPP */



/* CCOLLISION_SETSWEEPRANGE_DATA.CPP */



/* CCOLLISION_TESTSEGMENTDISK_DATA.CPP */



/* CCOLLISION_INTERSECTSEGMENTBOX_DATA.CPP */
#if defined(VERSION_DE)
const f32 g_collisionSegmentBoxLeadingTolerance = 0.0199999996f;
#endif
#if defined(VERSION_EU)
const f32 g_collisionSegmentBoxLeadingTolerance = 0.0199999996f;
#endif
#if defined(VERSION_EU_X)
const f32 g_collisionSegmentBoxLeadingTolerance = 0.0199999996f;
#endif
#if defined(VERSION_US)
const f32 g_collisionSegmentBoxLeadingTolerance = 0.0199999996f;
#endif
#if defined(VERSION_US_REV1)
const f32 g_collisionSegmentBoxLeadingTolerance = 0.0199999996f;
#endif
#if defined(VERSION_DE)
const f32 g_collisionSegmentBoxTrailingTolerance = 0.0199999996f;
#endif
#if defined(VERSION_EU)
const f32 g_collisionSegmentBoxTrailingTolerance = 0.0199999996f;
#endif
#if defined(VERSION_EU_X)
const f32 g_collisionSegmentBoxTrailingTolerance = 0.0199999996f;
#endif
#if defined(VERSION_US)
const f32 g_collisionSegmentBoxTrailingTolerance = 0.0199999996f;
#endif
#if defined(VERSION_US_REV1)
const f32 g_collisionSegmentBoxTrailingTolerance = 0.0199999996f;
#endif

/* CCOLLISION_TESTSEGMENTPOLYGON_DATA.CPP */



/* GAMEOBJECT_MOVETOXZKEEPHEIGHT_DATA.CPP */

#if defined(VERSION_DE)
/**
 * Collision counters and the retained words that follow them.
 * @behavior Holds the movement and sweep counters in the order the ROM stores them.
 */
struct {
    s32 g_collisionMovementCount; /* actor moves that changed position or continued motion */
    s32 g_collisionPeakMovementCount; /* highest value of the movement count */
    s32 g_collisionSweepCount; /* sweeps between two different positions */
    s32 g_collisionPeakSweepCount; /* highest value of the sweep count */
    s32 g_cinemaLastUpdatedFrame; /* last frame the cinema update ran for */
    u8 retainedFloatAndInstructionWords[12]; /* ROM words kept for the byte match */
} g_gameObjectMoveToXzKeepHeightRetainedWords __attribute__((aligned(4))) = {
    0,
    0,
    0,
    0,
    -1,
    { 0x40, 0x40, 0x0, 0x0, 0x10, 0x62, 0x0, 0x3, 0x3c, 0x3, 0xa4, 0x60 }
};
typedef char g_gameObjectMoveToXzKeepHeightRetainedWordsSizeCheck[(sizeof(g_gameObjectMoveToXzKeepHeightRetainedWords) == 32) ? 1 : -1];
#endif

#if defined(VERSION_US_REV1)
/**
 * Collision counters and the retained words that follow them.
 * @behavior Holds the movement and sweep counters in the order the ROM stores them.
 */
extern struct {
    s32 g_collisionMovementCount; /* actor moves that changed position or continued motion */
    s32 g_collisionPeakMovementCount; /* highest value of the movement count */
    s32 g_collisionSweepCount; /* sweeps between two different positions */
    s32 g_collisionPeakSweepCount; /* highest value of the sweep count */
    s32 g_cinemaLastUpdatedFrame; /* last frame the cinema update ran for */
    u8 retainedFloatWords[12]; /* ROM words kept for the byte match */
} g_gameObjectMoveToXzKeepHeightRetainedWords __attribute__((aligned(4)));
typedef char g_gameObjectMoveToXzKeepHeightRetainedWordsSizeCheck[(sizeof(g_gameObjectMoveToXzKeepHeightRetainedWords) == 32) ? 1 : -1];
#endif

/* G_COLLIDERETAINEDRECORDWORDS.CPP */

#if defined(VERSION_US_REV1)
/**
 * Retained ROM words of this translation unit.
 * @behavior Keeps the bytes of the original image at their place; collision code does not read them.
 */
extern struct {
    u8 retainedRecordWords[4]; /* ROM words kept for the byte match */
} g_collideRetainedRecordWords __attribute__((aligned(4)));
#endif

/* OVERLAY_SEVEN_FLOAT_ONE_POINT_FIVE_SIX_THREE.CPP */

#if defined(VERSION_US_REV1)
/**
 * Retained ROM words of this translation unit.
 * @behavior Keeps the bytes of the original image at their place; collision code does not read them.
 */
extern struct {
    u8 retainedFloatWord[4]; /* ROM word kept for the byte match */
} g_weaponSlotNearQuarterTurnRadians __attribute__((aligned(4)));
#endif

/* Retained data for this translation unit. */

const float k_CcollisionIntersectsegmentbox[11] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 10.24f, 10.24f, 1.0f, 10.24f,
};

const float k_CcollisionIntegrategravityanddrag[11] = {
    0.06666667f, 15.0f, 1.0f, 0.5f, 1.0f, 10.24f,
    30.72f, 0.2048f, 1.0f, 4.096f, 1.0485761f,
};

const float k_CcollisionSetsweeprange[1] = {
    1.024f,
};

const float k_CcollisionTestsegmentdisk[3] = {
    10.24f, 10.24f, 10.24f,
};

const float k_CcollisionTestsegmentpolygon[1] = {
    0.1f,
};
