#include "Common/triple.h"
#include "Camera/collision_sweep_views.h"
#include "Game/builddirectionmatrix.h"
#include "Engine/gregion.h"
#include "Graphu64/graphu64_buildlookatmatrix.h"
#include "Insthdr/insthdr_getactorshadowradius.h"
#include "Engine/Unicol/instcol.h"
#include "Common/player_sequence_state.h"
#include "Collide/ccollision_testsegmentdisk.h"
#include "Engine/Unicol/collide.h"
#include "Engine/Unicol/plane.h"
#include "Scene/cache_allocatememory.h"
#include "Engine/Unicol/unicol.h"
#include "Engine/Instance/insthdr.h"

/* UNICOL.CPP */

struct Input; void CCollision_StoreContactResult(struct Input *contactInput);

struct CollisionSegmentSurface; struct Query; void CCollision_ProjectSegmentOntoSurface(struct CollisionSegmentSurface *segment, struct Query *query);

struct ActorMotion; void CCollision_IntegrateGravityAndDrag(struct ActorMotion *motion);

typedef Shared_CollisionMoveFrame UnicolMotionFrame;

typedef CVector3 UnicolPosition;

/**
 * Moves an actor toward a position with full collision response.
 *
 * @behavior Applies gravity and drag, then traces and responds up to 1, 3 or 4 times as the settings and actor type select. Flag 0x40000 adds a floor probe that snaps to ground and attaches platform actors, a rear wall probe may slide and turn the actor, and flag 0x80000 resolves the floor polygon and its flags. Writes the actor's position, room, velocity, flags, ground and attachment, and the sweep counters.
 * @param actor Actor to move.
 * @param position Destination.
 * @param motionSettings Pointer to the settings word; the floor probe may clear its bit 8.
 * @return The number of collision responses; 0 when there were none or the actor did not move.
 * @note The addresses of four global settings words are tested so that sweeps using them keep the actor's attachment and motion flags.
 */
s32 Unicol_MoveActorWithCollision(UnicolActor *actor, CVector3 position, u32 *motionSettings) {
    UnicolMotionFrame frame;
    f32 headingCosine;
    f32 surfaceCeilingHeight;
    f32 high;
    f32 count;
    f32 actorReach;
    f32 headingSine;
    f32 groundSeparation;
    s32 collisionFound;
    s32 flags;
    s32 motionContinuation;
    s32 repeatFloorProbe;
    s32 remainingIterations;
    s32 collisionCount;
    s32 unusedMovementState;
    s32 groundFollowEnabled;
    s32 peakMoveCount;
    s32 horizontalResponseTicks;
    s32 verticalResponseTicks;
    u16 *surface;
    u32 preProbeFlags;
    u32 settingsFlags;
    u32 floorProbeBaseFlags;
    u32 attachmentFlags;
    u32 loopMask;
    f32 dropDistance;
    UnicolActor *attachedActor;
    s32 collisionOne;
    f32 hitY;
    f32 actorY;
    f32 savedY;

    CCollision_ClearResultFlags(&frame.actor);
    __builtin_memcpy(&g_collisionCurrentActor->particleVelocity, &actor->room, 12);
    actor->flags = (u32) (actor->flags & ~0x18);
    frame.actor = actor;
    motionContinuation = 0;
    if (actor->type == 1) {
        motionContinuation = (u32) motionContinuation < (actor->status & 0x300000);
    }
    frame.motionContinuation = motionContinuation;
    actorReach = InstHdr_GetActorReach(actor);
    count = Gobjinst_GetActorRadius(actor);
    high = Gobjinst_GetActorHeight(actor);
    CCollision_SetSweepRange(&frame.actor, actorReach, count, high, InstHdr_GetActorBaseOffset(actor));
    *(UnicolPosition *)&frame.startX = *(UnicolPosition *)&actor->x;
    __builtin_memcpy(&frame.targetX, &position, 12);
    __builtin_memcpy(&frame.room, &actor->room, 12);
    frame.surface = actor->collision;
    groundFollowEnabled = 0;
    if ((*motionSettings & 0x200) && (actor->velY <= 0.0f)) {
        groundFollowEnabled = 1;
    }
    frame.groundFollowEnabled = groundFollowEnabled;
    frame.motionSettingsBit1 = ((u32) *motionSettings >> 1) & 1;
    frame.actorFlagsBit2Clear = (((u32) actor->flags >> 2) ^ 1) & 1;
    frame.traceEnabled = 1;
    frame.motionFlags = actor->flags;
    frame.scaledSweepReach = frame.sweepReach * k_collisionHeightMarginScale_de;
    frame.motionSettingsBit19 = ((u32) *motionSettings >> 19) & 1;
    frame.motionSettings = motionSettings;
    CCollision_IntegrateGravityAndDrag(&frame.actor);
    if ((frame.groundFollowEnabled != 0) && (frame.motionFlags & 7) && !(frame.motionFlags & 0x2000)) {
        __builtin_memcpy(&frame.previousContactX, &actor->contactX, 12);
        frame.groundProbeX = actor->x;
        frame.groundProbeY = actor->groundY;
        frame.groundProbeZ = actor->z;
        CCollision_ProjectSegmentOntoSurface(&frame.actor, &frame.segmentProjection);
    }
    if ((frame.motionContinuation != 0) || (frame.startX != frame.targetX) || (frame.startY != frame.targetY) || (unusedMovementState = 0, (frame.startZ != frame.targetZ))) {
        peakMoveCount = ++g_collisionMovementCount;
        if (peakMoveCount < g_collisionPeakMovementCount) {
            peakMoveCount = g_collisionPeakMovementCount;
        }
        g_collisionPeakMovementCount = peakMoveCount;
        if ((motionSettings != &g_supportingPlatformCollisionQuery[0].info.dwFlags) && (motionSettings != &g_collisionNoDetachSettingsAlternate) && (motionSettings != &g_particleCollisionProbeResult) && (motionSettings != &g_collisionSurfaceExcludedFromTrace)) {
            actor->attached = 0;
            frame.motionFlags &= ~0x7B;
        }
        frame.motionFlags &= ~0x80;
        if (actor->type == 1) {
            frame.heading = actor->angle;
        } else {
            frame.heading = 0.0f;
        }
        headingSine = Gu_Sinf(frame.heading);
        headingCosine = Math_Cosf(frame.heading);
        frame.motionFlags &= ~0x2000;
        settingsFlags = *motionSettings;
        if (settingsFlags & 4) {
            remainingIterations = 1;
        } else if (settingsFlags & 0x800) {
            remainingIterations = 3;
        } else {
            if (actor->type == 1) remainingIterations = 4;
            else remainingIterations = 1;
        }
        horizontalResponseTicks = remainingIterations;
        if (remainingIterations >= 3) {
            horizontalResponseTicks = 2;
        }
        frame.horizontalResponseTicks = horizontalResponseTicks;
        verticalResponseTicks = remainingIterations + 1;
        if (verticalResponseTicks >= 4) {
            verticalResponseTicks = 3;
        }
        frame.verticalResponseTicks = verticalResponseTicks;
        CCollision_ResetContactNormal(&frame.actor);
        collisionCount = 0;
        loopMask = 0x80000;
        collisionOne = 1;
        sweepAgain:
        if (*motionSettings & loopMask) {
            frame.surface = Scene_ResolveFloorPolygon(frame.surface, &frame.targetX);
        }
        collisionFound = CCollision_TraceActorMotion((struct ActorMotion *) &frame);
        motionContinuation = 0;
        if (collisionFound != 0) {
            if (frame.hitType != collisionOne) {
                if (frame.hitType == 4) {
                    if (((frame.contactX * -headingSine) + (frame.contactZ * -headingCosine)) < k_collisionWallFacingDotLimit_de) {
                        frame.motionFlags |= 0x80;
                        CCollision_UpdateSurfaceResponseFlags(&frame.actor, &frame.hitType);
                    }
                } else {
                    goto clearSurfaceResponseFlag;
                }
            } else {
                frame.motionSettingsBit1 = 0;
                clearSurfaceResponseFlag:
                frame.motionFlags &= ~0x80;
            }
            CCollision_StoreContactResult(&frame.actor);
            collisionCount += 1;
            motionContinuation = CCollision_ApplyMotionResponse(&frame.actor);
            __builtin_memcpy(&frame.startX, &frame.resultX, 12);
            __builtin_memcpy(&frame.targetX, &frame.resultTargetX, 12);
            __builtin_memcpy(&frame.room, &frame.resultRoom, 12);
        } else {
            __builtin_memcpy(&frame.startX, &frame.targetX, 12);
        }
        remainingIterations -= 1;
        if (motionContinuation == 0) {
        } else if (remainingIterations != 0) {
            goto sweepAgain;
        }
        __builtin_memcpy(&actor->x, &frame.startX, 12);
        __builtin_memcpy(&actor->room, &frame.room, 12);
        frame.motionFlags &= ~4;
        if (*motionSettings & 0x40000) {
            __builtin_memcpy(&frame.targetX, &frame.startX, 12);
            frame.traceEnabled = 0;
            frame.horizontalResponseTicks = 0;
            frame.verticalResponseTicks = 0;
            savedY = frame.targetY;
            dropDistance = k_collisionFloorProbeDrop_de;
            frame.targetY = savedY - dropDistance;
            __builtin_memcpy(&frame.probeFlags, &g_playerCollisionProbe, sizeof(g_playerCollisionProbe));
            frame.motionSettings = &frame.probeFlags;
            floorProbeBaseFlags = frame.probeFlags & 0xFFE7FFF7;
            frame.probeFlags = floorProbeBaseFlags;
            frame.probeFlags = floorProbeBaseFlags | (*motionSettings & 0x180008);
            frame.motionSettingsBit19 = 0;
            CCollision_ResetContactNormal(&frame.actor);
            actor->contactX = 0.0f;
            actor->contactZ = 0.0f;
            actor->contactBits = k_collisionUpNormalY_de;
            actor->groundY = (f32) (actor->y - dropDistance);
            probeFloor:
            if (CCollision_TraceActorMotion((struct ActorMotion *) &frame) != 0) {
                if (frame.probeHitType == 7) {
                    frame.groundFollowEnabled = 0;
                }
                CCollision_ApplyMotionResponse(&frame.actor);
                repeatFloorProbe = 0;
                actor->groundY = frame.resultY;
                __builtin_memcpy(&actor->contactX, &frame.contactX, 12);
                actorY = actor->y;
                hitY = frame.resultY;
                groundSeparation = actorY - hitY;
                if ((frame.groundFollowEnabled != 0) && (groundSeparation < k_collisionGroundSnapDistance_de)) {
                    frame.groundFollowEnabled = 0;
                    actor->velY = 0.0f;
                    groundSeparation = actor->velY;
                    actor->y = hitY;
                }
                if ((actor->velY <= 0.0f) && (groundSeparation < k_collisionGroundContactDistance_de)) {
                    if (frame.hitType == 5) {
                        frame.motionFlags |= 0x2004;
                        CCollision_UpdateMaterialFlags(&frame.actor, &frame.hitType);
                        repeatFloorProbe = 1;
                        *frame.motionSettings &= ~8;
                    } else {
                        if (frame.hitType < 5) goto no_attach;
                        if (frame.hitType >= 10) goto no_attach;
                        if (frame.hitType < 7) goto no_attach;
                        if (frame.hitActor->type != 1) goto no_attach;
                        attachedActor = frame.hitActor;
                        actor->attached = attachedActor;
                        flags = attachedActor->flags;
                        attachedActor->flags = (s32) (flags | 0x20);
                        if (frame.motionContinuation != 0) {
                            attachedActor->flags = (s32) (flags | 0x60);
                        }
                        attachmentFlags = (frame.motionFlags & ~3) | 2;
                        goto attach_done;
                        no_attach:
                        attachmentFlags = frame.motionFlags | 4;
                        attach_done:
                        frame.motionFlags = attachmentFlags;
                    }
                }
                if (repeatFloorProbe != 0) {
                    __builtin_memcpy(&frame.startX, &frame.resultX, 12);
                    goto checkRepeatProbe;
                }
            } else {
                repeatFloorProbe = 0;
                checkRepeatProbe:
                if (repeatFloorProbe == 0) {

                } else {
                    goto probeFloor;
                }
            }
        }
        preProbeFlags = frame.motionFlags;
        frame.motionFlags = preProbeFlags & ~0x100;
        if ((frame.motionSettingsBit1 != 0) || (preProbeFlags & 0x80)) {
            __builtin_memcpy(&frame.startX, &actor->x, 12);
            __builtin_memcpy(&frame.targetX, &actor->x, 12);
            frame.traceEnabled = 0;
            frame.horizontalResponseTicks = 0;
            frame.verticalResponseTicks = 0;
            frame.motionSettings = &g_playerCollisionProbe.flags;
            frame.targetX -= headingSine * k_collisionWallProbeReach_de;
            frame.targetZ -= headingCosine * k_collisionWallProbeReach_de;
            CCollision_ResetContactNormal(&frame.actor);
            if ((CCollision_TraceActorMotion((struct ActorMotion *) &frame) != 0) && (frame.hitType == 4)) {
                if (frame.motionSettingsBit1 != 0) {
                    CCollision_ApplyMotionResponse(&frame.actor);
                    actor->x = frame.resultX;
                    actor->z = frame.resultZ;
                    frame.motionFlags |= 0x100;
                    CCollision_UpdateSurfaceResponseFlags(&frame.actor, &frame.hitType);
                    if (actor->type == 1) {
                        Graphu64_EaseValueToward(&frame.heading, frame.heading - Graphu64_GetWrappedDifference(frame.heading, CCollision_GetContactYaw((f32 *) &frame.hitType)), 0.9f);
                        actor->angle = frame.heading;
                    }
                }
            } else {
                frame.motionFlags &= ~0x80;
            }
        }
        if (*motionSettings & 0x80000) {
            surface = Scene_ResolveFloorPolygon(frame.surface, &actor->x);
            frame.motionFlags &= ~0x5000;
            if ((surface != 0) && ((((UnicolSurfaceRecord *)surface)->flags & 0x41) == 0x41) && (Region_GetPolygonHeight(surface, actor->x, actor->z) <= actor->y)) {
                surfaceCeilingHeight = Graphu64_GetTrianglePlaneHeight(surface, actor->x, actor->z);
                if (actor->y <= surfaceCeilingHeight) {
                    frame.motionFlags |= 0x4000;
                }
                surfaceCeilingHeight += frame.scaledSweepReach;
                if (actor->y <= surfaceCeilingHeight) {
                    frame.motionFlags |= 0x1000;
                }
                CCollision_UpdateModelSurfaceFlags(&frame.actor, surface);
            }
            actor->collision = surface;
        }
        actor->flags = frame.motionFlags;
        return collisionCount;
    }
    return 0;
}

/**
 * Sweeps a point of zero extent from one position toward another.
 *
 * @behavior Returns at once when the positions are equal. Otherwise counts the sweep in g_collisionSweepCount and its peak, runs one trace and, on a hit, stores the contact and applies one motion response in a local work area.
 * @param actorStorage Actor making the sweep, or NULL.
 * @param startPosition Start.
 * @param desired Destination.
 * @param motionSettings Address of the motion settings record.
 * @return 1 when the trace hit something, otherwise 0.
 */
s32 CCollision_SweepPoint(char *actorStorage, CVector3 startPosition, CVector3 desired, s32 motionSettings) {
    CollisionSweepWork work;
    VectorPair vectors;
    char *object = actorStorage;
    char *out;
    s32 count;
    s32 active;
    s32 result;
    s32 next;
    s32 maximum;
    s32 flags;

    CCollision_SetUniformSweepExtent(work.data, 0.0f);
    out = work.data;
    vectors.first = startPosition;
    vectors.second = desired;
    CCollision_ClearResultFlags(out);
    if (vectors.first.x == vectors.second.x &&
        vectors.first.y == vectors.second.y &&
        vectors.first.z == vectors.second.z) {
        return 0;
    }

    g_collisionSweepCount += 1;
    maximum = g_collisionPeakSweepCount;
    next = g_collisionSweepCount;
    if (next < maximum) {
        next = maximum;
    }
    g_collisionPeakSweepCount = next;

    ((struct ActorMotion *)(out))->actor = object;
    if (object != 0) {
        s32 value = 0;
        if (((LevelActor *)object)->kind == 1) {
            flags = ((struct LevelActor *)(object))->flags;
            flags &= 0x300000;
            value = flags != 0;
        }
        ((struct ActorMotion *)(out))->actorFlags = value;
    } else {
        ((struct ActorMotion *)(out))->actorFlags = 0;
    }

    ((struct ActorMotion *)(out))->start = vectors.first;
    ((struct ActorMotion *)(out))->end = vectors.second;
    ((struct ActorMotion *)(out))->grounded = 0;
    ((struct ActorMotion *)(out))->candidate = 0;
    ((struct ActorMotion *)(out))->candidateIndex = 0;
    ((struct ActorMotion *)(out))->orientationActive = 0;
    ((struct ActorMotion *)(out))->scaledSweepReach = 0;
    ((struct ActorMotion *)(out))->surface = (CCollisionInfo2_t *)motionSettings;
    ((struct ActorMotion *)(out))->floorPolygon = 0;
    ((struct ActorMotion *)(out))->horizontalTicks = 0;
    ((struct ActorMotion *)(out))->verticalTicks = 0;
    CCollision_ResetContactNormal(out);

    active = 1;
    count = 0;
    do {
        if (CCollision_TraceActorMotion(out) != 0) {
            CCollision_StoreContactResult(out);
            count += 1;
            result = CCollision_ApplyMotionResponse(out);
            ((struct ActorMotion *)(out))->start = ((struct ActorMotion *)(out))->interpolated;
            ((struct ActorMotion *)(out))->end = ((struct ActorMotion *)(out))->position;
            ((struct ActorMotion *)(out))->orientation = ((struct ActorMotion *)(out))->projectedOrientation;
            active -= 1;
        } else {
            result = 0;
            ((struct ActorMotion *)(out))->start = ((struct ActorMotion *)(out))->end;
            active -= 1;
        }
    } while (result != 0 && active != 0);
    return count;
}

/**
 * Sweeps a body of one uniform extent between two positions.
 *
 * @behavior Sets the extent and returns at once when the positions are equal. Otherwise counts the sweep in g_collisionSweepCount and its peak, then runs one trace and, on a hit, stores the contact and applies one motion response.
 * @param actorStorage Actor making the sweep, or NULL.
 * @param startPosition Start.
 * @param endPosition End.
 * @param sweepSurfaceSettings Motion settings record.
 * @param sweepExtent Extent applied to every axis of the sweep, in world units.
 * @return 1 when the trace hit something, otherwise 0.
 */
s32 CCollision_SweepUniformExtent(char *actorStorage, CVector3 startPosition, CVector3 endPosition, CCollisionInfo2_t *sweepSurfaceSettings,
    f32 sweepExtent) {
    CollisionSweepWork work;
    VectorPair vectors;
    char *object = actorStorage;
    char *out;
    s32 count;
    s32 active;
    s32 result;
    s32 next;
    s32 maximum;
    s32 flags;

    CCollision_SetUniformSweepExtent(work.data, sweepExtent);
    out = work.data;
    vectors.first = startPosition;
    vectors.second = endPosition;
    CCollision_ClearResultFlags(out);
    if (vectors.first.x == vectors.second.x &&
        vectors.first.y == vectors.second.y &&
        vectors.first.z == vectors.second.z) {
        return 0;
    }

    g_collisionSweepCount += 1;
    maximum = g_collisionPeakSweepCount;
    next = g_collisionSweepCount;
    if (next < maximum) {
        next = maximum;
    }
    g_collisionPeakSweepCount = next;

    ((struct ActorMotion *)(out))->actor = object;
    if (object != 0) {
        s32 value = 0;
        if (((LevelActor *)object)->kind == 1) {
            flags = ((struct LevelActor *)(object))->flags;
            flags &= 0x300000;
            value = flags != 0;
        }
        ((struct ActorMotion *)(out))->actorFlags = value;
    } else {
        ((struct ActorMotion *)(out))->actorFlags = 0;
    }

    ((struct ActorMotion *)(out))->start = vectors.first;
    ((struct ActorMotion *)(out))->end = vectors.second;
    ((struct ActorMotion *)(out))->grounded = 0;
    ((struct ActorMotion *)(out))->candidate = 0;
    ((struct ActorMotion *)(out))->candidateIndex = 0;
    ((struct ActorMotion *)(out))->orientationActive = 0;
    ((struct ActorMotion *)(out))->scaledSweepReach = 0;
    ((struct ActorMotion *)(out))->surface = sweepSurfaceSettings;
    ((struct ActorMotion *)(out))->floorPolygon = 0;
    ((struct ActorMotion *)(out))->horizontalTicks = 0;
    ((struct ActorMotion *)(out))->verticalTicks = 0;
    CCollision_ResetContactNormal(out);

    active = 1;
    count = 0;
    do {
        if (CCollision_TraceActorMotion(out) != 0) {
            CCollision_StoreContactResult(out);
            count += 1;
            result = CCollision_ApplyMotionResponse(out);
            ((struct ActorMotion *)(out))->start = ((struct ActorMotion *)(out))->interpolated;
            ((struct ActorMotion *)(out))->end = ((struct ActorMotion *)(out))->position;
            ((struct ActorMotion *)(out))->orientation = ((struct ActorMotion *)(out))->projectedOrientation;
            active -= 1;
        } else {
            result = 0;
            ((struct ActorMotion *)(out))->start = ((struct ActorMotion *)(out))->end;
            active -= 1;
        }
    } while (result != 0 && active != 0);
    return count;
}

/**
 * Sweeps an actor's body between two positions without moving the actor.
 *
 * @behavior Sets the sweep range from the extents and base offset and returns at once when the positions are equal. Otherwise counts the sweep in g_collisionSweepCount and its peak, then runs one trace and, on a hit, stores the contact and applies one motion response.
 * @param actorStorage Actor making the sweep, or NULL.
 * @param startPosition Start.
 * @param endPosition End.
 * @param motionSettings Motion settings record.
 * @param motionExtents The x, y and z range values passed to CCollision_SetSweepRange (reach, radius and height at the callers).
 * @param baseOffset Offset of the body base.
 * @return 1 when the trace hit something, otherwise 0.
 */
s32 Unicol_SweepActorMotion(char *actorStorage, CVector3 startPosition, CVector3 endPosition, CCollisionInfo2_t *motionSettings,
    CVector3 motionExtents, f32 baseOffset) {
    CollisionSweepWork work;
    VectorPair vectors;
    char *object = actorStorage;
    char *out;
    s32 count;
    s32 active;
    s32 result;
    s32 next;
    s32 maximum;
    s32 flags;

    CCollision_SetSweepRange(work.data, motionExtents.x, motionExtents.y, motionExtents.z, baseOffset);
    out = work.data;
    vectors.first = startPosition;
    vectors.second = endPosition;
    CCollision_ClearResultFlags(out);
    if (vectors.first.x == vectors.second.x &&
        vectors.first.y == vectors.second.y &&
        vectors.first.z == vectors.second.z) {
        return 0;
    }

    g_collisionSweepCount += 1;
    maximum = g_collisionPeakSweepCount;
    next = g_collisionSweepCount;
    if (next < maximum) {
        next = maximum;
    }
    g_collisionPeakSweepCount = next;

    ((struct ActorMotion *)(out))->actor = object;
    if (object != 0) {
        s32 value = 0;
        if (((LevelActor *)object)->kind == 1) {
            flags = ((struct LevelActor *)(object))->flags;
            flags &= 0x300000;
            value = flags != 0;
        }
        ((struct ActorMotion *)(out))->actorFlags = value;
    } else {
        ((struct ActorMotion *)(out))->actorFlags = 0;
    }

    ((struct ActorMotion *)(out))->start = vectors.first;
    ((struct ActorMotion *)(out))->end = vectors.second;
    ((struct ActorMotion *)(out))->grounded = 0;
    ((struct ActorMotion *)(out))->candidate = 0;
    ((struct ActorMotion *)(out))->candidateIndex = 0;
    ((struct ActorMotion *)(out))->orientationActive = 0;
    ((struct ActorMotion *)(out))->scaledSweepReach = 0;
    ((struct ActorMotion *)(out))->surface = motionSettings;
    ((struct ActorMotion *)(out))->floorPolygon = 0;
    ((struct ActorMotion *)(out))->horizontalTicks = 0;
    ((struct ActorMotion *)(out))->verticalTicks = 0;
    CCollision_ResetContactNormal(out);

    active = 1;
    count = 0;
    do {
        if (CCollision_TraceActorMotion(out) != 0) {
            CCollision_StoreContactResult(out);
            count += 1;
            result = CCollision_ApplyMotionResponse(out);
            ((struct ActorMotion *)(out))->start = ((struct ActorMotion *)(out))->interpolated;
            ((struct ActorMotion *)(out))->end = ((struct ActorMotion *)(out))->position;
            ((struct ActorMotion *)(out))->orientation = ((struct ActorMotion *)(out))->projectedOrientation;
            active -= 1;
        } else {
            result = 0;
            ((struct ActorMotion *)(out))->start = ((struct ActorMotion *)(out))->end;
            active -= 1;
        }
    } while (result != 0 && active != 0);
    return count;
}

/**
 * Sweeps in a caller-supplied work area that keeps the result.
 *
 * @behavior Clears the result flags and returns 0 when the positions are equal. Otherwise counts the sweep in g_collisionSweepCount and its peak, then runs one trace and, on a hit, stores the contact and applies one motion response in motionWork.
 * @param actorStorage Actor making the sweep, or NULL.
 * @param motionWork Work area; the caller MUST set its sweep range beforehand.
 * @param first Start.
 * @param second End.
 * @param motionSurface Address of the motion settings record.
 * @return 1 when the trace hit something, otherwise 0.
 */
s32 CCollision_SweepWithWorkBuffer(char *actorStorage, char *motionWork, CVector3 first, CVector3 second,
    s32 motionSurface) {
    char *object = actorStorage;
    char *out = motionWork;
    s32 count;
    s32 active;
    s32 result;
    s32 next;
    s32 maximum;
    s32 flags;

    CCollision_ClearResultFlags(out);
    if (first.x == second.x && first.y == second.y && first.z == second.z) {
        return 0;
    }

    g_collisionSweepCount += 1;
    maximum = g_collisionPeakSweepCount;
    next = g_collisionSweepCount;
    if (next < maximum) {
        next = maximum;
    }
    g_collisionPeakSweepCount = next;

    ((struct ActorMotion *)(out))->actor = object;
    if (object != 0) {
        s32 value = 0;
        if (*(u8 *)object == 1) {
            flags = ((struct LevelActor *)(object))->flags;
            flags &= 0x300000;
            value = flags != 0;
        }
        ((struct ActorMotion *)(out))->actorFlags = value;
    } else {
        ((struct ActorMotion *)(out))->actorFlags = 0;
    }

    ((struct ActorMotion *)(out))->start = first;
    ((struct ActorMotion *)(out))->end = second;
    ((struct ActorMotion *)(out))->grounded = 0;
    ((struct ActorMotion *)(out))->candidate = 0;
    ((struct ActorMotion *)(out))->candidateIndex = 0;
    ((struct ActorMotion *)(out))->orientationActive = 0;
    ((struct ActorMotion *)(out))->scaledSweepReach = 0;
    ((struct ActorMotion *)(out))->surface = motionSurface;
    ((struct ActorMotion *)(out))->floorPolygon = 0;
    ((struct ActorMotion *)(out))->horizontalTicks = 0;
    ((struct ActorMotion *)(out))->verticalTicks = 0;
    CCollision_ResetContactNormal(out);

    active = 1;
    count = 0;
    do {
        if (CCollision_TraceActorMotion(out) != 0) {
            CCollision_StoreContactResult(out);
            count += 1;
            result = CCollision_ApplyMotionResponse(out);
            ((struct ActorMotion *)(out))->start = ((struct ActorMotion *)(out))->interpolated;
            ((struct ActorMotion *)(out))->end = ((struct ActorMotion *)(out))->position;
            ((struct ActorMotion *)(out))->orientation = ((struct ActorMotion *)(out))->projectedOrientation;
            active -= 1;
        } else {
            result = 0;
            ((struct ActorMotion *)(out))->start = ((struct ActorMotion *)(out))->end;
            active -= 1;
        }
    } while (result != 0 && active != 0);
    return count;
}



/* UNICOL_FLOAT_CONSTANTS.CPP */
#if defined(VERSION_DE)

float g_unicolHalfDegreeRadianConstants[3] = {
    3.0f, 1.0f, 0.008726647f,
};
#endif
#if defined(VERSION_US) || defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X)
const float k_Unicol[9] = {
    0.5f, 0.5f, 1.0f, 0.35f, 1.0f, 47.5f,
    1.0f, 10.24f, 0.06666667f,
};
#endif

#if defined(VERSION_US_REV1)
const float k_Unicol[4] = {
    0.5f, 0.5f, 1.0f, 0.35f,
};
#endif

#if defined(VERSION_EU_X)

float k_UnicolUnitFloats[3] = {
    1.0f, 1.0f, 1.0f,
};
#endif

/* Retained data for this translation unit. */

const float k_UnicolFloatConstants[7] = {
    -0.45f, -0.7071f, 204.79999f, 1.0f, 51.199997f, 1.024f,
    51.199997f,
};
