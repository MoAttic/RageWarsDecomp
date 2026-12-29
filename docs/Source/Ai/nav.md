<!-- cakeunbake:generated, do not edit by hand -->

[Prev](early_actor_states.md) | [Up](../../Home.md) | [Next](player.md)

# nav

Source: `Source/Ai/nav.c`

## Data

None.

## Functions

### find_node

```c
static inline NavigationSearchNode *find_node(CNavData *obj, int id);
```

Looks up a search node of a navigation graph by node key.

Behavior:

- Walks obj->searchNodes from its head and returns the first node whose key equals id. Writes nothing.

Parameters:

- `obj`: Navigation graph whose search node list is scanned. MUST NOT be null.
- `id`: Node key to find.

Returns: The matching search node, or null when no node has that key.

### Nav_AddGoalNode

```c
void Nav_AddGoalNode(CNavData *obj, int id);
```

Pointer hazard: The search node lookup is not null checked: an id with no search node writes through a null pointer.

Registers a node as one of the goals of the next path search.

Behavior:

- Writes id into the first entry of m_nGoalList (64 entries) that holds -1 and sets the goal field of the matching search node to 1. Does nothing when all 64 entries are in use.

Parameters:

- `obj`: Navigation graph with the goal list and search nodes.
- `id`: Node key to add. MUST name an existing search node.

### Nav_OpenSearchNode

```c
int Nav_OpenSearchNode(void *navigationSearchNode);
```

Places a search node on the open set of the path search.

Behavior:

- Sets the node's open field to 1.

Parameters:

- `navigationSearchNode`: Search node to change. MUST NOT be null.

Returns: Always 1.

### Nav_TakeLowestCostOpenNode

```c
void *Nav_TakeLowestCostOpenNode(void *cNavData);
```

Removes and returns the cheapest node of the open set.

Behavior:

- Scans every search node with open equal to 1, picks the one with the lowest total, sets its open field to 0 and returns it. A total of -1.0 doubles as the "nothing picked yet" marker.

Parameters:

- `cNavData`: Navigation graph whose search nodes are scanned. MUST NOT be null.

Returns: The picked search node, or null when no node is open.

### Nav_CloseSearchNode

```c
void Nav_CloseSearchNode(void *object);
```

Marks a search node as already expanded.

Behavior:

- Sets the node's open field to 2 (closed).

Parameters:

- `object`: Search node to change. MUST NOT be null.

### Nav_IsSearchNodeOpen

```c
int Nav_IsSearchNodeOpen(void *navigationSearchNode);
```

Tests whether a search node is waiting to be expanded.

Behavior:

- Compares the node's open field with 1. Writes nothing.

Parameters:

- `navigationSearchNode`: Search node to test. MUST NOT be null.

Returns: 1 when the node is open, otherwise 0.

### Nav_IsSearchNodeClosed

```c
int Nav_IsSearchNodeClosed(void *navigationSearchNode);
```

Tests whether a search node has already been expanded.

Behavior:

- Compares the node's open field with 2. Writes nothing.

Parameters:

- `navigationSearchNode`: Search node to test. MUST NOT be null.

Returns: 1 when the node is closed, otherwise 0.

### Nav_HasOpenSearchNodes

```c
s32 Nav_HasOpenSearchNodes(CNavData *cNavData);
```

Tests whether the path search still has a node to expand.

Behavior:

- Walks the search node list and stops at the first node with open equal to 1. Writes nothing.

Parameters:

- `cNavData`: Navigation graph whose search nodes are scanned. MUST NOT be null.

Returns: 1 when at least one node is open, otherwise 0.

### Nav_ClearSearchNodeStatus

```c
void Nav_ClearSearchNodeStatus(void *controller);
```

Takes a search node out of both the open and the closed set.

Behavior:

- Sets the word at offset 0x28 of the record, the open field of a search node, to 0.

Parameters:

- `controller`: Search node to change. MUST NOT be null.

### Nav_AdvancePickupRouteSelection

```c
s32 Nav_AdvancePickupRouteSelection(Selection *sel);
```

Runs one step of the staged detour that replaces part of a route with a node reached by a kind 6 link.

Behavior:

- Stage 0 calls Nav_FindSpecialLinkedCandidate. With a chosen node and matches still 0, counts into matches the kind 6 links leaving it. Stages 1 to matches call Nav_AppendDirectionalRouteStage, stage matches+1 calls Nav_InsertPickupRouteNode and stage matches+2 calls Nav_ComputeScaledPointCentroid.

Parameters:

- `sel`: Route state of the AI controller: stage, chosen node (selection) and match count.

Returns: The result of the stage handler called, or 1 for any other stage. 0 asks to be called again.

### Nav_AppendDirectionalRouteStage

```c
s32 Nav_AppendDirectionalRouteStage(SelectionNavAppendDirectionalRouteStage *sel);
```

Pointer hazard: The stage index is not bounded to the ten entries of `stages` and `directions`. The link's end point stays null when no kind 6 link leaves `brain.selection`, and is then read.

Scores one kind 6 link leaving the chosen node by its distance to the goal and its direction from the candidates.

Behavior:

- Takes kind 6 link number `brain.stage` (counted from 1) leaving `brain.selection` and stores its ends in `brain.stages[brain.stage - 1]`. Multiplies component by component the unit vectors from each listed player to the link's end, sums the components (made positive for a single player), stores that times the squared distance to the `brain.destination` node, and increments `brain.stage`.

Parameters:

- `sel`: Route state with the chosen node, goal node, candidate players and stage table.

Returns: Always 0.

### Nav_InsertPickupRouteNode

```c
s32 Nav_InsertPickupRouteNode(SelectionNavAppendDirectionalRouteStage *sel);
```

Original bug: The loop never records a best score, so it keeps the last positive stage, not the highest. It also runs over `brain.candidateCount`, the number of candidate players, rather than the number of stages filled.

Pointer hazard: `brain.candidateCount` is not bounded to the ten entries of `stages` and `directions`.

Splices the end node of a scored kind 6 link into the route queue and sets an aim point beside it.

Behavior:

- Picks a stage with a positive `distance`, checks that its end node is linked from both `brain.selection` and the queued node after it, inserts it after `brain.selection` in `brain.recentNodes`, and stores in `brain.home` its point plus the mean of `brain.directions` times the search node's `wait` value. Sets `brain.lastNode` and increments `brain.stage`. On failure clears `brain.matches` and adds 20 to `brain.stage`.

Parameters:

- `sel`: Route state with the stage table, route queue and directions.

Returns: 0 when the node was inserted, otherwise 1.

### Nav_ComputeScaledPointCentroid

```c
s32 Nav_ComputeScaledPointCentroid(ObjNavComputeScaledPointCentroid *request);
```

Pointer hazard: `brain.candidateCount` is not bounded to the ten entries of `directions`, and the search node is not null checked.

Sets the aim point to the inserted node's position offset by the average of the stored direction vectors.

Behavior:

- Averages the first `brain.candidateCount` entries of `brain.directions`, scales the average by g_pointCentroidUnitScale and by the scale of search node `brain.lastNode`, adds that node's position and writes `brain.home`. Writes nothing when `brain.candidateCount` is 0.

Parameters:

- `request`: Route state with the direction vectors, their count and the node index.

Returns: Always 1.

### Nav_FindSpecialLinkedCandidate

```c
int Nav_FindSpecialLinkedCandidate(ObjNavFindSpecialLinkedCandidate *request);
```

Chooses the first queued route node that has a kind 6 link leaving it.

Behavior:

- Sets `brain.selection` to -1 and `brain.matches` to 0, then tests the four queued nodes in order against every link. On the first kind 6 link from one of them, increments `brain.stage` and stores that node in `brain.selection`.

Parameters:

- `request`: Route state with the four queued nodes.

Returns: 0 when a node was found, otherwise 1.

### Nav_RefineBallisticAim

```c
s32 Nav_RefineBallisticAim(ActorRec *actor);
```

Original bug: A converged secondary pass stores its offset in pitchDelta, not previousPitchDelta, so it replaces the primary offset. previousPitchDelta is written by a direct aim or when the secondary pass runs out of iterations.

Pointer hazard: actor->brain.player is read before actor is tested for null.

Solves the launch pitch that carries the current weapon's projectile to the target, one bisection step per call.

Behavior:

- Weapon modes 6, 8, 9, 10 and 12 bisect targetPitch with speed and gravity sampled from resource key 302, to within 1 unit of the target height: a primary pass (iterations 1 to 10), a secondary pass (11 to 20) or both, depending on the mode. A blocked arc moves to a higher 45 degree band. Other modes aim straight.

Parameters:

- `actor`: AI controller view with the player, target position, pitch offsets and solver state.

Returns: 1 when the solve finished or was abandoned, 0 when it must be called again.

### Nav_IsBallisticArcObstructed

```c
s32 Nav_IsBallisticArcObstructed(ActorRec *actor, f32 scale, f32 lateral);
```

Original bug: targetPitch is in degrees but is passed to Math_Cosf and Gu_Sinf without conversion to radians.
Original bug: The per segment velocity update adds acceleration.x (always 0) to all three axes instead of each axis's own.

Sweeps a projectile's arc toward the target segment by segment to detect geometry in the way.

Behavior:

- Returns 0 at once when actor is null, its target distance is 0 or the arc has no segments. Otherwise sweeps each segment with CCollision_SweepPoint into g_particleCollisionProbeResult and reports a hit unless g_collisionCurrentActor's typeFC is 7 or 8.

Parameters:

- `actor`: AI controller view with the player, target position, distance and trial pitch.
- `scale`: Projectile launch speed.
- `lateral`: Vertical acceleration of the projectile.

Returns: 1 when the arc is obstructed, otherwise 0.

### Nav_ShouldSeekUnclaimedTeamMarker

```c
s32 Nav_ShouldSeekUnclaimedTeamMarker(void **controller);
```

Rolls whether a computer player should go after the marker while nobody holds it.

Behavior:

- Returns 0 when the team rule is off, the player's profile has bonus set or a player holds the marker. Otherwise returns 1 when a random value from 0 to g_teamMarkerSeekRandomRange exceeds aggression times g_teamMarkerAggressionScale plus g_teamMarkerSeekBaseThreshold.

Parameters:

- `controller`: AI controller; its first word is the player.

Returns: 1 to seek the marker, otherwise 0.

Note: With the retail constants (0.6, 0.2, range 1.0) a more aggressive player is less likely to seek it.

### Nav_EvaluateCaptureFlagMarkerSearch

```c
s32 Nav_EvaluateCaptureFlagMarkerSearch(void **controller);
```

Behavior step that runs the marker seek roll when capture the flag is on.

Behavior:

- With m_bCTFOn set, calls Nav_ShouldSeekUnclaimedTeamMarker. No behavior state or route changes here.

Parameters:

- `controller`: AI controller; its first word is the player.

Returns: Always 1.

Note: The roll's result is discarded, so only the random draw and aggression lookup take effect.

### Nav_RebuildRequestedGoalRoute

```c
s32 Nav_RebuildRequestedGoalRoute(void *controller);
```

Pointer hazard: graph->result is set to -1 before the search and not checked after it: an unreachable goal makes Route_ReconstructSearchPath dereference a null search node.

Searches a new route to the requested goal node unless the current route already serves it.

Behavior:

- Does nothing without a goal (mode -1), at the goal, or while the committed queue still continues from the current node. Else resets the search, applies the enabled node cost passes and Nav_SetPickupGoalWeights, searches from current, fills queue, clears linkState, sets selection to -1 and records routeGoal.

Parameters:

- `controller`: AI controller with the current node, goal node, route queue and cost flags.

Returns: Always 1.

### Nav_SetPickupGoalWeights

```c
void Nav_SetPickupGoalWeights(void *arg);
```

Pointer hazard: The nearest node lookup is not null checked before the cost is written.

Penalizes the route nodes nearest to certain live effects so that paths go around them.

Behavior:

- Walks the three lists of g_actorParticleEffectSystem. For effect types 1026, 1028, 1035 and 1039, and type 1054 only when owned by another player, sets the extra cost of the search node nearest the effect to 51200.

Parameters:

- `arg`: AI controller; its first word is the player, whose own type 1054 effects are skipped.

### Nav_UpdateRouteIntermediateGoal

```c
s32 Nav_UpdateRouteIntermediateGoal(AiController *owner);
```

Picks a stepping stone goal node while the destination node has no relation to the current one.

Behavior:

- When fallback (destination node) is not -1, differs from current and Route_GetRouteRelation between them is 0, sets mode to the result of Portal_SearchRelatedGoalPath, which resets and reruns the path search.

Parameters:

- `owner`: AI controller with the current, destination and goal nodes.

Returns: Always 1.

### Nav_SetLinkedActorNodeCosts

```c
void Nav_SetLinkedActorNodeCosts(char *actor);
```

Pointer hazard: The search node lookup is not null checked.

Makes the nodes occupied by the listed candidate players expensive so that routes avoid them.

Behavior:

- For each non-null entry of candidates[10], sets the extra cost of the search node at that player's current node to g_linkedActorNodeDefaultCost (51200).

Parameters:

- `actor`: AI controller whose candidate list is read.

### Nav_AccumulateNodeTickCosts

```c
void Nav_AccumulateNodeTickCosts(struct AiController *controller);
```

Adds a route penalty to each search node in proportion to its tick count.

Behavior:

- Walks every search node (g_pickupNavigationGoalList) and adds ticks * 30 * g_navigationNodeTickCostScale to its extra cost.

Parameters:

- `controller`: Unused.

### Nav_AddPickupCategoryCosts

```c
void Nav_AddPickupCategoryCosts(struct AiController *controller);
```

Biases path costs toward nodes that hold ammunition or 1722/1723 pickups.

Behavior:

- For each search node whose point has flag 1 and an object id in 1722 to 1723 or 3012 to 3017, adds g_pickupCategoryNodeCost to its extra cost.

Parameters:

- `controller`: Unused.

Note: The retail constant is -614.4, a discount; Portal_SearchPath clamps a negative edge cost to 0.

### Nav_SelectPickupGoal

```c
s32 Nav_SelectPickupGoal(AiController *controller);
```

Picks the nearest path reachable pickup of the wanted category and builds a route to it.

Behavior:

- Only when routeObject is null. routeState 0 to 7 selects object ids (health pickups 1722/1723 and ammo 3012 to 3017), which become search goals. On success writes mode, routeObject and queue; otherwise clears routeObject and sets routeState to -1. Built for every version except EU, which has Nav_SelectPickupGoalEu.

Parameters:

- `controller`: AI controller with the goal category and current node.

Returns: Always 1.

### Nav_SelectPickupGoalEu

```c
int Nav_SelectPickupGoalEu(void *self);
```

EU build of Nav_SelectPickupGoal: routes the computer player to a pickup of the wanted category.

Behavior:

- Only when routeObject is null. routeState 0 to 7 selects object ids from 1722/1723 and 3012 to 3017, which become search goals. On success writes mode, routeObject and queue; otherwise clears routeObject and sets routeState to -1.

Parameters:

- `self`: AI controller with the goal category and current node.

Returns: Always 1.

### Nav_AddPickupGoalsByObjectIds

```c
s32 Nav_AddPickupGoalsByObjectIds(s32 *ids);
```

Turns every node holding one of the listed objects into a search goal, preferring objects that are active.

Behavior:

- First adds, via Nav_AddGoalNode, the flag 1 nodes whose object id is listed and whose object has pitchActive set. When none qualifies, adds every flag 1 node with a listed id regardless of its object.

Parameters:

- `ids`: Array of 30 object ids; unused entries are 0.

Returns: The number of matches passed to Nav_AddGoalNode, which may exceed the 64 goals the list can hold.

### Nav_SelectCloseAttackPickupGoal

```c
s32 Nav_SelectCloseAttackPickupGoal(CloseAttackBrain *closeAttackBrain);
```

Routes the computer player to a pickup with object id 3031.

Behavior:

- Resets the search, adds the id 3031 nodes as goals and searches from the current node. On success writes destination, routeObject and recentNodes; with no node or no path clears routeObject and sets routeState to -1.

Parameters:

- `closeAttackBrain`: AI controller view with the current node and route fields.

Returns: Always 1.

### Nav_SelectChaseObjectGoal

```c
s32 Nav_SelectChaseObjectGoal(void *controller);
```

Plans a route toward an object with id 1619.

Behavior:

- Resets the search, adds the id 1619 nodes as goals and searches from the current node. On success writes goal and the route queue. With no such node clears target and sets targetId to -1. An unreachable node changes neither.

Parameters:

- `controller`: AI controller viewed as a RouteChaseBot.

Returns: Always 1.

### Nav_SelectStationaryObjectGoal

```c
s32 Nav_SelectStationaryObjectGoal(AiController *controller);
```

Pointer hazard: The node's object pointer is read without a null check.

Routes the computer player to an object with id 1614 that is in motion mode 0.

Behavior:

- Resets the search, adds as goals the flag 1 nodes with id 1614 whose platform motion.ai.mode is 0, and searches from the current node. On success writes mode and queue. With no candidate clears routeObject and sets routeState to -1.

Parameters:

- `controller`: AI controller whose route is set.

Returns: Always 1.

### Nav_IsPickupObjectInPairCategory

```c
s32 Nav_IsPickupObjectInPairCategory(s32 objectId);
```

Classifies an object id as one of the two 1722/1723 pickups.

Behavior:

- Range test only; writes nothing.

Parameters:

- `objectId`: Object id to test.

Returns: 1 when objectId is 1722 or 1723, otherwise 0.

### Nav_IsPickupObjectInSixEntryCategory

```c
s32 Nav_IsPickupObjectInSixEntryCategory(s32 objectId);
```

Classifies an object id as one of the six ammunition pickups.

Behavior:

- Range test only; writes nothing.

Parameters:

- `objectId`: Object id to test.

Returns: 1 when objectId is from 3012 to 3017, otherwise 0.

### Nav_PickupGoalReturnZero

```c
int Nav_PickupGoalReturnZero(void);
```

Stub that reports zero.

Behavior:

- Returns a constant and has no side effects.

Returns: Always 0.

### Nav_GetWeaponPickupGoalClass

```c
s32 Nav_GetWeaponPickupGoalClass(void **pickupHandle);
```

Picks the pickup goal category that refills the ammunition of the player's current weapon.

Behavior:

- Reads the ammo class of the player's selectedAction with Playerai_GetWeaponClassId and maps class 0, 1 and 2 to routeState values 5, 6 and 7. Writes nothing.

Parameters:

- `pickupHandle`: AI controller; its first word is the player.

Returns: 5, 6 or 7 for ammo class 0, 1 or 2, otherwise 4 (any ammunition).

### Nav_AddInactiveObjectGoals

```c
s32 Nav_AddInactiveObjectGoals(void);
```

Pointer hazard: The node's object pointer is read without a null check.

Turns the nodes of id 1614 objects whose aiMode is 0 into search goals.

Behavior:

- For each search node with point flag 1, object id 1614 and object aiMode 0, calls Nav_AddGoalNode. Does not reset the search state or clear the goal list first.

Returns: The number of nodes added.

### setSelectedTarget

```c
static inline AiTarget *setSelectedTarget(AiController *controller, AiTarget *target);
```

Commits a chosen target to the controller and hands it back.

Behavior:

- Writes controller->target.

Parameters:

- `controller`: AI controller to change. MUST NOT be null.
- `target`: Target to store.

Returns: target.

### Target_UpdateTargetSelection

```c
s32 Target_UpdateTargetSelection(void *object);
```

Original bug: When accepted candidates exist but none has flags 0x300000, Target_FindNearestFlaggedTarget returns -1 on the reacquire path and candidates[-1] is stored and dereferenced.

Keeps the computer player's target valid and switches to the preferred or a closer enemy.

Behavior:

- Drops a target with no health, reaction flag 0x20 or (in team play) the same team. Then takes the preferred or nearest accepted candidate, or keeps the current one, and copies its position to targetPosition. Drops the target when nothing is accepted, or in state 1 when it is more than 3072 units away.

Parameters:

- `object`: AI controller to update.

Returns: Always 1.

### Target_IsPreferredTargetAccepted

```c
s32 Target_IsPreferredTargetAccepted(AiController *controller);
```

Tests whether the preferred target is currently attackable.

Behavior:

- Searches candidates[10] for the preferred pointer with a nonzero candidateAccepted entry. Writes nothing.

Parameters:

- `controller`: AI controller with the preferred target and candidate arrays.

Returns: 1 when found and accepted; 0 otherwise, or when there is no preferred target.

### Target_CountAcceptedTargets

```c
s32 Target_CountAcceptedTargets(AiController *controller);
```

Counts the enemies the computer player may currently attack.

Behavior:

- Counts the slots of candidates[10] that are non-null with candidateAccepted set. Writes nothing.

Parameters:

- `controller`: AI controller with the candidate arrays.

Returns: The count, 0 when candidateCount is 0.

### Target_FindNearestFlaggedTarget

```c
s32 Target_FindNearestFlaggedTarget(AiController *controller);
```

Finds the accepted, targetable candidate with the smallest weighted distance.

Behavior:

- Scans the first candidateCount candidates for flags 0x300000, candidateAccepted set and the lowest candidateDistances value. Writes nothing.

Parameters:

- `controller`: AI controller with the candidate arrays.

Returns: The candidate index, or -1 when none qualifies.

### Nav_SelectPlayerState

```c
s32 Nav_SelectPlayerState(AiController *controller);
```

Decides the computer player's next behavior state from game mode, health, ammunition and target.

Behavior:

- By priority: CTF marker carrier (10, or 1 for others with a target); frag tag bonus player (2, or 11); low health or ammo below 10 percent (8, with routeState); reserves exhausted in states 3, 4, 13 (8); fight with no target (2); marker seek (9); pickup done (2); idle with a target (1, or 13). Else unchanged.

Parameters:

- `controller`: AI controller whose state, routeState and frag tag cost flags may be written.

Returns: Always 1.

### Nav_SelectAvailableWeapon

```c
void Nav_SelectAvailableWeapon(WeaponSelectBrain *brain, s32 *ammo);
```

Chooses which weapon a computer player should switch to from one of its character's slot groups.

Behavior:

- Returns for non computer players; state 14 defers to Nav_RequestRandomArmedWeapon. Gathers enabled slots with ammo, filtered by difficulty. When the held weapon qualifies it is usually kept (changed about 21 percent of the time). Else picks at random into weapon and clears `brain.actionDelay` if it differs from the held one.

Parameters:

- `brain`: AI controller view whose player and action delay are used.
- `ammo`: Eight slot enable words of the chosen group; 0 excludes the slot.

Note: Difficulty 0 (and invalid values, reset to 0) drops weapon class 1 and 2 and maps kind 6 to 5; 1 drops class 2; 2 allows all. Weapons 0 and 1 are never filtered.

### Nav_SelectWeaponFromFirstAmmoGroup

```c
int Nav_SelectWeaponFromFirstAmmoGroup(void *controller);
```

Behavior step that selects a weapon from the character's first slot group.

Behavior:

- Calls Nav_SelectAvailableWeapon with ammoGroups[0] of the player's definition.

Parameters:

- `controller`: AI controller view of a computer player.

Returns: Always 1.

### Nav_SelectWeaponFromSecondAmmoGroup

```c
int Nav_SelectWeaponFromSecondAmmoGroup(void *controller);
```

Behavior step that selects a weapon from the character's second slot group.

Behavior:

- Calls Nav_SelectAvailableWeapon with ammoGroups[1] of the player's definition.

Parameters:

- `controller`: AI controller view of a computer player.

Returns: Always 1.

### Nav_SelectWeaponFromThirdAmmoGroup

```c
int Nav_SelectWeaponFromThirdAmmoGroup(void *controller);
```

Behavior step that selects a weapon from the character's third slot group.

Behavior:

- Calls Nav_SelectAvailableWeapon with ammoGroups[2] of the player's definition.

Parameters:

- `controller`: AI controller view of a computer player.

Returns: Always 1.

### Nav_SelectSecondAmmoGroupVariantOne

```c
int Nav_SelectSecondAmmoGroupVariantOne(void *controller);
```

Duplicate behavior step for selecting a weapon from the character's second slot group.

Behavior:

- Calls Nav_SelectAvailableWeapon with ammoGroups[1], exactly as Nav_SelectWeaponFromSecondAmmoGroup does.

Parameters:

- `controller`: AI controller view of a computer player.

Returns: Always 1.

### Nav_SelectSecondAmmoGroupVariantTwo

```c
int Nav_SelectSecondAmmoGroupVariantTwo(void *controller);
```

Second duplicate behavior step for selecting a weapon from the character's second slot group.

Behavior:

- Calls Nav_SelectAvailableWeapon with ammoGroups[1], exactly as Nav_SelectWeaponFromSecondAmmoGroup does.

Parameters:

- `controller`: AI controller view of a computer player.

Returns: Always 1.

### Nav_RequestRandomArmedWeapon

```c
void Nav_RequestRandomArmedWeapon(void *brain);
```

Occasionally switches the computer player to a random weapon it has ammunition for.

Behavior:

- With 21 percent probability draws Weapon_PickRandomArmedWeapon until the result is below 16, writes it to the player's weapon and clears actionDelay when it differs from selectedAction.

Parameters:

- `brain`: AI controller of the player.

### Nav_CheckCloseAttackRoute

```c
s32 Nav_CheckCloseAttackRoute(Brain *brain);
```

Behavior step that updates the attack style when the target is visible or the goal node is close.

Behavior:

- With a target, calls UpdateCloseAttack if Scaled_HasLineOfSight succeeds, and again if destination is not -1 and lies within 100 units of the player. Both calls may happen in one step.

Parameters:

- `brain`: AI controller with the target and goal node.

Returns: Always 1.

### Nav_UpdatePursuitStrafe

```c
void Nav_UpdatePursuitStrafe(Player *actor);
```

Per frame update of the pursuit state: chases the target, strafing while it is in sight.

Behavior:

- Runs one handler step. With a target: retests sight every 4th frame; enters state 12 if only this player is jumping or falling, state 7 (combat 3) within 600 units. In sight it turns, strafes and fires; else follows the route to the target's node. A new target node with no relation to the current node gives state 1.

Parameters:

- `actor`: Player whose AI controller is updated.

### Nav_UpdateRangedCombat

```c
void Nav_UpdateRangedCombat(CloseAttackActor *actor);
```

Per frame update of ranged combat: holds a randomly chosen distance from the target while strafing and firing.

Behavior:

- Runs one handler step. A target on a flag 0x400 node is dropped and the state reselected. In sight it turns, moves forward or back around distance, strafes where the floor allows, jumps at times (action bit 0x10) and fires; else follows the route. May set state 12, or 1 on a new unrelated target node.

Parameters:

- `actor`: Player whose AI controller is updated.

### Nav_UpdateCloseCombat

```c
void Nav_UpdateCloseCombat(CloseAttackActor *actor);
```

Per frame update of close combat: circles the target at short range while firing.

Behavior:

- As ranged combat, with a 100 to 206 unit preferred distance, faster strafing and a 2 to 5 frame strafe timer. In sight and beyond about 614 units it sets combat 5 and enters state 6. A target on a flag 0x400 node is dropped. Jumps at times (action bit 0x10) and may set state 12 or 1.

Parameters:

- `actor`: Player whose AI controller is updated.

### Nav_UpdateVisiblePursuit

```c
void Nav_UpdateVisiblePursuit(Self *actor);
```

Per frame update of a pursuit that lasts only while the target stays in sight.

Behavior:

- Runs one handler step. Without a target or sight of it, returns to state 2. Enters state 12 if only this player is jumping or falling, state 7 (combat 13) within 600 units. Else turns, strafes and fires. A new target node with no relation to the current node clears the target and sets state 2.

Parameters:

- `actor`: Player whose AI controller is updated.

### Nav_InitPursuitStrafe

```c
void Nav_InitPursuitStrafe(void *closeAttackActor);
```

Enter routine of the pursuit state (all versions except DE).

Behavior:

- Zeroes the handler index, calls Scaled_ResetBehaviorState, then rolls timer (12 to 15) and strafe pattern (0 or 1).

Parameters:

- `closeAttackActor`: Player whose AI controller is reset.

### Nav_InitRangedCombat

```c
void Nav_InitRangedCombat(CloseAttackActor *actor);
```

Enter routine of ranged combat (all versions except DE).

Behavior:

- Zeroes the handler index, calls Scaled_ResetBehaviorState, rolls timer (12 to 15), pattern (0 or 1) and squared preferred distance (360000 to 609999), sets fireTimer to -1 and clears frames and visible.

Parameters:

- `actor`: Player whose AI controller is reset.

### Nav_InitCloseCombat

```c
void Nav_InitCloseCombat(CloseAttackActor *actor);
```

Enter routine of close combat (all versions except DE).

Behavior:

- Zeroes the handler index, rolls timer (2 to 5), pattern (0 or 1) and squared preferred distance (10000 to 42399), calls Scaled_ResetBehaviorState, clears frames and visible and sets fireTimer to -1.

Parameters:

- `actor`: Player whose AI controller is reset.

### Nav_InitVisiblePursuit

```c
void Nav_InitVisiblePursuit(CloseAttackActor *actor);
```

Enter routine of the visible target pursuit state (all versions except DE).

Behavior:

- Zeroes the handler index, calls Scaled_ResetBehaviorState, then rolls timer (12 to 15) and strafe pattern (0 or 1).

Parameters:

- `actor`: Player whose AI controller is reset.

### Nav_SelectFarthestReachableNeighbor

```c
void Nav_SelectFarthestReachableNeighbor(AiController *object);
```

Original bug: mode receives the index of the pick within the collected link list, not the neighbor's node key.

Pointer hazard: target is not null checked, and more than 64 incident links would overflow the local arrays.

Chooses a retreat step: the linked neighbor node farthest from the target.

Behavior:

- Over the links of the current node with kind 1, 2 or 7, keeps neighbors with a nonzero route relation from the target's node and picks the one farthest from the target. Writes the pick to mode, -1 when none.

Parameters:

- `object`: AI controller with a target.

### Nav_InitCombatTargetApproach

```c
void Nav_InitCombatTargetApproach(void *actor);
```

Enter routine of the state that approaches a combat target along the route.

Behavior:

- Zeroes handlerIndex, calls Scaled_ResetBehaviorState and then clears behaviorResetFlag.

Parameters:

- `actor`: Level actor view of the player whose AI controller is reset.

### Nav_ApproachCombatTargetAlongRoute

```c
void Nav_ApproachCombatTargetAlongRoute(CloseAttackActor *actor);
```

Per frame update that walks the route toward the target until close enough to resume combat.

Behavior:

- Without a target only runs a handler step. Else sets destination to the target's node, entering state 1 if a new node has no relation to the current one. Follows the route and steers; within about 461 units or at the destination node it returns to the combat state.

Parameters:

- `actor`: Player whose AI controller is updated.

### Nav_InitRetreatMovement

```c
void Nav_InitRetreatMovement(LevelActor *actor);
```

Enter routine of the retreat state.

Behavior:

- Zeroes the handler index, calls Scaled_ResetBehaviorState, clears behaviorResetFlag (0x2FC) and sets the destination node to -1.

Parameters:

- `actor`: Level actor view of the player whose AI controller is reset.

### Nav_UpdateRetreatMovement

```c
void Nav_UpdateRetreatMovement(void *actorObject);
```

Per frame update that backs away from the target node by node.

Behavior:

- Without a target only runs a handler step. With no destination picks one, entering state 4 if there is none or it is the current node. Beyond about 922 units returns to the combat state. Else follows the route and clears destination on arrival.

Parameters:

- `actorObject`: Player whose AI controller is updated.

Note: The destination comes from Nav_SelectFarthestReachableNeighbor, which stores a link list index as a node.

### Nav_InitNearbyUnrestrictedGoal

```c
void Nav_InitNearbyUnrestrictedGoal(LevelActor *actor);
```

Enter routine of the state that heads for any unrestricted node nearby.

Behavior:

- Zeroes the handler index, sets the goal node to -1 so the first update searches, calls Scaled_ResetBehaviorState and clears behaviorResetFlag.

Parameters:

- `actor`: Level actor view of the player whose AI controller is reset.

### Nav_SeekNearbyUnrestrictedGoal

```c
void Nav_SeekNearbyUnrestrictedGoal(LevelActor *actor);
```

Pointer hazard: graph result is not reset before the search or checked after it: a failed search reuses the old result, or dereferences a null node when that is -1.

Per frame update that walks to the nearest reachable unrestricted node and then picks a new behavior.

Behavior:

- With mode -1, makes goals of all nodes within 1024 units lacking attributes 0x04300000, searches and stores queue, mode and routeGoal. Then steers along it; at the goal and not jumping or falling, calls Nav_SelectPlayerState.

Parameters:

- `actor`: Actor whose entity is the computer player.

### Nav_InitUnclaimedMarkerSearch

```c
void Nav_InitUnclaimedMarkerSearch(void *actor);
```

Enter routine of the unclaimed marker search state.

Behavior:

- Zeroes handlerIndex, calls Scaled_ResetBehaviorState and then clears behaviorResetFlag.

Parameters:

- `actor`: Level actor view of the player whose AI controller is reset.

### Nav_SeekUnclaimedMarker

```c
void Nav_SeekUnclaimedMarker(void *actorStorage);
```

Per frame update that heads for the marker while nobody holds it.

Behavior:

- If this player holds the marker enters state 10; if another does, state 2. Otherwise runs a handler step, follows the route to the goal node and steers.

Parameters:

- `actorStorage`: Level actor view of the computer player.

### Nav_InitCarrierRoute

```c
void Nav_InitCarrierRoute(AiTarget *aiTarget);
```

Enter routine of the marker carrier state.

Behavior:

- Zeroes the handler index, calls Scaled_ResetBehaviorState and then clears behaviorResetFlag.

Parameters:

- `aiTarget`: Player view whose AI controller is reset.

### Nav_FollowMarkerCarrierRoute

```c
void Nav_FollowMarkerCarrierRoute(AiTarget *aiTarget);
```

Per frame update of a computer player that is carrying the marker.

Behavior:

- Enters state 2 unless this player is the marker holder. Otherwise runs a handler step, follows the route to the goal node and steers.

Parameters:

- `aiTarget`: Player view whose AI controller is updated.

### Nav_UpdateObjectArrivalChase

```c
void Nav_UpdateObjectArrivalChase(RouteChaseActor *actor);
```

Pointer hazard: A node with no outgoing links makes path[pathLength - 1] read before the array.

DE build of the object chase update: runs to the object's goal node, touches the object, then moves on.

Behavior:

- A route state of -1 gives state 2; no target only runs a handler step. Off the goal node and over 102.4 units from it, follows the route; else enters state 8 if arrived, or aims the destination at the object. Within 51.2 units sets arrived, empties the queue and picks a new goal two links from the old one.

Parameters:

- `actor`: Actor whose player holds the chase bot.

### Nav_ResetObjectArrivalChase

```c
void Nav_ResetObjectArrivalChase(void *actor);
```

Enter routine of the object chase state.

Behavior:

- Clears `routeObject`, the chased object, arrived and the handler index, then calls Scaled_ResetBehaviorState.

Parameters:

- `actor`: Level actor view of the player whose AI controller is reset.

### Nav_InitTimedJumpRoute

```c
void Nav_InitTimedJumpRoute(LevelActor *actor);
```

Enter routine of the timed jump route state.

Behavior:

- Zeroes handlerIndex, calls Scaled_ResetBehaviorState, sets jumpTimer to -1 and clears behaviorResetFlag.

Parameters:

- `actor`: Level actor view of the player whose AI controller is reset.

### Nav_UpdateTransientJumpRoute

```c
void Nav_UpdateTransientJumpRoute(LevelActor *actor);
```

Per frame route update for a player with the profile bonus set, jumping on a timer and near the goal.

Behavior:

- Without bonus enters state 2. Else runs a handler step; when jumpTimer hits 0 jumps unless in pose 15 or jumping or falling, and rerolls it to 45 to 105 frames. Within 102.4 units of the goal node always requests a jump. Then follows the route and steers.

Parameters:

- `actor`: Level actor view of the computer player.

### Nav_SelectFlaggedRoamingGoal

```c
void Nav_SelectFlaggedRoamingGoal(void *controller);
```

Original bug: With no flagged node it rolls a fallback node and then overwrites it with node 0.

Pointer hazard: More than 32 flagged nodes overflow the local choices array.

Picks a random node marked with flag 0x800 as the roaming goal.

Behavior:

- Collects the nodes with point flag 0x800 and writes a random one to roamingGoal and mode. No route is searched here.

Parameters:

- `controller`: AI controller whose goal is set.

### Nav_UpdateRoamingWithJumps

```c
void Nav_UpdateRoamingWithJumps(LevelActor *actorContext);
```

Per frame update of roaming: moves from random goal to random goal, jumping at random intervals.

Behavior:

- On reaching roamingGoal (or if it is out of range) picks a new one, flagged nodes only for an enabled profile of character 12. Jumps when jumpTimer expires (45 to 135 frames) unless in pose 15, airborne or on a link traversal. Then runs a handler step, follows the route and steers.

Parameters:

- `actorContext`: Actor whose entity is the computer player.

### Nav_InitRoamingWithJumps

```c
void Nav_InitRoamingWithJumps(LevelActor *actorStorage);
```

Enter routine of the roaming state.

Behavior:

- Zeroes handlerIndex, picks a goal as Nav_UpdateRoamingWithJumps does, calls Scaled_ResetBehaviorState and sets jumpTimer to -1.

Parameters:

- `actorStorage`: Actor whose entity is the computer player.

### Nav_ChooseNewRoamingGoal

```c
void Nav_ChooseNewRoamingGoal(void *controller);
```

Rolls a new random roaming goal node.

Behavior:

- Makes up to ten draws, skipping flag 0x400 nodes and the current goal, and writes roamingGoal and mode. If all ten fail the current goal is kept.

Parameters:

- `controller`: AI controller whose goal is set.

Note: With fewer than two nodes the goal is set to node index 1.

---

## Related

- Uses: [farthest](../../Include/Ai/Nav/farthest.md), [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [navigation_actor_search_views](../../Include/Common/navigation_actor_search_views.md), [navigation_node_and_route_views](../../Include/Common/navigation_node_and_route_views.md), [output](../../Include/Common/output.md), [session_state](../../Include/Common/session_state.md), [small_records](../../Include/Common/small_records.md), [weaponselect](../../Include/Game/weaponselect.md), [doublebits](../../Include/Math/doublebits.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md), [events](../Engine/events.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
