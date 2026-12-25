#include "Common/actorresourceheader.h"
#include "Common/rec.h"
#include "Common/output.h"
#include "Common/libsn_and_resident_callbacks.h"
#include "Ai/Enemies/turretai.h"
#include "Game/builddirectionmatrix.h"
#include "Graphu64/graphu64_buildlookatmatrix.h"
#include "Engine/Unicol/instcol.h"
#include "Common/animationtriggerdefinition.h"
#include "types.h"
#include "Common/world.h"
#include "Engine/actor_state_bits.h"
#include "Animpool/animpool_spawndescribedsceneeffect.h"
#include "Common/breakable_hits.h"
#include "Rsp/random_direction_and_affine_math.h"
#include "Ai/Enemies/turretai_layouts.h"

/* Debug function records left in the retail image. */


/**
 * Builds the matrix that tilts straight up onto the rider's aim direction.
 * @behavior Copies rider->aim, converts it with CVector3_GetDirectionRotation2 and writes the matrix.
 * @param matrix Receives the 4x4 matrix.
 * @param rider Rider whose aim direction is used.
 */
static inline void alignment_from_rider(f32 *matrix, struct TurretSetupState *rider) {
    CQuatern q;
    CVector3 aim;
    aim.x = rider->aim.x;
    aim.y = rider->aim.y;
    aim.z = rider->aim.z;
    q = CVector3_GetDirectionRotation2(&aim);
    MatrixFromQuaternion(&q.x, matrix);
}

/**
 * Builds the quaternion that rotates the world up vector onto a direction.
 * @behavior Normalizes dir in place. Near straight up it returns identity, near straight down a half turn about
 *    x, otherwise a turn about up cross dir. The last two cases also write g_turretAimSine.
 * @param dir Target direction, modified.
 * @return The rotation quaternion.
 */
CQuatern CVector3_GetDirectionRotation2(CVector3 *dir) {
    CQuatern q;
    CVector3 up;
    CVector3 axis;
    f32 angle;
    f32 turn;

    up = k_turretUpDirection;
    Graphu64_NormalizeVec3(dir);
    if (dir->y > k_turretVerticalAimUpperLimit) {
        q.x = q.y = q.z = 0.0f;
        q.w = k_turretIdentityQuaternionW;
    } else if (dir->y < k_turretVerticalAimLowerLimit) {
        angle = k_turretInvertedAimAngle;
        q.x = g_turretAimSine = Gu_Sinf(angle);
        q.y = 0.0f;
        q.z = 0.0f;
        q.w = Math_Cosf(angle);
    } else {
        turn = Graphu64_ArcCos(dir->x * up.x + dir->y * up.y + dir->z * up.z);
        Graphu64_CrossVectors(&axis, &up, dir);
        Graphu64_NormalizeVec3(&axis);
        angle = turn * k_turretTurnAngleScale;
        g_turretAimSine = Gu_Sinf(angle);
        q.x = axis.x * g_turretAimSine;
        q.y = axis.y * g_turretAimSine;
        q.z = axis.z * g_turretAimSine;
        q.w = Math_Cosf(angle);
    }
    return q;
}

/**
 * Builds the turret's world matrix from its mounting direction, heading, scale and position.
 * @behavior Composes a yaw quaternion with owner->orientation, scales it, clamps the length of owner->position to
 *    20000 in place, translates, multiplies with the rider aim alignment and swaps the up and forward axes into
 *    owner->transform. The yaw is the rider heading; also writes g_turretAimSine.
 * @param owner Turret whose transform is written; its navigationTrack MUST be valid.
 * @param rider Rider giving aim direction and heading.
 * @bug With no rotation node (m_RotNode -1) the quaternion takes its sine from owner->yaw and its cosine from
 *    rider->ai.startYaw.
 */
void Turret_CalcOrientMtx(struct LevelActor *owner, struct TurretSetupState *rider) {
    CQuatern rotation;
    CQuatern combined;
    f32 model[16];
    f32 alignment[16];
    CTurretIntelligence *segment;
    f32 angleScale;
    f32 angle;
    f32 sine;

    segment = &((struct NavigationTrack *)owner->definition)->segment;
    alignment_from_rider(alignment, rider);
    if (segment->m_RotNode == -1) {
        angle = owner->yaw;
        angleScale = k_turretQuaternionAngleScale;
        sine = Gu_Sinf(angle * angleScale);
        rotation.x = 0.0f;
        rotation.y = sine;
        g_turretAimSine = sine;
        rotation.z = 0.0f;
        rotation.w = Math_Cosf(owner->yaw * angleScale);
    } else {
        g_turretAimSine = Gu_Sinf(rider->ai.startYaw * k_turretHeadingSineScale);
    }
    rotation.x = 0.0f;
    rotation.z = 0.0f;
    rotation.y = g_turretAimSine;
    rotation.w = Math_Cosf(rider->ai.startYaw * k_turretHeadingCosineScale);
    MultiplyQuaternions(&combined, &rotation, &owner->rotation);
    MatrixFromQuaternion(&combined, model);
    ScaleMatrixLocal(model, owner->scale.x, owner->scale.y, owner->scale.z);
    Graphu64_LimitVectorLength(&owner->position0.x, 20000.0f);
    TranslateMatrix((char *)model, owner->position0.x, owner->position0.y, owner->position0.z);
    Graphu64_MultiplyAffineMatrices(owner->transform, alignment, model);
    SwapMatrixUpForward((struct CMatrix4 *)owner->transform);
}

struct LevelActor;

/* Moves a rider along its path segment: limits the throttle change by the segment's length over its radius, then
 * either rocks the throttle back and forth between 0 and 1 (mode 1, flipping direction at the ends) or steers it
 * toward a target's projected distance along the segment (mode 2), eases the change through
 * Graphu64_ApproachValue_TurretMove, clamps the throttle to 0..1 and places the rider at the segment's circle
 * point for that throttle through Graphu64_InterpolateVector. */




/* Picks a rider's nearest target: walks the player list g_transientPlayerList for players within the segment's
 * range (squared distance through Graphu64_GetSquaredDistance) that are not the rider's own player, are active
 * and, in team play (g_teamScoringEnabled), are on the other team, keeps those with a clear line of sight
 * between their raised centres through CCollision_SweepPoint (or whose blocker is the player itself), and
 * records the nearest in the rider and in the result with its distance through Gu_Sqrtf_TurretMove, clearing
 * both when none qualifies. */




#if defined(VERSION_DE)
unsigned int g_turretUpDirectionLinkerFill[2] = {
    0x00000000, 0x3F7FFF58,
};
#endif
/**
 * Slides the turret along its track segment, either shuttling end to end or following a target.
 * @behavior The step limit is length over the length of (radius, rise). Mode 1 eases rider->change toward plus or
 *    minus the limit and reverses past 0 or 1. Mode 2 with a target and nonzero segment angle aims for the target's
 *    local z over radius (else 0), step clamped to the limit. The throttle is clamped to 0..1 and &rider->ai.desiredPosition is
 *    set to the interpolation from rider->ai.startPosition to the segment end. Other modes only reposition.
 * @param owner Turret whose track segment is read.
 * @param rider Rider state updated.
 * @param mode 0 hold, 1 shuttle, 2 follow.
 * @param target Player followed in mode 2, may be NULL.
 * @hazard Mode 2 divides by the segment radius without a zero check.
 */
void Turret_Move(struct LevelActor *owner, struct TurretSetupState *rider, s32 mode, Player *target) {
    CTurretIntelligence *segment;
    f32 throttle;
    f32 limit;
    f32 step;
    f32 goal;
    CVector3 position;
    CVector3 offset;
    CVector3 local;
    f32 matrix[16];

    segment = &((struct NavigationTrack *)owner->definition)->segment;
    throttle = rider->ai.moveTime;
    if (segment->m_HorizDist != 0.0f || segment->m_VertDist != 0.0f) {
        limit = segment->m_MoveSpeed / Gu_Sqrtf(segment->m_HorizDist * segment->m_HorizDist + segment->m_VertDist * segment->m_VertDist);
    } else {
        limit = 0.0f;
    }
    switch (mode) {
    case 0:
        break;
    case 1:
        step = limit;
        if (rider->ai.action == mode) {
            step = -step;
        }
        rider->change = Graphu64_ApproachValue(rider->change, step, 0.25f);
        throttle += rider->change;
        if (rider->ai.action == 0) {
            if (throttle > 1.0f) {
                rider->change = 0.0f;
                rider->ai.action = mode;
            }
        } else if (throttle < 0.0f) {
            rider->change = 0.0f;
            rider->ai.action = 0;
        }
        break;
    case 2:
        if (target != 0) {
            if (segment->m_HorizDir != 0.0f) {
                Graphu64_SubtractVectors(&offset, &target->pos, &rider->ai.startPosition);
                BuildYawMatrix(matrix, -segment->m_HorizDir);
                Graphu64_TransformPoint(matrix, &offset, &local);
                goal = local.z / segment->m_HorizDist;
            } else {
                goal = 0.0f;
            }
            step = goal - throttle;
            if (step > limit) {
                step = limit;
            } else if (step < -limit) {
                step = -limit;
            }
            rider->change = Graphu64_ApproachValue(rider->change, step, 0.25f);
            throttle += rider->change;
        }
        break;
    }
    if (throttle > 1.0f) {
        throttle = 1.0f;
    } else if (throttle < 0.0f) {
        throttle = 0.0f;
    }
    rider->ai.moveTime = throttle;
    position = rider->ai.startPosition;
    position.x += segment->m_HorizDist * Gu_Sinf(segment->m_HorizDir);
    position.y += segment->m_VertDist;
    position.z += segment->m_HorizDist * Math_Cosf(segment->m_HorizDir);
    Graphu64_InterpolateVector(&rider->ai.desiredPosition, throttle, &rider->ai.startPosition, &position);
}

/**
 * Picks the nearest visible enemy player within the turret segment's range.
 * @behavior Walks g_transientPlayerList, skipping the turret's linked player, players with no health and, in team
 *    games, that player's teammates. A candidate needs a clear or self-hitting sweep between half heights. Stores
 *    the winner in ((Player *)rider->ai.sightTarget) and result->target with result->m_XZDistFrom, or NULL in both targets.
 * @param player The turret viewed as a player record; its definition holds the track.
 * @param rider Rider that receives the target.
 * @param result Receives target and distance; distance is not written without a target.
 * @hazard In team games the linked player pointer is dereferenced without a NULL check.
 */
void AI_DynTurretGetTargetInfo(Player *player, struct TurretSetupState *rider, BarrelTargetInfo *result) {
    f32 nearest;
    Player *best;
    CTurretIntelligence *segment;
    Player *other;
    f32 distance;
    f32 lift;
    s32 enemy;
    s32 valid;
    s32 blocked;
    CVector3 from;
    CVector3 to;

    nearest = 0.0f;
    best = 0;
    segment = (CTurretIntelligence *)(&((struct NavigationTrack *)(*(char * *)&player->definition))->segment);
    other = g_transientPlayerList.actorList;
    if (other != 0) {
        lift = (0.5f);
        do {
            distance = Graphu64_GetSquaredDistance(&player->pos, &other->pos);
            if (distance < segment->range * segment->range) {
                enemy = 0;
                if (player->actorParts[0].controller != other && other->health != 0) {
                    enemy = 1;
                    if (g_gameSettings.counters.teams != 0) {
                        enemy = ((Player *)player->actorParts[0].controller)->profile->team != other->profile->team;
                    }
                }
                if (enemy) {
                    Graphu64_SubtractVectors(&to, &other->pos, &player->pos);
                    from.x = rider->aim.x;
                    from.y = rider->aim.y;
                    from.z = rider->aim.z;
                    from = player->pos;
                    from.y += Gobjinst_GetActorHeight(player) * lift;
                    to = other->pos;
                    to.y += Gobjinst_GetActorHeight(other) * lift;
                    blocked = CCollision_SweepPoint(player, from, to, g_particleCollisionProbeResult);
                    valid = 1;
                    if (blocked != 0) {
                        valid = g_collisionCurrentActor->instance0 == other;
                    }
                    if (valid && (best == 0 || distance < nearest)) {
                        best = other;
                        nearest = distance;
                    }
                }
            }
            other = other->next;
        } while (other != 0);
    }
    if (best != 0) {
        rider->ai.sightTarget = (LevelActor *)best;
        result->m_XZDistFrom = Gu_Sqrtf(nearest);
        result->target = (LevelActor *)best;
    } else {
        result->target = 0;
        rider->ai.sightTarget = (LevelActor *)0;
    }
}

/**
 * Calls the direction-to-quaternion routine with an explicit result pointer.
 * @behavior Invokes CVector3_GetDirectionRotation2, which normalizes aim in place and fills rotation.
 * @param rotation Receives the quaternion.
 * @param aim Direction, modified.
 */
static inline void navRotation(CQuatern *rotation, CVector3 *aim) {
    ((void (*)(CQuatern *, CVector3 *))CVector3_GetDirectionRotation2)(rotation, aim);
}

/**
 * Expresses the offset between two points in the frame of a rotation matrix.
 * @behavior Writes to - from into local, then local transformed by the matrix transpose into out.
 * @param matrix Rotation matrix.
 * @param local Receives the difference.
 * @param out Receives the transformed difference, may be the same vector as to.
 * @param to End point.
 * @param from Start point.
 */
static inline void navProject(f32 *matrix, CVector3 *local, CVector3 *out, CVector3 *to, CVector3 *from) {
    Graphu64_SubtractVectors(local, to, from);
    Graphu64_TransformDirectionTranspose(matrix, local, out);
}


typedef struct NavWork {
    NavResult result;
    NavVec origin, destination, relative;
    f32 matrix[16];
    NavVec local;
    CQuatern rotation;
    NavVec aim;
    f32 heading;
} NavWork;

/* Installs a weapon record's handler table and routine pointers and, when its owner's id is 0x40C,
   clears its counters and sets its rate to 200 and its range and speed from k_turretInitialRange and k_turretInitialSpeeds. */


/** Run the object's update hook, then advance its timer and fire the expiry action when due. */


struct LevelActor;

/**
 * Runs one frame of turret aiming: chooses a target, turns and moves toward it and reports whether it may fire.
 * @behavior Object 1035 uses Barrel_UpdateTrackGoals, 1036 AI_DynTurretGetTargetInfo. For a target within
 *    m_SightRadius it computes elevation and heading error in the mount's frame at half heights, clamps the turn
 *    when limit is under 2 pi and calls Turret_Move with the visible motion type; otherwise it turns back to
 *    rider->ai.startYaw and level with the other type. It starts looping sound 3135 while
 *    turning and stops it when settled, applies Barrel_ApplyClampedTurn and eases rider->speed (the elevation)
 *    toward the target value.
 * @param actor Turret actor.
 * @param riderState Turret rider state, updated.
 * @return 1 when the target is within range and half of m_FireAngle on either side, otherwise 0.
 * @hazard For other object ids the target distance is read without having been set here.
 */
s32 Turret_TrackTarget(NavActor *actor, struct TurretSetupState *riderState) {
    NavWork work;
    Player *target;
    f32 heightScale;
    f32 maxTurn;
    f32 minTurn;
    f32 fireCone;
    f32 turnLimit;
    f32 turnedAimError;
    f32 aimError;
    f32 desiredSpeed;
    s32 inFireCone;
    u16 actorKind;
    CTurretIntelligence *turret;

    inFireCone = 0;
    turret = &(*(struct NavigationTrack * *)&actor->player.definition)->segment;
    work.heading = actor->player.heading - riderState->ai.startYaw;
    Graphu64_WrapPeriodicValue(&work.heading);
    actorKind = actor->player.objectId;
    switch (actorKind) {                              /* irregular */
    case 1035:
        Barrel_UpdateTrackGoals(&actor->actor, riderState, &work.result.targetInfo, 0, 1);
        break;
    case 1036:
        AI_DynTurretGetTargetInfo(&actor->player, riderState, &work.result.targetInfo);
        break;
    }
    target = ((Player *)riderState->ai.sightTarget);
    if ((target != NULL) && (work.result.targetInfo.m_XZDistFrom <= turret->m_SightRadius)) {
        heightScale = k_turretAimHeightScale;
        work.origin.v = actor->player.pos;
        desiredSpeed = Gobjinst_GetActorHeight(&actor->player);
        work.origin.v.y += desiredSpeed*heightScale;
        work.destination.v = target->pos;
        desiredSpeed = Gobjinst_GetActorHeight(target);
        work.destination.v.y += desiredSpeed*heightScale;
        work.aim.v.x = riderState->aim.x;
        work.aim.v.y = riderState->aim.y;
        work.aim.v.z = riderState->aim.z;
        /* SN64 struct-return ABI writes directly to the caller-supplied CQuatern. */
        navRotation(&work.rotation, &work.aim.v);
        MatrixFromQuaternion(&work.rotation.x, work.matrix);
        navProject(work.matrix, &work.local.v, &work.destination.v, &work.destination.v, &work.origin.v);
        Graphu64_AddVec3(&work.destination.v, &work.destination.v, &work.origin.v);
        Graphu64_SubtractVectors(&work.relative.v, &work.destination.v, &work.origin.v);
        desiredSpeed = Graphu64_GetVerticalAngle(&work.relative.v.x);
        aimError = Barrel_GetSignedAngleToPoint(&actor->actor, work.destination.v);
        work.result.targetInfo.m_DeltaAngle = aimError;
        if (work.result.targetInfo.m_XZDistFrom <= turret->range) {
            fireCone = turret->m_FireAngle * heightScale;
            if (aimError < 0.0f) {
                if (!(-aimError < fireCone)) {

                } else {
                    goto block_12;
                }
            } else if (aimError < fireCone) {
block_12:
                inFireCone = 1;
            }
        }
        turnLimit = turret->limit;
        if (turnLimit < k_turretTurnLimitThreshold) {
            maxTurn = turnLimit * k_turretMaximumTurnScale;
            turnedAimError = work.heading + aimError;
            if (maxTurn < turnedAimError) {
                aimError = maxTurn - work.heading;
            } else {
                minTurn = -maxTurn;
                if (turnedAimError < minTurn) {
                    aimError = minTurn - work.heading;
                }
            }
        }
        Turret_Move(&actor->actor, riderState, turret->m_TargetVisibleMotionType, target);
    } else {
        desiredSpeed = 0.0f;

        aimError = -work.heading;
        Turret_Move(&actor->actor, riderState, turret->m_TargetNotVisibleMotionType, target);
    }

    if (aimError<0.0f) {
        if (k_turretNegativeAimTolerance < -aimError) goto changed;
    } else if (k_turretPositiveAimTolerance < aimError) goto changed;
    if (riderState->speed != desiredSpeed) {
changed:
        Barrel_SetLoopingSound(actor, riderState, 3135);
    } else Barrel_StopActorLoopingSound(actor, riderState);
    /* The second ABI word is the actual rider pointer, used as such by this callee. */
    ((void (*)(void *, void *, f32, f32))Barrel_ApplyClampedTurn)(actor, riderState, turret->rate, aimError);
    riderState->speed = Graphu64_ApproachValue(riderState->speed, desiredSpeed, turret->rate);
    return inFireCone;
}

/**
 * Gives the quaternion that tilts straight up onto a turret actor's mounting direction.
 * @behavior Reads the three floats at offset 0x130 as a direction and passes a copy to
 *    CVector3_GetDirectionRotation2, which writes the quaternion to out.
 * @param out Address of the result quaternion.
 * @param actor Unused.
 * @param rotation Object holding the direction.
 * @return out.
 */
s32 Turret_BuildPlaneRot(s32 out, s32 actor, struct RotationObject *rotation) {
    f32 angles[3];
    angles[0] = rotation->turret.aim.x;
    angles[1] = rotation->turret.aim.y;
    angles[2] = rotation->turret.aim.z;
    ((void (*)(s32, f32 *))CVector3_GetDirectionRotation2)(out, angles);
    return out;
}
/**
 * Installs the turret's handlers and initial counters on a new actor.
 * @behavior Sets the mode table to g_turretDispatchTable and the four handlers (advance, damage, orientation,
 *    special effects). For type 1036 it also sets aim to (0, k_turretInitialRange, 0), clears the timer, sets
 *    remainingCount to 200 and speed to k_turretInitialSpeeds.
 * @param owner Actor whose type is tested.
 * @param record Actor state viewed as setup fields.
 */
void Turret_Construct(struct LevelActor *owner, struct TurretSetupState *record)
{
    record->ai.modeTable = g_turretDispatchTable;
    record->ai.advance = Turret_AdvanceRomEntry;
    record->ai.decreaseHealth = Turret_DecreaseHealthRomEntry;
    record->ai.calculateOrientation = Turret_CalcOrientMtxRomEntry;
    record->specialEffects = Turret_SpecialEffectsRomEntry;
    if (owner->type == 1036) {
        record->aim.x = 0;
        record->aim.z = 0;
        record->specialEffects = Turret_SpecialEffectsRomEntry;
        record->remainingCount = 200;
        record->timer = 0;
        record->aim.y = k_turretInitialRange;
        record->speed = k_turretInitialSpeeds;
    }
}

/**
 * Initializes a placed turret and requests its starting state.
 * @behavior Sets speed to k_turretInitialSpeeds[1] for type 1036, else 0, and the move time from the definition.
 *    When the world state bit is set it requests state 64. Otherwise definition flag 0x1000 clears actor flags
 *    0x2000 and 0x100, flag 0x800 clears 0x100 and requests state 0, and without it state 1 is requested. Zeroes
 *    the running action afterwards.
 * @param actor Turret actor with a valid definition.
 * @param turret Actor state viewed as setup fields.
 */
void Turret_Setup(LevelActor *actor, struct TurretSetupState *turret) {
    s32 flags;
    CPlatformIntelligence *record;

    record = &((ActorMotionResource *)actor->definition)->motion;
    if (actor->type == 1036) {
        turret->speed = (&k_turretInitialSpeeds)[1];
    } else {
        turret->speed = 0.0f;
    }
    turret->change = 0;
    turret->ai.moveTime = ((CTurretIntelligence *)record)->m_StartOffset;

    if (Rumble_TestActorStateBit(&g_world, actor) == 0) {
        if (record->flags & 0x1000) {
            flags = actor->flags & ~0x2000;
            flags = flags & ~0x100;
            actor->flags = flags;
        }
        if (record->flags & 0x800) {
            actor->flags =
                actor->flags & ~0x100;
            Actor_RequestActorState(actor, turret, 0);
        } else {
            Actor_RequestActorState(actor, turret, 1);
        }
    } else {
        Actor_RequestActorState(actor, turret, 64);
    }
    turret->ai.action = 0;
}

/**
 * Runs the turret's per-frame state hook and retires a timed turret.
 * @behavior Calls the mode hook when it and its function are set. For type 1036 it adds g_frameElapsedTime to timer and
 *    requests state 64 when timer exceeds k_turretStateTimeout or remainingCount is 0 or less.
 * @param actor Turret actor.
 * @param state Turret state with mode hook, count and timer.
 */
void Turret_Advance(char *actor, struct TurretSetupState *state) {
    InteractionModeInfo *hook = state->ai.modeInfo;

    if (hook != 0 && hook->update != 0) {
        hook->update(actor, state);
    }
    if (((struct LevelActor *)(actor))->type == 1036) {
        state->timer += g_frameElapsedTime;
        if (k_turretStateTimeout < state->timer || state->remainingCount <= 0) {
            Actor_RequestActorState(actor, state, 64);
        }
    }
}

/**
 * Selects the animation of the activation state.
 * @behavior Reads the word the track record names locked.
 * @param owner Turret whose track record is read.
 * @return That word when nonzero, otherwise 12100.
 */
int Turret_Anim_ACTIVATE(struct LevelActor *owner) {
    int activationAnimation = ((struct MenuRules *) owner->definition)->locked;
    if (activationAnimation != 0) {
        return activationAnimation;
    }
    return 12100;
}

/**
 * Leaves the activation state for the idle state once the event flag is raised.
 * @behavior Requests state 62 when eventEnabled is nonzero.
 * @param actor Turret actor.
 * @param eventSource Actor state holding the flag.
 */
void Turret_Code_ACTIVATE(void *actor, struct WeaponEventSource *eventSource) {
    if (eventSource->eventEnabled != 0) {
        Actor_RequestActorState(actor, eventSource, 62);
    }
}

/**
 * Watches for a target and starts firing.
 * @behavior Runs Turret_TrackTarget and requests state 63 when it returns nonzero.
 * @param actor Turret actor.
 * @param state Turret rider state.
 */
void Turret_Code_IDLE(void *actor, void *state) {
    if (Turret_TrackTarget(actor, state) != 0) {
        Actor_RequestActorState(actor, state, 63);
    }
}

/**
 * Keeps tracking while firing and returns to idle when the shot is lost.
 * @behavior Runs Turret_TrackTarget and requests state 62 when it returns 0.
 * @param actor Turret actor.
 * @param state Turret rider state.
 */
void Turret_Code_FIRE(void *actor, void *state) {
    if (Turret_TrackTarget(actor, state) == 0) {
        Actor_RequestActorState(actor, state, 62);
    }
}

/**
 * Performs the one-time effects of a turret's destruction.
 * @behavior Spawns the definition's flagged effects, clears the state's event word, sets the world state bit,
 *    dispatches the actor's links, clears actor flag 0x10000 and, unless world mode is 4, sets 0x08000000.
 * @param actor Turret actor with a valid definition.
 * @param state Actor motion state.
 */
void Turret_Setup_DEATH(void *actor, void *state) {
    LevelActor *actorView = actor;
    ActorMotionState *stateView = state;
    CPlatformIntelligence *motion;
    s32 clearedFlags;
    Shared_World *world;

    motion = &((ActorMotionResource *)actorView->definition)->motion;
    Barrel_SpawnFlaggedEffects(actor, state, 4, motion->eventMask, motion->secondaryEventMask);
    world = &g_world;
    stateView->ai.decreaseHealth = 0;
    Rumble_SetActorStateBit(world, actor, 1);
    Link_DispatchActorLinks(actor, 1, actor);
    clearedFlags = actorView->flags & 0xFFFEFFFF;
    actorView->flags = clearedFlags;
    if (world->mode != 4) {
        actorView->flags = clearedFlags | 0x08000000;
    }
}

/**
 * Removes a destroyed turret that was spawned as a scene effect once its pending action is raised.
 * @behavior Calls Animpool_ReleaseSceneEffect when animationPlayed is nonzero and actor flag 0x80000 is set.
 * @param actor Turret actor.
 * @param state Actor motion state.
 */
void Turret_Code_DEATH(LevelActor *actor, ActorMotionState *state) {
    if ((state->ai.animationPlayed != 0) && (actor->flags & 0x80000)) {
        Animpool_ReleaseSceneEffect(actor);
    }
}
/**
 * Shows the turret in response to a link event unless it is already recorded in the world state.
 * @behavior Sets actor->weaponFlags bits 0x2100 when the world state bit is clear.
 * @param actor Turret actor.
 * @param effectActor Unused.
 * @param unusedEvent Unused.
 */
void Turret_LinkEffect_MakeVisible(LevelActor *actor, void *effectActor, s32 unusedEvent) {
    if (Rumble_TestActorStateBit(&g_world, actor) == 0) {
        actor->weaponFlags |= 0x2100;
    }
}

/**
 * Builds the matrix that tilts straight up onto the object's mounting direction.
 * @behavior Reads the three floats at offset 0x130 as a direction, converts them with
 *    CVector3_GetDirectionRotation2 and writes the matrix.
 * @param object Object holding the direction.
 * @param matrix Receives the 4x4 matrix.
 */
static inline void build_rotation(struct RotationObject *object, f32 *matrix) {
    CQuatern rotation;
    CVector3 angles;

    angles.x = object->turret.aim.x;
    angles.y = object->turret.aim.y;
    angles.z = object->turret.aim.z;
    rotation = CVector3_GetDirectionRotation2(&angles);
    MatrixFromQuaternion(&rotation.x, matrix);
}


/* Returns whether a player may act on a target: never on its own linked object or an inactive
   target, always when the team rule g_teamScoringEnabled is off, otherwise only across different teams. */


/* Tests whether a viewer can see a target: raises both positions by their heights scaled by one half and casts
   a ray between them through CCollision_SweepPoint into g_particleCollisionProbeResult, returning 1 when nothing or the target itself
   blocks it. */




/**
 * Shows and wakes a variant 0 turret in response to a link event.
 * @behavior When the world state bit is clear and state->ai.mode is 0, calls Turret_LinkEffect_MakeVisible and
 *    requests state 1.
 * @param actor Turret actor.
 * @param state Actor state holding the variant.
 * @param unusedArg Passed through, unused by the callee.
 */
void Turret_LinkEffect_Activate(void *actor, WeaponFireState *state, s32 unusedArg) {
    if ((Rumble_TestActorStateBit(&g_world, actor) == 0) &&
        (state->ai.mode == 0)) {
        Turret_LinkEffect_MakeVisible(actor, state, unusedArg);
        Actor_RequestActorState(actor, state, 1);
    }
}

/**
 * Gives the orientation matrix of a turret actor's mounting direction.
 * @behavior Reads the three floats at offset 0x130 as a direction and writes the matrix that rotates up onto it.
 * @param ownerActor Unused.
 * @param object Object holding the direction.
 * @param out Receives the 4x4 matrix.
 */
void Turret_BuildPlaneOrient(void *ownerActor, struct RotationObject *object, f32 *out) {
    CQuatern orientation;
    CVector3 angles;

    angles.x = object->turret.aim.x;
    angles.y = object->turret.aim.y;
    angles.z = object->turret.aim.z;
    orientation = CVector3_GetDirectionRotation2(&angles);
    MatrixFromQuaternion(&orientation.x, out);
}

/**
 * Re-expresses a point in the frame of a tilted turret, keeping the pivot fixed.
 * @behavior Subtracts pivot, applies the transpose of the mounting rotation and adds pivot back.
 * @param ownerActor Unused.
 * @param object Object holding the mounting direction.
 * @param pivot Center of the rotation.
 * @param point Point transformed in place.
 */
void Turret_MoveTargetIntoTurretSpace(void *ownerActor, struct RotationObject *object, CVector3 *pivot, CVector3 *point) {
    f32 matrix[16];
    CVector3 offset;

    build_rotation(object, matrix);
    Graphu64_SubtractVectors(&offset, point, pivot);
    Graphu64_TransformDirectionTranspose(matrix, &offset, point);
    Graphu64_AddVec3(point, point, pivot);
}

/**
 * Poses the turret's gun and rotation nodes while the model is built.
 * @behavior For node m_GunNode applies the actor's pitch; for node m_RotNode applies targetHeading minus yaw
 *    with RollMatrix.
 * @param actor Matrix of the node being posed.
 * @param event Pose context with the node index and turret actor.
 */
void Turret_SpecialEffects(void *actor, Shared_PoseContext *event) {
    LevelActor *eventOwner;
    CTurretIntelligence *turretInfo;
    LevelActor *headingOwner;

    struct NavigationTrack *track;

    eventOwner = (LevelActor *)event->actor;
    track = (void *)eventOwner->definition;
    turretInfo = &track->segment;
    if (event->index == turretInfo->m_GunNode) {
        PitchMatrix(actor, eventOwner->pitch);
    }
    if (event->index == turretInfo->m_RotNode) {
        headingOwner = (LevelActor *)event->actor;
        RollMatrix(actor,
                      headingOwner->targetHeading -
                          headingOwner->yaw);
    }
}

/**
 * Applies damage to a turret and destroys it at zero health.
 * @behavior Subtracts m_Hits from health, clamps at 0 and requests state 64 when the result is 0.
 * @param actor Turret actor.
 * @param state Actor state holding health.
 * @param damage Damage record.
 */
void Turret_DecreaseHealth(void *actor, Dest *state, CDamageInfo *damage) {
    s32 health;

    health = state->health - damage->m_Hits;
    if (health < 0) {
        health = 0;
    }
    state->health = health;
    if (health == 0) {
        Actor_RequestActorState(actor, state, 64);
    }
}

/**
 * Decides whether a player is a legitimate turret target.
 * @behavior Rejects the turret's linked player and inactive targets, and in team games targets on the linked
 *    player's team.
 * @param self Turret viewed as a player record, holding the linked player.
 * @param trackerState Unused.
 * @param target Candidate player.
 * @return 1 when the candidate may be attacked, otherwise 0.
 * @hazard In team games linked is dereferenced without a NULL check.
 */
int AI_DynTurretOpposingPlayer(Player *self, int trackerState, Player *target) {
    Player *linked = self->actorParts[0].linkedPlayer;
    if (linked == target || target->health == 0) {
        return 0;
    }
    if (g_gameSettings.counters.teams != 0) { if (linked->profile->team == target->profile->team) { return 0; } } return 1;
}

/**
 * Tests whether the turret has a clear line to a player.
 * @behavior Sweeps between the two positions raised by half of each actor's height, writing
 *    g_particleCollisionProbeResult.
 * @param player Viewing turret.
 * @param rider Read for its aim, which does not affect the result.
 * @param other Target player.
 * @return 1 when nothing or other is hit, otherwise 0.
 */
s32 AI_DynTurretCanSeePlayer(Player *player, struct TurretSetupState *rider, Player *other) {
    CVector3 from;
    CVector3 to;
    f32 lift;
    s32 blocked;

    Graphu64_SubtractVectors(&to, &other->pos, &player->pos);
    lift = 0.5f;
    from.x = rider->aim.x;
    from.y = rider->aim.y;
    from.z = rider->aim.z;
    from = player->pos;
    from.y += Gobjinst_GetActorHeight(player) * lift;
    to = other->pos;
    to.y += Gobjinst_GetActorHeight(other) * lift;
    blocked = CCollision_SweepPoint(player, from, to, g_particleCollisionProbeResult);
    if (blocked != 0 && g_collisionCurrentActor->instance0 != other) {
        return 0;
    }
    return 1;
}

#if defined(VERSION_DE)
/* two stale words ahead of the up vector (0, 0.99999f): linker fill, read by nothing */
/* 800C19F0: world up, copied to the stack by CVector3_GetDirectionRotation2 (lw x3) */
CVector3 k_turretUpDirection = { 0.0f, 1.0f, 0.0f };
#endif

#if defined(VERSION_US)
/* two stale words ahead of the up vector ('RGBR', 0): linker fill, read by nothing */
/* world up, copied to the stack by CVector3_GetDirectionRotation2 */
#endif

#if defined(VERSION_EU)
/* two stale opcode words (lw v0,12(s0); lui a2,0x500) ahead of the up vector: linker fill, read by nothing */
/* world up, copied to the stack by CVector3_GetDirectionRotation2 */
#endif

#if defined(VERSION_DE) || defined(VERSION_EU_X)
#if defined(VERSION_DE)
/* Two unread padding words between the aim jitter table and the behaviour literals; nothing reads them. */
unsigned int g_difficultyAimJitterLinkerFill[2] = {
    0x00209EF4, 0x00209EF4,
};
#endif
#if defined(VERSION_EU_X)
/* two stale words (8.0f, 23.0f as bit patterns) ahead of the up vector: linker fill, read by nothing */
/* world up, copied to the stack by CVector3_GetDirectionRotation2 */
#endif
#endif

#if defined(VERSION_US)
/* two stale words ahead of the up vector ('RGBR', 0): linker fill, read by nothing */
const unsigned int g_turretUpDirectionLinkerFill[2] = {
    0x52474252, 0x00000000,
};
/* world up, copied to the stack by CVector3_GetDirectionRotation2 */
const CVector3 k_turretUpDirection = { 0.0f, 1.0f, 0.0f };
#endif

#if defined(VERSION_EU)
/* two stale opcode words (lw v0,12(s0); lui a2,0x500) ahead of the up vector: linker fill, read by nothing */
const unsigned int g_turretUpDirectionLinkerFill[2] = {
    0x8E02000C, 0x3C060500,
};
/* world up, copied to the stack by CVector3_GetDirectionRotation2 */
const CVector3 k_turretUpDirection = { 0.0f, 1.0f, 0.0f };
#endif

#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/* Both versions retain 8.0f and 23.0f immediately before world up. */
unsigned int g_turretUpDirectionLinkerFill[2] = {
    0x41000000, 0x41B80000,
};
/* world up, copied to the stack by CVector3_GetDirectionRotation2 */
CVector3 k_turretUpDirection = { 0.0f, 1.0f, 0.0f };
#endif

float k_turretVerticalAimUpperLimit = 0.999989986f;
float k_turretIdentityQuaternionW = 1.0f;
float k_turretVerticalAimLowerLimit = -0.999989986f;
f32 k_turretInvertedAimAngle = 1.57079649f;
float k_turretTurnAngleScale = 0.5f;
float k_turretQuaternionAngleScale = 0.5f;
float k_turretHeadingSineScale = 0.5f;
float k_turretHeadingCosineScale = 0.5f;

float k_turretAimHeightScale = 0.5f;
float k_turretTurnLimitThreshold = 6.28318596f;
float k_turretMaximumTurnScale = 0.5f;
float k_turretNegativeAimTolerance = 0.00999999978f;
float k_turretPositiveAimTolerance = 0.00999999978f;
float k_turretInitialRange = 1.0f;
