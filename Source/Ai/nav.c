#include "Ai/Weapon/weapon.h"
#include "Engine/events.h"
#include "Ai/Nav/pickuptarget.h"
#include "Ai/portal_searchpath.h"
#include "Ai/shared_pickupgoalnode.h"
#include "pickup.h"
#include "Ai/ai_functions.h"
#include "Ai/Nav/Route/route.h"
#include "Engine/session.h"
#if defined(VERSION_DE)
#endif
#include "Common/output.h"
#include "Engine/defs.h"
#include "Render/rangenode.h"
#include "Math/doublebits.h"
#include "Common/session_state.h"
#include "Ai/Player/scaled_updatetargetpitch.h"
#if defined(VERSION_DE)
#endif
#include "Ai/Nav/farthest.h"
#include "Ai/nav_symbols.h"
#include "Common/small_records.h"
#include "Common/navigation_node_and_route_views.h"
#include "Fx/target.h"
#include "Game/weaponselect.h"
#include "Particle/particle_releaseownerlistoneeffects.h"
#include "World/playerai_respawnfragtagplayer.h"
#include "Ai/Nav/wheel.h"
#include "Behaviour/behaviour.h"
#include "Frontend/player.h"
#include "Ai/player_symbols.h"
#include "Common/player_sequence_state.h"
#include "Ai/Nav/roam.h"
#include "Ai/weaponselect.h"
#include "Rsp/random_direction_and_affine_math.h"
#include "Ai/ai_address_labels.h"

/* Stores an id in the first free (-1) of the object's 64 id slots and flags the node with that
   id in the object's list as active. */

/**
 * Looks up a search node of a navigation graph by node key.
 * @behavior Walks obj->searchNodes from its head and returns the first node whose key equals id. Writes nothing.
 * @param obj Navigation graph whose search node list is scanned. MUST NOT be null.
 * @param id Node key to find.
 * @return The matching search node, or null when no node has that key.
 */
static inline NavigationSearchNode *find_node(CNavData *obj, int id) {
    NavigationSearchNode *node;

    for (node = obj->searchNodes.head; node != 0; node = node->next) {
        if (node->key == id) {
            return node;
        }
    }
    return 0;
}

/**
 * Registers a node as one of the goals of the next path search.
 * @behavior Writes id into the first entry of m_nGoalList (64 entries) that holds -1 and sets the goal field of the
 * matching search node to 1. Does nothing when all 64 entries are in use.
 * @param obj Navigation graph with the goal list and search nodes.
 * @param id Node key to add. MUST name an existing search node.
 * @hazard The search node lookup is not null checked: an id with no search node writes through a null pointer.
 */
void Nav_AddGoalNode(CNavData *obj, int id) {
    int i;

    for (i = 0; i < 64; i++) {
        if (obj->m_nGoalList[i] == -1) {
            obj->m_nGoalList[i] = id;
            find_node(obj, id)->goal = 1;
            return;
        }
    }
}

/**
 * Places a search node on the open set of the path search.
 * @behavior Sets the node's open field to 1.
 * @param navigationSearchNode Search node to change. MUST NOT be null.
 * @return Always 1.
 */
int Nav_OpenSearchNode(void *navigationSearchNode) {
    NavigationSearchNode *node = navigationSearchNode;
    node->open = 1;
    return 1;
}

/**
 * Removes and returns the cheapest node of the open set.
 * @behavior Scans every search node with open equal to 1, picks the one with the lowest total, sets its open field
 * to 0 and returns it. A total of -1.0 doubles as the "nothing picked yet" marker.
 * @param cNavData Navigation graph whose search nodes are scanned. MUST NOT be null.
 * @return The picked search node, or null when no node is open.
 */
void *Nav_TakeLowestCostOpenNode(void *cNavData) {
    CNavData *graph = cNavData;
    NavigationSearchNode *node;
    NavigationSearchNode *best;
    f32 best_value;

    node = graph->searchNodes.head;
    best_value = (-1.0f);
    best = 0;
    if (node != 0) {
        do {
            if (node->open == 1) {
                f32 value = node->total;
                if (value < best_value || best_value == (-1.0f)) {
                    best = node;
                    best_value = value;
                }
            }
            node = node->next;
        } while (node != 0);
    }
    if (best != 0) {
        best->open = 0;
    }
    return best;
}

/**
 * Marks a search node as already expanded.
 * @behavior Sets the node's open field to 2 (closed).
 * @param object Search node to change. MUST NOT be null.
 */
void Nav_CloseSearchNode(void *object) {
    NavigationSearchNode *node = object;
    node->open = 2;
}

/**
 * Tests whether a search node is waiting to be expanded.
 * @behavior Compares the node's open field with 1. Writes nothing.
 * @param navigationSearchNode Search node to test. MUST NOT be null.
 * @return 1 when the node is open, otherwise 0.
 */
int Nav_IsSearchNodeOpen(void *navigationSearchNode) {
    NavigationSearchNode *node = navigationSearchNode;
    return node->open == 1;
}

/**
 * Tests whether a search node has already been expanded.
 * @behavior Compares the node's open field with 2. Writes nothing.
 * @param navigationSearchNode Search node to test. MUST NOT be null.
 * @return 1 when the node is closed, otherwise 0.
 */
int Nav_IsSearchNodeClosed(void *navigationSearchNode) {
    NavigationSearchNode *node = navigationSearchNode;
    return node->open == 2;
}

/**
 * Tests whether the path search still has a node to expand.
 * @behavior Walks the search node list and stops at the first node with open equal to 1. Writes nothing.
 * @param cNavData Navigation graph whose search nodes are scanned. MUST NOT be null.
 * @return 1 when at least one node is open, otherwise 0.
 */
s32 Nav_HasOpenSearchNodes(CNavData *cNavData) {
    CNavData *graph = cNavData;
    NavigationSearchNode *record = graph->searchNodes.head;
    if (record != 0) {
        do {
            if (record->open == 1) {
                return 1;
            }
            record = record->next;
        } while (record != 0);
    }
    return 0;
}

/**
 * Takes a search node out of both the open and the closed set.
 * @behavior Sets the word at offset 0x28 of the record, the open field of a search node, to 0.
 * @param controller Search node to change. MUST NOT be null.
 */
void Nav_ClearSearchNodeStatus(void *controller) {
    NavigationSearchNode *node = controller;
    node->open = 0;
}

/** Reset the float field of each occupied player slot's table entry to the default value. */

#if defined(VERSION_EU_X)
/* One page ahead, the player pool holds the same half and both float pose thresholds. */
const f32 g_routeFloatPoseFill[3] = { 0.5f, 1.024f, -1.024f };
#endif

/* Advances a committed selection's stage against the node list g_navigationGraph: finishes through
   Nav_FindSpecialLinkedCandidate when there are no stages, counts once into 0x1C8 the list's kind-6 nodes whose
   id matches the selection id, then runs Nav_AppendDirectionalRouteStage while the stage is within that count,
   Nav_InsertPickupRouteNode on the stage right after it and Nav_ComputeScaledPointCentroid on the one after that. */
/* Navigation selection/list/node canonical ownership remains unresolved. */

/**
 * Runs one step of the staged detour that replaces part of a route with a node reached by a kind 6 link.
 * @behavior Stage 0 calls Nav_FindSpecialLinkedCandidate. With a chosen node and matches still 0, counts into
 * matches the kind 6 links leaving it. Stages 1 to matches call Nav_AppendDirectionalRouteStage, stage matches+1
 * calls Nav_InsertPickupRouteNode and stage matches+2 calls Nav_ComputeScaledPointCentroid.
 * @param sel Route state of the AI controller: stage, chosen node (selection) and match count.
 * @return The result of the stage handler called, or 1 for any other stage. 0 asks to be called again.
 */
s32 Nav_AdvancePickupRouteSelection(Selection *sel)
{
    CNavData *list = (CNavData *)&g_navigationGraph;
    PickupGoalAvailabilityNode *node;
    s32 i;

    if (list == 0) {
        return 1;
    }
    if (sel->stage == 0) {
        return Nav_FindSpecialLinkedCandidate(sel);
    }
    if (sel->selection != -1 && sel->matches == 0) {
        for (i = 0; i < list->m_nNavLinks; i++) {
            node = (PickupGoalAvailabilityNode *)Portal_GetStridedTableEntry((CNavData *)list, i);
            if (node->id == sel->selection && node->kind == 6) {
                sel->matches++;
            }
        }
    }
    if (sel->stage > 0 && sel->stage < sel->matches + 1) {
        return Nav_AppendDirectionalRouteStage((SelectionNavAppendDirectionalRouteStage *)sel);
    }
    if (sel->stage == sel->matches + 1) {
        return Nav_InsertPickupRouteNode((SelectionNavAppendDirectionalRouteStage *)sel);
    }
    if (sel->stage == sel->matches + 2) {
        return Nav_ComputeScaledPointCentroid(sel);
    }
    return 1;
}

/* Records the next stage of a selection: finds the kind-6 link from the selection's node in the route
 * g_navigationGraph (stopping at the stage number), stores its two node ids in that stage's entry, measures the
 * distance from the selection's own node through Nav_MeasureNodeDistance_de and Graphu64_GetSquaredDistance,
 * multiplies the unit directions from each attached object to the stage's node (Graphu64_NormalizeVector_de)
 * into a facing term, and stores the distance scaled by that term (made positive for a single object) before
 * advancing the stage count. Returns zero. */

#if defined(VERSION_DE)
const unsigned int k_FindData[3] = {
    0x3F800000, 0x3F800000, 0x0C0AC91C,
};
#endif
#if defined(VERSION_EU)
const unsigned int k_findFragment[3] = {
    0x00000000, 0x0007000D, 0x2401FFFF,
};
#endif
/**
 * Scores one kind 6 link leaving the chosen node by its distance to the goal and its direction from the candidates.
 * @behavior Takes kind 6 link number `brain.stage` (counted from 1)
 * leaving `brain.selection` and stores its ends in `brain.stages[brain.stage - 1]`. Multiplies component by
 * component the unit vectors from each listed player to the link's end, sums the components (made
 * positive for a single player), stores that times the squared
 * distance to the `brain.destination` node, and increments `brain.stage`.
 * @param sel Route state with the chosen node, goal node, candidate players and stage table.
 * @return Always 0.
 * @hazard The stage index is not bounded to the ten entries of `stages` and `directions`. The link's end point stays
 * null when
 * no kind 6 link leaves `brain.selection`, and is then read.
 */
s32 Nav_AppendDirectionalRouteStage(SelectionNavAppendDirectionalRouteStage *sel) {
    CVector3 facing;
    CVector3 *node;
    s32 i;
    s32 stage;
    Link *link;
    f32 distance;
    f32 term;
    CNavData *route;

    node = 0;
    i = 0;
    stage = 0;
    route = &g_navigationGraph;
    for (; i < route->m_nNavLinks; i++) {
        link = Portal_GetStridedTableEntry((CNavData *)route, i);
        if (link->from == sel->brain.selection && link->type == 6) {
            node = Portal_GetGraphPoint(route, link->to);
            sel->brain.stages[stage].from = link->from;
            sel->brain.stages[stage].to = link->to;
            if (stage + 1 == sel->brain.stage) {
                break;
            }
            stage++;
        }
    }
    distance = Graphu64_GetSquaredDistance(node, Portal_GetGraphPoint(route, sel->brain.destination));
    facing.x = facing.y = facing.z = 1.0f;
    for (i = 0; i < sel->brain.candidateCount; i++) {
        if (sel->brain.candidates[i] == 0) {
            break;
        }
        sel->brain.directions[stage].x = node->x - sel->brain.candidates[i]->pos.x;
        sel->brain.directions[stage].y = node->y - sel->brain.candidates[i]->pos.y;
        sel->brain.directions[stage].z = node->z - sel->brain.candidates[i]->pos.z;
        Graphu64_NormalizeVec3(&sel->brain.directions[stage]);
        facing.x *= sel->brain.directions[stage].x;
        facing.y *= sel->brain.directions[stage].y;
        facing.z *= sel->brain.directions[stage].z;
    }
    term = facing.x + facing.y + facing.z;
    if (sel->brain.candidateCount == 1 && term < 0.0f) {
        term = -term;
    }
    sel->brain.stages[stage].distance = term * distance;
    sel->brain.stage++;
    return 0;
}

/**
 * Splices the end node of a scored kind 6 link into the route queue and sets an aim point beside it.
 * @behavior Picks a stage with a positive `distance`, checks that its end node is linked from both
 * `brain.selection` and the queued node after it, inserts it after `brain.selection` in `brain.recentNodes`, and
 * stores in `brain.home` its point plus the mean of `brain.directions` times the search node's `wait` value. Sets
 * `brain.lastNode` and increments `brain.stage`. On failure clears `brain.matches` and adds 20 to `brain.stage`.
 * @param sel Route state with the stage table, route queue and directions.
 * @return 0 when the node was inserted, otherwise 1.
 * @bug The loop never records a best score, so it keeps the last positive stage, not the highest. It also runs over
 * `brain.candidateCount`, the number of candidate players, rather than the number of stages filled.
 * @hazard `brain.candidateCount` is not bounded to the ten entries of `stages` and `directions`.
 */
s32 Nav_InsertPickupRouteNode(SelectionNavAppendDirectionalRouteStage *sel) {
    CVector3 avg;
    NavigationSearchNode *info;
    CVector3 *node;
    CNavData *list;
    s32 next;
    s32 best;
    s32 i;
    s32 count;
    f32 inv;

    next = -1;
    count = 0;
    best = sel->brain.candidateCount;
    list = &g_navigationGraph;
    for (i = 0; i < sel->brain.candidateCount; i++) {
        if (sel->brain.stages[i].distance > count) {
            best = i;
        }
    }
    count = sel->brain.candidateCount;
    if (best == count) {
        sel->brain.matches = 0;
        sel->brain.stage += 20;
        return 1;
    }
    if (sel->brain.stages[best].to < 0) {
        sel->brain.matches = 0;
        sel->brain.stage += 20;
        return 1;
    }
    for (i = 0; i < 3; i++) {
        if (sel->brain.recentNodes[i] == sel->brain.selection) {
            next = sel->brain.recentNodes[i + 1];
            break;
        }
    }
    if (next == -1 || Portal_FindLinkIndex((CNavData *)list, sel->brain.selection, sel->brain.stages[best].to) == -1 ||
        Portal_FindLinkIndex((CNavData *)list, next, sel->brain.stages[best].to) == -1) {
        sel->brain.matches = 0;
        sel->brain.stage += 20;
        return 1;
    }
    for (i = 3; i > 0; i--) {
        if (sel->brain.recentNodes[i - 1] == sel->brain.selection) {
            sel->brain.recentNodes[i] = sel->brain.stages[best].to;
            break;
        }
        sel->brain.recentNodes[i] = sel->brain.recentNodes[i - 1];
    }
    avg.x = avg.y = avg.z = 0.0f;
    for (i = 0; i < sel->brain.candidateCount; i++) {
        avg.x += sel->brain.directions[i].x;
        avg.y += sel->brain.directions[i].y;
        avg.z += sel->brain.directions[i].z;
    }
    count = sel->brain.candidateCount;
    inv = 1.0f / (f32)count;
    avg.x = avg.x * inv;
    avg.y = avg.y * inv;
    avg.z = avg.z * inv;
    info = Portal_FindSearchNode(list, sel->brain.stages[best].to);
    avg.x = avg.x * info->wait;
    avg.y = avg.y * info->wait;
    avg.z = avg.z * info->wait;
    node = Portal_GetGraphPoint(list, sel->brain.stages[best].to);
    sel->brain.home.x = node->x + avg.x;
    sel->brain.home.y = node->y + avg.y;
    sel->brain.home.z = node->z + avg.z;
    sel->brain.lastNode = sel->brain.stages[best].to;
    sel->brain.stage++;
    return 0;
}

/**
 * Sets the aim point to the inserted node's position offset by the average of the stored direction vectors.
 * @behavior Averages the first `brain.candidateCount` entries of `brain.directions`, scales the average by
 * g_pointCentroidUnitScale and by the scale of search node `brain.lastNode`, adds that node's position and writes
 * `brain.home`. Writes nothing when `brain.candidateCount` is 0.
 * @param request Route state with the direction vectors, their count and the node index.
 * @return Always 1.
 * @hazard `brain.candidateCount` is not bounded to the ten entries of `directions`, and the search node is not null
 * checked.
 */
s32 Nav_ComputeScaledPointCentroid(ObjNavComputeScaledPointCentroid *request) {
    CVector3 sum;
    s32 i;
    f32 scale;
    Info *info;
    CVector3 *base;
    void *global;

    sum.x = sum.y = sum.z = 0.0f;
    global = &g_navigationGraph;
    for (i = 0; i < request->brain.candidateCount; i++) {
        sum.x += request->brain.directions[i].x;
        sum.y += request->brain.directions[i].y;
        sum.z += request->brain.directions[i].z;
    }
    if (request->brain.candidateCount == 0)
        return 1;

    scale = g_pointCentroidUnitScale / (f32)request->brain.candidateCount;
    sum.x *= scale;
    sum.y *= scale;
    sum.z *= scale;
    info = (Info *)Portal_FindSearchNode((CNavData *)global, request->brain.lastNode);
    sum.x *= info->scale;
    sum.y *= info->scale;
    sum.z *= info->scale;
    base = Portal_GetGraphPoint(global, request->brain.lastNode);
    request->brain.home.x = base->x + sum.x;
    request->brain.home.y = base->y + sum.y;
    request->brain.home.z = base->z + sum.z;
    return 1;
}

/**
 * Chooses the first queued route node that has a kind 6 link leaving it.
 * @behavior Sets `brain.selection` to -1 and `brain.matches` to 0, then tests the four queued nodes in order against
 * every link. On the
 * first kind 6 link from one of them, increments `brain.stage` and
 * stores that node in `brain.selection`.
 * @param request Route state with the four queued nodes.
 * @return 0 when a node was found, otherwise 1.
 */
int Nav_FindSpecialLinkedCandidate(ObjNavFindSpecialLinkedCandidate *request) {
    int j;
    int i;
    Link *link;
    CNavData *graph = (CNavData *)&g_navigationGraph;

    request->brain.selection = -1;
    request->brain.matches = 0;
    for (j = 0; j < 4; j++) {
        for (i = 0; i < graph->m_nNavLinks; i++) {
            link = Portal_GetStridedTableEntry(graph, i);
            if (link->from == request->brain.recentNodes[j] && link->type == 6) {
                request->brain.stage++;
                request->brain.selection = request->brain.recentNodes[j];
                return 0;
            }
        }
    }
    return 1;
}

#if defined(VERSION_DE)
void *const k_NavComputescaledpointcentroidData[1] = {
    (void *)addrLow_Nav_RefineBallisticAim_label336,
};
#endif


#if defined(VERSION_US_REV1)
#if defined(VERSION_US_REV1)
const char g_navPickupRouteFloatLiteral[4] __attribute__((aligned(4))) = "Bp\000\000";
#endif
#endif



s32 Nav_IsBallisticArcObstructed(ActorRec *actor, f32 scale, f32 lateral);

/**
 * Solves the launch pitch that carries the current weapon's projectile to the target, one bisection step per call.
 * @behavior Weapon modes 6, 8, 9, 10 and 12 bisect targetPitch with speed and gravity sampled from resource key 302,
 * to within 1 unit of the target height: a primary pass (iterations 1 to 10), a secondary pass (11 to 20) or both,
 * depending on the mode. A blocked arc moves to a higher 45 degree band. Other modes aim straight.
 * @param actor AI controller view with the player, target position, pitch offsets and solver state.
 * @return 1 when the solve finished or was abandoned, 0 when it must be called again.
 * @bug A converged secondary pass stores its offset in pitchDelta, not previousPitchDelta, so it replaces the
 * primary offset. previousPitchDelta is written by a direct aim or when the secondary pass runs out of iterations.
 * @hazard actor->brain.player is read before actor is tested for null.
 */
s32 Nav_RefineBallisticAim(ActorRec *actor) {
    CVector3 current;
    CVector3 delta;
    s32 first, last;
    s32 keyCount;
    CloseAttackActor *instance;
    CloseAttackActor *activeInstance;
    f32 angleCosineSquared;
    f32 horizontalDistance;
    f32 heightDelta;
    f32 scale;
    f32 deltaX;
    f32 lateral;
    f32 angleCosine;
    f32 deltaZ;
    f32 trajectoryHeight;
    f32 initialHeightDelta;
    f32 currentDeltaZ;
    f32 fallbackPitch;
    f32 initialDeltaX;
    f32 currentDeltaY;
    f32 secondaryPitch;
    s32 trajectoryMode;
    s32 *ballisticResource;
    s32 obstructedQuadrant;
    s32 iterationState;
    s32 nextIteration;
    s32 initialQuadrant;
    s32 secondaryQuadrant;
    s32 fallbackQuadrant;
    BallisticResourceKeys *resourceKeys;
    u32 resourceKey;
    Shared_ParticleDesc *parameterRecord;
    EffectMotion *speedParameters;
    EffectMotion *gravityParameters;

    trajectoryMode = actor->brain.player->selectedAction;
    resourceKey = 0;
    if (trajectoryMode != actor->brain.trajectoryMode) {
        actor->brain.trajectoryInitialized = 0;
        actor->brain.trajectoryMode = (s32) trajectoryMode;
    }
    if (actor != 0) {
        iterationState = actor->brain.trajectoryInitialized;
        if (iterationState == 0) {
            instance = (CloseAttackActor *)actor->brain.player;
            current = instance->record.pos;
            delta = actor->brain.targetPosition;
            initialDeltaX = delta.x - current.x;
            initialHeightDelta = delta.y - current.y;
            deltaZ = delta.z - current.z;
            delta.x = initialDeltaX;
            delta.y = initialHeightDelta;
            delta.z = deltaZ;
            actor->brain.trajectoryDistance = Gu_Sqrtf((initialDeltaX * initialDeltaX) + (initialHeightDelta * initialHeightDelta) + (deltaZ * deltaZ));
            heightDelta = delta.y;
            delta.y = 0;
            horizontalDistance = Gu_Sqrtf((delta.x * delta.x) + (delta.z * delta.z));
            {
                switch (trajectoryMode) {
                case 10:
                case 12:
                    actor->brain.trajectoryInitialized = 1;
                    actor->brain.trajectoryPending = 1;
                    actor->brain.trajectoryComplete = 0;
                    break;
                case 6:
                case 8:
                    actor->brain.trajectoryInitialized = 11;
                    actor->brain.trajectoryPending = 0;
                    actor->brain.trajectoryComplete = 1;
                    break;
                case 9:
                    actor->brain.trajectoryInitialized = 1;
                    actor->brain.trajectoryPending = 1;
                    actor->brain.trajectoryComplete = 1;
                    break;
                default:
                case 7:
                case 11:
                if (horizontalDistance == 0.0f) {
                    if (heightDelta < 0.0f) {
                        actor->brain.initialPitch = (f32) -90.0f;
                    } else {
                        actor->brain.initialPitch = (f32) 90.0f;
                    }
                } else {
                    actor->brain.initialPitch = (f32) (XMath_EvaluateArcTangentTwo(heightDelta, horizontalDistance) * 57.2957764f);
                }
                actor->brain.trajectoryPending = 0;
                actor->brain.trajectoryComplete = 0;
                actor->brain.previousPitch = actor->brain.initialPitch;
                actor->brain.previousPitchDelta = actor->brain.pitchDelta = 0.0f;
                return 1;
                }
                    if (horizontalDistance == 0.0f) {
                        if (heightDelta < 0.0f) {
                            actor->brain.targetPitch = -90.0f;
                        } else {
                            actor->brain.targetPitch = 90.0f;
                        }
                    } else {
                        actor->brain.targetPitch = XMath_EvaluateArcTangentTwo(heightDelta, horizontalDistance) * 57.2957764f;
                    }
                    actor->brain.previousPitch = actor->brain.targetPitch;
                    if (45.0f < actor->brain.targetPitch) {
                        actor->brain.pitchSearchStep = 0;
                    } else {
                        initialQuadrant = 1;
                        if (!(actor->brain.targetPitch > 0.0f)) {
                            initialQuadrant = 2;
                            if (!(-45.0f < actor->brain.targetPitch)) {
                                initialQuadrant = 3;
                            }
                        }
                        actor->brain.pitchSearchStep = initialQuadrant;
                    }
                    actor->brain.upperPitchBound = 90.0f - ((f32) actor->brain.pitchSearchStep * 45.0f);
                    actor->brain.lowerPitchBound = actor->brain.targetPitch;
                    actor->brain.targetPitch = (actor->brain.upperPitchBound + actor->brain.lowerPitchBound) * 0.5f;
                    if (actor->brain.trajectoryPending != 0) {
                        actor->brain.previousPitch = actor->brain.targetPitch;
                    }
                    return 0;
            }
        } else {
            if (iterationState < 11) {
                switch (trajectoryMode) {
                case 2: resourceKey = 302; break;
                case 9: resourceKey = 302; break;
                case 10: resourceKey = 302; break;
                case 12: resourceKey = 302; break;
                }
            } else if (iterationState < 21) {
                actor->brain.trajectoryPending = 0;
                switch (trajectoryMode) {
                case 6: resourceKey = 302; break;
                case 8: resourceKey = 302; break;
                case 9: resourceKey = 302; break;
                }
            } else {
                goto block_88;
            }
            {
block_43:
                if (actor->brain.trajectoryInitialized < 21) {
                    ballisticResource = g_ballisticParameterResource;
                    resourceKeys = (void *)SetN64_GetPackSection(ballisticResource, 1);
                    keyCount = resourceKeys->count;
                    if (Defs_FindSortedGroupRange(resourceKeys->keys, keyCount, resourceKey, &first, &last) == 0) {
                        actor->brain.trajectoryPending = 0;
                        actor->brain.trajectoryComplete = 0;
                        actor->brain.trajectoryInitialized = 0;
                        return 1;
                    }
                    {
                        BallisticResourceRecords *records = (void *)SetN64_GetPackSection(ballisticResource, 2);
                        parameterRecord = records->records;
                        parameterRecord += first;
                    }
                    speedParameters = parameterRecord->motion;
                    scale = Rumble_SamplePackedFloatRange((speedParameters->speedHi << 16) | speedParameters->speedLo);
                    gravityParameters = parameterRecord->motion;
                    lateral = Rumble_SamplePackedFloatRange((gravityParameters->gravityHi << 16) | gravityParameters->gravityLo);
                    activeInstance = (CloseAttackActor *)actor->brain.player;
                    current = activeInstance->record.pos;
                    delta = actor->brain.targetPosition;
                    deltaX = delta.x - current.x;
                    currentDeltaY = delta.y - current.y;
                    currentDeltaZ = delta.z - current.z;
                    delta.x = deltaX;
                    delta.y = currentDeltaY;
                    delta.z = currentDeltaZ;
                    actor->brain.trajectoryDistance = Gu_Sqrtf((deltaX * deltaX) + (currentDeltaY * currentDeltaY) + (currentDeltaZ * currentDeltaZ));
                    heightDelta = delta.y;
                    delta.y = 0;
                    horizontalDistance = Gu_Sqrtf((delta.x * delta.x) + (delta.z * delta.z));
                    angleCosine = Math_Cosf(actor->brain.targetPitch * 0.0174532942f);
                    angleCosineSquared = angleCosine * angleCosine;
                    trajectoryHeight = (XMath_EvaluateTangent(actor->brain.targetPitch * 0.0174532942f) * horizontalDistance)
                        + ((lateral * (horizontalDistance * horizontalDistance)) / (2.0f * (scale * scale) * angleCosineSquared));
                    if (((heightDelta - 1.0f) <= trajectoryHeight) && (trajectoryHeight <= (heightDelta + 1.0f))) {
                        if (Nav_IsBallisticArcObstructed(actor, scale, lateral) != 0) {
                            obstructedQuadrant = actor->brain.pitchSearchStep;
                            if (obstructedQuadrant > 0) {
                                actor->brain.pitchSearchStep--;
                                actor->brain.upperPitchBound = (f32) (90.0f - ((f32) actor->brain.pitchSearchStep * 45.0f));
                                actor->brain.lowerPitchBound = (f32) (45.0f - ((f32) actor->brain.pitchSearchStep * 45.0f));
                                if (actor->brain.trajectoryPending != 0) {
                                    actor->brain.trajectoryInitialized = 1;
                                } else {
                                    actor->brain.trajectoryInitialized = 11;
                                }
block_54:
                                return 0;
                            }
                        }
                        if ((actor->brain.trajectoryPending != 0) && (actor->brain.trajectoryComplete != 0)) {
                            actor->brain.trajectoryInitialized = 11;
                            actor->brain.trajectoryPending = 0;
                            actor->brain.pitchDelta = (f32) (actor->brain.targetPitch - actor->brain.initialPitch);
                            secondaryPitch = actor->brain.previousPitch;
                            if (45.0f < secondaryPitch) {
                                actor->brain.pitchSearchStep = 0;
                            } else {
                                secondaryQuadrant = 1;
                                if (!(secondaryPitch > 0.0f)) {
                                    secondaryQuadrant = 2;
                                    if (!(-45.0f < secondaryPitch)) {
                                        secondaryQuadrant = 3;
                                    }
                                }
                                actor->brain.pitchSearchStep = secondaryQuadrant;
                            }
                            actor->brain.upperPitchBound = (f32) (90.0f - ((f32) actor->brain.pitchSearchStep * 45.0f));
                            actor->brain.lowerPitchBound = (f32) (45.0f - ((f32) actor->brain.pitchSearchStep * 45.0f));
                            return 0;
                        }
                        actor->brain.trajectoryPending = 0;
                        actor->brain.trajectoryComplete = 0;
                        actor->brain.trajectoryInitialized = (s32) (actor->brain.trajectoryInitialized + 1);
                        actor->brain.pitchDelta = (f32) (actor->brain.targetPitch - actor->brain.initialPitch);
                        return 1;
                    }
                    nextIteration = actor->brain.trajectoryInitialized + 1;
                    if (nextIteration == 11) {
                        fallbackPitch = actor->brain.previousPitch;
                        actor->brain.trajectoryPending = 0;
                        actor->brain.trajectoryInitialized = (s32) (actor->brain.trajectoryInitialized + 1);
                        actor->brain.pitchDelta = (f32) (actor->brain.targetPitch - actor->brain.initialPitch);
                        if (45.0f < fallbackPitch) {
                            actor->brain.pitchSearchStep = 0;
                        } else {
                            fallbackQuadrant = 1;
                            if (!(fallbackPitch > 0.0f)) {
                                fallbackQuadrant = 2;
                                if (!(-45.0f < fallbackPitch)) {
                                    fallbackQuadrant = 3;
                                }
                            }
                            actor->brain.pitchSearchStep = fallbackQuadrant;
                        }
                        actor->brain.upperPitchBound = (f32) (90.0f - ((f32) actor->brain.pitchSearchStep * 45.0f));
                        actor->brain.lowerPitchBound = (f32) (45.0f - ((f32) actor->brain.pitchSearchStep * 45.0f));
                        if (actor->brain.trajectoryComplete == 0) {
                            actor->brain.trajectoryInitialized = 0;
                        }
                        return actor->brain.trajectoryComplete == 0;
                    }
                    if (nextIteration >= 21) {
                        actor->brain.trajectoryPending = 0;
                        actor->brain.trajectoryComplete = 0;
                        actor->brain.trajectoryInitialized = (s32) (actor->brain.trajectoryInitialized + 1);
                        actor->brain.previousPitchDelta = (f32) (actor->brain.targetPitch - actor->brain.previousPitch);
                        return 1;
                    }
                    if (trajectoryHeight < (heightDelta - 1.0f)) {
                        switch (actor->brain.pitchSearchStep) {
                        case 0: actor->brain.upperPitchBound = actor->brain.targetPitch; break;
                        case 1: case 2: case 3: actor->brain.lowerPitchBound = actor->brain.targetPitch; break;
                        }
                    } else {
                        switch (actor->brain.pitchSearchStep) {
                        case 0: actor->brain.lowerPitchBound = actor->brain.targetPitch; break;
                        case 1: case 2: case 3: actor->brain.upperPitchBound = actor->brain.targetPitch; break;
                        }
                    }
                    actor->brain.trajectoryInitialized = (s32) (actor->brain.trajectoryInitialized + 1);
                    actor->brain.targetPitch = (actor->brain.upperPitchBound + actor->brain.lowerPitchBound) * 0.5f;
                    return 0;
                }
                goto block_88;
            }
block_88:
            actor->brain.trajectoryInitialized = 0;
            actor->brain.trajectoryPending = 0;
            actor->brain.trajectoryComplete = 0;
            /* Duplicate return node #89. Try simplifying control flow for better match */
            return 1;
        }
    } else {
        return 1;
    }
}

/**
 * Sweeps a projectile's arc toward the target segment by segment to detect geometry in the way.
 * @behavior Returns 0 at once when actor is null, its target distance is 0 or the arc has no segments. Otherwise
 * sweeps each segment with CCollision_SweepPoint into g_particleCollisionProbeResult and reports a hit unless
 * g_collisionCurrentActor's typeFC is 7 or 8.
 * @param actor AI controller view with the player, target position, distance and trial pitch.
 * @param scale Projectile launch speed.
 * @param lateral Vertical acceleration of the projectile.
 * @return 1 when the arc is obstructed, otherwise 0.
 * @bug targetPitch is in degrees but is passed to Math_Cosf and Gu_Sinf without conversion to radians.
 * @bug The per segment velocity update adds acceleration.x (always 0) to all three axes instead of each axis's own.
 */
s32 Nav_IsBallisticArcObstructed(ActorRec *actor, f32 scale, f32 lateral) {
    CVector3 current;
    CVector3 desired;
    CVector3 delta;
    CVector3 acceleration;
    f32 invDuration;
    f32 total;
    f32 segment;
    f32 elapsed;
    f32 accelScale;
    f32 accelX;
    f32 accelY;
    f32 accelZ;
    s32 count;
    s32 i;

    if (actor == 0 || actor->brain.trajectoryDistance == 0.0f) {
        return 0;
    }

    invDuration = g_ballisticInverseDistanceScale / actor->brain.trajectoryDistance;
    delta.x = (actor->brain.targetPosition.x - actor->brain.player->pos.x) * invDuration;
    delta.x *= scale * Math_Cosf(actor->brain.targetPitch);
    delta.z = (actor->brain.targetPosition.z - actor->brain.player->pos.z) * invDuration;
    delta.z *= scale * Math_Cosf(actor->brain.targetPitch);
    delta.y = scale * Gu_Sinf(actor->brain.targetPitch);

    acceleration.x = 0.0f;
    acceleration.y = lateral;
    acceleration.z = 0.0f;

    total = (scale * Math_Cosf(actor->brain.targetPitch)) / actor->brain.trajectoryDistance;
    if (total == 0.0f) {
        return 0;
    }
    count = (s32)(total * g_ballisticArcSampleRate);
    if (count == 0) {
        return 0;
    }

    segment = total / (f32)count;
    current = actor->brain.player->pos;
    accelScale = segment * segment * g_ballisticAccelerationScale;
    accelX = acceleration.x * accelScale;
    accelY = acceleration.y * accelScale;
    accelZ = acceleration.z * accelScale;

    desired.x = current.x + delta.x * segment + accelX;
    desired.y = current.y + delta.y * segment + accelY;
    desired.z = current.z + delta.z * segment + accelZ;

    elapsed = segment;

    if (CCollision_SweepPoint((InstanceHdr *)actor->brain.player, current, desired, &g_particleCollisionProbeResult) != 0 &&
        (unsigned)(g_collisionCurrentActor->typeFC - 7) >= 2) {
        return 1;
    }

    i = 0;
    delta.x += acceleration.x * elapsed;
    delta.y += acceleration.x * elapsed;
    delta.z += acceleration.x * elapsed;
    elapsed += segment;

    while (i < count) {
        current = desired;
        desired.x = current.x + delta.x * elapsed + accelX;
        desired.y = current.y + delta.y * elapsed + accelY;
        desired.z = current.z + delta.z * elapsed + accelZ;

        if (CCollision_SweepPoint((InstanceHdr *)actor->brain.player, current, desired, &g_particleCollisionProbeResult) != 0 &&
            (unsigned)(g_collisionCurrentActor->typeFC - 7) >= 2) {
            return 1;
        }

        delta.x += acceleration.x * elapsed;
        delta.y += acceleration.x * elapsed;
        delta.z += acceleration.x * elapsed;
        elapsed += segment;
        i++;
    }
    return 0;
}

#if defined(VERSION_US_REV1)
void *const g_navBallisticArcCodePointer[1] = {
    (void *)addrLow_Playerai_ApplyLinkedProjectileStatus_label2276,
};
#endif



/**
 * Rolls whether a computer player should go after the marker while nobody holds it.
 * @behavior Returns 0 when the team rule is off, the player's profile has bonus set or a player holds the marker.
 * Otherwise returns 1 when a random value from 0 to g_teamMarkerSeekRandomRange exceeds aggression times
 * g_teamMarkerAggressionScale plus g_teamMarkerSeekBaseThreshold.
 * @param controller AI controller; its first word is the player.
 * @return 1 to seek the marker, otherwise 0.
 * @note With the retail constants (0.6, 0.2, range 1.0) a more aggressive player is less likely to seek it.
 */
s32 Nav_ShouldSeekUnclaimedTeamMarker(void **controller) {
    char *base;
    f32 seekThreshold;

    base = (char *)&g_gameSettings.counters;
    if (((GameRules *)base)->teamRule == 0) {
        return 0;
    }
    if (((Player *)*controller)->profile->bonus != 0) {
        return 0;
    }
    if (Playerai_FindPlayerWithMarker(base - (s32)offsetof(Shared_MenuData, game.counters)) != 0) {
        return 0;
    }
    seekThreshold = Scaled_GetScaledAggression(controller) * g_teamMarkerAggressionScale + g_teamMarkerSeekBaseThreshold;
    if (seekThreshold < Graphu64_RandomBetween(0.0f, g_teamMarkerSeekRandomRange)) {
        return 1;
    }
    return 0;
}

/**
 * Behavior step that runs the marker seek roll when capture the flag is on.
 * @behavior With m_bCTFOn set, calls Nav_ShouldSeekUnclaimedTeamMarker. No behavior state or route changes here.
 * @param controller AI controller; its first word is the player.
 * @return Always 1.
 * @note The roll's result is discarded, so only the random draw and aggression lookup take effect.
 */
s32 Nav_EvaluateCaptureFlagMarkerSearch(void **controller) {
    if (g_gameSettings.counters.m_bCTFOn != 0) {
        Nav_ShouldSeekUnclaimedTeamMarker(controller);
    }
    return 1;
}




#if defined(VERSION_EU_X)
void *const k_playeraiApplyLinkedProjectileStatusCaseAddress[1] = {
    (void *)addrLow_Playerai_ApplyLinkedProjectileStatus_label2276,
};
#endif

#if defined(VERSION_DE)
void *const k_navRebuildRequestedGoalRouteCaseAddress[1] = {
    (void *)addrLow_Nav_RebuildRequestedGoalRoute_label544,
};
#endif

#if defined(VERSION_US_REV1)
void *const g_navTeamMarkerCodePointer[1] = {
    (void *)addrLow_Playerai_ApplyLinkedProjectileStatus_label2276,
};
#endif

/* Commits a pending selection to the controller g_navigationGraph: returns at once when nothing is
   requested, the request is already active, or it continues the committed request
   through valid links that are already current or that Portal_FindLinkIndex joins;
   otherwise it resets the controller, runs the pending release passes for the two flagged
   sides, rebuilds through Nav_SetPickupGoalWeights, loads the request, clears the controller's link word,
   reselects the active entry, copies the four link words and records the request as
   committed. Always returns 1. Written from its own assembly with early returns. */

/**
 * Searches a new route to the requested goal node unless the current route already serves it.
 * @behavior Does nothing without a goal (mode -1), at the goal, or while the committed queue still continues from the
 * current node. Else resets the search, applies the enabled node cost passes and Nav_SetPickupGoalWeights, searches
 * from current, fills queue, clears linkState, sets selection to -1 and records routeGoal.
 * @param controller AI controller with the current node, goal node, route queue and cost flags.
 * @return Always 1.
 * @hazard graph->result is set to -1 before the search and not checked after it: an unreachable goal makes
 * Route_ReconstructSearchPath dereference a null search node.
 */
s32 Nav_RebuildRequestedGoalRoute(void *controller) {
    s32 *base;
    s32 requested;
    s32 current;
    s32 link;

    base = &g_navigationGraph;
    if (base == 0) {
        return 1;
    }
    requested = ((AiController *)controller)->mode;
    if (requested == -1) {
        return 1;
    }
    current = ((AiController *)controller)->current;
    if (current == requested) {
        return 1;
    }
    if (((AiController *)controller)->routeGoal == requested) {
        link = ((AiController *)controller)->queue[0];
        if (link != -1 && ((AiController *)controller)->queue[1] != -1) {
            if (current == link) {
                return 1;
            }
            if (Portal_FindLinkIndex(base, current, link) != -1) {
                return 1;
            }
        }
    }
    Portal_ResetSearchState((CNavData *)base);
    if (((AiController *)controller)->behaviorStateWordA != 0) {
        Nav_SetLinkedActorNodeCosts(controller);
    }
    if (((AiController *)controller)->behaviorStateWordB != 0) {
        Nav_AccumulateNodeTickCosts(controller);
    }
    if (((AiController *)controller)->behaviorResetFlag != 0) {
        Nav_AddPickupCategoryCosts(controller);
    }
    Nav_SetPickupGoalWeights(controller);
    Route_ClearGoalList(base);
    Nav_AddGoalNode(base, ((AiController *)controller)->mode);
    base[6] = -1;
    Route_SearchPathByKey(base, ((AiController *)controller)->current);
    Route_ReconstructSearchPath(base, &((AiController *)controller)->queue[0], 4);
    ((AiController *)controller)->linkState = 0;
    ((AiController *)controller)->selection = -1;
    ((AiController *)controller)->routeGoal = ((AiController *)controller)->mode;
    return 1;
}

/* Finds the nav node of obj and stores weight as its goal weight (+0x18). */
#define navigationNodeOf(graph, obj, out) do { (out) = Portal_FindSearchNode((CNavData *)(graph), Portal_FindNearestPointIndex((CNavData *)(graph), (obj))); } while (0)
#define navigationSetGoalWeight(graph, obj, weight) do { u8 *node_; navigationNodeOf(graph, obj, node_); ((NavigationSearchNode *)node_)->extra = (weight); } while (0)
#if defined(VERSION_US)
const unsigned int k_TeammarkerData[1] = {
    0x4353776F,
};
#endif
#if defined(VERSION_US)
const unsigned int k_navIsballisticarcobstructedFragment[1] = {
    0x52000000,
};
#endif
/**
 * Penalizes the route nodes nearest to certain live effects so that paths go around them.
 * @behavior Walks the three lists of g_actorParticleEffectSystem. For effect types 1026, 1028, 1035 and 1039, and
 * type 1054 only when owned by another player, sets the extra cost of the search node nearest the effect to 51200.
 * @param arg AI controller; its first word is the player, whose own type 1054 effects are skipped.
 * @hazard The nearest node lookup is not null checked before the cost is written.
 */
void Nav_SetPickupGoalWeights(void *arg) {
    s32 *ctrl = &g_navigationGraph;
    u8 *node;
    u8 *link;
    s32 i;
    u8 *effects = (u8 *)g_actorParticleEffectSystem;
    if (ctrl == 0) {
        return;
    }
    for (i = 0; i < 3; i++) {
        for (node = (u8 *)((IntrusiveList *)(effects + offsetof(struct EffectSystem, lists) + i * sizeof(IntrusiveList)))->head; node != 0; node = (u8 *)((struct Shared_Particle *)node)->next) {
            switch (*(u16 *)(node + 4)) {
            case 1054:
                link = (u8 *)((struct Shared_Particle *)node)->owner;
                if (link == 0 || *link != 1 || !(((LevelActor *)link)->flags & 0x300000) || link == (u8 *)*(s32 **)arg) {
                    break;
                }
            case 1026:
            case 1028:
            case 1035:
            case 1039:
                navigationSetGoalWeight(ctrl, (u8 *)&((struct Shared_Particle *)node)->inst.pos, 51200.0f);
                break;
            default:
                break;
            }
        }
    }
}


#if defined(VERSION_EU_X)
void *const k_PickupgoalData[2] = {
    (void *)&Weapon_FireStateEnterCallbackEntry_label1120, (void *)&Weapon_FireStateEnterCallbackEntry_label948,
};
#endif

/**
 * Picks a stepping stone goal node while the destination node has no relation to the current one.
 * @behavior When fallback (destination node) is not -1, differs from current and Route_GetRouteRelation between them
 * is 0, sets mode to the result of Portal_SearchRelatedGoalPath, which resets and reruns the path search.
 * @param owner AI controller with the current, destination and goal nodes.
 * @return Always 1.
 */
s32 Nav_UpdateRouteIntermediateGoal(AiController *owner) {
    s32 *base;

    base = &g_navigationGraph;
    if (base != 0) {
        if (owner->fallback == -1) {
            return 1;
        }
        if (owner->current == owner->fallback) {
            return 1;
        }
        if (Route_GetRouteRelation(base, owner->current, owner->fallback) == 0) {
            owner->mode = Portal_SearchRelatedGoalPath((CNavData *)base, owner->current, owner->fallback, owner);
        }
    }
    return 1;
}

/**
 * Makes the nodes occupied by the listed candidate players expensive so that routes avoid them.
 * @behavior For each non-null entry of candidates[10], sets the extra cost of the search node at that player's
 * current node to g_linkedActorNodeDefaultCost (51200).
 * @param actor AI controller whose candidate list is read.
 * @hazard The search node lookup is not null checked.
 */
void Nav_SetLinkedActorNodeCosts(char *actor) {
    CNavData *table = &g_navigationGraph;
    int i;
    float value;

    if (table != 0) {
        value = g_linkedActorNodeDefaultCost;
        for (i = 0; i < 10; i++) {
            AiTarget *a = ((AiController *)actor)->candidates[i];
            if (a != 0) {
                ((NavigationSearchNode *) Portal_FindSearchNode(table, a->record.actorParts[0].linkedPlayer->controller->current))->extra = value;
            }
        }
    }
}
/**
 * Adds a route penalty to each search node in proportion to its tick count.
 * @behavior Walks every search node (g_pickupNavigationGoalList) and adds ticks * 30 * g_navigationNodeTickCostScale
 * to its extra cost.
 * @param controller Unused.
 */
void Nav_AccumulateNodeTickCosts(struct AiController *controller) {
    NavigationSearchNode *node;
    f32 nodeTickCostScale;

    node = g_pickupNavigationGoalList;
    if (node != 0) {
        nodeTickCostScale = g_navigationNodeTickCostScale;
        do {
            node->extra =
                node->extra +
                (f32) (node->ticks * 30) * nodeTickCostScale;
            node = node->next;
        } while (node != 0);
    }
}
/**
 * Biases path costs toward nodes that hold ammunition or 1722/1723 pickups.
 * @behavior For each search node whose point has flag 1 and an object id in 1722 to 1723 or 3012 to 3017, adds
 * g_pickupCategoryNodeCost to its extra cost.
 * @param controller Unused.
 * @note The retail constant is -614.4, a discount; Portal_SearchPath clamps a negative edge cost to 0.
 */
void Nav_AddPickupCategoryCosts(struct AiController *controller) {
    CNavData *base;
    NavigationSearchNode *node;
    NavigationPoint *result;
    f32 addVal;
    u16 objectId;

    base = &g_navigationGraph;
    node = base->searchNodes.head;
    if (node != 0) {
        addVal = g_pickupCategoryNodeCost;
        do {
            result = Portal_GetGraphPoint(base, node->key);
            if (navigation_point_flags(result) & 1) {
                objectId = navigation_point_object_id(result);
                if (Nav_IsPickupObjectInPairCategory(objectId) != 0 || Nav_IsPickupObjectInSixEntryCategory(navigation_point_object_id(result)) != 0) {
                    node->extra = node->extra + addVal;
                }
            }
            node = node->next;
        } while (node != 0);
    }
}


#if defined(VERSION_DE)
void *const k_navFragment[2] = {
    (void *)addrLow_Nav_SelectPickupGoal_label188, (void *)addrLow_Nav_SelectPickupGoal_label200,
};
#endif


#undef navigationNodeOf
#undef navigationSetGoalWeight

#if defined(VERSION_US_REV1)
const unsigned int g_navRouteCostUnitWeights[2] = {
    0x3F800000, 0x3F800000,
};
#endif
#if defined(VERSION_US)
const unsigned int k_RoutecostData[2] = {
    0x14000000, 0x00000E43,
};
#endif
#if !defined(VERSION_EU)
/**
 * Picks the nearest path reachable pickup of the wanted category and builds a route to it.
 * @behavior Only when routeObject is null. routeState 0 to 7 selects object ids (health pickups 1722/1723 and ammo
 * 3012 to 3017), which become search goals. On success writes mode, routeObject and queue; otherwise clears
 * routeObject and sets routeState to -1. Built for every version except EU, which has Nav_SelectPickupGoalEu.
 * @param controller AI controller with the goal category and current node.
 * @return Always 1.
 */
s32 Nav_SelectPickupGoal(AiController *controller) {
    s32 buffer[30];
    s32 count;
    NavigationSearchNode *record;
    CNavData *base;
    u32 sel;
    s32 *key;

    if (controller->routeObject == 0) {
        base = &g_navigationGraph;
        for (count = 29; count >= 0; count--) {
            buffer[count] = 0;
        }

        switch (controller->routeState) {
        case 0:
            buffer[0] = 3014;
            buffer[1] = 3015;
            buffer[2] = 3012;
            buffer[3] = 3013;
            buffer[4] = 3016;
            buffer[5] = 3017;
            buffer[6] = 1722;
            buffer[7] = 1723;
            break;
        case 1:
            buffer[0] = 1722;
            buffer[1] = 1723;
            break;
        case 2:
            buffer[0] = 1722;
            break;
        case 3:
            buffer[0] = 1723;
            break;
        case 4:
            buffer[0] = 3014;
            buffer[1] = 3015;
            buffer[2] = 3012;
            buffer[3] = 3013;
            buffer[4] = 3016;
            buffer[5] = 3017;
            break;
        case 5:
            buffer[0] = 3014;
            buffer[1] = 3015;
            break;
        case 6:
            buffer[0] = 3012;
            buffer[1] = 3013;
            break;
        case 7:
            buffer[0] = 3016;
            buffer[1] = 3017;
            break;
        }

        if (buffer[0] != 0) {
            Portal_ResetSearchState((CNavData *)base);
            Route_ClearGoalList(base);

            key = &controller->current;
            if (Nav_AddPickupGoalsByObjectIds(buffer) == 0) {
                controller->routeObject = 0;
                controller->routeState = -1U;
                return 1;
            }

            base->result = -1U;
            Route_SearchPathByKey(base, *key);

            sel = base->result;
            if (sel != -1U) {
                record = Portal_FindSearchNode(base, sel);
                controller->mode = base->result;
                controller->routeObject = record->object;
                Route_ReconstructSearchPath(base, controller->queue, 4);
                return 1;
            }
            controller->routeObject = 0;
            controller->routeState = sel;
        } else {
            controller->routeObject = 0;
            controller->routeState = -1U;
        }
    }

    return 1;
}
#endif

#if defined(VERSION_EU)
/**
 * EU build of Nav_SelectPickupGoal: routes the computer player to a pickup of the wanted category.
 * @behavior Only when routeObject is null. routeState 0 to 7 selects object ids from 1722/1723 and 3012 to 3017,
 * which become search goals. On success writes mode, routeObject and queue; otherwise clears routeObject and sets
 * routeState to -1.
 * @param self AI controller with the goal category and current node.
 * @return Always 1.
 */
int Nav_SelectPickupGoalEu(void *self) {
    AiController *controller = self;
    s32 buffer[30];
    s32 count;
    NavigationSearchNode *record;
    CNavData *base;
    u32 sel;
    s32 *key;

    if (controller->routeObject == 0) {
        base = &g_navigationGraph;
        for (count = 29; count >= 0; count--) {
            buffer[count] = 0;
        }

        switch (controller->routeState) {
        case 0:
            buffer[0] = 3014;
            buffer[1] = 3015;
            buffer[2] = 3012;
            buffer[3] = 3013;
            buffer[4] = 3016;
            buffer[5] = 3017;
            buffer[6] = 1722;
            buffer[7] = 1723;
            break;
        case 1:
            buffer[0] = 1722;
            buffer[1] = 1723;
            break;
        case 2:
            buffer[0] = 1722;
            break;
        case 3:
            buffer[0] = 1723;
            break;
        case 4:
            buffer[0] = 3014;
            buffer[1] = 3015;
            buffer[2] = 3012;
            buffer[3] = 3013;
            buffer[4] = 3016;
            buffer[5] = 3017;
            break;
        case 5:
            buffer[0] = 3014;
            buffer[1] = 3015;
            break;
        case 6:
            buffer[0] = 3012;
            buffer[1] = 3013;
            break;
        case 7:
            buffer[0] = 3016;
            buffer[1] = 3017;
            break;
        }

        if (buffer[0] != 0) {
            Portal_ResetSearchState((CNavData *)base);
            Route_ClearGoalList(base);

            key = &controller->current;
            if (Nav_AddPickupGoalsByObjectIds(buffer) == 0) {
                controller->routeObject = 0;
                controller->routeState = -1U;
                return 1;
            }

            base->result = -1U;
            Route_SearchPathByKey(base, *key);

            sel = base->result;
            if (sel != -1U) {
                record = Portal_FindSearchNode(base, sel);
                controller->mode = base->result;
                controller->routeObject = record->object;
                Route_ReconstructSearchPath(base, controller->queue, 4);
                return 1;
            }
            controller->routeObject = 0;
            controller->routeState = sel;
        } else {
            controller->routeObject = 0;
            controller->routeState = -1U;
        }
    }

    return 1;
}
#endif

/* Selects the nodes of g_navigationGraph's list whose flagged record matches one of thirty ids: every match
   whose owner is active is selected through Nav_AddGoalNode, and when none was, every
   matching node is selected regardless of owner. Returns the number of selections. Written from its
   own assembly in the style of Nav_AddPickupCategoryCosts. */

struct CNavData_t;


/**
 * Turns every node holding one of the listed objects into a search goal, preferring objects that are active.
 * @behavior First adds, via Nav_AddGoalNode, the flag 1 nodes whose object id is listed and whose object has
 * pitchActive set. When none qualifies, adds every flag 1 node with a listed id regardless of its object.
 * @param ids Array of 30 object ids; unused entries are 0.
 * @return The number of matches passed to Nav_AddGoalNode, which may exceed the 64 goals the list can hold.
 */
s32 Nav_AddPickupGoalsByObjectIds(s32 *ids) {
    s32 *base;
    NavigationSearchNode *node;
    void *record;
    s32 count;
    s32 i;

    base = (s32 *)&g_navigationGraph;
    count = 0;
    for (node = (NavigationSearchNode *)((CNavData *)base)->searchNodes.head; node != 0; node = node->next) {
        record = Portal_GetGraphPoint(base, node->key);
        if (navigation_point_flags((NavigationPoint *)record) & 1) {
            for (i = 0; i < 30; i++) {
                if (navigation_point_object_id((NavigationPoint *)record) == ids[i] && node->object != 0
                    && ((LevelActor *)node->object)->pitchActive != 0) {
                    Nav_AddGoalNode((CNavData *)base, node->key);
                    count++;
                }
            }
        }
    }
    if (count == 0) {
        for (node = (NavigationSearchNode *)((CNavData *)base)->searchNodes.head; node != 0; node = node->next) {
            record = Portal_GetGraphPoint(base, node->key);
            if (navigation_point_flags((NavigationPoint *)record) & 1) {
                for (i = 0; i < 30; i++) {
                    if (navigation_point_object_id((NavigationPoint *)record) == ids[i]) {
                        Nav_AddGoalNode((CNavData *)base, node->key);
                        count++;
                    }
                }
            }
        }
    }
    return count;
}


/**
 * Routes the computer player to a pickup with object id 3031.
 * @behavior Resets the search, adds the id 3031 nodes as goals and searches from the current node. On success writes
 * destination, routeObject and recentNodes; with no node or no path clears routeObject and sets routeState to -1.
 * @param closeAttackBrain AI controller view with the current node and route fields.
 * @return Always 1.
 */
s32 Nav_SelectCloseAttackPickupGoal(CloseAttackBrain *closeAttackBrain) {
    s32 data[30];
    s32 count;
    CNavData *global;
    s32 value;
    s32 current;
    NavigationSearchNode *entry;

    global = (CNavData *)&g_navigationGraph;
    Portal_ResetSearchState((CNavData *)global);
    Route_ClearGoalList((s32)global);
    for (count = 29; count >= 0; count--) {
        data[count] = 0;
    }
    data[0] = 3031;
    if (Nav_AddPickupGoalsByObjectIds(data) == 0) {
        closeAttackBrain->brain.routeObject = 0;
        closeAttackBrain->brain.routeState = -1;
        return 1;
    }
    value = -1;
    global->result = value;
    Route_SearchPathByKey(global, closeAttackBrain->brain.currentNode);
    current = global->result;
    if (current != value) {
        entry = (NavigationSearchNode *)Portal_FindSearchNode((CNavData *)global, current);
        closeAttackBrain->brain.destination = global->result;
        closeAttackBrain->brain.routeObject = entry->object;
        Route_ReconstructSearchPath(global, &closeAttackBrain->brain.recentNodes[0], 4);
    } else {
        closeAttackBrain->brain.routeObject = 0;
        closeAttackBrain->brain.routeState = current;
    }
    return 1;
}

/**
 * Plans a route toward an object with id 1619.
 * @behavior Resets the search, adds the id 1619 nodes as goals and searches from the current node. On success writes
 * goal and the route queue. With no such node clears target and sets targetId to -1. An unreachable node changes
 * neither.
 * @param controller AI controller viewed as a RouteChaseBot.
 * @return Always 1.
 */
s32 Nav_SelectChaseObjectGoal(void *controller) {
    s32 data[30];
    s32 count;
    char *global;
    s32 value;
    s32 current;

    global = (char *)&g_navigationGraph;
    Portal_ResetSearchState((CNavData *)global);
    Route_ClearGoalList((s32)global);
    for (count = 29; count >= 0; count--) {
        data[count] = 0;
    }
    data[0] = 1619;
    if (Nav_AddPickupGoalsByObjectIds(data) == 0) {
        ((RouteChaseBot *)controller)->controller.routeObject = 0;
        ((RouteChaseBot *)controller)->controller.routeState = -1;
        return 1;
    }
    value = -1;
    ((CNavData *)global)->result = value;
    Route_SearchPathByKey(global, ((RouteChaseBot *)controller)->brain.currentNode);
    current = ((CNavData *)global)->result;
    if (current != value) {
        ((RouteChaseBot *)controller)->brain.destination = current;
        Route_ReconstructSearchPath(global, &((AiController *)controller)->queue[0], 4);
    }
    return 1;
}

/**
 * Routes the computer player to an object with id 1614 that is in motion mode 0.
 * @behavior Resets the search, adds as goals the flag 1 nodes with id 1614 whose platform motion.ai.mode is 0, and
 * searches from the current node. On success writes mode and queue. With no candidate clears routeObject and sets
 * routeState to -1.
 * @param controller AI controller whose route is set.
 * @return Always 1.
 * @hazard The node's object pointer is read without a null check.
 */
s32 Nav_SelectStationaryObjectGoal(AiController *controller) {
    CNavData *global;
    CNavData *scanbase;
    NavigationSearchNode *node;
    NavigationPoint *result;
    s32 count;
    s32 type;
    s32 value;
    s32 current;

    global = (CNavData *)&g_navigationGraph;
    Portal_ResetSearchState((CNavData *)global);
    Route_ClearGoalList((s32)global);
    count = 0;
    node = g_pickupNavigationGoalList;
    scanbase = global;
    if (node != 0) {
        type = 1614;
        do {
            result = Portal_GetGraphPoint(scanbase, node->key);
            if ((navigation_point_flags(result) & 1) &&
                navigation_point_object_id(result) == type &&
                ((NavigationPlatform *)node->object)->motion.ai.mode == 0) {
                Nav_AddGoalNode(scanbase, node->key);
                count += 1;
            }
            node = node->next;
        } while (node != 0);
    }
    if (count == 0) {
        controller->routeObject = 0;
        controller->routeState = -1;
        return 1;
    }
    value = -1;
    global->result = value;
    Route_SearchPathByKey(global, controller->current);
    current = global->result;
    if (current != value) {
        controller->mode = current;
        Route_ReconstructSearchPath(global, &controller->queue, 4);
    }
    return 1;
}

/**
 * Classifies an object id as one of the two 1722/1723 pickups.
 * @behavior Range test only; writes nothing.
 * @param objectId Object id to test.
 * @return 1 when objectId is 1722 or 1723, otherwise 0.
 */
s32 Nav_IsPickupObjectInPairCategory(s32 objectId) {
    if (objectId < 1724) {
        if (objectId >= 1722) {
            return 1;
        }
    }
    return 0;
}

/**
 * Classifies an object id as one of the six ammunition pickups.
 * @behavior Range test only; writes nothing.
 * @param objectId Object id to test.
 * @return 1 when objectId is from 3012 to 3017, otherwise 0.
 */
s32 Nav_IsPickupObjectInSixEntryCategory(s32 objectId) {
    if (objectId < 3018) {
        if (objectId >= 3012) {
            return 1;
        }
    }
    return 0;
}

/**
 * Stub that reports zero.
 * @behavior Returns a constant and has no side effects.
 * @return Always 0.
 */
int Nav_PickupGoalReturnZero(void) {
    return 0;
}

/**
 * Picks the pickup goal category that refills the ammunition of the player's current weapon.
 * @behavior Reads the ammo class of the player's selectedAction with Playerai_GetWeaponClassId and maps class 0, 1
 * and 2 to routeState values 5, 6 and 7. Writes nothing.
 * @param pickupHandle AI controller; its first word is the player.
 * @return 5, 6 or 7 for ammo class 0, 1 or 2, otherwise 4 (any ammunition).
 */
s32 Nav_GetWeaponPickupGoalClass(void **pickupHandle) {
    s32 weaponClassIdResult;
    void *pickupObject;

    pickupObject = *pickupHandle;
    weaponClassIdResult = Playerai_GetWeaponClassId(pickupObject, (s32) ((Player *)(pickupObject))->selectedAction);
    switch (weaponClassIdResult) {
        case 0:
            return 5;
        case 1:
            return 6;
        case 2:
            return 7;
        default:
            return 4;
    }
}

/**
 * Turns the nodes of id 1614 objects whose aiMode is 0 into search goals.
 * @behavior For each search node with point flag 1, object id 1614 and object aiMode 0, calls Nav_AddGoalNode.
 * Does not reset the search state or clear the goal list first.
 * @return The number of nodes added.
 * @hazard The node's object pointer is read without a null check.
 */
s32 Nav_AddInactiveObjectGoals(void) {
    s32 *base;
    NavigationSearchNode *node;
    void *result;
    s32 count;

    base = (s32 *)&g_navigationGraph;
    node = ((CNavData *)base)->searchNodes.head;
    count = 0;
    if (node != 0) {
        do {
            result = Portal_GetGraphPoint(base, node->key);
            if ((navigation_point_flags((NavigationPoint *)result) & 1) &&
                navigation_point_object_id((NavigationPoint *)result) == 1614 &&
                (s8)((LevelActor *)node->object)->aiMode == 0) {
                Nav_AddGoalNode((CNavData *)base, node->key);
                count += 1;
            }
            node = node->next;
        } while (node != 0);
    }
    return count;
}

/**
 * Commits a chosen target to the controller and hands it back.
 * @behavior Writes controller->target.
 * @param controller AI controller to change. MUST NOT be null.
 * @param target Target to store.
 * @return target.
 */
static inline AiTarget *setSelectedTarget(AiController *controller, AiTarget *target) {
    controller->target = target;
    return target;
}

/**
 * Keeps the computer player's target valid and switches to the preferred or a closer enemy.
 * @behavior Drops a target with no health, reaction flag 0x20 or (in team play) the same team. Then takes the
 * preferred or nearest accepted candidate, or keeps the current one, and copies its position to targetPosition.
 * Drops the target when nothing is accepted, or in state 1 when it is more than 3072 units away.
 * @param object AI controller to update.
 * @return Always 1.
 * @bug When accepted candidates exist but none has flags 0x300000, Target_FindNearestFlaggedTarget returns -1 on the
 * reacquire path and candidates[-1] is stored and dereferenced.
 */
s32 Target_UpdateTargetSelection(void *object) {
    AiController *controller = object;
    CVector3 *position;
    Player *linked;
    Player *alternate;
    f32 linkedDistance;
    f32 alternateDistance;
    s32 index;
    AiTarget *target;

    position = Scaled_GetControllerPosition(controller);
    if (controller->target != NULL) {
        linked = controller->target->record.actorParts[0].linkedPlayer;
        if (linked->health == 0) {
            controller->target = NULL;
        }
        if (linked->reactionFlags & 0x20) {
            controller->target = NULL;
        }
        if (g_gameSettings.counters.teams != 0) {
            if (controller->player->profile->team == linked->profile->team) {
                controller->target = NULL;
            }
        }
        if (controller->target != NULL) {
            linked = controller->target->record.actorParts[0].linkedPlayer;
            linkedDistance = Graphu64_GetPointDistance(&position->x, &linked->pos.x);
        } else {
            linked = NULL;
            linkedDistance = 0.0f;
        }
    } else {
        linked = NULL;
        linkedDistance = 0.0f;
    }
    if (controller->preferred != NULL && (controller->preferred->record.actorParts[0].flags & 0x300000)) {
        alternate = controller->preferred->record.actorParts[0].linkedPlayer;
        alternateDistance = Graphu64_GetPointDistance(&position->x, &alternate->pos.x);
    } else {
        alternate = NULL;
        alternateDistance = 0.0f;
    }
    if (Scaled_MatchesBehaviorStateFilter(controller) == 0 || linked == NULL) {
        if (Target_CountAcceptedTargets(controller) == 0) {
            controller->target = NULL;
            return 1;
        }
        if (alternate != NULL && Target_IsPreferredTargetAccepted(controller) != 0) {
            controller->target = (AiTarget *)alternate;
            controller->targetPosition.x = alternate->pos.x;
            target = (AiTarget *)alternate;
        } else {
            index = Target_FindNearestFlaggedTarget(controller);
            target = setSelectedTarget(controller, controller->candidates[index]);
            controller->targetPosition.x = target->record.pos.x;
        }
    } else if (alternate != NULL && alternateDistance <= linkedDistance) {
        controller->target = (AiTarget *)alternate;
        controller->targetPosition.x = alternate->pos.x;
        target = (AiTarget *)alternate;
    } else {
        index = Target_FindNearestFlaggedTarget(controller);
        if (index != -1 && (f32)controller->candidateDistances[index] < linkedDistance) {
            target = setSelectedTarget(controller, controller->candidates[index]);
            controller->targetPosition.x = target->record.pos.x;
        } else if (controller->state == 1 && 3072.0f < linkedDistance) {
            controller->target = NULL;
            return 1;
        } else {
            target = controller->target;
            controller->targetPosition.x = target->record.pos.x;
        }
    }
    controller->targetPosition.y = target->record.pos.y;
    controller->targetPosition.z = target->record.pos.z;
    return 1;
}

/**
 * Tests whether the preferred target is currently attackable.
 * @behavior Searches candidates[10] for the preferred pointer with a nonzero candidateAccepted entry. Writes
 * nothing.
 * @param controller AI controller with the preferred target and candidate arrays.
 * @return 1 when found and accepted; 0 otherwise, or when there is no preferred target.
 */
s32 Target_IsPreferredTargetAccepted(AiController *controller) {
    s32 i;

    if (controller->preferred == NULL) {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        if (controller->candidates[i] == controller->preferred && controller->candidateAccepted[i] != 0) {
            return 1;
        }
    }
    return 0;
}

/**
 * Counts the enemies the computer player may currently attack.
 * @behavior Counts the slots of candidates[10] that are non-null with candidateAccepted set. Writes nothing.
 * @param controller AI controller with the candidate arrays.
 * @return The count, 0 when candidateCount is 0.
 */
s32 Target_CountAcceptedTargets(AiController *controller) {
    s32 count;
    s32 i;

    count = 0;
    if (controller->candidateCount == 0) {
        return 0;
    }
    i = 0;
    do {
        if (controller->candidates[i] != NULL && controller->candidateAccepted[i] != 0) {
            count += 1;
        }
        i += 1;
    } while (i < 10);
    return count;
}

/**
 * Finds the accepted, targetable candidate with the smallest weighted distance.
 * @behavior Scans the first candidateCount candidates for flags 0x300000, candidateAccepted set and the lowest
 * candidateDistances value. Writes nothing.
 * @param controller AI controller with the candidate arrays.
 * @return The candidate index, or -1 when none qualifies.
 */
s32 Target_FindNearestFlaggedTarget(AiController *controller) {
    f32 distance;
    f32 unset;
    f32 nearest;
    s32 count;
    s32 mask;
    s32 found;
    s32 i;

    found = -1;
    nearest = -1.0f;
    i = 0;
    if (controller->candidateCount > 0) {
        mask = 0x300000;
        unset = nearest;
        count = controller->candidateCount;
        do {
            if ((controller->candidates[i]->record.actorParts[0].flags & mask) &&
                ((distance = (f32)controller->candidateDistances[i], distance < nearest) || (nearest == unset)) &&
                (controller->candidateAccepted[i] != 0)) {
                nearest = distance;
                found = i;
            }
            i += 1;
        } while (i < count);
    }
    return found;
}







/* Choose the next AI state from game objectives, supplies and the current target. */
#if defined(VERSION_US_REV1)
const unsigned int g_Target_FindNearestFlaggedTargetConstants[2] = {
    0x3DCCCCCD, 0x3C8EFA36,
};
#endif
#if defined(VERSION_US)
const unsigned int k_SetselectedtargetData[2] = {
    0x08000000, 0x00001043,
};
#endif
#if defined(VERSION_EU)
const unsigned int k_setSelectedTargetLoadByteInstructionWords[2] = {
    0x00000000, 0x90420000,
};
#endif
#if defined(VERSION_EU_X)
const unsigned int k_setSelectedTargetScalePair[2] = {
    0x3FE52EDF, 0x3FE52EDF,
};
#endif
#if defined(VERSION_DE)
const unsigned int k_setSelectedTargetUnitAndRangeFloats[2] = {
    0x3F800000, 0x42A00000,
};
#endif
/**
 * Decides the computer player's next behavior state from game mode, health, ammunition and target.
 * @behavior By priority: CTF marker carrier (10, or 1 for others with a target); frag tag bonus player (2, or 11);
 * low health or ammo below 10 percent (8, with routeState); reserves exhausted in states 3, 4, 13 (8); fight with
 * no target (2); marker seek (9); pickup done (2); idle with a target (1, or 13). Else unchanged.
 * @param controller AI controller whose state, routeState and frag tag cost flags may be written.
 * @return Always 1.
 */
s32 Nav_SelectPlayerState(AiController *controller) {
    s32 nextState;
    s32 health;
    s32 maxHealth;
    s32 ammoCount;
    s32 capacity;
    s32 ammoType;
    s32 healthThreshold;
    s32 state;
    f32 healthPercent;
    f32 ammoPercent;
    s32 ammo0;
    s32 ammo1;
    s32 ammo2;
    Player *carrier;
    CGameStatus *gameStatus;

    health = controller->player->health >> 8;
    maxHealth = Player_GetMaxHealth(controller->player) >> 8;
    healthPercent = (f32)health / (f32)maxHealth * 100.0f;
    ammoCount = Playerai_GetWeaponAmmo(controller->player, (s16) controller->player->selectedAction);
    ammoType = Playerai_GetWeaponClassId(controller->player, controller->player->selectedAction);
    capacity = Player_GetAmmoCapacity(controller->player, ammoType, 1);
    if (capacity != 0 && ammoCount != -1) {
        ammoPercent = (f32)ammoCount / (f32)capacity * 100.0f;
    } else {
        ammoPercent = 100.0f;
    }
    ammo0 = controller->player->ammo[0];
    ammo1 = controller->player->ammo[1];
    ammo2 = controller->player->ammo[2];
    carrier = Playerai_FindPlayerWithMarker((char *)&g_playerViewRenderContext);
    if (carrier != 0 && g_playerViewRenderContext.game.counters.m_bCTFOn != 0) {
        if (carrier == controller->player) {
            nextState = 10;
            Scaled_SetBehaviourState(controller, nextState);
            return 1;
        }
        if (controller->target != 0) {
            nextState = 1;
            Scaled_SetBehaviourState(controller, nextState);
            return 1;
        }
    }
    gameStatus = &g_playerViewRenderContext.game.counters;
    if (gameStatus->m_bFragTagOn != 0 && controller->player->profile->bonus != 0) {
        if (gameStatus->m_FragTagFlipTimer > 0) {
            if (controller->state != 2) {
                Scaled_SetBehaviourState(controller, 2);
                return controller->behaviorStateWordB = controller->behaviorStateWordA = 1;
            }
            return 1;
        }
        nextState = 11;
        Scaled_SetBehaviourState(controller, nextState);
        return 1;
    }
    healthThreshold = (s32)((1.0f - Scaled_GetScaledAggression(controller)) * 80.0f);
    if (g_gameSettings.counters.enabled != 0 && controller->player->profile->enabled != 0) {
        healthThreshold = 0;
    }
    if (Scaled_IsSeekingPickup(controller) == 0 && healthPercent < (f32)healthThreshold) {
        controller->routeState = 1;
        nextState = 8;
        Scaled_SetBehaviourState(controller, nextState);
        return 1;
    }
    if (Scaled_IsSeekingPickup(controller) == 0 && ammoPercent < 10.0f) {
        controller->routeState = Nav_GetWeaponPickupGoalClass(controller);
        nextState = 8;
        Scaled_SetBehaviourState(controller, nextState);
        return 1;
    }
    state = controller->state;
    if ((state == 3 || state == 4 || state == 13) && ammo0 < 10 && ammo1 < 10 && ammo2 <= 0) {
        controller->routeState = 4;
        nextState = 8;
        Scaled_SetBehaviourState(controller, nextState);
        return 1;
    }
    if (Scaled_MatchesBehaviorStateFilter(controller) != 0 && controller->target == 0) {
        nextState = 2;
        Scaled_SetBehaviourState(controller, nextState);
        return 1;
    }
    if (Nav_ShouldSeekUnclaimedTeamMarker(controller) != 0 && (state = controller->state) != 9) {
        if (state == 1 || state == 2) {
            nextState = 9;
            Scaled_SetBehaviourState(controller, nextState);
            return 1;
        }
    } else if (Scaled_IsSeekingPickup(controller) != 0 && (f32)healthThreshold < healthPercent && 10.0f < ammoPercent) {
        nextState = 2;
        Scaled_SetBehaviourState(controller, nextState);
        return 1;
    } else if (Scaled_MatchesBehaviorStateFilter(controller) == 0 && Scaled_IsSeekingPickup(controller) == 0 && controller->target != 0) {
        if (controller->player->profile->enabled != 0) {
            if (controller->player->profile->character == 12) {
                Scaled_SetBehaviourState(controller, 13);
                return 1;
            }
        }
        Scaled_SetBehaviourState(controller, 1);
        return 1;
    }
    return 1;

}

/* Picks a computer player's next weapon: in state 14 defers to Nav_RequestRandomArmedWeapon; otherwise gathers
 * the loaded weapons it carries (slot kinds, with ammunition and allowed by Nav_IsWeaponAllowed_de),
 * filtering the specials by the record's weapon mode (mode 0 or an unknown mode, reset to 0, skips class-1
 * weapons and treats kind 6 as 5; modes 0 and 1 skip class-2 weapons; mode 2 allows all), and unless it already
 * holds one of them and should keep it (holding kind 4 in gear 2, Particle_CountOwnerListOneEffects reporting a
 * threat, or a 79 percent roll through Nav_RollRandom_de) chooses one at random into 0x770, clearing the brain's
 * switch timer when it changes. */




/**
 * Chooses which weapon a computer player should switch to from one of its character's slot groups.
 * @behavior Returns for non computer players; state 14 defers to Nav_RequestRandomArmedWeapon. Gathers enabled slots
 * with ammo, filtered by difficulty. When the held weapon qualifies it is usually kept (changed about 21 percent of
 * the time). Else picks at random into weapon and clears `brain.actionDelay` if it differs from the held one.
 * @param brain AI controller view whose player and action delay are used.
 * @param ammo Eight slot enable words of the chosen group; 0 excludes the slot.
 * @note Difficulty 0 (and invalid values, reset to 0) drops weapon class 1 and 2 and maps kind 6 to 5; 1 drops
 * class 2; 2 allows all. Weapons 0 and 1 are never filtered.
 */
void Nav_SelectAvailableWeapon(WeaponSelectBrain *brain, s32 *ammo) {
    s32 choices[8];
    u32 count;
    s32 holding;
    u32 i;
    s32 weapon;
    s32 pick;

    if (brain->brain.player->computer == 0) {
        return;
    }
    if (brain->brain.player->state == 14) {
        Nav_RequestRandomArmedWeapon(brain);
        return;
    }
    holding = count = 0;
    for (i = count; i < 8; i++) {
        weapon = ((Character *)brain->brain.player->definition)->loadout[i];
        weapon -= 1219;
        if (weapon < 0 || ammo[i] == 0 || Playerai_PlayerHasAmmoForWeapon(brain->brain.player, weapon) == 0) {
            continue;
        }
        if ((u32)weapon >= 2) {
            switch (brain->brain.player->profile->difficulty) {
            case 1:
                goto second;
            case 0:
                break;
            case 2:
                goto add;
            default:
                brain->brain.player->profile->difficulty = 0;
                break;
            }
            if (*((WeaponInfo *)g_weaponInfoByType[weapon])->weaponClass == 1) {
                continue;
            }
            if (weapon == 6) {
                weapon = 5;
            }
        second:
            if (*((WeaponInfo *)g_weaponInfoByType[weapon])->weaponClass == 2) {
                continue;
            }
        }
    add:
        choices[count++] = weapon;
        if (weapon == brain->brain.player->selectedAction) {
            holding = 1;
        }
    }
    if (holding) {
        if (brain->brain.player->selectedAction == 4 && brain->brain.player->actorParts[1].gear == 2) {
            return;
        }
        if (Particle_CountOwnerListOneEffects(g_actorParticleEffectSystem, brain->brain.player) > 0) {
            return;
        }
        if (Graphu64_NextRandom() % 100 >= 21) {
            return;
        }
    }
    if (count == 0) {
        return;
    }
    pick = choices[Graphu64_NextRandom() % count];
    brain->brain.player->weapon = pick;
    if (pick != brain->brain.player->selectedAction) {
        brain->brain.actionDelay = 0;
    }
}

/**
 * Behavior step that selects a weapon from the character's first slot group.
 * @behavior Calls Nav_SelectAvailableWeapon with ammoGroups[0] of the player's definition.
 * @param controller AI controller view of a computer player.
 * @return Always 1.
 */
int Nav_SelectWeaponFromFirstAmmoGroup(void *controller) {
    WeaponSelectBrain *brain = controller;
    WeaponSelectionDefinition *definition = (WeaponSelectionDefinition *)(*(char * *)&brain->brain.player->definition);
    Nav_SelectAvailableWeapon(brain, definition->ammoGroups[0]);
    return 1;
}

/**
 * Behavior step that selects a weapon from the character's second slot group.
 * @behavior Calls Nav_SelectAvailableWeapon with ammoGroups[1] of the player's definition.
 * @param controller AI controller view of a computer player.
 * @return Always 1.
 */
int Nav_SelectWeaponFromSecondAmmoGroup(void *controller) {
    WeaponSelectBrain *brain = controller;
    WeaponSelectionDefinition *definition = (WeaponSelectionDefinition *)(*(char * *)&brain->brain.player->definition);
    Nav_SelectAvailableWeapon(brain, definition->ammoGroups[1]);
    return 1;
}

/**
 * Behavior step that selects a weapon from the character's third slot group.
 * @behavior Calls Nav_SelectAvailableWeapon with ammoGroups[2] of the player's definition.
 * @param controller AI controller view of a computer player.
 * @return Always 1.
 */
int Nav_SelectWeaponFromThirdAmmoGroup(void *controller) {
    WeaponSelectBrain *brain = controller;
    WeaponSelectionDefinition *definition = (WeaponSelectionDefinition *)(*(char * *)&brain->brain.player->definition);
    Nav_SelectAvailableWeapon(brain, definition->ammoGroups[2]);
    return 1;
}

/**
 * Duplicate behavior step for selecting a weapon from the character's second slot group.
 * @behavior Calls Nav_SelectAvailableWeapon with ammoGroups[1], exactly as Nav_SelectWeaponFromSecondAmmoGroup does.
 * @param controller AI controller view of a computer player.
 * @return Always 1.
 */
int Nav_SelectSecondAmmoGroupVariantOne(void *controller) {
    WeaponSelectBrain *brain = controller;
    WeaponSelectionDefinition *definition = (WeaponSelectionDefinition *)(*(char * *)&brain->brain.player->definition);
    Nav_SelectAvailableWeapon(brain, definition->ammoGroups[1]);
    return 1;
}

/**
 * Second duplicate behavior step for selecting a weapon from the character's second slot group.
 * @behavior Calls Nav_SelectAvailableWeapon with ammoGroups[1], exactly as Nav_SelectWeaponFromSecondAmmoGroup does.
 * @param controller AI controller view of a computer player.
 * @return Always 1.
 */
int Nav_SelectSecondAmmoGroupVariantTwo(void *controller) {
    WeaponSelectBrain *brain = controller;
    WeaponSelectionDefinition *definition = (WeaponSelectionDefinition *)(*(char * *)&brain->brain.player->definition);
    Nav_SelectAvailableWeapon(brain, definition->ammoGroups[1]);
    return 1;
}

/**
 * Occasionally switches the computer player to a random weapon it has ammunition for.
 * @behavior With 21 percent probability draws Weapon_PickRandomArmedWeapon until the result is below 16, writes it
 * to the player's weapon and clears actionDelay when it differs from selectedAction.
 * @param brain AI controller of the player.
 */
void Nav_RequestRandomArmedWeapon(void *brain) {
    AiController *controller = brain;
    s32 chosenWeapon;

    if ((Graphu64_NextRandom() % 100) < 21) {
        do {
            chosenWeapon = Weapon_PickRandomArmedWeapon(controller->player);
        } while (chosenWeapon >= 16);
        ((Player *)controller->player)->weapon = chosenWeapon;
        if (chosenWeapon != ((Player *)controller->player)->selectedAction) {
            controller->actionDelay = 0;
        }
    }
}







/* Route-following check for a computer driver's brain: when it has a target, it calls UpdateCloseAttack if
 * Nav_CheckTarget_de reports the target reached, and again when its route node (unless -1) lies closer than 100
 * to the position Scaled_GetControllerPosition gives; always returns one. */


struct Player;


#if defined(VERSION_US_REV1)
const unsigned int g_NavSelectplayerstateData[2] = {
    0x3F800000, 0x3FE52EDF,
};
#endif
#if defined(VERSION_EU)
const unsigned int k_ActionMixedConstantFragmentsData[2] = {
    0x01014824, 0x40896000,
};
#endif
#if defined(VERSION_EU_X)
const unsigned int k_actionMixedConstantFragments[2] = {
    0x3C5F0B72, 0x3FE52EDF,
};
#endif
/**
 * Behavior step that updates the attack style when the target is visible or the goal node is close.
 * @behavior With a target, calls UpdateCloseAttack if Scaled_HasLineOfSight succeeds, and again if destination is
 * not -1 and lies within 100 units of the player. Both calls may happen in one step.
 * @param brain AI controller with the target and goal node.
 * @return Always 1.
 */
s32 Nav_CheckCloseAttackRoute(Brain *brain) {
    void *pos;

    if (brain->target == 0) {
        return 1;
    }
    if (Scaled_HasLineOfSight(brain, brain->target) != 0) {
        UpdateCloseAttack(brain);
    }
    if (brain->destination == -1) {
        return 1;
    }
    pos = Scaled_GetControllerPosition(brain);
    if (Graphu64_GetPointDistance(pos, Portal_GetGraphPoint(&g_navigationGraph, brain->destination)) < 100.0f) {
        UpdateCloseAttack(brain);
    }
    return 1;
}

#if defined(VERSION_DE)
float g_Nav_EvaluateAttackTargetConstants[3] = {
    921.6f, 512.0f, 0.78539824f,
};
#endif




/* Runs a computer rider's close attack state: refreshes its view, re-checks line of sight every fourth frame, backs off
   when its target is out of its layer or too close, re-rolls its strafe pattern and steers toward the target. */

struct Brain;




/**
 * Per frame update of the pursuit state: chases the target, strafing while it is in sight.
 * @behavior Runs one handler step. With a target: retests sight every 4th frame; enters state 12 if only this player
 * is jumping or falling, state 7 (combat 3) within 600 units. In sight it turns, strafes and fires; else follows the
 * route to the target's node. A new target node with no relation to the current node gives state 1.
 * @param actor Player whose AI controller is updated.
 */
void Nav_UpdatePursuitStrafe(Player *actor) {
    s32 ownStatusBits, targetHasStatus, probeSector, route;
    Player *player;
    Player *target;
    Brain *brain;
    f32 speed;
    s32 pattern;

    brain = ((Brain *)((Player *)actor->actorParts[0].controller)->controller);
    Nav_RunBehaviorHandler(brain);
    player = brain->target;
    if (player != 0) {
        if (!(brain->frames & 3)) {
            brain->visible = Scaled_HasLineOfSight(brain, player);
        }
        brain->frames += 1;
        target = (Player *)((LevelActor *)brain->target)->controller;
        ownStatusBits = ((Player *)brain->player)->movementFlags & 0x3000;
        targetHasStatus = (target->movementFlags & 0x3000) != 0;
        if (ownStatusBits && !targetHasStatus) {
            Scaled_SetBehaviourState(brain, 12);
            return;
        }
        route = ((Brain *)target->controller)->currentNode;
        if (brain->visible != 0) {
            if (Graphu64_GetSquaredDistance(&target->pos, &((Player *)brain->player)->pos) < 360000.0f) {
                brain->combat = 3;
                Scaled_SetBehaviourState(brain, 7);
                return;
            }
            speed = Scaled_ScaleCharacterSettingByDifficulty(brain) * 0.4f;
            if (--brain->timer <= 0) {
                brain->timer = Graphu64_NextRandom() % 4 + 12;
                brain->pattern = Graphu64_NextRandom() % 2;
                if (Graphu64_NextRandom() % 2 == 1) {
                    brain->pattern = 2;
                }
            }
            Nav_SteerTowardPoint(brain, &target->pos, 2.0f, Scaled_UpdateDifficultyAimJitter(brain));
            pattern = brain->pattern;
            if (pattern == 0) {
                probeSector = Wheel_GetDirectionSector((((Player *)brain->player)->heading - 3.1415927f) - 1.5707964f);
                player = ((Player *)brain->player);
                if ((player->slot % 2) == g_lightingBufferIndex) {
                    Wheel_MeasureWheelClearance(player, probeSector);
                }
                if (!(brain->clearance[probeSector] < 100.0f)) {
                    ((Player *)brain->player)->strafe = -speed;
                } else {
                    goto halt;
                }
            } else if (pattern == 1) {
                probeSector = Wheel_GetDirectionSector((((Player *)brain->player)->heading - 3.1415927f) + 1.5707964f);
                player = ((Player *)brain->player);
                if ((player->slot % 2) == g_lightingBufferIndex) {
                    Wheel_MeasureWheelClearance(player, probeSector);
                }
                if (brain->clearance[probeSector] < 100.0f) {
halt:
                    ((Player *)brain->player)->strafe = 0.0f;
                    brain->pattern = 2;
                } else {
                    ((Player *)brain->player)->strafe = speed;
                }
            } else {
                ((Player *)brain->player)->strafe = 0.0f;
            }
            brain->recentNodes[0] = -1;
            Portal_DispatchActorBehavior(brain);
        } else {
            brain->destination = route;
            Nav_SteerAlongRoute(brain);
            Nav_UpdatePlayerSteering(brain);
        }
        if (route != brain->node) {
            brain->node = route;
            if (Route_GetRouteRelation(&g_navigationGraph, brain->currentNode, route) == 0) {
                Scaled_SetBehaviourState(brain, 1);
            }
        }
    }
}

struct Player; struct AiController; struct AiController; struct CVector3_t; struct Player;
/* Drives combat pursuit, retreat and strafing while refreshing target visibility, routes and fire timing. */


/**
 * Per frame update of ranged combat: holds a randomly chosen distance from the target while strafing and firing.
 * @behavior Runs one handler step. A target on a flag 0x400 node is dropped and the state reselected. In sight it
 * turns, moves forward or back around distance, strafes where the floor allows, jumps at times (action bit 0x10)
 * and fires; else follows the route. May set state 12, or 1 on a new unrelated target node.
 * @param actor Player whose AI controller is updated.
 */
void Nav_UpdateRangedCombat(CloseAttackActor *actor) {
 char *routes;int ownStatusBits, targetHasStatus, probeSector; CloseAttackActor *player;
    CloseAttackActor *target;
    CloseAttackActor *targetActor;
    CloseAttackActor *playerValue;
    Brain *brain;
    CVector3 *targetPosition;
    f32 squaredDistance;
    f32 approachThreshold;
    f32 retreatThreshold;
    f32 strafeSpeed;
    f32 difficultySetting;
    f32 distance;
    f32 desiredSquaredDistance;
    s32 route;
    s32 movementTimer;
    s32 fireTimer;
    s32 unusedValue;
    s32 pattern;
    s32 unusedValue1;
    s32 unusedValue2;
    s32 unusedValue3;
    s32 unusedValue4;
    s32 unusedValue5;
    s32 unusedValue6;

    brain = (Brain *)actor->record.actorParts[0].linkedPlayer->controller;
    Nav_RunBehaviorHandler(brain);
    target = brain->target;routes = (char *)&g_navigationGraph;
    if (target != 0) {
        if (!(brain->frames & 3)) {
            brain->visible = Scaled_HasLineOfSight(brain, target);
        }
        brain->frames += 1;
        targetActor = (CloseAttackActor *)brain->target->actorParts[0].linkedPlayer;
        ownStatusBits = brain->player->movementFlags&0x3000;targetHasStatus = (targetActor->record.movementFlags&0x3000)!=0;
        if (ownStatusBits && !targetHasStatus) {
            Scaled_SetBehaviourState(brain, 12);return;
        }
        route = ((Brain *)targetActor->record.controller)->currentNode;
        if (((NavigationPoint *)Portal_GetGraphPoint(routes, route))->flags & 0x400) {
            brain->target = 0;
            Nav_SelectPlayerState(brain);
            return;
        }
        if (brain->visible != 0) {
            difficultySetting = Scaled_ScaleCharacterSettingByDifficulty(brain);
            movementTimer = brain->timer - 1;
            strafeSpeed = difficultySetting * 0.6f;
            brain->timer = movementTimer;
            if (movementTimer <= 0) {
                brain->timer = Graphu64_NextRandom()%4+12;
                brain->pattern = Graphu64_NextRandom() % 2;
                brain->distance = (Graphu64_NextRandom() % 250000) + 360000;
            }
            targetPosition = &targetActor->record.pos;
            Nav_SteerTowardPoint(brain, targetPosition, 2.0f, Scaled_UpdateDifficultyAimJitter(brain));
            squaredDistance = Graphu64_GetSquaredDistance(targetPosition, &brain->player->pos);
            approachThreshold = squaredDistance + 10000.0f;
            distance = (f32) brain->distance;
            if (approachThreshold < 0.0f) {
                if (distance < -approachThreshold) {
                    goto block_19;
                }
                goto block_23;
            }
            if (distance < approachThreshold) {
block_19:
                probeSector = Wheel_GetDirectionSector(brain->player->heading - 3.1415927f);
                player = (CloseAttackActor *)brain->player;
                if ((player->record.slot % 2) == g_lightingBufferIndex) {
                    Wheel_MeasureWheelClearance(&player->record, probeSector);
                }
                if (!(brain->clearance[probeSector] < 100.0f)) {
                    brain->player->forward = 1.0f;
                } else {
                    goto block_31;
                }
            } else {
block_23:
                retreatThreshold = squaredDistance - 10000.0f;
                desiredSquaredDistance = (f32) brain->distance;
                if (retreatThreshold < 0.0f) {
                    if (-retreatThreshold < desiredSquaredDistance) {
                        goto block_27;
                    }
                    goto block_31;
                }
                if (retreatThreshold < desiredSquaredDistance) {
block_27:
                    probeSector = Wheel_GetDirectionSector(brain->player->heading);
                    player = (CloseAttackActor *)brain->player;
                    if ((player->record.slot % 2) == g_lightingBufferIndex) {
                        Wheel_MeasureWheelClearance(&player->record, probeSector);
                    }
                    if (!(brain->clearance[probeSector] < 100.0f)) {
                        brain->player->forward = -1.0f;
                    } else {
                        goto block_31;
                    }
                } else {
block_31:
                    brain->player->forward = 0.0f;
                }
            }
            pattern = brain->pattern;
            if (pattern == 0) {
                probeSector = Wheel_GetDirectionSector((brain->player->heading - 3.1415927f) - 1.5707964f);
                player = (CloseAttackActor *)brain->player;
                if ((player->record.slot % 2) == g_lightingBufferIndex) {
                    Wheel_MeasureWheelClearance(&player->record, probeSector);
                }
                if (!(brain->clearance[probeSector] < 100.0f)) {
                    brain->player->strafe = -strafeSpeed;
                } else {
                    goto block_41;
                }
            } else if (pattern == 1) {
                probeSector = Wheel_GetDirectionSector((brain->player->heading - 3.1415927f) + 1.5707964f);
                player = (CloseAttackActor *)brain->player;
                if ((player->record.slot % 2) == g_lightingBufferIndex) {
                    Wheel_MeasureWheelClearance(&player->record, probeSector);
                }
                if (brain->clearance[probeSector] < 100.0f) {
block_41:
                    brain->player->strafe = 0.0f;
                    brain->pattern = 2;
                } else {
                    brain->player->strafe = strafeSpeed;
                }
            } else {
                brain->player->strafe = 0.0f;
            }
            brain->recentNodes[0] = -1;
            fireTimer = brain->fireTimer - 1;
            brain->fireTimer = fireTimer;
            if ((fireTimer == 0) && ((Graphu64_NextRandom() % 100) < (s32) difficultySetting)) {
                playerValue = (CloseAttackActor *)brain->player;
                playerValue->record.actionFlags |= 0x10;
            }
            if (brain->fireTimer < 0) {
                brain->fireTimer = ((Graphu64_NextRandom() % 2) + 2) * 15;
            }
            Portal_DispatchActorBehavior(brain);
        } else {
            brain->destination = route;
            Nav_SteerAlongRoute(brain);
            Nav_UpdatePlayerSteering(brain);
        }
        if (route != brain->node) {
            brain->node = route;
            if (Route_GetRouteRelation(routes, brain->currentNode, route) == 0) {
                Scaled_SetBehaviourState(brain, 1);
            }
        }
    }
}

/* Drives close-range combat: pursuit, retreat and strafing around a target, bailing out when it gets too far away. */

/**
 * Per frame update of close combat: circles the target at short range while firing.
 * @behavior As ranged combat, with a 100 to 206 unit preferred distance, faster strafing and a 2 to 5 frame strafe
 * timer. In sight and beyond about 614 units it sets combat 5 and enters state 6. A target on a flag 0x400 node is
 * dropped. Jumps at times (action bit 0x10) and may set state 12 or 1.
 * @param actor Player whose AI controller is updated.
 */
void Nav_UpdateCloseCombat(CloseAttackActor *actor) {
    char *routes;
    s32 ownStatusBits, targetHasStatus, probeSector, route;
    CloseAttackActor *player;
    CloseAttackActor *target;
    Brain *brain;
    CVector3 *pos;
    f32 dist, near, far, range, speed, strafe;
    s32 pattern;

    brain = (Brain *)actor->record.actorParts[0].linkedPlayer->controller;
    Nav_RunBehaviorHandler(brain);
    player = (CloseAttackActor *)brain->target;
    routes = (char *)&g_navigationGraph;
    if (player != 0) {
        if (!(brain->frames & 3)) {
            brain->visible = Scaled_HasLineOfSight(brain, player);
        }
        brain->frames += 1;
        target = (CloseAttackActor *)brain->target->actorParts[0].linkedPlayer;
        ownStatusBits = brain->player->movementFlags & 0x3000;
        targetHasStatus = (target->record.movementFlags & 0x3000) != 0;
        if (ownStatusBits && !targetHasStatus) {
            Scaled_SetBehaviourState(brain, 12);
            return;
        }
        route = ((Brain *)target->record.controller)->currentNode;
        if (((NavigationPoint *)Portal_GetGraphPoint(routes, route))->flags & 0x400) {
            brain->target = 0;
            Nav_SelectPlayerState(brain);
            return;
        }
        if (brain->visible != 0) {
            speed = Scaled_ScaleCharacterSettingByDifficulty(brain);
            strafe = speed;
            if (--brain->timer <= 0) {
                brain->timer = Graphu64_NextRandom() % 4 + 2;
                brain->pattern = Graphu64_NextRandom() % 2;
                brain->distance = Graphu64_NextRandom() % 32400 + 10000;
            }
            pos = &target->record.pos;
            Nav_SteerTowardPoint(brain, pos, 2.0f, Scaled_UpdateDifficultyAimJitter(brain));
            dist = Graphu64_GetSquaredDistance(pos, &brain->player->pos);
            if (dist > 377487.3f) {
                brain->combat = 5;
                Scaled_SetBehaviourState(brain, 6);
                return;
            }
            near = dist + 10000.0f;
            range = (f32)brain->distance;
            if (near < 0.0f) {
                if (range < -near) {
                    goto fwd;
                }
                goto back_test;
            }
            if (range < near) {
fwd:
                probeSector = Wheel_GetDirectionSector(brain->player->heading - 3.1415927f);
                player = (CloseAttackActor *)brain->player;
                if ((player->record.slot % 2) == g_lightingBufferIndex) {
                    Wheel_MeasureWheelClearance(&player->record, probeSector);
                }
                if (!(brain->clearance[probeSector] < 100.0f)) {
                    brain->player->forward = 1.0f;
                } else {
                    goto stop;
                }
            } else {
back_test:
                far = dist - 10000.0f;
                range = (f32)brain->distance;
                if (far < 0.0f) {
                    if (-far < range) {
                        goto back;
                    }
                    goto stop;
                }
                if (far < range) {
back:
                    probeSector = Wheel_GetDirectionSector(brain->player->heading);
                    player = (CloseAttackActor *)brain->player;
                    if ((player->record.slot % 2) == g_lightingBufferIndex) {
                        Wheel_MeasureWheelClearance(&player->record, probeSector);
                    }
                    if (!(brain->clearance[probeSector] < 100.0f)) {
                        brain->player->forward = -1.0f;
                    } else {
                        goto stop;
                    }
                } else {
stop:
                    brain->player->forward = 0.0f;
                }
            }
            pattern = brain->pattern;
            if (pattern == 0) {
                probeSector = Wheel_GetDirectionSector((brain->player->heading - 3.1415927f) - 1.5707964f);
                player = (CloseAttackActor *)brain->player;
                if ((player->record.slot % 2) == g_lightingBufferIndex) {
                    Wheel_MeasureWheelClearance(&player->record, probeSector);
                }
                if (!(brain->clearance[probeSector] < 100.0f)) {
                    brain->player->strafe = -strafe;
                } else {
                    goto halt;
                }
            } else if (pattern == 1) {
                probeSector = Wheel_GetDirectionSector((brain->player->heading - 3.1415927f) + 1.5707964f);
                player = (CloseAttackActor *)brain->player;
                if ((player->record.slot % 2) == g_lightingBufferIndex) {
                    Wheel_MeasureWheelClearance(&player->record, probeSector);
                }
                if (brain->clearance[probeSector] < 100.0f) {
halt:
                    brain->player->strafe = 0.0f;
                    brain->pattern = 2;
                } else {
                    brain->player->strafe = strafe;
                }
            } else {
                brain->player->strafe = 0.0f;
            }
            brain->recentNodes[0] = -1;
            if (--brain->fireTimer == 0 && (Graphu64_NextRandom() % 100) < (s32)speed) {
                brain->player->actionFlags |= 0x10;
            }
            if (brain->fireTimer < 0) {
                brain->fireTimer = ((Graphu64_NextRandom() % 1) + 2) * 15;
            }
            Portal_DispatchActorBehavior(brain);
        } else {
            brain->destination = route;
            Nav_SteerAlongRoute(brain);
            Nav_UpdatePlayerSteering(brain);
        }
        if (route != brain->node) {
            brain->node = route;
            if (Route_GetRouteRelation(routes, brain->currentNode, route) == 0) {
                Scaled_SetBehaviourState(brain, 1);
            }
        }
    }
}

/* Runs a computer player's chase state: refreshes its view through Nav_RunBehaviorHandler and, without a target,
 * returns to roaming (state 2); otherwise re-checks the target's visibility every fourth frame through
 * Nav_CheckTarget_de, backs off (state 12) when only it is on the upper layer, switches to close combat (state
 * 7, sub-state 13) within 600 units, re-rolls its strafe pattern through Nav_RollRandom_de when its timer runs
 * out, steers at the target through Nav_SteerAtTarget_de and strafes left or right at 0.4 of its speed while
 * Wheel_MeasureWheelClearance reports room to walk, stopping otherwise, then drives through
 * Portal_DispatchActorBehavior; losing sight of the target or failing to re-route to the target's new node
 * through Route_GetRouteRelation also returns it to roaming. */

/**
 * Per frame update of a pursuit that lasts only while the target stays in sight.
 * @behavior Runs one handler step. Without a target or sight of it, returns to state 2. Enters state 12 if only this
 * player is jumping or falling, state 7 (combat 13) within 600 units. Else turns, strafes and fires. A new target
 * node with no relation to the current node clears the target and sets state 2.
 * @param actor Player whose AI controller is updated.
 */
void Nav_UpdateVisiblePursuit(Self *actor) {
    Brain *brain;
    s32 ownStatusBits;
    CloseAttackActor *target;
    s32 node;
    f32 speed;
    s32 probeSector;
    s32 roll;
    s32 targetHasStatus;

    brain = (Brain *)actor->record.actorParts[0].linkedPlayer->controller;
    Nav_RunBehaviorHandler(brain);
    if (brain->target == 0) {
        brain->target = 0;
        Scaled_SetBehaviourState(brain, 2);
        return;
    }
    if (!(brain->frames & 3)) {
        brain->visible = Scaled_HasLineOfSight(brain, brain->target);
    }
    brain->frames++;
    target = (CloseAttackActor *)brain->target->actorParts[0].linkedPlayer;
    ownStatusBits = brain->player->movementFlags & 0x3000;
    targetHasStatus = (target->record.movementFlags & 0x3000) != 0;
    if (ownStatusBits && !targetHasStatus) {
        Scaled_SetBehaviourState(brain, 12);
        return;
    }
    node = ((Brain *)target->record.controller)->currentNode;
    if (brain->visible != 0) {
        if (Graphu64_GetSquaredDistance(&target->record.pos, &brain->player->pos) < 360000.0f) {
            brain->combat = 13;
            Scaled_SetBehaviourState(brain, 7);
            return;
        }
        speed = Scaled_ScaleCharacterSettingByDifficulty(brain) * 0.4f;
        if (--brain->timer <= 0) {
            brain->timer = Graphu64_NextRandom() % 4 + 12;
            brain->pattern = Graphu64_NextRandom() % 2;
            roll = Graphu64_NextRandom();
            if (roll / 2 * 2 == roll - 1) {
                brain->pattern = 2;
            }
        }
        Nav_SteerTowardPoint(brain, &target->record.pos, 2.0f, Scaled_UpdateDifficultyAimJitter(brain));
        if (brain->pattern == 0) {
            probeSector = Wheel_GetDirectionSector(brain->player->heading - 3.1415927f - 1.5707964f);
            if (brain->player->slot % 2 == g_lightingBufferIndex) {
                Wheel_MeasureWheelClearance(brain->player, probeSector);
            }
            if (brain->clearance[probeSector] < 100.0f) {
                goto stop;
            }
            brain->player->strafe = -speed;
        } else if (brain->pattern == 1) {
            probeSector = Wheel_GetDirectionSector(brain->player->heading - 3.1415927f + 1.5707964f);
            if (brain->player->slot % 2 == g_lightingBufferIndex) {
                Wheel_MeasureWheelClearance(brain->player, probeSector);
            }
            if (brain->clearance[probeSector] < 100.0f) {
            stop:
                brain->player->strafe = 0.0f;
                brain->pattern = 2;
            } else {
                brain->player->strafe = speed;
            }
        } else {
            brain->player->strafe = 0.0f;
        }
        brain->recentNodes[0] = -1;
        Portal_DispatchActorBehavior(brain);
    } else {
        brain->target = 0;
        Scaled_SetBehaviourState(brain, 2);
    }
    if (node != brain->node) {
        brain->node = node;
        if (Route_GetRouteRelation(&g_navigationGraph, brain->currentNode, node) == 0) {
            brain->target = 0;
            Scaled_SetBehaviourState(brain, 2);
        }
    }
}

#if !(defined(VERSION_DE))
/**
 * Enter routine of the pursuit state (all versions except DE).
 * @behavior Zeroes the handler index, calls Scaled_ResetBehaviorState, then rolls timer (12 to 15) and strafe
 * pattern (0 or 1).
 * @param closeAttackActor Player whose AI controller is reset.
 */
void Nav_InitPursuitStrafe(void *closeAttackActor) {
    CloseAttackActor *actor = closeAttackActor;
    CloseAttackActor *level1 = (CloseAttackActor *)actor->record.actorParts[0].linkedPlayer;
    Brain *inner = (Brain *)level1->record.controller;
    s32 r1, r2;

    inner->state = 0;
    Scaled_ResetBehaviorState(inner);

    r1 = Graphu64_NextRandom();
    inner->timer = r1 % 4 + 12;

    r2 = Graphu64_NextRandom();
    inner->pattern = r2 % 2;
}
#endif

#if !(defined(VERSION_DE))
/**
 * Enter routine of ranged combat (all versions except DE).
 * @behavior Zeroes the handler index, calls Scaled_ResetBehaviorState, rolls timer (12 to 15), pattern (0 or 1) and
 * squared preferred distance (360000 to 609999), sets fireTimer to -1 and clears frames and visible.
 * @param actor Player whose AI controller is reset.
 */
void Nav_InitRangedCombat(CloseAttackActor *actor) {
    CloseAttackActor *level1 = (CloseAttackActor *)actor->record.actorParts[0].linkedPlayer;
    Brain *inner = (Brain *)level1->record.controller;
    s32 r1, r2, r3;

    inner->state = 0;
    Scaled_ResetBehaviorState(inner);

    r1 = Graphu64_NextRandom();
    inner->timer = r1 % 4 + 12;

    r2 = Graphu64_NextRandom();
    inner->pattern = r2 % 2;

    r3 = Graphu64_NextRandom();
    inner->fireTimer = -1;
    inner->frames = 0;
    inner->visible = 0;
    inner->distance = r3 % 250000 + 360000;
}

/**
 * Enter routine of close combat (all versions except DE).
 * @behavior Zeroes the handler index, rolls timer (2 to 5), pattern (0 or 1) and squared preferred distance (10000
 * to 42399), calls Scaled_ResetBehaviorState, clears frames and visible and sets fireTimer to -1.
 * @param actor Player whose AI controller is reset.
 */
void Nav_InitCloseCombat(CloseAttackActor *actor) {
    CloseAttackActor *level1 = (CloseAttackActor *)actor->record.actorParts[0].linkedPlayer;
    Brain *inner = (Brain *)level1->record.controller;
    s32 r1, r2, r3;

    inner->state = 0;

    r1 = Graphu64_NextRandom();
    inner->timer = r1 % 4 + 2;

    r2 = Graphu64_NextRandom();
    inner->pattern = r2 % 2;

    r3 = Graphu64_NextRandom();
    inner->distance = r3 % 32400 + 10000;

    Scaled_ResetBehaviorState(inner);

    inner->frames = 0;
    inner->visible = 0;
    inner->fireTimer = -1;
}

/**
 * Enter routine of the visible target pursuit state (all versions except DE).
 * @behavior Zeroes the handler index, calls Scaled_ResetBehaviorState, then rolls timer (12 to 15) and strafe
 * pattern (0 or 1).
 * @param actor Player whose AI controller is reset.
 */
void Nav_InitVisiblePursuit(CloseAttackActor *actor) {
    CloseAttackActor *level1 = (CloseAttackActor *)actor->record.actorParts[0].linkedPlayer;
    Brain *inner = (Brain *)level1->record.controller;
    s32 r1, r2;

    inner->state = 0;
    Scaled_ResetBehaviorState(inner);

    r1 = Graphu64_NextRandom();
    inner->timer = r1 % 4 + 12;

    r2 = Graphu64_NextRandom();
    inner->pattern = r2 % 2;
}
#endif

#if defined(VERSION_US)
/* Zero word ending the COMBAT init object; no instruction reads it. */
unsigned int g_combatInitZeroTail[1] = {
    0x00000000,
};
#endif


/* FARTHEST.CPP */
/* 802106E0_17.CPP */
void *Portal_GetStridedTableEntry(struct CNavData_t *object, int index);

/**
 * Chooses a retreat step: the linked neighbor node farthest from the target.
 * @behavior Over the links of the current node with kind 1, 2 or 7, keeps neighbors with a nonzero route relation
 * from the target's node and picks the one farthest from the target. Writes the pick to mode, -1 when none.
 * @param object AI controller with a target.
 * @bug mode receives the index of the pick within the collected link list, not the neighbor's node key.
 * @hazard target is not null checked, and more than 64 incident links would overflow the local arrays.
 */
void Nav_SelectFarthestReachableNeighbor(AiController *object)
{
    s32 neighbors[64];
    s32 links[64];
    s32 *linkCursor;
    CVector3 position;
    Player *actor;
    f32 *point;
    f32 distance;
    f32 farthest;
    s32 actor_node;
    register s32 best;
    s32 count;
    s32 i;
    Link *link;
    void *graph = &g_navigationGraph;

    actor = object->target->record.actorParts[0].linkedPlayer;
    actor_node = actor->controller->current;
    position = actor->pos;
    for (i = 0; i < 64; i++) {
        neighbors[i] = -1;
        links[i] = -1;
    }
    linkCursor = links;
    farthest = g_navigationFarthestDistanceAndArrivalLimits[0];
    count = Portal_CollectIncidentLinks(graph, object->current, neighbors, linkCursor);
    best = -1;
    for (i = 0; i < count; i++) {
        link = Portal_GetStridedTableEntry(graph, links[i]);
        if ((link->type >= 1 && link->type <= 2) || link->type == 7) {
            point = Portal_GetGraphPoint(graph, neighbors[i]);
            if (Route_GetRouteRelation(graph, actor_node, neighbors[i])) {
                distance = Graphu64_GetSquaredDistance(&position.x, point);
                if (farthest < distance) {
                    farthest = distance;
                    best = i;
                }
            }
        }
    }
    object->mode = best;
}





struct AiController;

struct AiController;

struct CNavData_t;

/**
 * Enter routine of the state that approaches a combat target along the route.
 * @behavior Zeroes handlerIndex, calls Scaled_ResetBehaviorState and then clears behaviorResetFlag.
 * @param actor Level actor view of the player whose AI controller is reset.
 */
void Nav_InitCombatTargetApproach(void *actor) {
    void *brain;
    brain = (((struct Player *) ((s8 *) ((struct LevelActor *) ((s8 *) actor))->controller))->controller);
    (((struct AiController *) ((s8 *) brain))->handlerIndex) = 0;
    Scaled_ResetBehaviorState(brain);
    (((struct AiController *) ((s8 *) brain))->behaviorResetFlag) = 0;
}

/**
 * Per frame update that walks the route toward the target until close enough to resume combat.
 * @behavior Without a target only runs a handler step. Else sets destination to the target's node, entering state 1
 * if a new node has no relation to the current one. Follows the route and steers; within about 461 units or at the
 * destination node it returns to the combat state.
 * @param actor Player whose AI controller is updated.
 */
void Nav_ApproachCombatTargetAlongRoute(CloseAttackActor *actor)
{
    Brain *state;
    CloseAttackActor *peer;
    CloseAttackActor *peer_actor;
    Brain *peer_state;
    s32 value;

    state = (Brain *)actor->record.actorParts[0].linkedPlayer->controller;
    peer = (CloseAttackActor *)state->target;
    if (peer == 0) {
        Nav_RunBehaviorHandler(state);
        return;
    }

    peer_actor = (CloseAttackActor *)peer->record.actorParts[0].linkedPlayer;
    peer_state = (Brain *)peer_actor->record.controller;
    value = peer_state->currentNode;
    state->destination = value;
    if (value != state->node) {
        state->node = value;
        if (!Route_GetRouteRelation(&g_navigationGraph, state->currentNode, value)) {
            Scaled_SetBehaviourState(state, 1);
            return;
        }
    }

    Nav_RunBehaviorHandler(state);
    Nav_SteerAlongRoute(state);
    Nav_UpdateTargetSteering(state);
    if (Graphu64_GetSquaredDistance(&peer_actor->record.pos.x,
                       &state->player->pos.x) < g_navigationFarthestDistanceAndArrivalLimits[1] ||
        state->currentNode == state->destination) {
        Scaled_SetBehaviourState(state, state->combat);
    }
}

/**
 * Enter routine of the retreat state.
 * @behavior Zeroes the handler index, calls Scaled_ResetBehaviorState, clears behaviorResetFlag (0x2FC) and sets the
 * destination node to -1.
 * @param actor Level actor view of the player whose AI controller is reset.
 */
void Nav_InitRetreatMovement(LevelActor *actor) {
    Player *level1 = actor->controller;
    Brain *inner = level1->controller;
    inner->state = 0;
    Scaled_ResetBehaviorState(inner);
    inner->behaviorResetFlag = 0;
    inner->destination = -1;
}

/**
 * Per frame update that backs away from the target node by node.
 * @behavior Without a target only runs a handler step. With no destination picks one, entering state 4 if there is
 * none or it is the current node. Beyond about 922 units returns to the combat state. Else follows the route and
 * clears destination on arrival.
 * @param actorObject Player whose AI controller is updated.
 * @note The destination comes from Nav_SelectFarthestReachableNeighbor, which stores a link list index as a node.
 */
void Nav_UpdateRetreatMovement(void *actorObject)
{
    Brain *brain;
    CloseAttackActor *actor = actorObject;
    s32 previousDestination;

    brain = (Brain *)actor->record.actorParts[0].linkedPlayer->controller;
    if (brain->target == 0) {
        Nav_RunBehaviorHandler(brain);
        return;
    }

    previousDestination = brain->destination;
    if (previousDestination == -1) {
        Nav_SelectFarthestReachableNeighbor((AiController *)brain);
        if (brain->destination == previousDestination ||
            brain->destination == brain->currentNode) {
            Scaled_SetBehaviourState(brain, 4);
            return;
        }
    }

    if (g_navigationRetreatDistanceLimit < Graphu64_GetSquaredDistance(
            &brain->target->actorParts[0].linkedPlayer->pos.x,
            &brain->player->pos.x)) {
        Scaled_SetBehaviourState(brain, brain->combat);
        return;
    }

    Nav_RunBehaviorHandler(brain);
    Nav_SteerAlongRoute(brain);
    Nav_UpdateTargetSteering(brain);
    if (brain->currentNode == brain->destination) {
        brain->destination = -1;
    }
}

/**
 * Enter routine of the state that heads for any unrestricted node nearby.
 * @behavior Zeroes the handler index, sets the goal node to -1 so the first update searches, calls
 * Scaled_ResetBehaviorState and clears behaviorResetFlag.
 * @param actor Level actor view of the player whose AI controller is reset.
 */
void Nav_InitNearbyUnrestrictedGoal(LevelActor *actor) {
    Player *level1 = actor->controller;
    Brain *inner = level1->controller;
    inner->state = 0;
    inner->destination = -1;
    Scaled_ResetBehaviorState(inner);
    inner->behaviorResetFlag = 0;
}

/**
 * Per frame update that walks to the nearest reachable unrestricted node and then picks a new behavior.
 * @behavior With mode -1, makes goals of all nodes within 1024 units lacking attributes 0x04300000, searches and
 * stores queue, mode and routeGoal. Then steers along it; at the goal and not jumping or falling, calls
 * Nav_SelectPlayerState.
 * @param actor Actor whose entity is the computer player.
 * @hazard graph result is not reset before the search or checked after it: a failed search reuses the old result,
 * or dereferences a null node when that is -1.
 */
void Nav_SeekNearbyUnrestrictedGoal(Shared_Actor *actor)
{
    AiController *state;
    CNavData *table;
    NavigationPoint *entry;
    f32 threshold;
    s32 index;
    s32 value;
    u32 flags;

    state = ((Player *)actor->entity)->controller;
    table = &g_navigationGraph;
    if (state->mode == -1) {
        Portal_ResetSearchState(table);
        Route_ClearGoalList(table);
        threshold = g_navigationNearbyGoalDistanceLimit;
        index = 0;
        if (table->m_nNavNodes > 0) {
            do {
                entry = Portal_GetGraphPoint(table, index);
                if (Graphu64_GetSquaredDistance(&state->player->pos.x, entry) < threshold &&
                    !(navigation_attributes(entry) & 0x04300000)) {
                    Nav_AddGoalNode(table, index);
                }
                index++;
            } while (index < table->m_nNavNodes);
        }
        Route_SearchPathByKey(table, state->current);
        Route_ReconstructSearchPath(table, &state->queue, 4);
        value = table->result;
        state->mode = value;
        state->routeGoal = value;
    }
    Nav_RunBehaviorHandler(state);
    Nav_SteerAlongRoute(state);
    Nav_UpdatePlayerSteering(state);
    flags = (state->player->movementFlags & 0x3000) != 0;
    if (state->current == state->mode &&
        !flags) {
        Nav_SelectPlayerState(state);
    }
}

/**
 * Enter routine of the unclaimed marker search state.
 * @behavior Zeroes handlerIndex, calls Scaled_ResetBehaviorState and then clears behaviorResetFlag.
 * @param actor Level actor view of the player whose AI controller is reset.
 */
void Nav_InitUnclaimedMarkerSearch(void *actor) {
    void *brain;
    brain = (((struct Player *) ((s8 *) ((struct LevelActor *) ((s8 *) actor))->controller))->controller);
    (((struct AiController *) ((s8 *) brain))->handlerIndex) = 0;
    Scaled_ResetBehaviorState(brain);
    (((struct AiController *) ((s8 *) brain))->behaviorResetFlag) = 0;
}

/**
 * Per frame update that heads for the marker while nobody holds it.
 * @behavior If this player holds the marker enters state 10; if another does, state 2. Otherwise runs a handler
 * step, follows the route to the goal node and steers.
 * @param actorStorage Level actor view of the computer player.
 */
void Nav_SeekUnclaimedMarker(void *actorStorage) {
    s32 *behaviorWords;
    void *markerHolder;

    LevelActor *object = actorStorage;
    Player *actor = object->controller;

    behaviorWords = (s32 *)actor->controller;
    markerHolder = Playerai_FindPlayerWithMarker((char *)&g_playerViewRenderContext);
    if (markerHolder == (void *) *behaviorWords) {
        Scaled_SetBehaviourState(behaviorWords, 10);
        return;
    }
    if (markerHolder != 0) {
        Scaled_SetBehaviourState(behaviorWords, 2);
        return;
    }
    Nav_RunBehaviorHandler(behaviorWords);
    Scaled_DistanceToNode(behaviorWords, behaviorWords[3]);
    Nav_SteerAlongRoute(behaviorWords);
    Nav_UpdateTargetSteering(behaviorWords);
}



/**
 * Enter routine of the marker carrier state.
 * @behavior Zeroes the handler index, calls Scaled_ResetBehaviorState and then clears behaviorResetFlag.
 * @param aiTarget Player view whose AI controller is reset.
 */
void Nav_InitCarrierRoute(AiTarget *aiTarget) {
    AiController *controller;
    controller = aiTarget->record.actorParts[0].linkedPlayer->controller;
    ((Brain *)controller)->state = 0;
    Scaled_ResetBehaviorState(controller);
    controller->behaviorResetFlag = 0;
}

/**
 * Per frame update of a computer player that is carrying the marker.
 * @behavior Enters state 2 unless this player is the marker holder. Otherwise runs a handler step, follows the route
 * to the goal node and steers.
 * @param aiTarget Player view whose AI controller is updated.
 */
void Nav_FollowMarkerCarrierRoute(AiTarget *aiTarget) {
    AiController *controller;
    void *markerHolder;

    controller = aiTarget->record.actorParts[0].linkedPlayer->controller;
    markerHolder = Playerai_FindPlayerWithMarker((char *)&g_playerViewRenderContext);
    if (markerHolder == 0 || markerHolder != (void *)controller->player) {
        Scaled_SetBehaviourState(controller, 2);
        return;
    }
    controller = aiTarget->record.actorParts[0].linkedPlayer->controller;
    Nav_RunBehaviorHandler(controller);
    Scaled_DistanceToNode(controller, controller->mode);
    Nav_SteerAlongRoute(controller);
    Nav_UpdateTargetSteering(controller);
}

#if defined(VERSION_US)
#if defined(VERSION_US)
const struct {
    f32 g_patrolGoalArrivalDistance;
    u8 retainedArrivalWords[12];
    f32 g_objectChaseRouteDistanceLimit;
    f32 g_objectChaseArrivalDistance;
    u8 retainedEffectTagText[8];
    f32 g_timedJumpRouteArrivalDistance;
    u8 retainedJumpWords[12];
} g_navPatrolRouteDistanceLimits __attribute__((aligned(4))) = {
    102.399994f,
    { 0x52, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xa, 0x0, 0x8, 0x0, 0x1c },
    102.399994f,
    51.1999969f,
    { 0x65, 0x72, 0x46, 0x78, 0x5f, 0x74, 0x54, 0x0 },
    102.399994f,
    { 0x0, 0x8, 0x0, 0x8, 0x0, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x7 }
};
typedef char g_navPatrolRouteDistanceLimitsSizeCheck[(sizeof(g_navPatrolRouteDistanceLimits) == 48) ? 1 : -1];
#endif
#endif

#if defined(VERSION_EU)
#if defined(VERSION_EU)
struct {
    u8 retainedRecordWords[8];
} k_navUpdateobjectarrivalchaseFragment __attribute__((aligned(4))) = {
    { 0x00, 0x0B, 0x58, 0x42, 0x01, 0x64, 0x60, 0x24 }
};
#endif
#endif

#if defined(VERSION_EU_X)
float k_navUpdateobjectarrivalchaseFragment[2] = {
    48.0f, 255.0f,
};
#endif

#if defined(VERSION_US_REV1)
#if defined(VERSION_US_REV1)
f32 g_navUpdateobjectarrivalchaseDataFloatConstants[2] = {
    30.0f, 0.0f
};
#endif
#endif


#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
#if defined(VERSION_EU)
const f32 k_navUpdateobjectarrivalchaseDataFloatConstants[2] = {
    102.399994f, 51.1999969f
};
#endif
#if defined(VERSION_EU_X)
const f32 k_navUpdateobjectarrivalchaseDataFloatConstants[2] = {
    102.399994f, 51.1999969f
};
#endif
#if defined(VERSION_US_REV1)
const f32 k_navUpdateobjectarrivalchaseDataFloatConstants[2] = {
    102.399994f, 51.1999969f
};
#endif
#endif

#if defined(VERSION_DE)
/* Fuzzy draft: the other versions' body, not diffed against this version's asm. */
/* Runs a computer player's chase step toward the object: without a target id it
   switches to mode 2 and without an object it only updates; farther than g_objectChaseRouteDistanceLimit from its goal
   node it heads there through Nav_SteerAlongRoute, otherwise it takes mode 8 once arrived or copies the
   object's position to 0x2C; then, within g_objectChaseArrivalDistance of the object and not yet arrived, it marks
   arrival and plans a new route through Portal_CollectDirectedNeighbors to pick the next goal node. */

struct CNavData_t;


/**
 * DE build of the object chase update: runs to the object's goal node, touches the object, then moves on.
 * @behavior A route state of -1 gives state 2; no target only runs a handler step. Off the goal node and over 102.4 units
 * from it, follows the route; else enters state 8 if arrived, or aims the destination at the object. Within 51.2 units sets
 * arrived, empties the queue and picks a new goal two links from the old one.
 * @param actor Actor whose player holds the chase bot.
 * @hazard A node with no outgoing links makes path[pathLength - 1] read before the array.
 */
void Nav_UpdateObjectArrivalChase(RouteChaseActor *actor)
{
    s32 path[64];
    RouteChaseBot *bot = (RouteChaseBot *)((Player *)actor->actor.controller)->controller;
    CNavData *graph = &g_navigationGraph;
    f32 dist;
    s32 i;
    s32 pathLength;
    s32 start;
    s32 none;

    if (bot->controller.routeState == -1) {
        Scaled_SetBehaviourState(bot, 2);
        return;
    }
    if (bot->controller.routeObject == 0) {
        Nav_RunBehaviorHandler(bot);
        return;
    }
    dist = Scaled_DistanceToNode(bot, bot->brain.destination);
    if (bot->brain.currentNode != bot->brain.destination && g_Nav_ResetPatrolRouteSelectionConstants[0] < dist) {
        Nav_SteerAlongRoute(bot);
    } else if (bot->brain.arrived != 0) {
        Scaled_SetBehaviourState(bot, 8);
    } else {
        bot->controller.destination = bot->controller.routeObject->pos;
    }
    Nav_RunBehaviorHandler(bot);
    if (bot->controller.routeObject != 0) {
        Nav_UpdateTargetSteering(bot);
        if (Graphu64_GetPointDistance(&bot->controller.player->pos, &bot->controller.routeObject->pos) < g_Nav_ResetPatrolRouteSelectionConstants[1] && bot->brain.arrived == 0) {
            bot->brain.arrived = 1;
            none = -1;
            for (i = 63; i >= 0; i--) {
                path[i] = none;
            }
            Portal_CollectDirectedNeighbors(graph, bot->brain.destination, bot->brain.destination, path, 0);
            start = path[0];
            none = -1;
            for (i = 63; i >= 0; i--) {
                path[i] = none;
            }
            pathLength = Portal_CollectDirectedNeighbors(graph, start, bot->brain.destination, path, 0);
            Scaled_ClearNodeQueue(bot);
            bot->brain.destination = path[pathLength - 1];
        }
    }
}
#endif

#if !defined(VERSION_DE)
/* Fuzzy draft: the other versions' body, not diffed against this version's asm. */
/* Runs a computer player's chase step toward the object: without a target id it
   switches to mode 2 and without an object it only updates; farther than g_objectChaseRouteDistanceLimit from its goal
   node it heads there through Nav_SteerAlongRoute, otherwise it takes mode 8 once arrived or copies the
   object's position to 0x2C; then, within g_objectChaseArrivalDistance of the object and not yet arrived, it marks
   arrival and plans a new route through Portal_CollectDirectedNeighbors to pick the next goal node. */

struct CNavData_t;


/**
 * Non DE build of the object chase update: runs to the object's goal node, touches the object, then moves on.
 * @behavior A route state of -1 gives state 2; no target only runs a handler step. Off the goal node and farther than
 * g_objectChaseRouteDistanceLimit, follows the route; else enters state 8 if arrived, or aims the destination at the object.
 * Within g_objectChaseArrivalDistance sets arrived, empties the queue and picks a goal two links away.
 * @param actor Actor whose player holds the chase bot.
 * @hazard A node with no outgoing links makes path[pathLength - 1] read before the array.
 */
void Nav_UpdateObjectArrivalChase(RouteChaseActor *actor)
{
    s32 path[64];
    RouteChaseBot *bot = (RouteChaseBot *)((Player *)actor->actor.controller)->controller;
    CNavData *graph = &g_navigationGraph;
    f32 dist;
    s32 i;
    s32 pathLength;
    s32 start;
    s32 none;

    if (bot->controller.routeState == -1) {
        Scaled_SetBehaviourState(bot, 2);
        return;
    }
    if (bot->controller.routeObject == 0) {
        Nav_RunBehaviorHandler(bot);
        return;
    }
    dist = Scaled_DistanceToNode(bot, bot->brain.destination);
    if (bot->brain.currentNode != bot->brain.destination && g_objectChaseRouteDistanceLimit < dist) {
        Nav_SteerAlongRoute(bot);
    } else if (bot->brain.arrived != 0) {
        Scaled_SetBehaviourState(bot, 8);
    } else {
        bot->controller.destination = bot->controller.routeObject->pos;
    }
    Nav_RunBehaviorHandler(bot);
    if (bot->controller.routeObject != 0) {
        Nav_UpdateTargetSteering(bot);
        if (Graphu64_GetPointDistance(&bot->controller.player->pos, &bot->controller.routeObject->pos) < g_objectChaseArrivalDistance && bot->brain.arrived == 0) {
            bot->brain.arrived = 1;
            none = -1;
            for (i = 63; i >= 0; i--) {
                path[i] = none;
            }
            Portal_CollectDirectedNeighbors(graph, bot->brain.destination, bot->brain.destination, path, 0);
            start = path[0];
            none = -1;
            for (i = 63; i >= 0; i--) {
                path[i] = none;
            }
            pathLength = Portal_CollectDirectedNeighbors(graph, start, bot->brain.destination, path, 0);
            Scaled_ClearNodeQueue(bot);
            bot->brain.destination = path[pathLength - 1];
        }
    }
}
#endif

/**
 * Enter routine of the object chase state.
 * @behavior Clears `routeObject`, the chased object, arrived and the handler index, then calls
 * Scaled_ResetBehaviorState.
 * @param actor Level actor view of the player whose AI controller is reset.
 */
void Nav_ResetObjectArrivalChase(void *actor) {
    void *brain;
    brain = (((struct Player *) ((s8 *) ((struct LevelActor *) ((s8 *) actor))->controller))->controller);
    (((Brain *) ((s8 *) brain))->routeObject) = 0;
    (((Brain *) ((s8 *) brain))->arrived) = 0;
    (((Brain *) ((s8 *) brain))->state) = 0;
    Scaled_ResetBehaviorState(brain);
}

/* JUMPROUTE.CPP */
/**
 * Enter routine of the timed jump route state.
 * @behavior Zeroes handlerIndex, calls Scaled_ResetBehaviorState, sets jumpTimer to -1 and clears behaviorResetFlag.
 * @param actor Level actor view of the player whose AI controller is reset.
 */
void Nav_InitTimedJumpRoute(LevelActor *actor) {
    AiController *inner;

    inner = (AiController *)((Player *)actor->controller)->controller;
    inner->handlerIndex = 0;
    Scaled_ResetBehaviorState(inner);
    inner->jumpTimer = -1;
    inner->behaviorResetFlag = 0;
}

struct AiController;

/**
 * Per frame route update for a player with the profile bonus set, jumping on a timer and near the goal.
 * @behavior Without bonus enters state 2. Else runs a handler step; when jumpTimer hits 0 jumps unless in pose 15 or
 * jumping or falling, and rerolls it to 45 to 105 frames. Within 102.4 units of the goal node always requests a
 * jump. Then follows the route and steers.
 * @param actor Level actor view of the computer player.
 */
void Nav_UpdateTransientJumpRoute(LevelActor *actor)
{
    void *state;
    s32 random;
    s32 actor_state;
    u32 flags;

    state = ((Player *)actor->controller)->controller;
    if (((AiController *)state)->player->profile->bonus == 0) {
        Scaled_SetBehaviourState(state, 2);
        return;
    }

    Nav_RunBehaviorHandler(state);
    if (--((AiController *)state)->jumpTimer == 0) {
        actor_state = ((AiController *)state)->player->pose;
        flags = ((AiController *)state)->player->movementFlags;
        actor_state ^= 15;
        flags = (flags & 0x3000) != 0;
        if (actor_state != 0 && !flags) {
            ((AiController *)state)->player->actionFlags |= 0x10;
        }
    }

    if (((AiController *)state)->jumpTimer < 0) {
        random = Graphu64_NextRandom();
        ((AiController *)state)->jumpTimer = ((random % 5) + 3) * 15;
    }

    if (Scaled_DistanceToNode(state, ((AiController *)state)->mode) < g_timedJumpRouteArrivalDistance) {
        ((AiController *)state)->player->actionFlags |= 0x10;
    }
    Nav_SteerAlongRoute(state);
    Nav_UpdatePlayerSteering(state);
}

/**
 * Picks a random node marked with flag 0x800 as the roaming goal.
 * @behavior Collects the nodes with point flag 0x800 and writes a random one to roamingGoal and mode. No route is
 * searched here.
 * @param controller AI controller whose goal is set.
 * @bug With no flagged node it rolls a fallback node and then overwrites it with node 0.
 * @hazard More than 32 flagged nodes overflow the local choices array.
 */
void Nav_SelectFlaggedRoamingGoal(void *controller)
{
    s32 choices[32];
    s32 count;
    s32 result;
    s32 fill;

    result = 0;
    count = result;
    fill = -1;
    {
        s32 index = 31;
        do {
            choices[index] = fill;
            index--;
        } while (index >= 0);

        {
            s32 *table = &g_navigationGraph;
        index = 0;
        if (table[1] > 0) {
            do {
                if (navigation_point_flags((NavigationPoint *)Portal_GetGraphPoint(table, index)) & 0x800) {
                    choices[count] = index;
                    count++;
                }
                index++;
            } while (index < table[1]);
        }
        }
    }

    if (count == 0) {
        s32 global_count = g_navigationNodeCount;
        s32 *table = &g_navigationGraph;
        s32 tries = 0;
        s32 candidate;
        if (global_count >= 2) {
            candidate = ((AiController *)controller)->roamingGoal;
loop:
            if (tries < 10) {
                candidate = Graphu64_NextRandom() % table[1];
                if (navigation_point_flags((NavigationPoint *)Portal_GetGraphPoint(table, candidate)) & 0x400) {
                    candidate = ((AiController *)controller)->roamingGoal;
                }
                tries++;
                if (candidate != ((AiController *)controller)->roamingGoal) {
                    goto store_both;
                }
                goto loop;
            } else {
                ((AiController *)controller)->roamingGoal = candidate;
                goto store_c;
            }
        } else {
            candidate = 1;
        }
store_both:
        ((AiController *)controller)->roamingGoal = candidate;
store_c:
        ((AiController *)controller)->mode = candidate;
    } else {
        result = choices[Graphu64_NextRandom() % count];
    }

    ((AiController *)controller)->roamingGoal = result;
    ((AiController *)controller)->mode = result;
}

/* Runs a computer player's think step: when it has reached its goal node or the goal is past
   the node count g_navigationNodeCount, it picks a new goal as Nav_InitRoamingWithJumps does (Nav_SelectFlaggedRoamingGoal for a player
   flagged in mode 12, otherwise up to ten random nodes of g_navigationGraph not flagged 0x400); then
   it counts down the jump timer and on expiry makes its player jump (bit 0x10)
   unless the player is in state 0xF, holds input bits 0x3000 or the bot is busy, rerolls an
   expired timer to 15 times 3 to 9 frames, and runs Nav_RunBehaviorHandler, Nav_SteerAlongRoute and Nav_UpdatePlayerSteering. */

struct AiController;

/**
 * Per frame update of roaming: moves from random goal to random goal, jumping at random intervals.
 * @behavior On reaching roamingGoal (or if it is out of range) picks a new one, flagged nodes only for an enabled
 * profile of character 12. Jumps when jumpTimer expires (45 to 135 frames) unless in pose 15, airborne or on a link
 * traversal. Then runs a handler step, follows the route and steers.
 * @param actorContext Actor whose entity is the computer player.
 */
void Nav_UpdateRoamingWithJumps(Shared_Actor *actorContext) {
    void *actor = ((Player *)(actorContext->entity))->controller;
    void *player;
    s32 busy;
    s32 held;
    s32 state;

    if (((AiController *)(actor))->current == ((AiController *)(actor))->roamingGoal
        || !(((AiController *)(actor))->roamingGoal < g_navigationNodeCount)) {
        void *data = ((Player *)(*(void **) actor))->profile;
        if (((AiProfile *)(data))->enabled && ((AiProfile *)(data))->character == 12) {
            Nav_SelectFlaggedRoamingGoal(actor);
        } else {
            s32 global_count = g_navigationNodeCount;
            s32 *table = &g_navigationGraph;
            s32 tries = 0;
            s32 candidate;

            if (global_count >= 2) {
                candidate = ((AiController *)(actor))->roamingGoal;
loop:
                if (tries < 10) {
                    candidate = Graphu64_NextRandom() % table[1];
                    if (navigation_point_flags((NavigationPoint *)(Portal_GetGraphPoint(table, candidate))) & 0x400) {
                        candidate = ((AiController *)(actor))->roamingGoal;
                    }
                    tries++;
                    if (candidate != ((AiController *)(actor))->roamingGoal) {
                        goto store_both;
                    }
                    goto loop;
                } else {
                    ((AiController *)(actor))->roamingGoal = candidate;
                    goto store_c;
                }
            } else {
                candidate = 1;
            }
store_both:
            ((AiController *)(actor))->roamingGoal = candidate;
store_c:
            ((AiController *)(actor))->mode = candidate;
        }
    }
    if (--((AiController *)(actor))->jumpTimer == 0) {
        player = *(void **) actor;
        state = ((Player *)(player))->pose != 15;
        busy = ((AiController *)(actor))->linkTraversalPhase != 0;
        held = (((Player *)(player))->movementFlags & 0x3000) != 0;
        if (state && !held && !busy) {
            ((Player *)(player))->actionFlags |= 0x10;
        }
    }
    if (((AiController *)(actor))->jumpTimer < 0) {
        ((AiController *)(actor))->jumpTimer = (Graphu64_NextRandom() % 7 + 3) * 15;
    }
    Nav_RunBehaviorHandler(actor);
    Nav_SteerAlongRoute(actor);
    Nav_UpdatePlayerSteering(actor);
}

/**
 * Enter routine of the roaming state.
 * @behavior Zeroes handlerIndex, picks a goal as Nav_UpdateRoamingWithJumps does, calls Scaled_ResetBehaviorState
 * and sets jumpTimer to -1.
 * @param actorStorage Actor whose entity is the computer player.
 */
void Nav_InitRoamingWithJumps(Shared_Actor *actorStorage)
{
    void *actor = ((Player *)(actorStorage->entity))->controller;

    ((AiController *)(actor))->handlerIndex = 0;
    {
        void *data = ((Player *)(*(void **)actor))->profile;
        if (((AiProfile *)(data))->enabled && ((AiProfile *)(data))->character == 12) {
            Nav_SelectFlaggedRoamingGoal(actor);
        } else {
            s32 global_count = g_navigationNodeCount;
            s32 *table = &g_navigationGraph;
            s32 tries = 0;
            s32 candidate;

            if (global_count >= 2) {
                candidate = ((AiController *)(actor))->roamingGoal;
loop:
                if (tries < 10) {
                    candidate = Graphu64_NextRandom() % table[1];
                    if (navigation_point_flags((NavigationPoint *)(Portal_GetGraphPoint(table, candidate))) & 0x400) {
                        candidate = ((AiController *)(actor))->roamingGoal;
                    }
                    tries++;
                    if (candidate != ((AiController *)(actor))->roamingGoal) {
                        goto store_both;
                    }
                    goto loop;
                } else {
                    ((AiController *)(actor))->roamingGoal = candidate;
                    goto store_c;
                }
            } else {
                candidate = 1;
            }
store_both:
            ((AiController *)(actor))->roamingGoal = candidate;
store_c:
            ((AiController *)(actor))->mode = candidate;
        }
    }
    Scaled_ResetBehaviorState(actor);
    ((AiController *)(actor))->jumpTimer = -1;
}

/**
 * Rolls a new random roaming goal node.
 * @behavior Makes up to ten draws, skipping flag 0x400 nodes and the current goal, and writes roamingGoal and mode.
 * If all ten fail the current goal is kept.
 * @param controller AI controller whose goal is set.
 * @note With fewer than two nodes the goal is set to node index 1.
 */
void Nav_ChooseNewRoamingGoal(void *controller)
{
    s32 *table = &g_navigationGraph;
    s32 tries = 0;
    s32 candidate;

    if (table[1] >= 2) {
        candidate = ((AiController *)(controller))->roamingGoal;
loop:
        if (tries < 10) {
            candidate = Graphu64_NextRandom() % table[1];
            if (navigation_point_flags((NavigationPoint *)(Portal_GetGraphPoint(table, candidate))) & 0x400) {
                candidate = ((AiController *)(controller))->roamingGoal;
            }
            tries++;
            if (candidate != ((AiController *)(controller))->roamingGoal) {
                goto store_both;
            }
            goto loop;
        } else {
            ((AiController *)(controller))->roamingGoal = candidate;
            goto store_c;
        }
    } else {
        candidate = 1;
    }
store_both:
    ((AiController *)(controller))->roamingGoal = candidate;
store_c:
    ((AiController *)(controller))->mode = candidate;
}

/* Retained data for this translation unit. */
#if defined(VERSION_US)
const char s_FindOshEdgeTCSText[12] =
    "oshEdge_t\013CS";
#endif
#if defined(VERSION_US_REV1)
const float g_Nav_ComputeScaledPointCentroidConstantWords[1] = {
    1.0f,
};
#endif

const float g_Nav_ShouldSeekUnclaimedTeamMarkerConstantWords[3] = {
    0.6f, 0.2f, 1.0f,
};
#if !(defined(VERSION_US_REV1))
const float g_Nav_SetLinkedActorNodeCostsConstantWords_de_eu_eu_x_us[3] = {
    51200.0f, 10.24f, -614.39996f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_Nav_SetLinkedActorNodeCostsConstantWords_us_rev1[1] = {
    51200.0f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_Nav_AccumulateNodeTickCostsConstantWords[1] = {
    10.24f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_Nav_AddPickupCategoryCostsConstantWords[1] = {
    -614.39996f,
};
#endif
#if defined(VERSION_US)
const char s_OvldatELoaderRText[8] =
    "eLoaderR";
#endif
#if defined(VERSION_US)
const unsigned int k_NavCheckCloseAttackRouteWordsUs[3] = {
    0x00000800, 0x11000000, 0x0000086D,
};
#endif
#if defined(VERSION_US_REV1)
const float g_navCloseAttackRouteDistanceFloats[3] = {
    1.0f, 1.0f, 25.0f,
};
#endif
#if !(defined(VERSION_US_REV1))
const float g_Nav_SelectFarthestReachableNeighborConstantWords_de_eu_eu_x_us[4] = {
    -1.0f, 212336.62f, 849346.5f, 1048576.0f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_Nav_SelectFarthestReachableNeighborConstantWords_us_rev1[1] = {
    -1.0f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_Nav_ApproachCombatTargetAlongRouteConstantWords[1] = {
    212336.62f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_Nav_UpdateRetreatMovementConstantWords[1] = {
    849346.5f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_Nav_SeekNearbyUnrestrictedGoalConstantWords[1] = {
    1048576.0f,
};
#endif
#if defined(VERSION_DE)
const unsigned int k_NavUpdateobjectarrivalchaseData[2] = {
    0x24040001, 0xAFBF0028,
};
#endif
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
const float g_Nav_UpdateTransientJumpRouteConstantWords[1] = {
    102.399994f,
};
#endif
#if defined(VERSION_DE)
const unsigned int k_JumprouteData[3] = {
    0x43000000, 0x41F00000, 0x00000000,
};
#endif
#if defined(VERSION_US_REV1)
#if defined(VERSION_US_REV1)
const f32 g_navJumpRouteOffsetFloats[3] = {
    0.0f, 30.0f, 0.0f
};
#endif
#endif
#if !(defined(VERSION_US_REV1))
const float g_pointCentroidUnitScale = 1.0f;
#endif
#if defined(VERSION_DE)
const unsigned int k_navIsballisticarcobstructedFragment[1] = {
    0x10400002,
};
#endif
#if defined(VERSION_EU)
const unsigned int k_navFragment[3] = {
    0x00000000, 0x03E00008, 0x00000000,
};
#endif
#if defined(VERSION_DE)
const float g_Nav_ResetPatrolRouteSelectionConstants[2] = {
    102.399994f, 51.199997f,
};
#endif
#if defined(VERSION_EU_X)
const unsigned int k_jumprouteFragment[3] = {
    0x00000000, 0x41F00000, 0x00000000,
};
#endif
#if defined(VERSION_EU)
const unsigned int k_jumprouteFragment[3] = {
    0x216BFFFF, 0x40021000, 0x04010002,
};
#endif

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
float g_ballisticInverseDistanceScale = 1.0f;
float g_ballisticArcSampleRate = 1.33333337f;
float g_ballisticAccelerationScale = 0.5f;
#endif
