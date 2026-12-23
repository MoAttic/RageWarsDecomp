#include "Common/output.h"
#include "Game/game.h"
#include "Ai/Player/player_getammocapacity.h"
#include "Cbarrel/barrel_spawnflaggedeffects.h"
#include "Insthdr/insthdr_getactorshadowradius.h"
#include "Engine/Instance/insthdr.h"
#include "Menu/pak_load.h"
#include "Ai/barrel_getfacingside.h"
#include "Engine/Instance/gobjinst_getactoroffsetpositionandmodel.h"
#include "Actor/nav_applysupportingplatformmotion.h"
#include "Cbarrel/barrel_spawnactoreffect.h"
#include "Particle/ghot_dispatchattachmenteffects_data.h"
#include "World/barrel_spawnactoreffect_data.h"
#include "Engine/lists.h"
#include "Audio/voice.h"
#include "Engine/Audio/audio.h"
#include "Gobjinst/gameobject_loadmodel.h"

typedef struct CAIMovementInfo {
    CVector3 first;
    CVector3 first_normalized;
    f32 first_length;
    CVector3 flat;
    CVector3 flat_normalized;
    f32 flat_length;
    f32 height;
} CAIMovementInfo;
#include "Ai/cbarrel_layouts.h"
typedef struct BarrelWordPair {
    int words[2];
} BarrelWordPair;
typedef struct Location {
    CVector3 pos;
    s32 room;
    f32 heading; /* 0x10 */
    u16 flags; /* 0x14 */
} Location;
typedef struct BarrelSequenceCursor {
    void *base;
    u16 *cur;
} BarrelSequenceCursor;
typedef struct CTeamSelectTeam_t {
    s32 reservedWord0;
    s32 reservedWord4;
    f32 x;
    f32 y;
    f32 z;
} CTeamSelectTeam;
struct DamagePacketWords { s32 source, damage, radiusBits, damageFlags, shield; };

/* Tests target visibility against range and horizontal and vertical angles; volatile zero accesses and identical
 * normalization branches preserve scheduling and register allocation. */



/**
 * Tests whether the target is within range and inside the horizontal and vertical view cone angles of the viewer.
 * @param viewer Viewing actor whose aim direction is used.
 * @param target Target actor.
 * @param range Maximum distance.
 * @param across Total horizontal cone angle.
 * @param up Total vertical cone angle.
 * @return 1 when the target is inside the cone, otherwise 0.
 * @behavior A nonzero result means the viewer can aim at the target, which is near enough and inside both view angles.
 */
s32 Cbarrel_IsTargetInViewCone(LevelActor *viewer, LevelActor *target, f32 range, f32 across, f32 up)
{
  CVector3 from;
  CVector3 to;
  CVector3 dir;
  CVector3 ahead;
  CVector3 forward;
  CVector3 flatDir;
  CVector3 flatForward;
  CVector3 pitchDir;
  CVector3 pitchForward;
  CQuatern rotation;
  Matrix matrix;
  f32 distance;
  f32 dirLength;
  f32 forwardLength;
  f32 angle;
  f32 zero;
  from = viewer->position0;
  from.y += viewer->eyeHeight;
  from.y += Gobjinst_GetActorHeight(viewer) * 0.9f;
  to = target->position0;
  to.y += target->eyeHeight;
  to.y += Gobjinst_GetActorHeight(target) * 0.9f;
  Graphu64_SubtractVectors(&dir, &to, &from);
  distance = Gu_Sqrtf(((dir.x * dir.x) + (dir.y * dir.y)) + (dir.z * dir.z));
  if (range < distance)
  {
    return 0;
  }
  rotation = Gobjinst_BuildActorAimQuaternion(viewer);
  MatrixFromQuaternion(&rotation, &matrix);
  ahead.x = 0.0f;
  ahead.y = 0.0f;
  ahead.z = distance;
  Graphu64_TransformPoint(&matrix, &ahead, &forward);
  across *= 0.5f;
  up *= 0.5f;
  flatDir.x = dir.x;
  flatDir.y = 0.0f;
  zero = *((volatile f32 *) (&flatDir.y));
  flatDir.z = dir.z;
  dirLength = Gu_Sqrtf((flatDir.x * flatDir.x) + (flatDir.z * flatDir.z));
  if (dirLength != zero)
  {
    if (across)
    {
      flatDir.x /= dirLength;
      flatDir.z /= dirLength;
    }
    else
    {
      flatDir.x /= dirLength;
      flatDir.z /= dirLength;
    }
  }
  flatForward.x = forward.x;
  flatForward.y = zero;
  flatForward.z = forward.z;
  forwardLength = Gu_Sqrtf((flatForward.x * flatForward.x) + (flatForward.z * flatForward.z));
  if (forwardLength != zero)
  {
    flatForward.x /= forwardLength;
    flatForward.z /= forwardLength;
  }
  angle = Graphu64_ArcCos(((flatDir.x * flatForward.x) + (flatDir.y * flatForward.y)) + (flatDir.z * flatForward.z));
  if (angle < zero)
  {
    angle = -angle;
  }
  if (across < angle)
  {
    return 0;
  }
  *((volatile f32 *) (&pitchDir.x)) = 0.0f;
  pitchDir.z = dirLength;
  pitchDir.y = dir.y;
  Graphu64_NormalizeVec3(&pitchDir);
  *((volatile f32 *) (&pitchForward.x)) = 0.0f;
  pitchForward.z = forwardLength;
  pitchForward.y = forward.y;
  Graphu64_NormalizeVec3(&pitchForward);
  angle = Graphu64_ArcCos(((pitchDir.x * pitchForward.x) + (pitchDir.y * pitchForward.y)) + (pitchDir.z * pitchForward.z));
  if (up < ((angle < 0.0f) ? (-angle) : (angle)))
  {
    return 0;
  }
  return 1;
}

/**
 * Chooses the aim point for a candidate target by its kind, probes the ground there and stores the aim height and yaw in the tracker.
 * @param actor Actor that aims.
 * @param tracker Tracker that receives the aim height and yaw.
 * @param candidate Candidate target, may be null.
 * @return 1 when an aim was set, otherwise 0.
 * @behavior The tracker aims at the right height and heading for the candidate, found by probing the ground at its position.
 */
s32 Cbarrel_UpdateTrackerAim(LevelActor *actor, Plan *tracker, LevelActor *candidate) {
    CVector3 pos,hit;
    s32 room;
    f32 unusedAimValue;
    LevelActor *unusedAimActor;
    s32 resolvedRoom;
    s32 targetKind;
    s32 unusedAimState;
    ApproachLocation *approachLocation;
    Player *runtime;

    if (tracker->aimTargetFlag == 0) {
        targetKind = 6;
    } else if (candidate == 0) {
        targetKind = 3;
        if (tracker->routeCursor != 0) {
            targetKind = 4;
        }
    } else {
        targetKind = 2;
        if (candidate != tracker->currentTarget) {
            if (candidate->definition->kind == 5) targetKind=5;
            else if(candidate->type==1615) targetKind=7;
            else {
                targetKind=0;
                if(!g_world.visibilityEnabled) {
                    if((!(candidate->flags&0x300000) || ((Player *)candidate->controller)->controllerOwner!=actor || (targetKind=1,((Player *)candidate->controller)->controllerMode!=2)) && (!(actor->renderFlags&2) || (targetKind=1,actor->type==202))) targetKind=0;
                }
            }
        }
    }
    switch (targetKind) {
    case 6:
        pos = actor->position0;
        room = actor->model;
        break;
    case 4:
        approachLocation = Playerai_GetRouteCursorPoint(&tracker->routeCursor);
        pos = approachLocation->pos;
        room = approachLocation->room;
        break;
    case 3:
        pos = tracker->pos;
        room = tracker->aimRoom;
        break;
    case 7:
        approach(actor, candidate, tracker->approachTarget, &pos, &room);
        break;
    case 1:
        resolvedRoom = CCollision_CopyPositionAndGetModelFlags(actor, tracker->collisionMask, candidate->position0, candidate->model, tracker->probeParams->flagWord, &pos);
        room = resolvedRoom;
        if (resolvedRoom == 0) {
        default:
            pos = candidate->position0;
            room = candidate->model;
        }
        break;
    }
    if (CCollision_CopyProbePosition(actor, pos, room, tracker->probeParams->flagWord, &hit) != 0) {
        if (Region_IsPointInTriangleXZ(actor->model, hit.x, hit.z) != 0) {
            tracker->aimHeight = hit.y;
        } else {
            tracker->aimHeight = (f32) (hit.y + k_barrelTargetAimOffsets[0]);
        }
        Graphu64_SubtractVectors(&hit, &hit, &actor->position0);
        tracker->aimYaw = (f32) (Graphu64_GetHorizontalAngle(&hit) + k_barrelTargetAimOffsets[1]);
        return 1;
    }
    if (targetKind == 1) {
        tracker->aimHeight = pos.y;
        tracker->aimYaw = (f32) (actor->yaw + Barrel_GetSignedAngleToPoint(actor, pos));
        return 1;
    }
    return 0;
}

typedef struct CollisionInfo CollisionInfo;


/* The nearest-player queries return entries in the shared player list. */

/**
 * Picks the best target for an actor: the locked target, otherwise the nearest candidate that passes the territory, aim and line of sight tests.
 * @param actor Actor that selects a target.
 * @param tracker Tracker with the locked target and home position.
 * @param lineOfSight Nonzero to require a clear line to the target.
 * @param combat Nonzero to apply the combat tests and set the home position when none qualifies.
 * @return The chosen target, or null when none qualifies.
 * @behavior An actor sticks with its locked target, and otherwise picks the closest one that passes territory, aim and sight checks.
 */
LevelActor *Cbarrel_SelectCombatTarget(LevelActor *actor, Tracker *tracker, s32 lineOfSight,
                                                   s32 combat) {
    LevelActor *candidates[128];
    struct ActorInstanceHeader saved;
    CVector3 target;
    LevelActor *best;
    LevelActor *candidate;
    f32 bestDistance;
    f32 distance;
    s32 count;
    s32 ok;
    s32 i;
    s32 blocked;

    if (tracker->lockedTarget != 0) {
        if (combat != 0) {
            Cbarrel_UpdateTrackerAim((LevelActor *)actor, (Plan *)tracker,
                             (LevelActor *)tracker->lockedTarget);
        }
        return tracker->lockedTarget;
    }
    count = 0;
    best = 0;
    ok = 1;
    if (Cinema_IsSequenceInWindow() != 0) {
        ok = 0;
        if (Cinema_GetSequenceRequest() >= 10) {
            ok = Cinema_GetSequenceRequest() < 61;
        }
    }
    if (ok != 0) {
        if (combat != 0) {
            candidate = tracker->self;
            if (candidate != 0) {
                candidates[count++] = candidate;
            }
        }
        if ((actor->definition->gate & 0x400) == 0) {
            if ((((LevelActor *)actor)->flags & 0x300000) != 0) {
                candidate = Playerai_FindNearestLivePlayer(&g_playerViewRenderContext, actor->position0, actor->controller);
            } else {
                candidate = Playerai_FindNearestPlayer(&g_playerViewRenderContext, actor->position0);
            }
            if (candidate != 0) {
                /* i and best are both reset again before the loop */
                i = 1;
                if (((SharedPlayer *)candidate)->views5E8.view5EA_3.respawns != 0 && ((SharedPlayer *)candidate)->views5E8.view650_16.state != 1) {
                    if (InstHdr_FindActorModelEntry(candidate) != 0) {
                        best = candidate;
                    } else {
                        i = 0;
                    }
                    if (candidate != 0) {
                        candidates[count++] = candidate;
                    }
                }
            }
        }
        bestDistance = g_barrelInitialBestTargetDistance;
        best = 0;
        for (i = 0; i < count; i++) {
            candidate = candidates[i];
            distance = Barrel_GetEyeDistanceSquared(candidate, actor->position0);
            if (!(distance < bestDistance)) {
                continue;
            }
            if (combat != 0) {
                if (actor->definition->kind == 1 && tracker->targetingDisabled == 0) {
                    continue;
                }
                if (Insthdr_HasActorTerritory(actor) != 0) {
                    f32 reach = Barrel_GetFlatDistanceSquared(candidate, tracker->homePos);
                    f32 range = InstHdr_GetActorTerritoryRadius(actor);
                    if (range * InstHdr_GetActorTerritoryRadius(actor) <= reach) {
                        continue;
                    }
                }
                if (Cbarrel_UpdateTrackerAim((LevelActor *)actor, (Plan *)tracker,
                                     (LevelActor *)candidate) == 0) {
                    continue;
                }
            }
            if (lineOfSight != 0) {
                saved = *(struct ActorInstanceHeader *)actor;
                actor->position0.y += Gobjinst_GetActorHeight((LevelActor *)actor);
                actor->position0.y += candidate->eyeHeight;
                target = candidate->position0;
                target.y += Gobjinst_GetActorHeight((LevelActor *)candidate);
                target.y += candidate->eyeHeight;
                blocked = CCollision_SweepPoint(actor, actor->position0, target, &g_defaultProbeMotionSettings);
                if (g_currentActorInstance.instance0 == (LevelActor *)candidate) {
                    blocked = 0;
                }
                *(struct ActorInstanceHeader *)actor = saved;
                if (blocked != 0) {
                    continue;
                }
            }
            bestDistance = distance;
            best = candidate;
        }
    }
    if (combat != 0 && best == 0 &&
        Cbarrel_UpdateTrackerAim((LevelActor *)actor, (Plan *)tracker, 0) == 0) {
        tracker->homePos = actor->position0;
        tracker->homeRoom = actor->model;
    }
    return best;
}



struct Cursor;




extern void InstHdr_CopyActorPositionAndModel(LevelActor *levelActor, CVector3 pos, CVector3 *outPos, s32 *outRoom, s32 copyFlags, s32 copyMode);

extern f32 Graphu64_GetHorizontalAngle(CVector3 *direction);
extern void Graphu64_AddVec3(CVector3 *result, CVector3 *left, CVector3 *right);
extern void Graphu64_SubtractVectors(CVector3 *result, CVector3 *left, CVector3 *right);



/**
 * Places the goal beside a kind 7 target, pushed away from the anchor by both actor radii and a clearance.
 * @param actor Actor that approaches.
 * @param target Target the goal is placed beside.
 * @param anchor Anchor the goal is pushed away from, may be null.
 * @param outPos Receives the goal position.
 * @param outRoom Receives the goal model flags.
 */
static inline void Weapons_PlaceGoalBeside(LevelActor *actor, LevelActor *target, LevelActor *anchor, CVector3 *outPos, s32 *outRoom) {
    CVector3 dir;
    CVector3 goal;
    if (anchor != 0) {
        Graphu64_SubtractVectors(&dir, &target->position0, &anchor->position0);
        dir.y = 0.0f;
        Graphu64_NormalizeVec3(&dir);
    } else {
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
    }
    Graphu64_ScaleVector(&dir, &dir, Gobjinst_GetActorRadius(target) + Gobjinst_GetActorRadius(actor) + g_goalBesideActorClearance);
    Graphu64_AddVec3(&goal, &target->position0, &dir);
    InstHdr_CopyActorPositionAndModel(target, goal, outPos, outRoom, 0, 0);
}
/**
 * Picks what the tracker aims at and fills the target info with its kind, target, goal position, angle and distances in 3D and on the ground plane.
 * @param actor Actor that tracks.
 * @param tracker Tracker with the target and home state.
 * @param boost Boost flag, overwritten inside the function.
 * @param out Target info that receives the result.
 * @behavior The caller learns what the tracker aims at, where it is and how far, near and flat.
 */
void Cbarrel_ResolveTrackGoal(LevelActor *actor, Tracker *tracker, s32 boost, BarrelTargetInfo *out) {
    CVector3 pos;
    CVector3 probe;
    CVector3 away;
    CVector3 delta;
    s32 room;
    LevelActor *target;
    s32 kind;
    s32 mode;
    f32 range;
    f32 gap;
    f32 angle;
    f32 reach;
    Location *loc;
    boost = 0; /* the shared tracker-callback slot (otherwise unread, as in Barrel_FillAnchorTargetInfo) holds the boost flag */
    if (actor->definition->kind != 1) {
        mode = -1;
    }
    if (tracker->team == g_world.kind1Cursor) {
        if ((tracker->flags & 0x40000) && tracker->lockedTarget == 0) {
            if (Cbarrel_UpdateTrackerAim(actor, (Plan *)tracker, tracker->target) == 0) {
                tracker->flags &= ~0x40000;
            }
        } else {
            tracker->target = Cbarrel_SelectCombatTarget(actor, tracker, 0, 1);
        }
    }
    target = tracker->target;
    kind = 6;
    if (tracker->active != 0) {
        if (target == 0) {
            kind = 3;
            if (tracker->slot != 0) {
                kind = 4;
            }
        } else if (target == tracker->self) {
            kind = 2;
        } else if (target->definition->kind == 5) {
            kind = 5;
        } else if (target->type == 1615) {
            kind = 7;
        } else if (g_world.visibilityEnabled != 0) {
            kind = 0;
        } else if (((target->flags & 0x300000) && ((Controller *)target->controller)->owner == actor &&
                    ((Controller *)target->controller)->state == 2) ||
                   ((actor->renderFlags & 2) && actor->type != 202)) {
            kind = 1;
        } else {
            kind = 0;
        }
    }
    if (target != 0) {
        if (kind == 7) {
            Weapons_PlaceGoalBeside(actor, target, tracker->anchor, &pos, &room);
        } else {
            pos = target->position0;
            room = target->model;
            if (mode == 1) {
                pos.y += target->eyeHeight + Gobjinst_GetActorHeight(target) * (*(float *)&g_trackGoalTargetHeightFactor);
            }
        }
        gap = Gobjinst_GetActorRadius(target) + Gobjinst_GetActorRadius(actor);
        switch (kind) {
            case 2:
                gap += (*(float *)&k_barrelTrackGoalApproachPadding);
            default:
                boost = 1;
                break;
            case 5:
            case 7:
                boost = 1;
                gap = 0.0f;
                break;
        }
    } else {
        gap = Gobjinst_GetActorRadius(actor);
        switch (kind) {
            case 4:
                loc = (Location *)Playerai_GetRouteCursorPoint(&tracker->slot);
                pos = loc->pos;
                gap = 0.0f;
                room = loc->room;
                if (tracker->slot == 2 || tracker->slot == kind) {
                    boost = 1;
                }
                break;
            case 3:
                pos = tracker->homePos;
                room = tracker->homeRoom;
                boost = 1;
                break;
            case 6:
                pos = actor->position0;
                room = actor->model;
                if (mode == 2) {
                    pos.y = InstHdr_GetModelRecordValue20(actor);
                }
                break;
        }
    }
    Graphu64_AddVec3(&pos, &pos, &tracker->offset);
    if (gap > 0.0f) {
        Graphu64_SubtractVectors(&away, &actor->position0, &pos);
        angle = Graphu64_GetHorizontalAngle(&away);
        pos.x -= gap * Gu_Sinf(angle);
        pos.z -= gap * Math_Cosf(angle);
    }
    if (mode == 2) {
        pos.y = RW_MIN_LT(pos.y, InstHdr_GetModelRecordValue20(actor));
    }
    if (boost) {
        reach = InstHdr_GetActorReach(actor);
        probe.x = actor->position0.x + reach * Gu_Sinf(tracker->angle);
        probe.y = tracker->height;
        probe.z = actor->position0.z + reach * Math_Cosf(tracker->angle);
        range = Barrel_FindClearAimAngle(actor, probe, target, (*(float *)&k_barrelClearAimSearchRange));
        pos.y = tracker->height;
    } else {
        range = Barrel_GetSignedAngleToPoint(actor, pos);
    }
    Graphu64_SubtractVectors(&delta, &pos, &actor->position0);
    out->kind = kind;
    out->target = target;
    out->m_DeltaAngle = range;
    out->m_vTargetPos = pos;
    out->m_vDeltaTargetPos = delta;
    out->m_DistFrom = Gu_Sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    delta.y = 0.0f;
    pos.y = 0.0f;
    out->m_vXZTargetPos = pos;
    out->m_vXZDeltaTargetPos = delta;
    out->m_XZDistFrom = Gu_Sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
}





/* 80213ED4_4.CPP */
/* Picks an actor's target (the tracked enemy when the aim point is chosen, else the nearest permitted target from Cbarrel_SelectCombatTarget), classifies it into one of eight kinds, and fills the target record with the kind, target, height difference, position, direction and distance, both in full and flattened to the horizontal plane. */


extern void Graphu64_SubtractVectors(CVector3 *, CVector3 *, CVector3 *);
/**
 * Classifies a target into one of eight kinds from the tracker state and the target's definition and controller.
 * @param self Actor that classifies.
 * @param ctx Tracker with the active flag, slot and self.
 * @param target Target to classify, may be null.
 * @return The target kind.
 */
static inline s32 Barrel_ClassifyAnchorTarget(LevelActor *self, Tracker *ctx, LevelActor *target) {
    if (ctx->active == 0) {
        return 6;
    }
    if (target == NULL) {
        if (ctx->slot != 0) {
            return 4;
        }
        return 3;
    }
    if (target == ctx->self) {
        return 2;
    }
    if (target->definition->kind == 5) {
        return 5;
    }
    if (target->type == 1615) {
        return 7;
    }
    if (g_world.visibilityEnabled == 0) {
        if ((target->flags & 0x300000) && ((Controller *)target->controller)->owner == self
            && ((Controller *)target->controller)->state == 2) {
            return 1;
        }
        if ((self->renderFlags & 2) && self->type != 202) {
            return 1;
        }
    }
    return 0;
}
/**
 * Selects the anchor target and fills the target info with its kind, position, angle and distances in 3D and on the ground plane.
 * @param actor Actor that tracks.
 * @param tracker Tracker with the anchor and home state.
 * @param boostFlag Boost flag, unused.
 * @param targetInfo Target info that receives the result.
 * @behavior The caller learns where the anchor target is and how far, near and flat.
 */
void Barrel_FillAnchorTargetInfo(LevelActor *actor, Tracker *tracker, s32 boostFlag, BarrelTargetInfo *targetInfo) {
    CVector3 pos;
    CVector3 delta;
    f32 height;
    s32 kind;
    LevelActor *target;
    Location *point;
    if ((tracker->team == g_world.kind1Cursor) && !(actor->definition->gate & 0x400) && (!(tracker->flags & 0x80000) || (tracker->lockedTarget != 0))) {
        tracker->anchor = Cbarrel_SelectCombatTarget(actor, tracker, 1, 0);
    }
    if ((actor->definition->kind == 1) && (tracker->mode == 11)
        && Barrel_ClassifyAnchorTarget(actor, tracker, tracker->target) == 4) {
        target = tracker->target;
        kind = 4;
    } else {
        target = tracker->anchor;
        kind = Barrel_ClassifyAnchorTarget(actor, tracker, target);
    }
    if (target != NULL) {
        pos = target->position0;
        height = Barrel_GetSignedAngleToPoint(actor, pos);
    } else {
        switch (kind) {
            case 4:
                point = (Location *)Playerai_GetRouteCursorPoint(&tracker->slot);
                pos = point->pos;
                if (point->flags & 1) {
                    height = point->heading * 0.0174532942f - actor->yaw;
                } else {
                    height = Barrel_GetSignedAngleToPoint(actor, pos);
                }
                break;
            case 3:
                pos = tracker->homePos;
                height = tracker->homeYaw - actor->yaw;
                break;
            case 6:
                pos = actor->position0;
                height = 0.0f;
                break;
        }
    }
    Graphu64_WrapPeriodicValue(&height);
    Graphu64_SubtractVectors(&delta, &pos, &actor->position0);
    targetInfo->m_DeltaAngle = height;
    targetInfo->kind = kind;
    targetInfo->target = target;
    targetInfo->m_vTargetPos = pos;
    targetInfo->m_vDeltaTargetPos = delta;
    targetInfo->m_DistFrom = Gu_Sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));
    delta.y = 0.0f;
    pos.y = 0;
    targetInfo->m_vXZTargetPos = pos;
    targetInfo->m_vXZDeltaTargetPos = delta;
    targetInfo->m_XZDistFrom = Gu_Sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));
}



/**
 * Returns the signed heading angle from the actor's facing to a point.
 * @param actor Actor whose position and yaw are used.
 * @param point Point to aim at.
 * @return The signed angle, 0 at the actor.
 */
static inline f32 Weapons_ProbeHeading(Actor_u1 *actor, CVector3 point) {
    f32 dx;
    f32 dz;
    f32 dist;
    f32 sine;
    f32 cosine;
    f32 dot;
    f32 angle;

    dx = point.x - actor->position.x;
    dz = point.z - actor->position.z;
    dist = Gu_Sqrtf(dx * dx + dz * dz);
    if (dist == 0.0f) {
        return 0.0f;
    }
    do {
        sine = Gu_Sinf(actor->yaw);
    } while (0);
    cosine = -Math_Cosf(actor->yaw);
    dot = (dx * -sine + dz * cosine) / dist;
    dot = ((RW_MIN(dot, 1.0f)) < (-1.0f) ? (-1.0f) : (RW_MIN(dot, 1.0f)));
    angle = Graphu64_ArcCos(dot);
    if (!(dx * cosine + dz * sine > 0.0f)) {
        angle = -angle;
    }
    return angle;
}
/**
 * Aims toward a point and, when movement is obstructed, tries wider left and right directions and returns the first clear angle.
 * @param actor Actor that probes.
 * @param point Point to aim at.
 * @param target Target actor, the heading is kept when it is the blocker.
 * @param distance Probe distance in actor radii.
 * @return The clear aim angle, or the heading when none is found.
 * @behavior The actor turns toward a point, and when a wall is in the way it tries wider angles to either side for the first open one.
 */
f32 Barrel_FindClearAimAngle(Actor_u1 *actor, CVector3 point, s32 target, f32 distance) {
    CVector3 probe;
    char *hit;
    f32 heading = Weapons_ProbeHeading(actor, point);
    f32 cosine, sine, offset, angle, bias;
    s32 step, side, parity;
    if ((actor->flags & 0x200) && Gobjinst_ProbeActorMovement(actor, point, &hit)) {
        if (target != 0 && g_currentActorInstance.instance0 == target) return heading;
        parity = ((u32)actor % 744U) & 1;
        probe.y = actor->position.y;
        for (step = 1; step < 6; step++) {
            offset = (f32)step * (RW_PI_F6 / 6.0f);
            for (side = 0; side < 2; side++) {
                angle = heading;
                if (side != parity) {
                    angle += offset;
                    bias = (RW_PI_F6 / 12.0f);
                } else {
                    angle -= offset;
                    bias = (-RW_PI_F6 / 12.0f);
                }
                cosine = Gu_Sinf(actor->yaw + 3.1415927f + angle);
                probe.x = actor->position.x + cosine * (distance * Gobjinst_GetActorRadius(actor));
                sine = Math_Cosf(actor->yaw + 3.1415927f + angle);
                probe.z = actor->position.z + sine * (distance * Gobjinst_GetActorRadius(actor));
                if (!Gobjinst_ProbeActorMovement(actor, probe, 0)) {
                    angle += bias;
                    Graphu64_WrapPeriodicValue(&angle);
                    return angle;
                }
            }
        }
    }
    return heading;
}


/**
 * Returns the signed angle between the actor's facing and the direction to a point.
 * @param actor Actor whose position and yaw are used.
 * @param point Point to measure toward.
 * @return The signed angle, 0 at the actor.
 */
static inline f32 angleTo(LevelActor *actor, CVector3 point) {
    f32 dx;
    f32 dz;
    f32 dist;
    f32 sine;
    f32 cosine;
    f32 dot;
    f32 angle;

    dx = point.x - actor->position0.x;
    dz = point.z - actor->position0.z;
    dist = Gu_Sqrtf(dx * dx + dz * dz);
    if (dist == 0.0f) {
        return 0.0f;
    }
    do {
        sine = Gu_Sinf(actor->yaw);
    } while (0);
    cosine = -Math_Cosf(actor->yaw);
    dot = (dx * -sine + dz * cosine) / dist;
    dot = ((RW_MIN(dot, 1.0f)) < ((-1.0f)) ? ((-1.0f)) : (RW_MIN(dot, 1.0f)));
    angle = Graphu64_ArcCos(dot);
    if (!(dx * cosine + dz * sine > 0.0f)) {
        angle = -angle;
    }
    return angle;
}

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

/**
 * Reports whether an armed target faces the actor within a cone, and from which side.
 * @param self Actor to test.
 * @param trackerState Tracker state, unused.
 * @param target Target whose facing is tested.
 * @param cone Total cone angle.
 * @return 0 when not facing, otherwise -1 or 1 for the side.
 * @behavior The caller learns whether an armed target faces the actor and from which side.
 */
s32 Barrel_GetFacingSide(LevelActor *self, void *trackerState, LevelActor *target, f32 cone) {
    CVector3 dir;
    CVector3 facing;
    CVector3 forward;
    CVector3 from;
    CVector3 to;
    struct Controller *controller;
    f32 low;
    f32 high;
    f32 angle;

    if (target == NULL) {
        return 0;
    }
    if (target->flags & 0x300000) {
        controller = target->controller;
        if (Player_HasAmmoForMode(controller, controller->currentWeapon) <= 0) {
            return 0;
        }
        if (!(controller->buttons & 0x2000)) {
            return 0;
        }
    } else {
        switch (target->definition->kind) {
        case 1:
            if (target->animationType < 4300) {
                return 0;
            }
            break;
        case 4:
            if (((s8)target->aiMode) != 63) {
                return 0;
            }
            break;
        default:
            return 0;
        }
    }
    low = self->position0.y + self->eyeHeight;
    high = low + Gobjinst_GetActorHeight(self);
    to.x = target->position0.x;
    to.y = target->position0.y + target->eyeHeight + Gobjinst_GetActorHeight(target) * 0.9f;
    to.z = target->position0.z;
    from.x = self->position0.x;
    from.z = self->position0.z;
    if (high < to.y) {
        from.y = high;
    } else if (to.y < low) {
        from.y = low;
    } else {
        from.y = to.y;
    }
    angle = ABS(angleTo(self, to));
    if (angle > 70.0f * RW_PI_F6 / 180.0f && angle < 110.0f * RW_PI_F6 / 180.0f) {
        return 0;
    }
    Graphu64_SubtractVectors(&dir, &from, &to);
    Graphu64_NormalizeVec3(&dir);
    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = 1.0f;
    Gobjinst_TransformVectorByActorAim(&facing, target, forward);
    if (Graphu64_ArcCos(dir.x * facing.x + dir.y * facing.y + dir.z * facing.z) < cone * 0.5f) {
        if (dir.x * -facing.z + dir.z * facing.x < 0.0f) {
            return -1;
        }
        return 1;
    }
    return 0;
}

#undef ABS

/**
 * Maps the actor's type to an impact slot from 0 to 9, with slot 9 for a shielded or boosted player.
 * @param actorObject Actor to classify.
 * @return The impact slot.
 * @behavior Each actor type has an impact effect slot, and shielded or boosted players use the last one.
 */
s32 Barrel_GetImpactSlot(void *actorObject)
{
    char *actor = actorObject;
    CGameStatus *audio;
    s32 type;

    type = InstHdr_GetActorType(actor);
    switch (type) {
    case 1:
    case 2:
        return 0;
    case 3:
    case 4:
        return 1;
    case 5:
    case 6:
        return 2;
    case 7:
    case 8:
        return 3;
    case 9:
    case 10:
    case 100:
    case 102:
    case 1120:
    case 1121:
    case 1122:
    case 1123:
    case 1126:
        if (*(u8 *)actor == 1) {
            if ((((LevelActor *)actor)->flags & 0x300000) != 0) {
                if ((((Player *)actor)->reactionFlags & 0x18400) != 0) {
                    return 9;
                }
                audio = &g_gameSettings.counters;
                if (audio->enabled != 0 &&
                    ((Player *)actor)->profile->character == 11 &&
                    audio->m_nBastilleShield > 0) {
                    return 9;
                }
            }
        }
        return 4;
    case 11:
    case 12:
        return 5;
    case 13:
    case 14:
        return 6;
    case 15:
    case 16:
        return 7;
    case 17:
    case 18:
        return 8;
    case 19:
    case 20:
    case 103:
        return 9;
    default:
        return 3;
    }
}

/* The call sites in Events_SpawnFilteredActorEffect, Ghot_DispatchAttachmentEffects and Events_SpawnActorEffect
 * pass a fourth incoming slot; the callee never reads it. The signature here
 * is the one those callers and this definition agree on across the ROM. */



/**
 * Spawns an effect group of the given kind at an actor, using its position and aim rotation by actor type.
 * @param actor Actor that owns the effect.
 * @param kind Effect kind.
 * @param input Effect position.
 * @param spawnFlags Spawn flags, unused.
 * @behavior An effect appears at the actor, placed and turned to suit the actor type.
 */
void Barrel_SpawnActorEffect(void *actor, s32 kind, Triple input, s32 spawnFlags) {
    Triple copiedInput;
    CVector3 position;
    CQuatern rotation;
    s32 actorField;
    CActor_t *typedActor;
    s32 mode;
    s32 eventValue;
    s32 value;

    typedActor = 0;
    mode = 1;
    InstHdr_CopyActorPositionAndModel(actor, *(CVector3 *)&input, (CVector3 *)&copiedInput, &actorField, 0, mode);
    eventValue = 0;

    switch (((CActor_t *)actor)->type) {
    case 0:
    case 2:
        position.x = position.y = position.z = 0.0f;
        rotation.x = rotation.y = rotation.z = 0.0f;
        rotation.w = k_barrelEffectQuaternionValues[1];
        break;

    case 1:
        typedActor = actor;
        position = typedActor->position;
        rotation = Gobjinst_BuildActorAimQuaternion(typedActor);
        eventValue = typedActor->eventValue;
        if (Gobjinst_GetModelRenderMode(typedActor) == 5) {
            mode = 3;
        }
        break;

    case 3:
        position = ((CActor_t *)actor)->position;
        rotation = Simpinst_BuildGroundRotation(actor);
        break;
    }

    Particle_SpawnEffectGroup((struct EffectSystem *)&g_actorParticleEffectSystem[0], actor, actor, 0, eventValue, kind,
                  position, rotation, *(CVector3 *)&copiedInput, 0, -1, mode);

    if ((((CActor_t *)actor)->type == 1) && (typedActor->objectId == 1036)) {
        value = typedActor->eventCount - 1;
        if (value < 0) {
            value = 0;
        }
        typedActor->eventCount = value;
    }
}

/**
 * Stores the source, damage, radius, flags and shield in a damage packet.
 * @param packet Damage packet to fill.
 * @param damageSource Damage source.
 * @param damage Damage amount.
 * @param radius Damage radius.
 * @param damageFlags Damage flags.
 * @param shield Shield value.
 * @behavior The packet carries who caused the damage, how much, how far it reaches and what it ignores.
 */
void Barrel_FillDamagePacket(void *packet, s32 damageSource, s32 damage, f32 radius, s32 damageFlags, s32 shield) {
    (((struct DamagePacketWords *) packet)->source) = damageSource;
    (((struct DamagePacketWords *) packet)->damage) = damage;
    *(f32 *)&((struct DamagePacketWords *)packet)->radiusBits = radius;
    (((struct DamagePacketWords *) packet)->damageFlags) = damageFlags;
    (((struct DamagePacketWords *) packet)->shield) = shield;
}


/**
 * Updates an actor controller: stops the looping sound on a flagged state, counts down its timer, runs its callback and state animation and tracks positions.
 * @param src Source actor.
 * @param dst Actor state record.
 * @behavior An actor's controller counts down its timer each frame and runs its handler, and a flagged state cuts the looping sound.
 */
void Barrel_UpdateActorController(SourceBarrelUpdateActorController *src, DestBarrelUpdateActorController *dst) {
    if ((dst->aux != 0) && (dst->aux->flagWord == -1)) {
        Barrel_StopActorLoopingSound(src, dst);
    }
    if (dst->timer != 0) {
        dst->timer--;
        g_frameElapsedTime = 0.0f;
        return;
    }
    if ((src->active != 0) && (src->kind != 0)) {
        if (*src->kind == 2) {
            dst->old_position = src->position;
            dst->height = src->height;
        }
        dst->position = src->position;
        dst->value += g_frameElapsedTime;
        if (src->flags & 0x10000) {
            Actor_ApplySupportingPlatformMotion(src, dst);
        }
        if (dst->callback != 0) {
            dst->callback(src, dst);
        }
        Actor_UpdateActorStateAnimation(src, dst);
        if (*src->kind != 2) {
            dst->old_position = src->position;
            dst->height = src->height;
        }
    }
}


/**
 * Computes the offset from a motion state to the player in 3D and flat, with their normals and lengths and the heading difference.
 * @param player Player whose position and heading are used.
 * @param motionState Motion state with the position and height.
 * @param result Result that receives the offsets.
 * @behavior The caller learns where the player lies from a motion state, in flat and full distance with direction and heading difference.
 */
void Barrel_ComputeTargetOffset(Player *player, ActorMotionState *motionState, CAIMovementInfo *result) {
    Graphu64_SubtractVectors(&result->first, &player->pos,
                  &motionState->position);
    result->first_normalized = result->first;
    Graphu64_NormalizeVec3(&result->first_normalized.x);
    result->first_length = Gu_Sqrtf(
        result->first.x * result->first.x +
        result->first.y * result->first.y +
        result->first.z * result->first.z);
    result->flat.x = result->first.x;
    result->flat.y = 0.0f;
    result->flat.z = result->first.z;
    result->flat_normalized = result->flat;
    Graphu64_NormalizeVec3(&result->flat_normalized.x);
    result->flat_length = Gu_Sqrtf(
        result->flat.x * result->flat.x +
        result->flat.y * result->flat.y +
        result->flat.z * result->flat.z);
    result->height = player->heading -
                     motionState->height;
}

/* Picks a random entry from a table of mask and id records ending in -1: every id whose mask shares
   a bit with flags and that Gobjinst_ChooseAnimationVariant finds for the owner is added to a weighted picker with
   weight 10, a zero mask ends the search once something was added, the first id is added when the
   picker is still empty, and the pick is returned when Gobjinst_ChooseAnimationVariant finds it, otherwise the first
   id. */


/**
 * Picks a random animation from a table of mask and id records whose mask matches the flags and which the owner has.
 * @param owner Owner passed to the variant lookup.
 * @param trackerState Tracker state, unused.
 * @param table Table of mask and id pairs ending in -1.
 * @param flags Flags matched against the masks.
 * @return The picked animation id, or the first id when none is available.
 * @behavior An actor plays a random animation that suits its flags and that it owns, so repeated actions look varied.
 */
s32 Cbarrel_SelectWeightedAnimation(s32 owner, s32 trackerState, struct IntPair *table, s32 flags) {
    WeightedTable picker;
    s32 first;
    s16 pick;

    Lists_ClearWeightedTable(&picker);
    first = table->second;
    while (table->first != -1) {
        if (table->first == 0 && picker.count != 0) {
            goto choose;
        }
        if ((flags & table->first) && Gobjinst_ChooseAnimationVariant(owner, table->second, -1) != -1) {
            Lists_AppendWeightedEntry(&picker, (s16) table->second, 10);
        }
        table++;
    }
    if (picker.count == 0) {
        Lists_AppendWeightedEntry(&picker, (s16) first, 10);
    }
choose:
    pick = Lists_ChooseWeightedTableEntry(&picker);
    if (Gobjinst_ChooseAnimationVariant(owner, pick, -1) == -1) {
        return first;
    }
    return pick;
}

/**
 * Turns the actor's yaw by the desired turn limited by the turn limit and frame time, never past the desired amount.
 * @param actor Actor to turn.
 * @param motionState Motion state, unused.
 * @param turnLimit Maximum turn rate.
 * @param desiredTurn Desired turn amount.
 * @behavior The actor turns toward the wanted heading at a limited rate and never overshoots it.
 */
void Barrel_ApplyClampedTurn(void *actor, s32 motionState, f32 turnLimit, f32 desiredTurn) {
    f32 negatedTurnLimit;
    f32 yawStep;
    f32 stepMagnitude;
    f32 requestedTurn;

    negatedTurnLimit = turnLimit;
    yawStep = desiredTurn;
    requestedTurn = yawStep;
    if (negatedTurnLimit < yawStep || (negatedTurnLimit = -negatedTurnLimit, yawStep < negatedTurnLimit)) {
        yawStep = negatedTurnLimit;
    }
    yawStep = yawStep * g_frameElapsedTime;
    stepMagnitude = yawStep;
    if (yawStep < 0.0f) {
        stepMagnitude = -yawStep;
    }
    if (requestedTurn < 0.0f) {
        if (-requestedTurn < stepMagnitude) {
            goto clamp;
        }
    } else if (requestedTurn < stepMagnitude) {
clamp:
        yawStep = requestedTurn;
    }
    Barrel_AddActorYaw(actor, yawStep);
}

/**
 * Turns the actor toward a clear aim angle to a target, limited by the maximum turn and frame time.
 * @param actor Actor to turn.
 * @param unusedEvent Event, unused.
 * @param target Target to aim toward, ignored when null.
 * @param maximumTurn Maximum turn rate.
 * @behavior The actor turns toward the first open aim angle to its target at a limited rate.
 */
void Cbarrel_TurnTowardClearAim(void *actor, s32 unusedEvent, CTeamSelectTeam *target, f32 maximumTurn) {
    f32 negatedMaximumTurn;
    f32 turnStep;
    f32 stepMagnitude;
    f32 clearAimAngle;

    if (target != 0) {
        turnStep = Barrel_FindClearAimAngle(actor, *(CVector3 *)&target->x,
                           (s32)target, g_barrelClearAimClearance);
        clearAimAngle = turnStep;
        if (maximumTurn < turnStep) {
            turnStep = maximumTurn;
        } else {
            negatedMaximumTurn = -maximumTurn;
            if (turnStep < negatedMaximumTurn) {
                turnStep = negatedMaximumTurn;
            }
        }
        turnStep = turnStep * g_frameElapsedTime;
        stepMagnitude = turnStep;
        if (turnStep < 0.0f) {
            stepMagnitude = -turnStep;
        }
        if (clearAimAngle < 0.0f) {
            if (-clearAimAngle < stepMagnitude) {
                goto clamp;
            }
        } else if (clearAimAngle < stepMagnitude) {
clamp:
            turnStep = clearAimAngle;
        }
        Barrel_AddActorYaw(actor, turnStep);
    }
}

/**
 * Classifies a target into one of eight kinds from the tracker state, the target's definition and its controller.
 * @param actor Actor that classifies.
 * @param routeChaseBot Tracker bot with the node, route and target.
 * @param target Target to classify, may be null.
 * @return The target kind.
 * @behavior The caller learns which of eight kinds a target belongs to, which decides how the actor tracks it.
 */
s32 Cbarrel_ClassifyTrackTarget(LevelActor *actor, RouteChaseBot *routeChaseBot, LevelActor *target) {
    void *controller;

    if (routeChaseBot->node == 0) {
        return 6;
    }
    if (target == 0) {
        if (routeChaseBot->routeReady != 0) {
            return 4;
        }
        return 3;
    }
    if (target == routeChaseBot->target) {
        return 2;
    }
    if (target->definition->kind == 5) {
        return 5;
    }
    if (target->type == 1615) {
        return 7;
    }
    if (g_world.visibilityEnabled == 0) {
        if (target->flags & 0x300000) {
            controller = target->controller;
            if ((((Player *)controller)->controllerOwner == actor) &&
                (((Player *)controller)->controllerMode == 2)) {
                return 1;
            }
        }
        if (actor->renderFlags & 2) {
            if (actor->type != 202) {
                return 1;
            }
        }
    }
    return 0;
}

struct CollisionInfo;


/**
 * Sweeps a point between raised positions of the actor and target and reports whether a flagged collision actor blocks it.
 * @param probingActor Actor whose header is saved and restored.
 * @param trackerState Tracker state, unused.
 * @param target Target actor.
 * @return 1 when a flagged actor blocks the sweep, otherwise 0.
 * @behavior A nonzero result means a flagged collision actor sits between the shooter and the target.
 */
s32 Cbarrel_TestFlaggedAimObstruction(LevelActor *probingActor, void *trackerState, LevelActor *target) {
    u8 saved[0x50];
    CVector3 desired;
    f32 scale;

    __builtin_memcpy(saved, probingActor, sizeof(saved));
    scale = g_barrelFlaggedAimProbeScale;
    ((DraftAimPlayer *)probingActor)->position.y += Gobjinst_GetActorHeight(probingActor) * scale;
    ((DraftAimPlayer *)probingActor)->position.y += ((DraftAimPlayer *)probingActor)->height;

    desired = ((LevelActor *)(target))->position0;
    desired.y += Gobjinst_GetActorHeight(target) * scale;
    desired.y += ((LevelActor *)(target))->eyeHeight;

    CCollision_SweepPoint(probingActor, ((Player *)(probingActor))->pos, desired, &g_particleCollisionProbeResult);
    __builtin_memcpy(probingActor, saved, sizeof(saved));

    if (g_collisionProbePrimaryActor != 0 && (g_collisionProbePrimaryActor->flags & 2)) {
        return 1;
    }
    if (g_collisionProbeSecondaryActor != 0 && (g_collisionProbeSecondaryActor->flags & 2)) {
        return 1;
    }
    return 0;
}

struct CollisionInfo;




/**
 * Sweeps a point between the actor's and target's eye positions and reports whether anything but the target blocks it.
 * @param attacker Actor whose header is saved and restored.
 * @param trackerState Tracker state, unused.
 * @param target Target actor.
 * @return 1 when the sweep is blocked, otherwise 0.
 * @behavior A nonzero result means something other than the target blocks the line between the two pairs of eyes.
 */
s32 Cbarrel_TestTargetEyeObstruction(LevelActor *attacker, void *trackerState, LevelActor *target) {
    u8 saved[0x50];
    CVector3 desired;
    s32 collisions;

    __builtin_memcpy(saved, attacker, sizeof(saved));
    ((struct LevelActor *)attacker)->position0.y += Gobjinst_GetActorHeight(attacker);
    ((struct LevelActor *)attacker)->position0.y += ((LevelActor *)(target))->eyeHeight;

    desired = ((LevelActor *)(target))->position0;
    desired.y += Gobjinst_GetActorHeight(target);
    desired.y += ((LevelActor *)(target))->eyeHeight;

    collisions = CCollision_SweepPoint(attacker, ((struct LevelActor *)attacker)->position0, desired, &g_defaultProbeMotionSettings);
    if (g_currentActorInstance.instance0 == target)
        collisions = 0;

    __builtin_memcpy(attacker, saved, sizeof(saved));
    return collisions;
}

/**
 * Locks the tracker onto a target for a duration.
 * @param ownerActor Owner actor, unused.
 * @param trackerState Tracker to lock.
 * @param target Target to lock onto.
 * @param lockDuration Lock duration.
 * @behavior The tracker keeps its target for the lock duration, even when a closer one appears.
 */
void Cbarrel_LockTrackerTarget(void *ownerActor, void *trackerState, struct LevelActor *target, float lockDuration) {
    Tracker *tracker = trackerState;
    tracker->lockedTarget = target;
    tracker->targetTimer = lockDuration;
}

/**
 * Counts down the target lock and resolves the tracked and anchor target infos, or sets default infos when not updated.
 * @param actor Actor that tracks.
 * @param trackerState Tracker with the lock timer.
 * @param targetInfos Two target infos, the anchor first then the tracked target.
 * @param updateTrackedTarget Nonzero to resolve the tracked target goal.
 * @param updateAnchorTarget Nonzero to resolve the anchor target.
 * @behavior Each frame the lock timer runs down and the tracked and anchor targets are worked out again.
 */
void Barrel_UpdateTrackGoals(LevelActor *actor, void *trackerState, BarrelTargetInfo *targetInfos, s32 updateTrackedTarget, s32 updateAnchorTarget) {
    Tracker *tracker = trackerState;
    CVector3 first;
    CVector3 second;
    f32 lockTimeLeft;
    f32 targetTimer;

    targetTimer = tracker->targetTimer;
    if (targetTimer > 0.0f) {
        lockTimeLeft = targetTimer - g_frameElapsedTime;
        tracker->targetTimer = lockTimeLeft;
        if (lockTimeLeft <= 0.0f) {
            tracker->lockedTarget = 0;
            tracker->targetTimer = 0.0f;
        }
    }
    if (updateTrackedTarget != 0) {
        Cbarrel_ResolveTrackGoal(actor, tracker, (s32)tracker->target, &targetInfos[1]);
    } else {
        BarrelTargetInfo *out = &targetInfos[1];
        first = actor->position0;
        second.x = 0;
        second.y = 0;
        second.z = 0;
        out->kind = 3;
        out->target = 0;
        out->m_DeltaAngle = 0;
        out->m_vTargetPos = first;
        out->m_vDeltaTargetPos = second;
        out->m_DistFrom = 0;
        second.y = 0;
        first.y = 0;
        out->m_vXZTargetPos = first;
        out->m_vXZDeltaTargetPos = second;
        out->m_XZDistFrom = 0;
    }
    if (updateAnchorTarget != 0) {
        Barrel_FillAnchorTargetInfo(actor, tracker, (s32)tracker->anchor, targetInfos);
        return;
    }
    first = actor->position0;
    second.x = 0;
    second.y = 0;
    second.z = 0;
    targetInfos->kind = 3;
    targetInfos->target = 0;
    targetInfos->m_DeltaAngle = 0;
    targetInfos->m_vTargetPos = first;
    targetInfos->m_vDeltaTargetPos = second;
    targetInfos->m_DistFrom = 0;
    second.y = 0;
    first.y = 0;
    targetInfos->m_vXZTargetPos = first;
    targetInfos->m_vXZDeltaTargetPos = second;
    targetInfos->m_XZDistFrom = 0;
}

/* Returns the signed angle between an actor's facing and the direction to a point on the ground plane:
   normalises the offset from the actor to the point, takes its dot product with the facing
   built from the sine and cosine of the yaw, clamps it to -1..1, converts it through the arc
   cosine Graphu64_ArcCos and negates it when the point lies on the other side, or returns zero when the
   point is at the actor. Scheduler lever, disclosed: the sine read sits in a do-while (0) block. */

/**
 * Returns the signed angle between an actor's facing and the direction to a point on the ground plane, or zero when the point is at the actor.
 * @param actor Actor whose position and yaw are used.
 * @param point Point to measure toward.
 * @return The signed angle.
 * @behavior The caller learns how far left or right of the actor's facing a ground point lies, and zero when the point is the actor itself.
 */
f32 Barrel_GetSignedAngleToPoint(void *actor, CVector3 point) {
    f32 dx;
    f32 dz;
    f32 dist;
    f32 sine;
    f32 cosine;
    f32 dot;
    f32 angle;
    dx = point.x - ((struct LevelActor *)actor)->position0.x;
    dz = point.z - ((struct LevelActor *)actor)->position0.z;
    dist = Gu_Sqrtf(dx * dx + dz * dz);
    if (dist == 0.0f) {
        return 0.0f;
    }
    do {
        sine = Gu_Sinf(((struct LevelActor *)actor)->yaw);
    } while (0);
    cosine = -Math_Cosf(((struct LevelActor *)actor)->yaw);
    dot = (dx * -sine + dz * cosine) / dist;
    dot = ((RW_MIN(dot, 1.0f))<((-1.0f))?((-1.0f)):(RW_MIN(dot, 1.0f)));
    angle = Graphu64_ArcCos(dot);
    if (dx * cosine + dz * sine > 0.0f) {
        return angle;
    }
    return -angle;
}

#if defined(VERSION_US)
extern const float g_barrelFlaggedEffectRandomRanges[];
#endif

/**
 * Adds a yaw delta to the actor and wraps it.
 * @param actor Actor to turn.
 * @param yawDelta Yaw change.
 * @behavior The actor turns by the given angle and its heading stays within one full circle.
 */
void Barrel_AddActorYaw(LevelActor *actor, f32 yawDelta) {
    actor->yaw = (f32) (actor->yaw + yawDelta);
    ((s32 (*)(void *))Graphu64_WrapPeriodicValue)(&actor->yaw);
}

/**
 * Plays the sounds of the primary and secondary effect masks once, marking the emission flag.
 * @param actor Actor that plays the sounds.
 * @param emittedFlags Word of emitted flags, updated.
 * @param emissionFlag Flag marking this emission.
 * @param primaryEffectMask Mask matched against the primary sound table.
 * @param secondaryEffectMask Mask matched against the secondary sound table.
 * @behavior The sounds of an effect play once, and the emission flag stops them from playing again.
 */
void Barrel_SpawnFlaggedEffects(Player *actor, s32 *emittedFlags, s32 emissionFlag, s32 primaryEffectMask, s32 secondaryEffectMask) {
    s32 *entry;

    if ((emittedFlags[0] & emissionFlag) != 0) {
        return;
    }

    emittedFlags[0] |= emissionFlag;
    entry = g_barrelPrimaryFlagSoundTable;
    if (entry[0] != 0) {
        do {
            if ((primaryEffectMask & entry[0]) != 0) {
                Insthdr_PlayActorGraphSound(actor,
                              actor->pos,
                              entry[1],
                              Graphu64_RandomBetween(g_barrelFlaggedEffectRandomRanges[0], k_barrelPrimarySoundRandomMaximum));
            }
            entry += 2;
        } while (entry[0] != 0);
    }

    entry = g_barrelSecondaryFlagSoundTable;
    if (entry[0] != 0) {
        do {
            if ((secondaryEffectMask & entry[0]) != 0) {
                Insthdr_PlayActorGraphSound(actor,
                              actor->pos,
                              entry[1],
                              Graphu64_RandomBetween(k_barrelSecondarySoundRandomMinimum, k_barrelSecondarySoundRandomMaximum));
            }
            entry += 2;
        } while (entry[0] != 0);
    }
}

/**
 * Stores one word into both elements of a two word value.
 * @param value Two word value to fill.
 * @param word Word to store.
 * @behavior Both words of the pair hold the given value afterward.
 */
void Barrel_FillWordPair(int *value, int word) {
    value[0] = word;
    value[1] = word;
}

/**
 * Reads the next halfword from the cursor stream, wrapping back to the base on the -1 sentinel.
 * @param sequence Cursor with the current and base pointers.
 * @return The value read.
 * @behavior Each call reads the next value of a looping list, and the end marker sends the cursor back to the start.
 */
s16 Barrel_ReadLoopingSequenceValue(BarrelSequenceCursor *sequence) {
    u16 *cur;
    u16 value;

    cur = sequence->cur;
    value = *cur;
    cur += 1;
    sequence->cur = cur;
    if (*(s16 *) cur == -1) {
        sequence->cur = sequence->base;
    }
    return (s16) value;
}

/**
 * Calls the damage hook with the actor, the hook state and the damage record when one is set.
 * @param actor Actor passed to the hook.
 * @param callbackState Hook state with the callback.
 * @param damage Damage record passed to the hook.
 * @behavior An actor with a damage hook gets told about each hit, and an actor without one is unaffected.
 */
void Barrel_RunDamageHook(void *actor, struct ActorDamageHookView *callbackState, void *damage) {
    FuncPtr fn = callbackState->callback;
    if (fn != 0) {
        ((void (*)(void *, void *, void *))fn)(actor, callbackState, damage);
    }
}


/**
 * Returns the squared distance from a viewpoint to the candidate's eye position.
 * @param candidate Candidate actor.
 * @param viewpoint Viewpoint position.
 * @return The squared distance.
 * @behavior The caller gets the squared distance from a viewpoint to the candidate's eyes, which is cheap to compare.
 */
f32 Barrel_GetEyeDistanceSquared(void *candidate, CVector3 viewpoint) {
    f32 eyeDeltaY;

    Graphu64_SubtractVectors(&viewpoint, &viewpoint, &((LevelActor *)(candidate))->position0);
    eyeDeltaY = viewpoint.y - ((LevelActor *)(candidate))->eyeHeight;
    viewpoint.y = eyeDeltaY;
    return (viewpoint.x * viewpoint.x) + (eyeDeltaY * eyeDeltaY) + (viewpoint.z * viewpoint.z);
}

/**
 * Returns the squared horizontal distance from the actor to a point.
 * @param actor Actor to measure from.
 * @param point Point to measure to.
 * @return The squared horizontal distance.
 * @behavior The caller gets the squared distance on the ground plane, which is cheap to compare.
 */
f32 Barrel_GetFlatDistanceSquared(LevelActor *actor, CVector3 point)
{
    f32 dx = point.x - actor->position0.x;
    f32 dz = point.z - actor->position0.z;
    return dx * dx + dz * dz;
}

/**
 * Empty effect callback that ignores its arguments.
 * @param effectActor Effect actor, unused.
 * @param effectState Effect state, unused.
 * @param effectWords Effect words, unused.
 * @behavior Does nothing, so an effect that uses it reacts to no event.
 */
void Barrel_IgnoreEffectCallback(void *effectActor, void *effectState, BarrelWordPair effectWords) {
}


/**
 * Starts a spatial looping sound for the actor, stopping a different one first, and stores it in the state.
 * @param actor Actor that plays the sound.
 * @param stateController State holding the current sound node.
 * @param sixth Sound id.
 * @behavior A looping sound plays at the actor, and a different earlier loop stops first.
 */
void Barrel_SetLoopingSound(void *actor, void *stateController, s32 sixth) {
    CLoopingSoundData *node;
    void *fallback;
    s32 kind;

    node = ((Dest *)stateController)->sound;
    fallback = (void *)-1;
    if (node != 0) {
        if (node->state == sixth) {
            return;
        }
        SoundVoicePool_StopNode(SoundVoicePool_GetGlobalState(), ((Dest *)stateController)->sound);
    }

    kind = *(u8 *)actor;
    if (kind != 0) {
        if (kind >= 0) {
            if (kind < 3) {
                fallback = actor;
            }
        }
    } else {
        fallback = (void *)((LevelActor *)actor)->resourceFlags;
    }

    ((Dest *)stateController)->sound =
        SoundVoicePool_PlaySpatialSound(SoundVoicePool_GetGlobalState(), sixth, &((LevelActor *)actor)->position0,
                      &((LevelActor *)actor)->position0, (s32)fallback);
}

/**
 * Stops the actor's looping sound and clears it in the state.
 * @param actor Actor that owns the sound.
 * @param soundState State holding the sound node.
 * @behavior The actor's looping sound stops and the actor remembers no loop.
 */
void Barrel_StopActorLoopingSound(void *actor, void *soundState) {
    void *owner = 0;
    u8 type = *(u8 *)actor;

    switch (type) {
    case 1:
    case 2:
        owner = actor;
        break;
    case 0:
        owner = (void *)((LevelActor *)actor)->resourceFlags;
        break;
    }

    if (((Dest *)soundState)->sound != 0) {
        SoundElement_StopAudioBySecondaryValue(owner);
        if (((Dest *)soundState)->sound != 0) {
            SoundVoicePool_StopNode(SoundVoicePool_GetGlobalState(), ((Dest *)soundState)->sound);
            ((Dest *)soundState)->sound = 0;
        }
    }
}


/**
 * Finds a position beside the target, pushed away from a player by both radii and a clearance, and its model flags.
 * @param actor Actor that approaches.
 * @param trackerState Tracker state, unused.
 * @param target Target actor.
 * @param player Player the position is pushed away from, may be null.
 * @param positionOut Receives the position.
 * @param modelFlagsOut Receives the model flags.
 * @behavior The actor approaches a spot beside the target rather than on top of it, and keeps clear of any player.
 */
void Barrel_FindOffsetApproachPosition(void *actor, s32 trackerState, void *target, Player *player,
                   void *positionOut, s32 *modelFlagsOut) {
    CVector3 offset;
    CVector3 position;
    f32 distance;

    if (player != 0) {
        Graphu64_SubtractVectors(&offset, &((Player *)(target))->pos,
                       &player->pos);
        offset.y = 0.0f;
        Graphu64_NormalizeVec3(&offset.x);
    } else {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
    }

    distance = Gobjinst_GetActorRadius(target) + Gobjinst_GetActorRadius(actor) + g_barrelApproachClearance;
    Graphu64_ScaleVector(&offset, &offset, distance);
    Graphu64_AddVec3(&position, &((Player *)(target))->pos, &offset);
    InstHdr_CopyActorPositionAndModel(target, position, positionOut, modelFlagsOut, 0, 0);
}

/**
 * Sets a target info to kind 3 at the actor's position with zero deltas.
 * @param actorView Actor whose position is used.
 * @param trackerState Tracker state, unused.
 * @param targetInfo Target info to clear.
 * @behavior The target info says the actor has no target, with zero distances.
 */
void Barrel_ClearTargetInfo(LevelActor *actorView, void *trackerState, BarrelTargetInfo *targetInfo) {
    CVector3 local1;
    CVector3 local2;

    local1 = actorView->position0;
    local2.x = 0;
    local2.y = 0;
    local2.z = 0;
    targetInfo->kind = 3;
    targetInfo->target = 0;
    targetInfo->m_DeltaAngle = 0;
    targetInfo->m_vTargetPos = local1;
    targetInfo->m_vDeltaTargetPos = local2;
    targetInfo->m_DistFrom = 0;
    local2.y = 0;
    local1.y = 0;
    targetInfo->m_vXZTargetPos = local1;
    targetInfo->m_vXZDeltaTargetPos = local2;
    targetInfo->m_XZDistFrom = 0;
}

/**
 * Plays the sound of each table entry whose mask matches the effect mask.
 * @param actor Actor that plays the sounds.
 * @param trackerState Tracker state, unused.
 * @param effectMask Mask matched against the table.
 * @param entry Table of mask and sound pairs ending in a zero mask.
 * @behavior Each effect named by the mask plays its sound once.
 */
void Barrel_SpawnEffectsFromMask(Player *actor, s32 trackerState, s32 effectMask, s32 *entry) {
    if (entry[0] != 0) {
        do {
            if ((effectMask & entry[0]) != 0) {
                Insthdr_PlayActorGraphSound(actor,
                              actor->pos,
                              entry[1],
                              Graphu64_RandomBetween(g_barrelEffectSoundMinimumPitch, g_barrelEffectSoundMaximumPitch));
            }
            entry += 2;
        } while (entry[0] != 0);
    }
}




#if defined(VERSION_US) || defined(VERSION_US_REV1)
/* (flag mask, sound id) pairs walked by Barrel_SpawnFlaggedEffects for the primary effect mask: bits 0-5 play sounds 1701-1706, every other bit sound 2200;
   the {0, 0} terminator is the first pair of the following table's data */
s32 g_barrelPrimaryFlagSoundTable[64] = {
    0x00000001, 1701,
    0x00000002, 1702,
    0x00000004, 1703,
    0x00000008, 1704,
    0x00000010, 1705,
    0x00000020, 1706,
    0x00000040, 2200,
    0x00000080, 2200,
    0x00000100, 2200,
    0x00000200, 2200,
    0x00000400, 2200,
    0x00000800, 2200,
    0x00001000, 2200,
    0x00002000, 2200,
    0x00004000, 2200,
    0x00008000, 2200,
    0x00010000, 2200,
    0x00020000, 2200,
    0x00040000, 2200,
    0x00080000, 2200,
    0x00100000, 2200,
    0x00200000, 2200,
    0x00400000, 2200,
    0x00800000, 2200,
    0x01000000, 2200,
    0x02000000, 2200,
    0x04000000, 2200,
    0x08000000, 2200,
    0x10000000, 2200,
    0x20000000, 2200,
    0x40000000, 2200,
    0x80000000, 2200,
};
#endif

#if defined(VERSION_US_REV1)
extern const float g_barrelFlaggedEffectRandomRanges[4];
#endif

/* Retained data for this translation unit. */

const float k_barrelGetFacingSideUnit[1] = {
    1.0f,
};

const float k_BarrelGetfacingsideData[1] = {
    1.5f,
};

const float k_barrelGetFacingSideThreshold[1] = {
    0.8f,
};
#if defined(VERSION_US_REV1)
const float k_cbarrelUpdateTrackerAimConstants[3] = {
    51.199997f, 51.199997f, 3.1415927f,
};
#endif
#if defined(VERSION_US_REV1)
const float k_CbarrelUpdatetrackeraimMaxFiniteFloatWords[1] = {
    3.4028235e+38f,
};
#endif
#if defined(VERSION_US) || defined(VERSION_DE)
const float g_barrelFlaggedEffectRandomRanges[] = {
    450.0f, 600.0f, 450.0f, 600.0f,
};
#endif

const float g_goalBesideActorClearance = 51.19999695f;

const float g_trackGoalTargetHeightFactor = 0.8999999762f;

const float k_barrelTrackGoalApproachPadding = 102.3999939f;

const float k_barrelClearAimSearchRange = 1.5f;
#if defined(VERSION_US_REV1)
const float g_barrelFlaggedEffectRandomRanges[4] = {
    4.5e+02f, 6e+02f, 4.5e+02f, 6e+02f,
};
#endif
