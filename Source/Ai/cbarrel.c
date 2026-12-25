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
#include "Rsp/random_direction_and_affine_math.h"
#include "Ai/cbarrel.h"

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
 * Tests whether a target lies within range and inside a viewer's horizontal and vertical view cone.
 * @behavior Builds both eye points (position0.y plus eyeHeight plus 0.9 of the actor height) and rejects a target
 *    farther than range. It then compares the flattened direction to the target with the flattened aim of
 *    Gobjinst_BuildActorAimQuaternion against half of across, and the pitch between the two against half of up.
 *    Writes no actor or global state.
 * @param viewer Viewing actor; its eye point and aim rotation are used. MUST NOT be null.
 * @param target Actor being tested. MUST NOT be null.
 * @param range Maximum eye-to-eye distance, inclusive.
 * @param across Full horizontal cone angle in radians.
 * @param up Full vertical cone angle in radians.
 * @return 1 when the target is in range and inside both half angles, otherwise 0.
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
 * Picks an aim point from the kind of a candidate target and stores the resulting aim height and yaw.
 * @behavior Uses the actor position when the plan's aimTargetFlag is 0; with a null candidate, the route cursor
 *    point or the plan's pos; for type 1615, a point beside it from approach(); otherwise the candidate position.
 *    It passes the point to CCollision_CopyProbePosition and writes aimHeight (raised by 51.2 when the point is
 *    outside the actor's room triangle) and aimYaw (horizontal angle to the point plus pi). If that call fails
 *    for a player-controlled candidate, it takes aimHeight from the point and aimYaw from the actor's yaw.
 * @param actor Actor that aims.
 * @param tracker Plan record; reads the aim flag and targets, writes aimHeight and aimYaw.
 * @param candidate Candidate target, or null to aim at the route point or stored position.
 * @return 1 when aimHeight and aimYaw were written, otherwise 0.
 * @note CCollision_CopyProbePosition returns the input point unchanged and always succeeds, so no ground probe
 *    takes place and the failure path is never taken.
 */
s32 Cbarrel_UpdateTrackerAim(LevelActor *actor, Plan *tracker, LevelActor *candidate) {
    CVector3 pos,hit;
    struct Node75 *room;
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
        room = actor->region;
        break;
    case 4:
        approachLocation = Playerai_GetRouteCursorPoint(&tracker->routeCursor);
        pos = approachLocation->pos;
        room = (struct Node75 *)approachLocation->room;
        break;
    case 3:
        pos = tracker->pos;
        room = tracker->aimRoom;
        break;
    case 7:
        approach(actor, candidate, tracker->approachTarget, &pos, &room);
        break;
    case 1:
        resolvedRoom = CCollision_CopyPositionAndGetModelFlags(actor, tracker->collisionMask, candidate->position0, candidate->region, tracker->probeParams[3], &pos);
        room = (struct Node75 *)resolvedRoom;
        if (resolvedRoom == 0) {
        default:
            pos = candidate->position0;
            room = candidate->region;
        }
        break;
    }
    if (CCollision_CopyProbePosition(actor, pos, room, tracker->probeParams[3], &hit) != 0) {
        if (Region_IsPointInTriangleXZ(actor->region, hit.x, hit.z) != 0) {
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



/* The nearest-player queries return entries in the shared player list. */

/**
 * Selects a target for an actor: its locked target, else the nearest candidate that passes the enabled tests.
 * @behavior Returns lockedTarget at once, refreshing the aim when combat is set. Otherwise, unless a cinema
 *    sequence window blocks it (requests 10 to 60 stay allowed), it considers the tracker's self target (combat
 *    only) and the nearest player (unless definition gate bit 0x400 is set). The combat tests are a kind 1 and
 *    targetingDisabled rejection, the territory radius around homePos, and Cbarrel_UpdateTrackerAim; lineOfSight
 *    adds a collision sweep. In combat with no result and no aim, it stores the actor position and room as home.
 * @param actor Actor that selects a target; its header is temporarily raised for the sweep and then restored.
 * @param tracker Tracker with the locked target, self target and home position.
 * @param lineOfSight Nonzero to require an unobstructed sweep, or one that hits the candidate itself.
 * @param combat Nonzero to add self, apply the combat tests, update the aim and reset home when nothing qualifies.
 * @return The chosen actor, or null when none qualifies.
 * @bug The sweep raises the selecting actor by the candidate's eyeHeight instead of its own.
 * @note The aim is rewritten for each nearer candidate that reaches the aim test, even if the sweep then rejects it.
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
                if (((Player *)candidate)->respawnHealth != 0 && ((Player *)candidate)->pose != 1) {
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
        tracker->homeRoom = actor->region;
    }
    return best;
}



struct Cursor;

/**
 * Places a goal point next to a target, on the side facing away from an anchor actor.
 * @behavior Takes the flattened unit direction from the anchor to the target (zero with no anchor), scales it by
 *    both actor radii plus g_goalBesideActorClearance, adds it to the target position, and writes that point and
 *    the target's room through InstHdr_CopyActorPositionAndModel.
 * @param actor Actor that approaches; only its radius is used.
 * @param target Actor the goal is placed beside. MUST NOT be null.
 * @param anchor Actor the goal is pushed away from, or null to place it at the target.
 * @param outPos Receives the goal position.
 * @param outRoom Receives the target's room polygon.
 */
static inline void Weapons_PlaceGoalBeside(LevelActor *actor, LevelActor *target, LevelActor *anchor, CVector3 *outPos, struct Node75 **outRoom) {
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
 * Resolves what a tracker is pursuing into a goal point, a heading error and distances.
 * @behavior When the tracker team equals g_world.kind1Cursor, refreshes tracker->target (or, with flag 0x40000
 *    and no lock, only the aim, clearing the flag on failure). Classifies the result as kind 0 to 7, picks the
 *    goal from the target, route point, home or actor, adds tracker->offset and pulls it toward the actor by the
 *    stop gap. All cases except inactive and some route slots probe a clear angle along tracker->angle and take
 *    the goal height from tracker->height. Fills every field of out, in 3D and flattened.
 * @param actor Actor that tracks.
 * @param tracker Tracker with target, anchor, home, offset, route slot and steering angle and height.
 * @param boost Ignored; overwritten with 0 and reused as the flag that selects the clear-angle probe.
 * @param out Receives kind, target, angle, positions, deltas and distances.
 * @bug The local mode is assigned only when definition kind is not 1; for kind 1 it is read uninitialized and
 *    decides the target height offset (mode 1) and the goal height clamp (mode 2).
 */
void Cbarrel_ResolveTrackGoal(LevelActor *actor, Tracker *tracker, s32 boost, BarrelTargetInfo *out) {
    CVector3 pos;
    CVector3 probe;
    CVector3 away;
    CVector3 delta;
    struct Node75 *room;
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
        } else if (((target->flags & 0x300000) && ((Player *)target->controller)->controllerOwner == actor &&
                    ((Player *)target->controller)->controllerMode == 2) ||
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
            room = target->region;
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
                room = (struct Node75 *)loc->room;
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
                room = actor->region;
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

/**
 * Classifies a prospective target into the tracking kind codes used by the target info.
 * @behavior Returns 6 for an inactive tracker; 4 or 3 for no target (with or without a route slot); 2 for the
 *    tracker's self target; 5 for definition kind 5; 7 for type 1615; 0 when g_world.visibilityEnabled is set;
 *    1 for a player in controller state 2 owned by self, or when self has renderFlags bit 2 and is not type
 *    202; otherwise 0.
 * @param self Actor doing the tracking.
 * @param ctx Tracker supplying active, slot and self.
 * @param target Target to classify, or null.
 * @return The kind code, 0 to 7.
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
        if ((target->flags & 0x300000) && ((Player *)target->controller)->controllerOwner == self
            && ((Player *)target->controller)->controllerMode == 2) {
            return 1;
        }
        if ((self->renderFlags & 2) && self->type != 202) {
            return 1;
        }
    }
    return 0;
}
/**
 * Refreshes the anchor target and describes where it is relative to the actor.
 * @behavior On the tracker's team turn, unless gate bit 0x400 or flag 0x80000 without a lock forbids it, stores
 *    Cbarrel_SelectCombatTarget (line of sight, not combat) in tracker->anchor. A kind 1 actor in mode 11 whose
 *    tracked target classifies as route (4) uses that instead. With no actor target it uses the route point, home
 *    position and yaw, or own position. Writes all fields of targetInfo, with the angle wrapped.
 * @param actor Actor that tracks.
 * @param tracker Tracker with anchor, target, home and route state.
 * @param boostFlag Unused.
 * @param targetInfo Receives kind, target, angle, positions, deltas and 3D and flat distances.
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
 * Measures the signed horizontal angle from an actor's facing to a point.
 * @behavior Takes the arc cosine of the clamped dot product of the ground offset with the facing derived from
 *    yaw, and negates it according to which side of the facing the point lies. Writes no state.
 * @param actor Actor whose position and yaw are used.
 * @param point World point; only x and z matter.
 * @return Signed angle in radians within -pi to pi, or 0 when the point is at the actor's x and z.
 */
static inline f32 Weapons_ProbeHeading(LevelActor *actor, CVector3 point) {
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
    dot = ((RW_MIN(dot, 1.0f)) < (-1.0f) ? (-1.0f) : (RW_MIN(dot, 1.0f)));
    angle = Graphu64_ArcCos(dot);
    if (!(dx * cosine + dz * sine > 0.0f)) {
        angle = -angle;
    }
    return angle;
}
/**
 * Returns a heading offset toward a point, swinging to either side when the direct move is blocked.
 * @behavior Only when actor flag 0x200 is set and Gobjinst_ProbeActorMovement reports a hit that is not target,
 *    probes points at 30 degree steps up to 150 degrees on both sides, side order chosen from the actor address.
 *    The first clear direction is returned with 15 degrees more added on the same side and wrapped.
 * @param actor Actor that probes; the movement probe restores it.
 * @param point Point to aim at.
 * @param target Actor address that counts as an acceptable blocker, or 0.
 * @param distance Side probe length in multiples of the actor radius.
 * @return Signed angle relative to yaw in radians; the direct angle when unobstructed or no side is clear.
 */
f32 Barrel_FindClearAimAngle(LevelActor *actor, CVector3 point, s32 target, f32 distance) {
    CVector3 probe;
    char *hit;
    f32 heading = Weapons_ProbeHeading(actor, point);
    f32 cosine, sine, offset, angle, bias;
    s32 step, side, parity;
    if ((actor->flags & 0x200) && Gobjinst_ProbeActorMovement(actor, point, &hit)) {
        if (target != 0 && g_currentActorInstance.instance0 == target) return heading;
        parity = ((u32)actor % 744U) & 1;
        probe.y = actor->position0.y;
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
                probe.x = actor->position0.x + cosine * (distance * Gobjinst_GetActorRadius(actor));
                sine = Math_Cosf(actor->yaw + 3.1415927f + angle);
                probe.z = actor->position0.z + sine * (distance * Gobjinst_GetActorRadius(actor));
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
 * Computes the signed ground-plane angle between an actor's facing and the direction to a point.
 * @behavior Takes the arc cosine of the clamped dot product of the ground offset with the facing derived from
 *    yaw, and negates it according to which side of the facing the point lies. Writes no state.
 * @param actor Actor whose position0 and yaw are used.
 * @param point World point; only x and z matter.
 * @return Signed angle in radians within -pi to pi, or 0 when the point is at the actor's x and z.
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
 * Detects an attacking target that is aiming at an actor and reports which side its aim passes.
 * @behavior Requires, for a player target, ammo for its current weapon and button bit 0x2000; for definition
 *    kind 1, animationType of at least 4300; for kind 4, aiMode 63. Rejects when the target sits between 70 and
 *    110 degrees off self's facing. Compares the target's aim with the direction to the nearest point of self's
 *    vertical extent above its eye height. Writes no state.
 * @param self Actor being threatened.
 * @param trackerState Unused.
 * @param target Possible attacker, or null.
 * @param cone Full cone angle in radians.
 * @return 0 when no threat, otherwise -1 or 1 according to the side of the target's aim that self lies on.
 */
s32 Barrel_GetFacingSide(LevelActor *self, void *trackerState, LevelActor *target, f32 cone) {
    CVector3 dir;
    CVector3 facing;
    CVector3 forward;
    CVector3 from;
    CVector3 to;
    Player *controller;
    f32 low;
    f32 high;
    f32 angle;

    if (target == NULL) {
        return 0;
    }
    if (target->flags & 0x300000) {
        controller = target->controller;
        if (Player_HasAmmoForMode(controller, controller->selectedAction) <= 0) {
            return 0;
        }
        if (!(controller->inputFlags & 0x2000)) {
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
 * Maps an actor's type to the impact effect slot used when it is hit.
 * @behavior Switches on InstHdr_GetActorType to slots 0 to 9. For the slot 4 types, a kind 1 player returns 9
 *    when reactionFlags has any of 0x18400, or when g_gameSettings.counters is enabled, the profile character is
 *    11 and m_nBastilleShield is positive. Types 19, 20 and 103 give 9; unlisted types give 3.
 * @param actorObject Actor to classify.
 * @return Impact slot from 0 to 9.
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
 * Spawns a particle effect group on behalf of an actor, with velocity and rotation chosen by the actor's kind.
 * @behavior Kinds 0 and 2 use zero velocity and a fixed rotation; kind 1 uses the vector at offset 0x1C, the aim
 *    quaternion and lock-on word (spawn flags 3 for render mode 5, else 1); kind 3 uses that vector and the ground
 *    rotation. Calls Particle_SpawnEffectGroup on g_actorParticleEffectSystem at input. For a kind 1 actor of
 *    type 1036 it then decrements activeCount, not below 0.
 * @param actor Actor that owns and sources the effect.
 * @param kind Effect group id.
 * @param input World spawn position.
 * @param spawnFlags Unused.
 * @hazard Actor kinds other than 0 to 3 pass an uninitialized velocity and rotation to the particle system.
 */
void Barrel_SpawnActorEffect(void *actor, s32 kind, Triple input, s32 spawnFlags) {
    Triple copiedInput;
    CVector3 position;
    CQuatern rotation;
    struct Node75 *actorField;
    CActor_t *typedActor;
    s32 mode;
    s32 eventValue;
    s32 value;

    typedActor = 0;
    mode = 1;
    InstHdr_CopyActorPositionAndModel(actor, *(CVector3 *)&input, (CVector3 *)&copiedInput, &actorField, 0, mode);
    eventValue = 0;

    switch (((CActor_t *)actor)->actor.kind) {
    case 0:
    case 2:
        position.x = position.y = position.z = 0.0f;
        rotation.x = rotation.y = rotation.z = 0.0f;
        rotation.w = k_barrelEffectQuaternionValues[1];
        break;

    case 1:
        typedActor = actor;
        position = typedActor->actor.position1;
        rotation = Gobjinst_BuildActorAimQuaternion(typedActor);
        eventValue = (s32)typedActor->actor.lockOn;
        if (Gobjinst_GetModelRenderMode(typedActor) == 5) {
            mode = 3;
        }
        break;

    case 3:
        position = ((CActor_t *)actor)->actor.position1;
        rotation = Simpinst_BuildGroundRotation(actor);
        break;
    }

    Particle_SpawnEffectGroup((struct EffectSystem *)&g_actorParticleEffectSystem[0], actor, actor, 0, eventValue, kind,
                  position, rotation, *(CVector3 *)&copiedInput, 0, -1, mode);

    if ((((CActor_t *)actor)->actor.kind == 1) && (typedActor->actor.type == 1036)) {
        value = typedActor->activeCount - 1;
        if (value < 0) {
            value = 0;
        }
        typedActor->activeCount = value;
    }
}

/**
 * Builds the five-word damage record passed to damage hooks.
 * @behavior Writes source, damage, radius (as a float), damageFlags and shield to the packet in that order.
 *    Touches nothing else.
 * @param packet Destination of at least five words. MUST NOT be null.
 * @param damageSource Word identifying who caused the damage, or 0.
 * @param damage Damage amount.
 * @param radius Damage radius in world units.
 * @param damageFlags Damage type and behavior bits.
 * @param shield Shield value carried with the hit.
 */
void Barrel_FillDamagePacket(void *packet, s32 damageSource, s32 damage, f32 radius, s32 damageFlags, s32 shield) {
    (((struct DamagePacketWords *) packet)->source) = damageSource;
    (((struct DamagePacketWords *) packet)->damage) = damage;
    *(f32 *)&((struct DamagePacketWords *)packet)->radiusBits = radius;
    (((struct DamagePacketWords *) packet)->damageFlags) = damageFlags;
    (((struct DamagePacketWords *) packet)->shield) = shield;
}


/**
 * Runs one frame of an actor's controller, honoring its hit delay.
 * @behavior Stops the looping sound when sound word 3 is -1. While hitDelay is nonzero it decrements it, sets
 *    g_frameElapsedTime to 0 and returns. Otherwise, for an active source with a kind, copies position, adds the
 *    elapsed time to motion.ai.modeTime, applies platform motion for flag 0x10000, runs callback and
 *    Actor_UpdateActorStateAnimation, and saves position and height (before these when kind is 2, else after).
 * @param src Actor being updated.
 * @param dst Its controller state record.
 * @note The hit delay path zeroes the global frame time and does not restore it here.
 */
void Barrel_UpdateActorController(SourceBarrelUpdateActorController *src, DestBarrelUpdateActorController *dst) {
    if ((dst->soundWords != 0) && (dst->soundWords[3] == -1)) {
        Barrel_StopActorLoopingSound(src, dst);
    }
    if (dst->hitDelay != 0) {
        dst->hitDelay--;
        g_frameElapsedTime = 0.0f;
        return;
    }
    if ((((ActorMotionState *)&src->actor.behaviorFlags)->ai.modeTable != 0) && (src->actor.definition != 0)) {
        if (src->actor.definition->kind == 2) {
            dst->motion.ai.positionLastFrame = src->actor.position0;
            dst->motion.ai.height = src->actor.yaw;
        }
        dst->motion.ai.carried = src->actor.position0;
        dst->motion.ai.modeTime += g_frameElapsedTime;
        if (src->actor.flags & 0x10000) {
            Actor_ApplySupportingPlatformMotion(src, dst);
        }
        if (dst->motion.ai.advance != 0) {
            ((void (*)(SourceBarrelUpdateActorController *, DestBarrelUpdateActorController *))dst->motion.ai.advance)(src, dst);
        }
        Actor_UpdateActorStateAnimation(src, dst);
        if (src->actor.definition->kind != 2) {
            dst->motion.ai.positionLastFrame = src->actor.position0;
            dst->motion.ai.height = src->actor.yaw;
        }
    }
}


/**
 * Measures the offset from a motion state to a player, both in 3D and on the ground plane.
 * @behavior Writes player position minus motionState position, its unit vector and length, the same three for the
 *    vector with y zeroed, and player heading minus motionState height (not wrapped). Reads only the inputs.
 * @param player Player supplying position and heading.
 * @param motionState Motion state supplying the origin position and height word.
 * @param result Receives the two offsets, unit vectors, lengths and the difference.
 */
void Barrel_ComputeTargetOffset(Player *player, ActorMotionState *motionState, CAIMovementInfo *result) {
    Graphu64_SubtractVectors(&result->first, &player->pos,
                  &motionState->ai.positionLastFrame);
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
                     motionState->ai.height;
}

/* Picks a random entry from a table of mask and id records ending in -1: every id whose mask shares
   a bit with flags and that Gobjinst_ChooseAnimationVariant finds for the owner is added to a weighted picker with
   weight 10, a zero mask ends the search once something was added, the first id is added when the
   picker is still empty, and the pick is returned when Gobjinst_ChooseAnimationVariant finds it, otherwise the first
   id. */


/**
 * Picks a random animation that the given state flags allow and the actor actually has.
 * @behavior Walks mask and id pairs up to the -1 mask, adding with weight 10 each id whose mask shares a bit with
 *    flags and that Gobjinst_ChooseAnimationVariant finds. A zero mask ends the walk once something was added.
 *    With nothing added it uses the first id. Draws from the picker, which advances the random generator.
 * @param owner Actor address passed to the variant lookup.
 * @param trackerState Unused.
 * @param table Pairs of mask and animation id, terminated by a mask of -1.
 * @param flags State bits matched against the masks.
 * @return The drawn id, or the table's first id when the drawn one has no variant.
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
 * Turns an actor toward a wanted yaw change at a limited rate without overshooting.
 * @behavior Clamps desiredTurn to plus or minus turnLimit, scales by g_frameElapsedTime, caps the step at
 *    desiredTurn in magnitude and adds it to the yaw through Barrel_AddActorYaw.
 * @param actor Actor to turn.
 * @param motionState Unused.
 * @param turnLimit Non-negative maximum turn rate, radians per unit of elapsed time.
 * @param desiredTurn Signed yaw change still wanted, in radians.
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
 * Steers an actor toward an unobstructed heading to a target at a limited rate.
 * @behavior With a non-null target, gets the angle from Barrel_FindClearAimAngle using
 *    g_barrelClearAimClearance, clamps it to plus or minus maximumTurn, scales by g_frameElapsedTime, caps it at
 *    the angle itself and adds it to the yaw. Does nothing for a null target.
 * @param actor Actor to turn.
 * @param unusedEvent Unused.
 * @param target Record whose position at offset 0x8 is aimed at, or null.
 * @param maximumTurn Non-negative maximum turn rate, radians per unit of elapsed time.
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
 * Classifies a target into one of the eight tracking kind codes for a route chase bot.
 * @behavior Returns 6 when the node is 0; 4 or 3 for no target (top byte of the first goal slot set or not); 2 for the bot's own target;
 *    5 for definition kind 5; 7 for type 1615; 1 (only with g_world.visibilityEnabled clear) for a player in
 *    controller mode 2 owned by actor, or when actor has renderFlags bit 2 and is not type 202; otherwise 0.
 * @param actor Actor doing the tracking.
 * @param routeChaseBot Record supplying the node, goal slots and chased object.
 * @param target Target to classify, or null.
 * @return The kind code, 0 to 7.
 */
s32 Cbarrel_ClassifyTrackTarget(LevelActor *actor, RouteChaseBot *routeChaseBot, LevelActor *target) {
    void *controller;

    if (routeChaseBot->brain.currentNode == 0) {
        return 6;
    }
    if (target == 0) {
        if ((routeChaseBot->brain.goalSlotsB[0] >> 24) != 0) {
            return 4;
        }
        return 3;
    }
    if (target == (LevelActor *)routeChaseBot->controller.routeObject) {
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



/**
 * Tests whether an actor flagged with bit 2 obstructs the aim line between two actors.
 * @behavior Saves the first 0x50 bytes of probingActor, raises it by scaled height plus eye height, sweeps toward
 *    the similarly raised target with g_particleCollisionProbeResult, restores the bytes, then checks flags bit 2
 *    on g_collisionProbePrimaryActor and g_collisionProbeSecondaryActor. The sweep updates collision globals.
 * @param probingActor Actor that aims.
 * @param trackerState Unused.
 * @param target Actor being aimed at.
 * @return 1 when either probe actor is set and has flags bit 2, otherwise 0.
 */
s32 Cbarrel_TestFlaggedAimObstruction(LevelActor *probingActor, void *trackerState, LevelActor *target) {
    u8 saved[0x50];
    CVector3 desired;
    f32 scale;

    __builtin_memcpy(saved, probingActor, sizeof(saved));
    scale = g_barrelFlaggedAimProbeScale;
    ((LevelActor *)probingActor)->position0.y += Gobjinst_GetActorHeight(probingActor) * scale;
    ((LevelActor *)probingActor)->position0.y += ((LevelActor *)probingActor)->eyeHeight;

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





/**
 * Tests whether the line between an attacker and a target at head level is blocked.
 * @behavior Saves the first 0x50 bytes of attacker, raises it, sweeps toward the target's position raised by its
 *    height and eyeHeight, ignores a hit on the target itself, and restores the bytes. The sweep updates
 *    collision globals.
 * @param attacker Actor whose line is tested.
 * @param trackerState Unused.
 * @param target Actor being sighted. MUST NOT be null.
 * @return 1 when something other than the target is hit, otherwise 0.
 * @bug The attacker is raised by its own height plus the target's eyeHeight, not its own eyeHeight.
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
 * Forces a tracker onto one target for a limited time.
 * @behavior Writes target to lockedTarget and lockDuration to targetTimer. Barrel_UpdateTrackGoals counts the
 *    timer down and releases the lock when it expires.
 * @param ownerActor Unused.
 * @param trackerState Tracker record to lock.
 * @param target Actor to lock onto, or null to clear the lock.
 * @param lockDuration Duration in g_frameElapsedTime units; a value of 0 or less never expires.
 */
void Cbarrel_LockTrackerTarget(void *ownerActor, void *trackerState, struct LevelActor *target, float lockDuration) {
    Tracker *tracker = trackerState;
    tracker->lockedTarget = target;
    tracker->targetTimer = lockDuration;
}

/**
 * Advances the target lock timer and rebuilds an actor's two target descriptions.
 * @behavior Counts targetTimer down by g_frameElapsedTime and clears lockedTarget when it runs out. Fills
 *    targetInfos[1] through Cbarrel_ResolveTrackGoal and targetInfos[0] through Barrel_FillAnchorTargetInfo.
 *    A disabled slot gets kind 3, no target, the actor position and zero deltas and distances.
 * @param actor Actor that tracks.
 * @param trackerState Tracker record.
 * @param targetInfos Array of two: anchor description first, tracked description second.
 * @param updateTrackedTarget Nonzero to resolve the tracked goal.
 * @param updateAnchorTarget Nonzero to resolve the anchor target.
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
 * Returns how far an actor would have to turn to face a ground-plane point.
 * @behavior Takes the arc cosine of the clamped dot product of the ground offset with the facing derived from
 *    yaw, and negates it according to which side of the facing the point lies. Writes no state.
 * @param actor LevelActor whose position0 and yaw are used.
 * @param point World point; only x and z matter.
 * @return Signed angle in radians within -pi to pi, or 0 when the point is at the actor's x and z.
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

/**
 * Rotates an actor's heading by a delta while keeping it in the standard angle range.
 * @behavior Adds yawDelta to actor->yaw and wraps the result with Graphu64_WrapPeriodicValue.
 * @param actor Actor to turn. MUST NOT be null.
 * @param yawDelta Signed yaw change in radians.
 */
void Barrel_AddActorYaw(LevelActor *actor, f32 yawDelta) {
    actor->yaw = (f32) (actor->yaw + yawDelta);
    ((s32 (*)(void *))Graphu64_WrapPeriodicValue)(&actor->yaw);
}

/**
 * Plays the sounds selected by two effect masks, at most once per emission flag.
 * @behavior Returns if emissionFlag is already set in emittedFlags, otherwise sets it. For each matching entry of
 *    g_barrelPrimaryFlagSoundTable and g_barrelSecondaryFlagSoundTable plays the sound at the actor position via
 *    Insthdr_PlayActorGraphSound with a random volume between the table's configured limits.
 * @param actor Actor that emits the sounds.
 * @param emittedFlags Word of emission flags already used; updated.
 * @param emissionFlag Bit identifying this emission.
 * @param primaryEffectMask Bits matched against the primary table.
 * @param secondaryEffectMask Bits matched against the secondary table.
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
 * Initializes both words of a two-word value to the same word.
 * @behavior Writes word to value[0] and value[1].
 * @param value Destination of two words. MUST NOT be null.
 * @param word Word to store.
 */
void Barrel_FillWordPair(int *value, int word) {
    value[0] = word;
    value[1] = word;
}

/**
 * Reads the next value of a repeating halfword sequence and advances its cursor.
 * @behavior Returns the halfword at cur and advances cur; when the next halfword is -1, resets cur to base.
 * @param sequence Cursor holding the base and current pointers; cur is updated.
 * @return The halfword read, as a signed value.
 * @hazard Neither pointer is checked, and the sequence MUST end with -1 to stay in bounds.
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
 * Forwards a damage record to an actor's damage handler when it has one.
 * @behavior Reads the event word of callbackState as a function pointer and, when nonzero, calls it with actor,
 *    callbackState and damage. Side effects are those of the handler.
 * @param actor Actor that was hit.
 * @param callbackState Actor motion state holding the handler. MUST NOT be null.
 * @param damage Damage record passed through unchanged.
 */
void Barrel_RunDamageHook(void *actor, struct ActorMotionState *callbackState, void *damage) {
    FuncPtr fn = (FuncPtr)callbackState->ai.decreaseHealth;
    if (fn != 0) {
        ((void (*)(void *, void *, void *))fn)(actor, callbackState, damage);
    }
}


/**
 * Gives a squared distance from a viewpoint to a candidate's eyes, for nearest-target comparisons.
 * @behavior Subtracts the candidate's position0, then its eyeHeight on y, from the viewpoint copy and returns the
 *    sum of squares. Writes no caller state.
 * @param candidate LevelActor being measured. MUST NOT be null.
 * @param viewpoint Position to measure from.
 * @return Squared distance in world units.
 */
f32 Barrel_GetEyeDistanceSquared(void *candidate, CVector3 viewpoint) {
    f32 eyeDeltaY;

    Graphu64_SubtractVectors(&viewpoint, &viewpoint, &((LevelActor *)(candidate))->position0);
    eyeDeltaY = viewpoint.y - ((LevelActor *)(candidate))->eyeHeight;
    viewpoint.y = eyeDeltaY;
    return (viewpoint.x * viewpoint.x) + (eyeDeltaY * eyeDeltaY) + (viewpoint.z * viewpoint.z);
}

/**
 * Gives a squared ground-plane distance between an actor and a point, ignoring height.
 * @behavior Returns the sum of the squared x and z differences between point and actor position0.
 * @param actor Actor measured from. MUST NOT be null.
 * @param point Position measured to.
 * @return Squared horizontal distance in world units.
 */
f32 Barrel_GetFlatDistanceSquared(LevelActor *actor, CVector3 point)
{
    f32 dx = point.x - actor->position0.x;
    f32 dz = point.z - actor->position0.z;
    return dx * dx + dz * dz;
}

/**
 * Serves as a no-op effect callback for effects that need no reaction.
 * @behavior Returns immediately; reads and writes nothing.
 * @param effectActor Unused.
 * @param effectState Unused.
 * @param effectWords Unused.
 */
void Barrel_IgnoreEffectCallback(void *effectActor, void *effectState, BarrelWordPair effectWords) {
}


/**
 * Ensures an actor is playing the requested positional looping sound.
 * @behavior Returns if the stored voice node already has this id; otherwise stops it, then starts the sound with
 *    SoundVoicePool_PlaySpatialSound following position0 and stores the node (possibly null). The owner key is
 *    the actor for kinds 1 and 2, resourceFlags for kind 0, else -1.
 * @param actor Actor that emits the sound.
 * @param stateController State record holding the sound node; updated.
 * @param sixth Sound id.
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
 * Silences an actor's looping sound and forgets its voice node.
 * @behavior When a node is stored, stops audio keyed to the owner (the actor for kinds 1 and 2, resourceFlags for
 *    kind 0, else 0), then stops the node and clears it if still set. Does nothing without a node.
 * @param actor Actor that owns the sound.
 * @param soundState State record holding the sound node; updated.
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
 * Finds an approach point beside a target on the side away from a player.
 * @behavior Takes the flattened unit direction from player to target (zero with no player), scales it by both
 *    radii plus g_barrelApproachClearance, adds it to the target position, and writes that point and the target's
 *    room through InstHdr_CopyActorPositionAndModel.
 * @param actor Actor that approaches; only its radius is used.
 * @param trackerState Unused.
 * @param target Actor being approached. MUST NOT be null.
 * @param player Player to stay away from, or null to use the target position.
 * @param positionOut Receives the approach position.
 * @param modelFlagsOut Receives the target's room polygon.
 */
void Barrel_FindOffsetApproachPosition(void *actor, s32 trackerState, void *target, Player *player,
                   void *positionOut, struct Node75 **modelFlagsOut) {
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
 * Resets a target description to the no-target state.
 * @behavior Writes kind 3, a null target, zero angle, deltas and distances, the actor position as target position,
 *    and that position with y zeroed as the flat target position.
 * @param actorView Actor whose position0 is used.
 * @param trackerState Unused.
 * @param targetInfo Record to overwrite. MUST NOT be null.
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
 * Plays every sound of a table that is selected by an effect mask.
 * @behavior For each pair up to a zero mask whose mask shares a bit with effectMask, plays the sound at the actor
 *    position via Insthdr_PlayActorGraphSound with a random volume between g_barrelEffectSoundMinimumPitch and
 *    g_barrelEffectSoundMaximumPitch.
 * @param actor Actor that emits the sounds.
 * @param trackerState Unused.
 * @param effectMask Bits selecting table entries.
 * @param entry Pairs of mask and sound id terminated by a zero mask.
 * @note Despite their names, the two limit globals are passed as the sound volume.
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
