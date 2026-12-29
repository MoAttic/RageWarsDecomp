#include "Common/output.h"
#include "Common/game_session.h"
#include "Weapons/player_movement_interfaces.h"
#include "Ai/Player/scaled_updatetargetpitch.h"
#include "Behaviour/behaviour.h"
#include "Engine/contpad.h"
#include "Insthdr/insthdr_getactorshadowradius.h"
#include "Ai/Player/player_getammocapacity.h"
#include "Ai/ai_functions.h"
#include "Common/integerstate2c.h"
#include "Render/playerai_toggleforcemarker.h"
#include "Ai/shared_pickupgoalnode.h"
#include "types.h"
#include "Common/navigation_node_and_route_views.h"
#include "Engine/Unicol/instcol.h"
#include "Ai/Nav/farthest.h"
#include "Rsp/random_direction_and_affine_math.h"
#include "Ai/Nav/player.h"
#include "Ai/Nav/portal.h"

/* Resets a player controller: marks the active, requested and committed selections empty, sets the
   request kind to 0xB, clears the four link words to -1, resets the stage counters
   and 0x1C8 and the target list, installs the default table g_playerDefaultBehaviorTable through Scaled_SetBehaviorTable and mode
   2 through Scaled_SetBehaviourState_Player, zeroes the tracking values, runs the resets
   Nav_ResetWheelProbeState, Scaled_ResetBehaviorState and Scaled_ClearAuxiliaryBehaviorState, and clears the remaining state words. */


/**
 * Puts a computer player's controller into its starting state, with no route, goals or targets.
 * @behavior Sets `currentNode`, `previousNode`, `node`, `recentNodes`, `pickupGoal`, `routeState`, `patrolRoute`,
 * `fireTimer` and `previousPortalLink` to -1; sets `destination` to 11, `searchEnabled` to 1 and `stage` to 0xFFFF;
 * zeroes the goal tables, target, tracking and combat timer words.
 *    Installs g_playerDefaultBehaviorTable, selects behavior state 2 (running its enter callback), then calls
 *    Nav_ResetWheelProbeState, Scaled_ResetBehaviorState and Scaled_ClearAuxiliaryBehaviorState.
 * @param state Controller to reset, addressed through the Brain layout. state MUST NOT be NULL and its player
 *    word MUST already be set.
 */
void Nav_ResetPlayerState(s32 *state) {
    s32 i;
    s32 none;

    ((Brain *)state)->currentNode = -1;
    ((Brain *)state)->previousNode = -1;
    ((Brain *)state)->destination = 11;
    ((Brain *)state)->node = -1;
    ((Brain *)state)->goalCounters[0] = 0;
    ((Brain *)state)->goalCounters[1] = 0;
    ((Brain *)state)->goalCounters[2] = 0;
    none = -1;
    for (i = 3; i >= 0; i--) {
        ((Brain *)state)->recentNodes[i] = none;
    }
    ((Brain *)state)->pickupGoal = -1;
    ((Brain *)state)->stage = 0xFFFF;
    ((Brain *)state)->state = 0;
    ((Brain *)state)->matches = 0;
    ((Brain *)state)->searchEnabled = 1;
    ((Brain *)state)->goalHistory[0] = 0;
    ((Brain *)state)->target = 0;
    ((Brain *)state)->preferred = 0;
    ((Brain *)state)->routeObject = 0;
    ((Brain *)state)->routeState = -1;
    ((Brain *)state)->patrolRoute = -1;
    ((Brain *)state)->patrolPosition = 0;
    for (i = 0; i < 10; i++) {
        ((Brain *)state)->goalHistory[i] = 0;
        ((Brain *)state)->goalSlotsA[i] = 0;
        ((Brain *)state)->goalSlotsB[i] = 0;
    }
    ((Brain *)state)->arrived = 0;
    Scaled_SetBehaviorTable(state, &g_playerDefaultBehaviorTable);
    Scaled_SetBehaviourState(state, 2);
    ((Brain *)state)->tracking[0] = 0.0f;
    ((Brain *)state)->waitingFlag = 0;
    ((Brain *)state)->pursuitEndedFlag = 0;
    ((Brain *)state)->tracking[3] = ((Brain *)state)->tracking[4] = ((Brain *)state)->tracking[1] =
        ((Brain *)state)->tracking[2] = ((Brain *)state)->tracking[5] = ((Brain *)state)->tracking[6] =
        ((Brain *)state)->tracking[7] = ((Brain *)state)->tracking[0];
    Nav_ResetWheelProbeState(state);
    Scaled_ResetBehaviorState(state);
    Scaled_ClearAuxiliaryBehaviorState(state);
    ((Brain *)state)->frames = 0;
    ((Brain *)state)->visible = 0;
    ((Brain *)state)->fireTimer = -1;
    ((Brain *)state)->cooldown = 0;
    ((Brain *)state)->lastAttacker = 0;
    ((Brain *)state)->timer = 0;
    ((Brain *)state)->actionDelay = 0;
    ((Brain *)state)->alternateCountdown = 0;
    ((Brain *)state)->actionDuration = 0;
    ((Brain *)state)->pattern = 0;
    ((Brain *)state)->distance = 0;
    ((Brain *)state)->previousPortalLink = -1;
}

/* Nav_UpdateComputerPlayerStatus_Player.CPP */
/* Updates a computer player's brain for the frame: fixes its route start, runs its planner through Scaled_UpdateTargetPitch and its state callback, counts down its cooldown at 0x324, and for a displayed player sets the health meter from its health over the character's maximum (400 for kinds 11 and 12, 300 for 13 and 14, otherwise Player_GetMaxHealth_Player), as a percentage, rescaled for kind 14 by the difficulty g_difficulty; in the tutorial (g_gameSettings.counters) kind 11 also shows the timer and refills its ammunition, then the meter is drawn through OnScreen_SetFirstBarTarget or OnScreen_SetSecondBarTarget; finally it restarts a stalled player (state 0x12) through Scaled_HandlePlayerTimeout. */

/**
 * Runs the per-frame upkeep of a computer player: aim, behavior update, cooldown, tutorial health meter and stall
 * recovery.
 * @behavior Does nothing when player->computer is 0. Copies currentNode into previousNode when previousNode is -1,
 * calls
 *    Scaled_UpdateTargetPitch and the behavior's update callback, and counts a positive cooldown down. For a
 *    displayed player with g_gameSettings.counters.enabled set it updates a health bar: percent of 400 for
 *    characters 11 and 12, 300 for 13 and 14, else Player_GetMaxHealth; character 14's percent is folded into
 *    thirds by m_nTalsetLives. Character 11 also updates the shield bar and m_nBastilleTimer, clearing its input
 *    and fire words while the timer runs, then restores the shield to 100 and sets player state 2.
 *    While pose is 18 it increments resetState and calls Scaled_HandlePlayerTimeout.
 * @param brain Controller of the player. brain, its player and its behaviour pointer MUST be valid.
 * @hazard brain->behaviour is dereferenced without a NULL check.
 */
void Nav_UpdateComputerPlayerStatus(Brain *brain) {
    s32 health;
    s32 maximum;
    f32 meter;
    s32 kind;
    CGameStatus *tutorial;
    Player *player;

    if (brain->player->computer == 0) {
        return;
    }
    if (brain->previousNode == -1) {
        brain->previousNode = brain->currentNode;
    }
    Scaled_UpdateTargetPitch(brain);
    if (brain->behaviour->update.address != 0) {
        ((void (*)(Player *, s32))brain->behaviour->update.address)(brain->player, 0);
    }
    if (brain->cooldown > 0) {
        brain->cooldown--;
    }
    if (brain->player->profile->bossKind != 0) {
        health = brain->player->health >> 8;
        kind = brain->player->profile->character;
        if (kind == 11) {
            maximum = 400;
        } else if (kind == 12) {
            maximum = 400;
        } else if (kind == 14) {
            maximum = 300;
        } else if (kind == 13) {
            maximum = 300;
        } else {
            maximum = Player_GetMaxHealth(brain->player) >> 8;
        }
        meter = (f32)health / (f32)maximum * 100.0f;
        if (brain->player->profile->character == 14) {
            if (meter == 0.0f) {
                meter = (3 - g_gameSettings.counters.m_nTalsetLives) * 33;
            } else {
                meter *= 0.33333334f;
                meter += (2 - g_gameSettings.counters.m_nTalsetLives) * 33;
            }
            if (meter < 0.0f) {
                meter = 0.0f;
            }
        }
        tutorial = &g_gameSettings.counters;
        if (tutorial->enabled != 0) {
            if (brain->player->profile->character == 11) {
                OnScreen_SetFirstBarTarget((char *)&g_gameSession.hud, (f32)tutorial->m_nBastilleShield);
                if (tutorial->m_nBastilleTimer > 0) {
                    tutorial->m_nBastilleTimer--;
                    ContPad_ClearControllerInput((char *)&((Player *)brain->player)->tuning);
                    brain->waitingFlag = 0;
                    brain->pursuitEndedFlag = 0;
                }
                if (tutorial->m_nBastilleTimer == 0 && brain->player->health > 0) {
                    tutorial->m_nBastilleShield = 100;
                    tutorial->m_nBastilleTimer = -1;
                    Player_SetPlayerState(brain->player, brain->player, 2);
                }
            }
            if (brain->player->profile->bossKind == 1) {
                OnScreen_SetFirstBarTarget((char *)&g_gameSession.hud, meter);
            } else {
                OnScreen_SetSecondBarTarget((char *)&g_gameSession.hud, meter);
            }
        }
    }
    player = brain->player;
    if (player->pose == 18) {
        player->resetState++;
        Scaled_HandlePlayerTimeout(brain);
    }
}

f32 Graphu64_GetPointDistance(f32 *a, f32 *b);
f32 Nav_SteerTowardPoint(AiController *, CVector3 *, f32, f32);
void *Portal_GetStridedTableEntry(struct CNavData_t *object, int index);
struct CNavData_t; int Portal_FindLinkIndex(struct CNavData_t *graph, int from, int to);
s32 Scaled_AdvanceNodeQueue(AiController *);

/**
 * Follows the queued route: sets the destination, works through jump and platform links and advances the queue on
 * arrival.
 * @behavior Sets routeComplete and returns when mode or queue[0] is -1. Otherwise clears the link and hold flags,
 *    sets airPitchNode from point attributes 0x300000 and looks up the link into queue[0]. A kind 4 link sets
 *    kindFourLinkActive. A kind 8 link sets jumpLinkActive and steps linkTraversalPhase: walk to the current
 *    point, turn to the next point, wait, set actionFlags 0x10, and press again on movement flags 0x2000 or 0x1000.
 *    A kind 5 link walks to the current point, boards the node's platform (actionFlags 0x10), rides it and leaves
 *    when it is near the node endpoint, using holdMovement to wait. Within reach of queue[0] while it is the
 *    current point it pops the queue. The destination becomes queue[0]'s position, or home for point flag 2.
 * @param controller Controller to drive. controller and its player MUST be valid.
 * @hazard The search node from Portal_FindSearchNode and its platform are used without NULL checks.
 * @bug The link index is tested with link > 0, so link 0 is treated as no link.
 */
void Nav_SteerAlongRoute(AiController *controller) {
    CNavData *graph = &g_navigationGraph;
    CVector3 delta;
    Player *player;
    NavigationPoint *point;
    NavigationPoint *goal;
    NavigationPoint *start;
    NavigationPoint *entry;
    NavigationPortal *portal;
    NavigationSearchNode *node;
    LevelActor *ground;
    CVector3 *pos;
    f32 distance;
    f32 offset;
    f32 reach;
    f32 gap;
    s32 from;
    s32 link;
    s32 riding;
    s32 moving;

    player = controller->player;
    if (controller->mode != -1) {
        controller->routeComplete = 0;
        controller->holdMovement = 0;
        controller->airPitchNode = 0;
        controller->jumpLinkActive = 0;
        controller->kindFourLinkActive = 0;
        if (controller->queue[0] != -1) {
                point = Portal_GetGraphPoint(graph, controller->queue[0]);
                pos = &controller->player->pos;
                distance = Graphu64_GetPointDistance(pos, point);
                controller->airPitchNode = (navigation_attributes(point) & 0x300000) != 0;
                if (controller->queue[0] == controller->current) {
                    link = Portal_FindLinkIndex(graph, controller->previous, controller->queue[0]);
                } else {
                    link = Portal_FindLinkIndex(graph, controller->current, controller->queue[0]);
                }
                if (link > 0) {
                    portal = Portal_GetStridedTableEntry(graph, link);
                    if (portal->kind == 4) {
                        controller->kindFourLinkActive = 1;
                    }
                    if (portal->kind == 8) {
                        Graphu64_GetPointDistance(pos, Portal_GetGraphPoint(graph, controller->current));
                        goal = Portal_GetGraphPoint(graph, controller->queue[0]);
                        controller->jumpLinkActive = 1;
                        if (link != controller->previousPortalLink) {
                            controller->linkTraversalPhase = 0;
                            controller->previousPortalLink = link;
                        }
                        if (controller->linkTraversalPhase == 0) {
                            start = Portal_GetGraphPoint(graph, controller->current);
                            Graphu64_SubtractVectors(&delta, pos, &start->position);
                            if (!(Gu_Sqrtf(delta.x * delta.x + delta.z * delta.z) < g_jumpLinkStartDistance)) {
                                controller->destination = start->position;
                                return;
                            }
                            controller->linkTraversalPhase = 1;
                        }
                        if (controller->linkTraversalPhase == 1) {
                            controller->destination = goal->position;
                            offset = Nav_SteerTowardPoint(controller, &controller->destination, 2.0f, 0.0f);
                            if (offset < 0.0f ? g_jumpLinkNegativeAimTolerance < -offset : g_jumpLinkPositiveAimTolerance < offset) {
                                controller->holdMovement = 1;
                                return;
                            }
                            controller->linkTraversalPhase = 2;
                        }
                        if (controller->linkTraversalPhase == 2) {
                            controller->destination = goal->position;
                            controller->linkTraversalPhase = 3;
                            return;
                        }
                        if (controller->linkTraversalPhase == 3) {
                            controller->destination = goal->position;
                            controller->linkTraversalPhase = 4;
                            return;
                        }
                        if (controller->linkTraversalPhase == 4) {
                            controller->destination = goal->position;
                            controller->linkTraversalPhase = 5;
                            return;
                        }
                        if (controller->linkTraversalPhase == 5) {
                            controller->destination = goal->position;
                            player->actionFlags |= 0x10;
                            controller->linkTraversalPhase = 6;
                            return;
                        }
                        if (controller->linkTraversalPhase == 6) {
                            {
                            s32 jumping, falling;
                            moving = controller->player->movementFlags;
                            jumping = moving & 0x2000;
                            falling = moving & 0x1000;
                            if (jumping || falling) {
                                controller->linkTraversalPhase = 2;
                            }
                            }
                            controller->destination = goal->position;
                        }
                    } else if (portal->kind == 5) {
                        if (controller->linkTraversalPhase == 0) {
                            entry = Portal_GetGraphPoint(graph, controller->current);
                            if (!(Graphu64_GetPointDistance(pos, entry) < g_platformLinkStartDistance)) {
                                controller->destination = entry->position;
                                return;
                            }
                            controller->linkTraversalPhase = 1;
                        }
                        if (controller->linkTraversalPhase == 1) {
                            node = Portal_FindSearchNode(graph, controller->current);
                            if (Graphu64_GetPointDistance(&node->platform->pos, &node->endpoint) < g_platformBoardingDistance) {
                                controller->destination = node->platform->pos;
                                player->actionFlags |= 0x10;
                                controller->linkTraversalPhase = 2;
                                return;
                            }
                            controller->destination = node->endpoint;
                            controller->holdMovement = 1;
                        }
                        if (controller->linkTraversalPhase == 2) {
                            riding = 0;
                            ground = (LevelActor *)InstHdr_GetEnabledItemValue(controller->player);
                            if (ground != 0) {
                                riding = ((ActorMotionResource *)ground->definition)->head.kind == 2;
                            }
                            Graphu64_SubtractVectors(&delta, pos, &((NavigationSearchNode *)Portal_FindSearchNode(graph, controller->current))->platform->pos);
                            gap = Gu_Sqrtf(delta.x * delta.x + delta.z * delta.z);
                            if (riding != 0 && gap < g_platformRiderHorizontalTolerance) {
                                controller->linkTraversalPhase = 3;
                            } else {
                                controller->destination = ((NavigationSearchNode *)Portal_FindSearchNode(graph, controller->current))->platform->pos;
                                return;
                            }
                        }
                        if (controller->linkTraversalPhase == 3) {
                            riding = 0;
                            ground = (LevelActor *)InstHdr_GetEnabledItemValue(controller->player);
                            if (ground != 0) {
                                riding = ((ActorMotionResource *)ground->definition)->head.kind == 2;
                            }
                            if (riding == 0) {
                                controller->linkTraversalPhase = 0;
                            }
                            point = Portal_GetGraphPoint(graph, controller->queue[0]);
                            node = Portal_FindSearchNode(graph, controller->queue[0]);
                            if (Graphu64_GetPointDistance(&node->platform->pos, &node->endpoint) < g_platformExitEndpointDistance) {
                                controller->destination = point->position;
                                player->actionFlags |= 0x10;
                            } else {
                                controller->destination = point->position;
                                controller->holdMovement = 1;
                                return;
                            }
                        }
                    } else {
                        controller->linkTraversalPhase = 0;
                    }
                } else {
                    controller->linkTraversalPhase = 0;
                }
                if (controller->queue[1] == -1) {
                    reach = g_routeFinalNodeReach;
                } else {
                    reach = g_routeIntermediateNodeReach;
                    if (navigation_point_flags(point) & 0x100) {
                        reach = g_routeFinalNodeReach;
                    }
                }
                if (distance < reach && controller->current == controller->queue[0]) {
                    if (Scaled_AdvanceNodeQueue(controller) == 0) {
                        return;
                    }
                }
        } else {
            controller->routeComplete = 1;
            return;
        }
    } else {
        controller->routeComplete = 1;
        return;
    }
    if (controller->queue[0] != -1) {
        point = Portal_GetGraphPoint(graph, controller->queue[0]);
        if (navigation_point_flags(point) & 2) {
            controller->destination = controller->home;
            return;
        }
        controller->destination = point->position;
    }
}


/**
 * Rotates a horizontal direction a quarter turn in place, the counterpart of navigationTurnRight.
 * @behavior Maps (x, z) to (-z, x) and sets y to 0.
 * @param direction Direction rotated in place.
 */
static __inline__ void navigationTurnLeft(CVector3 *direction) {
    direction->y = direction->x;
    direction->x = -direction->z;
    direction->z = direction->y;
    direction->y = 0.0f;
}
/**
 * Rotates a horizontal direction a quarter turn in place, the counterpart of navigationTurnLeft.
 * @behavior Maps (x, z) to (z, -x) and sets y to 0.
 * @param direction Direction rotated in place.
 */
static __inline__ void navigationTurnRight(CVector3 *direction) {
    direction->y = direction->x;
    direction->x = direction->z;
    direction->z = -direction->y;
    direction->y = 0.0f;
}
/**
 * Turns the player toward the route destination and sets its forward and strafe inputs.
 * @behavior Does nothing when routeComplete is set. Without movement flag 0x1000 it calls Nav_SteerTowardPoint,
 *    sets forward from the facing against the direction to the destination and strafe from a correction along the
 *    perpendicular of the current-point-to-destination line. With flag 0x1000 it steers and sets forward only
 *    beyond g_playerSteeringFallDistance and within the fall aim angles. With flag 0x2000 or 0x1000 on an
 *    airPitchNode it pitches toward the destination and overrides forward. Pose 15 sets forward by whether the
 *    player is above the destination. holdMovement zeroes forward and strafe.
 * @param controller Controller to drive. controller and its player MUST be valid.
 * @hazard controller->current indexes the point table without a check against -1.
 */
void Nav_UpdatePlayerSteering(AiController *controller) {
    CNavData *graph;
    CVector3 delta;
    CVector3 desired;
    CVector3 facing;
    CVector3 tangent;
    CVector3 *destination;
    CVector3 *position;
    Player *player;
    f32 value;
    f32 angle;
    f32 distance;
    f32 projection;
    s32 jumping;
    s32 falling;

    if (controller->routeComplete == 0) {
        destination = &controller->destination;
        jumping = controller->player->movementFlags & 0x2000;
        player = controller->player;
        position = &player->pos;
        falling = player->movementFlags & 0x1000;
        Graphu64_SubtractVectors(&delta, destination, position);
        distance = Gu_Sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
        graph = &g_navigationGraph;
        if (falling) {
            if (g_playerSteeringFallDistance < distance) {
                angle = Nav_SteerTowardPoint(controller, destination, 2.0f, 0.0f);
                if (angle < 0.0f ? -angle < g_playerSteeringNegativeFallAngle : angle < g_playerSteeringPositiveFallAngle) {
                    player->forward = g_playerSteeringFallForward;
                }
                if ((jumping || falling) && controller->airPitchNode) {
                    value = delta.y;
                    Scaled_SetPitchFromAngle(controller, XMath_EvaluateArcTangentTwo(value, Gu_Sqrtf(delta.x * delta.x + delta.z * delta.z)), 1);
                    player->forward = g_playerSteeringAirPitchForward;
                }
            }
        } else {
            Nav_SteerTowardPoint(controller, destination, 2.0f, 0.0f);
            angle = controller->player->heading + g_playerSteeringHeadingOffset;
            facing.x = Gu_Sinf(angle);
            facing.y = 0.0f;
            facing.z = Math_Cosf(angle);
            angle = XMath_EvaluateArcTangentTwo(controller->destination.z - position->z, controller->destination.x - position->x);
            desired.x = Math_Cosf(angle);
            desired.y = 0.0f;
            desired.z = Gu_Sinf(angle);
            player->forward = desired.x * facing.x + desired.y * facing.y + desired.z * facing.z;
            if (graph != 0 && controller->current != -1) {
                angle = 0.0f;
            }
            tangent = ((NavigationPoint *)Portal_GetGraphPoint(graph, controller->current))->position;
            tangent.x -= controller->destination.x;
            tangent.z -= controller->destination.z;
            navigationTurnLeft(&tangent);
            value = XMath_EvaluateArcTangentTwo(tangent.z, tangent.x);
            tangent.x = Math_Cosf(value);
            tangent.z = Gu_Sinf(value);
            projection = desired.x * tangent.x + desired.y * tangent.y + desired.z * tangent.z;
            tangent.x *= projection;
            tangent.z *= projection;
            navigationTurnRight(&facing);
            tangent.z = tangent.x * facing.x + tangent.z * facing.z;
            player->strafe = tangent.z;
        }
        if ((jumping || falling) && controller->airPitchNode) {
            value = delta.y;
            Scaled_SetPitchFromAngle(controller, XMath_EvaluateArcTangentTwo(value, Gu_Sqrtf(delta.x * delta.x + delta.z * delta.z)), 1);
            player->forward = g_playerSteeringAirForward;
        }
        if (controller->player->pose == 15) {
            if (position->y > controller->destination.y) {
                player->forward = g_playerSteeringDescendingPoseForward;
            } else {
                player->forward = g_playerSteeringAscendingPoseForward;
            }
        }
        if (controller->holdMovement) {
            player->strafe = 0.0f;
            player->forward = 0.0f;
        }
    }
}

f32 Nav_SteerTowardPoint(AiController *, CVector3 *, f32, f32);


/**
 * Moves along the route while facing the target, and runs the attack behavior.
 * @behavior With a target and no jump link, kind 4 link or link phase active it turns toward the target's player
 *    and calls Portal_DispatchActorBehavior; otherwise it turns toward the destination. Unless routeComplete is
 *    set, it then sets forward and strafe by projecting the normalized, line-corrected direction to the destination
 *    onto the facing axes. Movement flag 0x1000 instead steers toward the destination beyond
 *    g_targetSteeringFallDistance. Flags 0x2000 or 0x1000 on an airPitchNode, pose 15 and holdMovement override
 *    forward, strafe and pitch as in Nav_UpdatePlayerSteering.
 * @param controller Controller to drive. controller and its player MUST be valid.
 * @hazard controller->current indexes the point table without a check against -1.
 */
void Nav_UpdateTargetSteering(AiController *controller) {
    CNavData *graph;
    AiTarget *target;
    CVector3 delta;
    CVector3 desired;
    CVector3 facing;
    CVector3 tangent;
    CVector3 steer;
    CVector3 *destination;
    CVector3 *position;
    Player *player;
    f32 value;
    f32 angle;
    f32 distance;
    f32 projection;
    s32 jumping;
    s32 falling;

    target = controller->target;
    if (target == 0 || controller->jumpLinkActive != 0 || controller->kindFourLinkActive != 0 || controller->linkTraversalPhase != 0) {
        Nav_SteerTowardPoint(controller, &controller->destination, 2.0f, 0.0f);
    } else {
        Nav_SteerTowardPoint(controller, &target->record.actorParts[0].linkedPlayer->pos, 2.0f, 0.0f);
        Portal_DispatchActorBehavior(controller);
    }
    if (controller->routeComplete == 0) {
        destination = &controller->destination;
        jumping = controller->player->movementFlags & 0x2000;
        player = controller->player;
        position = &player->pos;
        falling = player->movementFlags & 0x1000;
        Graphu64_SubtractVectors(&delta, destination, position);
        distance = Gu_Sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
        graph = &g_navigationGraph;
        if (falling) {
            if (g_targetSteeringFallDistance < distance) {
                angle = Nav_SteerTowardPoint(controller, destination, 2.0f, 0.0f);
                if (angle < 0.0f ? -angle < g_targetSteeringNegativeFallAngle : angle < g_targetSteeringPositiveFallAngle) {
                    player->forward = g_targetSteeringFallForward;
                }
                if ((jumping || falling) && controller->airPitchNode) {
                    value = delta.y;
                    Scaled_SetPitchFromAngle(controller, XMath_EvaluateArcTangentTwo(value, Gu_Sqrtf(delta.x * delta.x + delta.z * delta.z)), 1);
                    player->forward = g_targetSteeringAirPitchForward;
                }
            }
        } else {
            angle = controller->player->heading + g_targetSteeringHeadingOffset;
            facing.x = Gu_Sinf(angle);
            facing.y = 0.0f;
            facing.z = Math_Cosf(angle);
            desired.x = controller->destination.x - position->x;
            desired.z = controller->destination.z - position->z;
            desired.y = 0.0f;
            if (graph != 0 && controller->current != -1) {
                angle = 0.0f;
            }
            tangent = ((NavigationPoint *)Portal_GetGraphPoint(graph, controller->current))->position;
            tangent.x -= controller->destination.x;
            tangent.z -= controller->destination.z;
            navigationTurnLeft(&tangent);
            value = XMath_EvaluateArcTangentTwo(tangent.z, tangent.x);
            tangent.x = Math_Cosf(value);
            tangent.z = Gu_Sinf(value);
            projection = desired.x * tangent.x + desired.y * tangent.y + desired.z * tangent.z;
            tangent.x *= projection;
            tangent.z *= projection;
            steer.x = desired.x + tangent.x;
            steer.y = 0.0f;
            steer.z = desired.z + tangent.z;
            Graphu64_NormalizeVec3(&steer);
            player->forward = steer.x * facing.x + steer.y * facing.y + steer.z * facing.z;
            navigationTurnRight(&facing);
            player->strafe = steer.x * facing.x + steer.z * facing.z;
        }
        if ((jumping || falling) && controller->airPitchNode) {
            value = delta.y;
            Scaled_SetPitchFromAngle(controller, XMath_EvaluateArcTangentTwo(value, Gu_Sqrtf(delta.x * delta.x + delta.z * delta.z)), 1);
            player->forward = g_targetSteeringAirForward;
        }
        if (controller->player->pose == 15) {
            if (position->y > controller->destination.y) {
                player->forward = g_targetSteeringDescendingPoseForward;
            } else {
                player->forward = g_targetSteeringAscendingPoseForward;
            }
        }
        if (controller->holdMovement) {
            player->strafe = 0.0f;
            player->forward = 0.0f;
        }
    }
}

/* Return the signed heading error after applying the offset and wrapping to -pi..pi.
 * If the error's magnitude exceeds the turn-rate threshold, apply steering in the error's direction.
 * The 60, 30, 10 and 4 degree cutoffs select full, half, quarter, eighth or tenth lock.
 * Pass the gear-selected speed sum in radians to Scaled_SetPitchFromAngle, which applies the
 * difficulty scale. The helper's third parameter receives the turn rate and is unused. */



#if !(defined(VERSION_US_REV1))

#endif
#if !(defined(VERSION_US_REV1))

#endif
#if defined(VERSION_US_REV1)

#endif
#if defined(VERSION_US_REV1)

#endif
/**
 * Turns the player toward a point, steering harder the larger the heading error, and applies the aim pitch.
 * @behavior Computes the signed angle to the point plus offset, wrapped to -pi..pi. When its magnitude exceeds
 *    rate degrees it sets player->steer to the error's sign scaled by 1 above 60 degrees, 0.5 above 30, 0.25 above
 *    10, 0.125 above 4, else 0.1; otherwise steer is left unchanged. It then calls Scaled_SetPitchFromAngle with
 *    speed[1] + speed[3] in gear 2, else speed[0] + speed[2], converted from degrees to radians.
 * @param brain Controller whose player is steered. brain and its player MUST be valid.
 * @param target Point to turn toward.
 * @param rate Dead zone in degrees, also passed on truncated to Scaled_SetPitchFromAngle, which ignores it.
 * @param offset Angle in radians added to the heading error.
 * @return The signed heading error in radians, offset included.
 */
f32 Nav_SteerTowardPoint(AiController *brain, CVector3 *target, f32 rate, f32 offset) {
    f32 angle;
    f32 direction;
    f32 limit;
    f32 scale;

    angle = Barrel_GetSignedAngleToPoint(brain->player, *target) + offset;
    if (angle > 3.141593f) {
        angle -= 6.283186f;
    } else if (angle < -3.141593f) {
        angle += 6.283186f;
    }
    direction = -1.0f;
    if (angle > 0.0f) {
        direction = 1.0f;
    }
    limit = rate * 0.017453294f;
    if (angle < 0.0f ? limit < -angle : limit < angle) {
        if (angle < 0.0f ? 1.0471977f < -angle : 1.0471977f < angle) {
            brain->player->steer = direction;
        } else {
            if (angle < 0.0f ? 0.52359885f < -angle : 0.52359885f < angle) {
                scale = 0.5f;
            } else if (angle < 0.0f ? 0.17453295f < -angle : 0.17453295f < angle) {
                scale = 0.25f;
            } else if (angle < 0.0f ? 0.06981318f < -angle : 0.06981318f < angle) {
                scale = 0.125f;
            } else {
                scale = 0.1f;
            }
            brain->player->steer = direction * scale;
        }
    }
    Scaled_SetPitchFromAngle(brain, (brain->player->actorParts[1].gear == 2 ? brain->previousPitch + brain->previousPitchDelta : brain->initialPitch + brain->pitchDelta) * 0.017453294f, (s32)rate);
    return angle;
}

/* The gap after the aim jitter constants varies by image. The US halfwords
 * also occur in the m_Speed member record in the debug data. */
#if defined(VERSION_US)
const u16 g_aimJitterMemberFill[4] = { 28, 0, 8, 8 };
#elif defined(VERSION_EU)
/* Copy of __osLeoAbnormalResume + 0x38, five 4 KiB pages earlier. */
const u32 g_aimJitterLeoFill[2] = { 0x1440FFFD, 0 };
#elif defined(VERSION_EU_X)
unsigned int k_playerPointerAndByteScale[2] = {
    0x00229F54, 0x3B800000,
};
#endif

/**
 * Computes the pitch angle in degrees and the distance from the player to the controller's target.
 * @behavior With a target, measures from the player position to brain->targetPosition, writes the 3D length to
 *    distance, and writes atan2 of the vertical offset (corrected by target minus own view height) over the
 *    horizontal distance to initialPitch. The target height is scaled by g_targetPitchHeightScale, and again by
 *    g_fragTagTargetHeightScale when m_bFragTagOn and the target profile's bonus byte are set. A zero horizontal
 *    distance gives the down or up limit angle. Without a target initialPitch is 0. previousPitch is set to initialPitch.
 * @param object Controller of the computer player, read as an AiController. object and its player MUST be valid.
 */
void Scaled_UpdateTargetPitch(Brain *object) {
    void *memory = object;
    AiController *brain = memory;
    CVector3 origin, delta;
    f32 ownHeight, targetHeight, correction, vertical, horizontal, zero;
    Player *target;
    if (brain->target) {
        origin = brain->player->pos;
        Player_GetPlayerViewTranslation(brain->player, &delta.x);
        ownHeight = delta.y - brain->player->pos.y;
        target = brain->target->record.actorParts[0].linkedPlayer;
        if (target->computer) {
            Player_GetPlayerViewTranslation(target, &delta.x);
            targetHeight = delta.y - target->pos.y;
        } else targetHeight = target->view5DC->position.y - target->pos.y;
        targetHeight *= g_targetPitchHeightScale;
        if (g_gameSettings.counters.m_bFragTagOn && target->profile->bonus) targetHeight *= g_fragTagTargetHeightScale;
        delta = brain->targetPosition;
        delta.x -= origin.x;
        delta.y -= origin.y;
        delta.z -= origin.z;
        correction = targetHeight - ownHeight;
        brain->distance = Gu_Sqrtf(delta.x*delta.x + delta.y*delta.y + delta.z*delta.z);
        vertical = delta.y;
        delta.y = 0.0f;
        vertical += correction;
        zero = delta.y;
        horizontal = Gu_Sqrtf(delta.x*delta.x + delta.z*delta.z);
        if (horizontal == zero) {
            if (vertical < zero) brain->initialPitch = g_targetPitchDownAngle;
            else brain->initialPitch = g_targetPitchUpAngle;
        } else brain->initialPitch = XMath_EvaluateArcTangentTwo(vertical, horizontal) * g_targetPitchRadiansToDegrees;
    } else brain->initialPitch = 0.0f;
    brain->previousPitch = brain->initialPitch;
}

/**
 * Binds a controller to its player and resets its AI state.
 * @behavior Stores player in the controller's first word and calls Nav_ResetPlayerState.
 * @param state Controller storage. state MUST NOT be NULL.
 * @param player Address of the player record.
 */
void Scaled_InitPlayerState(int *state, int player) {
    *state = player;
    Nav_ResetPlayerState(state);
}

/**
 * Empties the queued route.
 * @behavior Sets all four queue entries to -1.
 * @param controller Controller whose queue is cleared. controller MUST NOT be NULL.
 */
void Scaled_ClearNodeQueue(AiController *controller)
{
    s32 i;
    s32 empty;
    empty = -1;
    i = 3;
    do {
        controller->queue[i] = empty;
        i -= 1;
    } while (i >= 0);
}

/* Pops the front of a four-entry queue of a record: shifts the entries down one,
   marks the last empty with -1 and returns whether an entry remains at the front. */

/**
 * Drops the front point of the route queue.
 * @behavior Shifts queue entries 1 to 3 down by one and sets the last entry to -1.
 * @param queue Controller whose queue is advanced. queue MUST NOT be NULL.
 * @return 1 when the new front entry is not -1, otherwise 0.
 */
s32 Scaled_AdvanceNodeQueue(AiController *queue) {
    s32 i;

    for (i = 1; i < 4; i++) {
        queue->queue[i - 1] = queue->queue[i];
    }
    queue->queue[3] = -1;
    return queue->queue[0] != -1;
}

/**
 * Chooses the behavior table that behavior state lookups use.
 * @behavior Stores value in controller->table. The current behaviour entry is not changed.
 * @param object Controller to change. object MUST NOT be NULL.
 * @param value First table of the chain.
 */
void Scaled_SetBehaviorTable(AiController *object, AiBehaviourTable *value) {
    object->table = value;
}

/**
 * Switches the controller to a behavior state and runs that behavior's enter callback.
 * @behavior Stores behaviourId in controller->state, then searches the table chain for the first entry with that
 *    id; each entry list ends at id -1. On a match it stores the entry in controller->behaviour and calls its
 *    enter callback, when nonzero, with the player and 0. Without a match state keeps the new id and behaviour
 *    keeps the old entry.
 * @param controller Controller to change. controller MUST NOT be NULL.
 * @param behaviourId Behavior id to select.
 * @return 1 when an entry was found, otherwise 0.
 */
s32 Scaled_SetBehaviourState(AiController *controller, s32 behaviourId) {
    AiBehaviourTable *node;
    AiBehaviourEntry *entry;
    AiBehaviourEntry *found;
    void (*callback)(Player *, s32);

    node = controller->table;
    found = 0;
    controller->state = behaviourId;
    while (node != 0) {
        entry = node->entries;
        if (entry->id != -1) {
            while (entry->id != -1) {
                if (entry->id == behaviourId) {
                    found = entry;
                    node = 0;
                    break;
                }
                entry++;
            }
        }
        if (node != 0) node = node->next;
    }
    if (found == 0) return 0;
    controller->behaviour = found;
    callback = (void (*)(Player *, s32))found->enter.address;
    if (callback != 0) callback(controller->player, 0);
    return 1;
}

/**
 * Sets the player's pitch input from an aim angle.
 * @behavior Writes the negated product of amount and g_difficultyAimAmountScale to player->pitch.
 * @param controller Controller whose player is pitched; NULL does nothing.
 * @param amount Pitch angle in radians.
 * @param rate Unused.
 */
void Scaled_SetPitchFromAngle(AiController *controller, float amount, s32 rate) {
    float result = amount * g_difficultyAimAmountScale;
    if (controller != 0) {
        controller->player->pitch = -result;
    }
}

/**
 * Gives access to the position of the controlled player.
 * @behavior Returns the address of player->pos without copying it.
 * @param controller Controller to read. controller and its player MUST be valid.
 * @return Pointer to the live player position.
 */
CVector3 *Scaled_GetControllerPosition(AiController *controller) {
    return &controller->player->pos;
}

/**
 * Measures how far the player is from a navigation point.
 * @behavior Passes the player position and the point nodeId of g_navigationGraph to Graphu64_GetPointDistance.
 * @param controller Controller to read. controller and its player MUST be valid.
 * @param nodeId Navigation point index.
 * @return The distance in world units.
 * @hazard nodeId is not range checked.
 */
f32 Scaled_DistanceToNode(AiController *controller, s32 nodeId) {
    return Graphu64_GetPointDistance(&controller->player->pos.x, Portal_GetGraphPoint(&g_navigationGraph, nodeId));
}

/**
 * Clears the per-behavior scratch words so a newly entered behavior starts fresh.
 * @behavior Sets behaviorStateWordA and behaviorStateWordB to 0 and behaviorResetFlag to 1.
 * @param object Controller to reset. object MUST NOT be NULL.
 */
void Scaled_ResetBehaviorState(void *object) {
    AiController *controller = object;
    controller->behaviorStateWordA = 0;
    controller->behaviorStateWordB = 0;
    controller->behaviorResetFlag = 1;
}

/**
 * Clears the movement flags that route following leaves behind.
 * @behavior Zeroes routeComplete, airPitchNode, jumpLinkActive, kindFourLinkActive and holdMovement.
 *    linkTraversalPhase is not changed.
 * @param controller Controller to clear. controller MUST NOT be NULL.
 */
void Scaled_ClearAuxiliaryBehaviorState(AiController *controller) {
    controller->routeComplete = 0;
    controller->airPitchNode = 0;
    controller->jumpLinkActive = 0;
    controller->kindFourLinkActive = 0;
    controller->holdMovement = 0;
}

/**
 * Tests whether one player has an unobstructed line to another.
 * @behavior Raises both positions by g_difficultyAimHeightOffset and calls CCollision_SweepPoint between them,
 *    writing g_particleCollisionProbeResult.
 * @param fromRef Address of the viewing player pointer, such as a controller.
 * @param target Target player.
 * @return 0 when fromRef or target is NULL or something other than target is hit; 1 when the sweep is clear or
 *    hits target.
 */
s32 Scaled_HasLineOfSight(Player **fromRef, Player *target) {
    CVector3 first;
    CVector3 second;

    if (fromRef == 0 || target == 0) {
        return 0;
    }

    first = (*fromRef)->pos;
    second = target->pos;
    first.y += g_difficultyAimHeightOffset;
    second.y += g_difficultyAimHeightOffset;
    if (CCollision_SweepPoint(*fromRef, first, second, &g_particleCollisionProbeResult) != 0) {
        return g_collisionCurrentActor->instance0 == target;
    }
    return 1;
}

/**
 * Classifies the current behavior state for target-dependent transitions.
 * @behavior Compares controller->state against 1, 3 through 7 and 13.
 * @param controller Controller to test. controller MUST NOT be NULL.
 * @return 1 for those states, otherwise 0.
 */
s32 Scaled_MatchesBehaviorStateFilter(AiController *controller) {
    s32 state;

    state = controller->state;
    if (state >= 8) {
        goto ge_8;
    }
    if (state >= 3) {
        goto ret1;
    }
    if (state == 1) {
        goto ret1;
    }
    goto ret0;
ge_8:
    if (state != 13) {
        goto ret0;
    }
ret1:
    return 1;
ret0:
    return 0;
}

/**
 * Tests whether the computer player is in the pickup-seeking behavior.
 * @behavior Compares controller->state with 8.
 * @param object Controller to test. object MUST NOT be NULL.
 * @return 1 when the state is 8, otherwise 0.
 */
int Scaled_IsSeekingPickup(AiController *object) {
    return object->state == 8;
}

/**
 * Gives the character's engagement value adjusted for the player's difficulty.
 * @behavior Multiplies definition->accuracy by g_difficultyEngagementScale, then by
 *    g_difficultyEngagementDefaultMultiplier at difficulty 0 or g_difficultyEngagementOtherMultiplier at 2;
 *    difficulty 1 is unscaled. Any other difficulty is rewritten to 0 in the player profile and treated as 0.
 * @param controller Controller to read. Its player, definition and profile MUST be valid.
 * @return The scaled engagement value.
 */
f32 Scaled_GetDifficultyEngagementAdjustment(AiController *controller)
{
  Player *object;
    Character *definition;
  u8 state;
  f32 difficultyMultiplier;
  f32 engagementAdjustment;
  object = controller->player;
    definition = object->definition;
  state = object->profile->difficulty;
  engagementAdjustment = definition->accuracy;
  engagementAdjustment = engagementAdjustment * g_difficultyEngagementScale;
  switch (state)
  {
    case 1:
      goto done;

    default:
      controller->player->profile->difficulty = 0;

    case 0:
      difficultyMultiplier = g_difficultyEngagementDefaultMultiplier;
      break;

    case 2:
      difficultyMultiplier = g_difficultyEngagementOtherMultiplier;
      break;

  }

  engagementAdjustment *= difficultyMultiplier;
  done:
  return engagementAdjustment;

}

/**
 * Gives the character's aggression adjusted for the player's difficulty.
 * @behavior Multiplies definition->aggressiveness by g_aiAggressionBaseScale, then by the easy scale at difficulty 0
 *    or the hard scale at 2; difficulty 1 is unscaled. Any other difficulty is rewritten to 0 in the player
 *    profile and treated as 0.
 * @param controller Controller to read. Its player, definition and profile MUST be valid.
 * @return The scaled aggression.
 */
f32 Scaled_GetScaledAggression(AiController *controller) {
    f32 value;
    u8 difficulty;
    Player *player;
    Character *definition;

    player = controller->player;
    definition = player->definition;
    difficulty = player->profile->difficulty;
    value = definition->aggressiveness;
    value *= g_aiAggressionBaseScale;
    switch (difficulty) {
    case 1:
        break;
    default:
        controller->player->profile->difficulty = 0;
    case 0:
        value *= g_aiAggressionEasyScale;
        break;
    case 2:
        value *= g_aiAggressionHardScale;
        break;
    }
    return value;
}

/**
 * Gives the character's characterSetting value adjusted for the player's difficulty.
 * @behavior Multiplies definition->evasiveness by g_aiCharacterSettingBaseScale, then by the easy scale at
 *    difficulty 0 or the hard scale at 2; difficulty 1 is unscaled. Any other difficulty is rewritten to 0 in the
 *    player profile and treated as 0.
 * @param controller Controller to read. Its player, definition and profile MUST be valid.
 * @return The scaled setting.
 */
f32 Scaled_ScaleCharacterSettingByDifficulty(AiController *controller) {
    f32 difficultyScale;
    f32 value;
    u8 difficulty;
    Player *player;
    Character *definition;

    player = controller->player;
    definition = player->definition;
    difficulty = player->profile->difficulty;
    value = definition->evasiveness;
    value *= g_aiCharacterSettingBaseScale;
    switch (difficulty) {
    case 1:
        goto done;
    default:
        controller->player->profile->difficulty = 0;
    case 0:
        difficultyScale = g_aiCharacterSettingEasyScale;
        goto multiply;
    case 2:
        difficultyScale = g_aiCharacterSettingHardScale;
    }
multiply:
    value *= difficultyScale;
done:
    return value;
}

/**
 * Gives the character's attack range value adjusted for the player's difficulty.
 * @behavior Multiplies definition->awareness by g_aiAttackRangeBaseScale, then by the easy scale at difficulty
 *    0 or the hard scale at 2; difficulty 1 is unscaled. Any other difficulty is rewritten to 0 in the player
 *    profile and treated as 0.
 * @param controller Controller to read. Its player, definition and profile MUST be valid.
 * @return The scaled attack range.
 */
f32 Scaled_GetScaledAttackRange(AiController *controller) {
    f32 difficultyScale;
    f32 value;
    u8 difficulty;
    Player *player;
    Character *definition;

    player = controller->player;
    definition = player->definition;
    difficulty = player->profile->difficulty;
    value = definition->awareness;
    value *= g_aiAttackRangeBaseScale;
    switch (difficulty) {
    case 1:
        break;
    default:
        controller->player->profile->difficulty = 0;
    case 0:
        difficultyScale = g_aiAttackRangeEasyScale;
        goto multiply;
    case 2:
        difficultyScale = g_aiAttackRangeHardScale;
multiply:
        value *= difficultyScale;
        break;
    }
    return value;
}

/**
 * Places a stalled computer player again for the round once its stall counter passes the limit.
 * @behavior The limit on resetState is 30, or 900 when g_gameSettings.counters.enabled is set and the profile's character
 *    is 12 or 15. Past it, resetState is zeroed and Player_PlacePlayerForRound is called. With counters enabled
 *    the call happens for a profile with enabled clear only when its active byte is 0 or m_nTalsetLives is 3,
 *    and for any other profile only when its character is 12 or 15.
 * @param brain Address of the player pointer, such as a controller. brain and the player MUST be valid.
 */
void Scaled_HandlePlayerTimeout(Player **brain) {
    s32 limit;
    PlayerSettings *profile;
    CGameStatus *session;
    s8 mode;

    if (g_gameSettings.counters.enabled != 0) {
        mode = (*brain)->profile->character;
        if (mode == 12 || mode == 15) {
            limit = 900;
        } else {
            limit = 30;
        }
    } else {
        limit = 30;
    }
    if (limit < (*brain)->resetState) {
        session = &g_gameSettings.counters;
        do {
            (*brain)->resetState = 0;
        } while (0);
        if (session->enabled != 0) {
            profile = (*brain)->profile;
            if (profile->bossKind == 0) {
                if (profile->active == 0 || session->m_nTalsetLives == 3) {
                    Player_PlacePlayerForRound(*brain);
                }
            } else {
                mode = profile->character;
                if (mode == 12 || mode == 15) {
                    Player_PlacePlayerForRound(*brain);
                }
            }
        } else {
            Player_PlacePlayerForRound(*brain);
        }
    }
}

/**
 * Advances the random aim error of a computer player, bounded more tightly at higher difficulty.
 * @behavior Draws a value between plus and minus 70, 50 or 30 degrees (difficulty 0, 1, 2) and moves
 *    controller->aim up by g_difficultyAimPositiveJitter when aim is below it, else down by
 *    g_difficultyAimNegativeJitter. Any other difficulty is rewritten to 0 in the player profile.
 * @param aiController Controller whose aim is updated; MUST have a valid player and profile.
 * @return The new aim offset in radians.
 */
f32 Scaled_UpdateDifficultyAimJitter(void *aiController) {
    AiController *brain = aiController;
    f32 aim;
    f32 aimLimit;
    u8 difficulty;

    difficulty = brain->player->profile->difficulty;
    switch (difficulty) {
    default:
        brain->player->profile->difficulty = 0;
    case 0:
        aimLimit = (1.2217305898666382f);
        break;
    case 1:
        aimLimit = (0.8726646900177002f);
        break;
    case 2:
        aimLimit = (0.523598849773407f);
        break;
    }
    aim = brain->aim;
    if (aim < Graphu64_RandomBetween(-aimLimit, aimLimit)) {
        aim += g_difficultyAimPositiveJitter;
    } else {
        aim -= g_difficultyAimNegativeJitter;
    }
    brain->aim = aim;
    return aim;
}

/* Retained data for this translation unit. */

const float g_Nav_SteerAlongRouteConstantWords[9] = {
    5e+01f, 0.26179942f, 0.26179942f, 5e+01f,
    5e+01f, 5e+01f, 5e+01f, 1e+02f,
    3e+01f,
};
#if !(defined(VERSION_US_REV1))
const float g_Nav_UpdatePlayerSteeringConstantWords_de_eu_eu_x_us[9] = {
    1e+01f, 0.26179942f, 0.26179942f, 0.5f,
    1.0f, 3.1415927f, 1.0f, -1.0f,
    1.0f,
};
#endif
#if !(defined(VERSION_US_REV1))
const float g_Nav_UpdateTargetSteeringConstantWords_de_eu_eu_x_us[9] = {
    1e+01f, 0.26179942f, 0.26179942f, 0.5f,
    1.0f, 3.1415927f, 1.0f, -1.0f,
    1.0f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_Nav_UpdatePlayerSteeringConstantWords_us_rev1[9] = {
    1e+01f, 0.26179942f, 0.26179942f, 0.5f,
    1.0f, 3.1415927f, 1.0f, -1.0f,
    1.0f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_Nav_UpdateTargetSteeringConstantWords_us_rev1[9] = {
    1e+01f, 0.26179942f, 0.26179942f, 0.5f,
    1.0f, 3.1415927f, 1.0f, -1.0f,
    1.0f,
};
#endif

const float g_Scaled_UpdateTargetPitchConstantWords[5] = {
    0.9f, 0.7f, -9e+01f, 9e+01f,
    57.295776f,
};

const float g_Scaled_SetPitchFromAngleConstantWords[1] = {
    0.6366197f,
};

const float g_Scaled_HasLineOfSightConstantWords[1] = {
    102.399994f,
};
#if !(defined(VERSION_US_REV1))
const float g_Scaled_GetDifficultyEngagementAdjustmentConstantWords_de_eu_eu_x_us[3] = {
    0.01f, 0.9f, 1.1f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_Scaled_GetDifficultyEngagementAdjustmentConstantWords_us_rev1[3] = {
    0.01f, 0.9f, 1.1f,
};
#endif
#if !(defined(VERSION_US_REV1))
const float g_Scaled_GetScaledAggressionConstantWords_de_eu_eu_x_us[3] = {
    0.01f, 0.9f, 1.1f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_Scaled_GetScaledAggressionConstantWords_us_rev1[3] = {
    0.01f, 0.9f, 1.1f,
};
#endif
#if !(defined(VERSION_US_REV1))
const float g_Scaled_ScaleCharacterSettingByDifficultyConstantWords[3] = {
    0.01f, 0.9f, 1.1f,
};
#endif
#if defined(VERSION_US_REV1)
const float k_PlayerEpsilonAndScaleBand[3] = {
    0.01f, 0.9f, 1.1f,
};
#endif
#if !(defined(VERSION_US_REV1))
const float g_Scaled_GetScaledAttackRangeConstantWords_de_eu_eu_x_us[3] = {
    0.01f, 0.9f, 1.1f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_Scaled_GetScaledAttackRangeConstantWords_us_rev1[3] = {
    0.01f, 0.9f, 1.1f,
};
#endif

const float g_Scaled_UpdateDifficultyAimJitterConstantWords[2] = {
    0.26179942f, 0.26179942f,
};
