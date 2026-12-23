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

Finds the search node with the given key.

Parameters:

- `obj`: Navigation graph whose search nodes are scanned.
- `id`: Node key to look for.

Returns: The search node, or null when none matches.

### Nav_AddGoalNode

```c
void Nav_AddGoalNode(CNavData *obj, int id);
```

Stores a node id in the first free slot of the 64 slot goal list and flags the matching search node as a goal.

Behavior:

- A node becomes a path search goal, up to 64 goals at once, and later searches can end there.

Parameters:

- `obj`: Navigation graph with the goal list.
- `id`: Node key to add.

### Nav_OpenSearchNode

```c
int Nav_OpenSearchNode(void *navigationSearchNode);
```

Marks a search node as open.

Behavior:

- The search will still expand this node.

Parameters:

- `navigationSearchNode`: Search node to change.

Returns: Always 1.

### Nav_TakeLowestCostOpenNode

```c
void *Nav_TakeLowestCostOpenNode(void *cNavData);
```

Finds the open search node with the lowest total cost and marks it as not open.

Behavior:

- The caller gets the most promising unexpanded node, and the search will not take it again.

Parameters:

- `cNavData`: Navigation graph whose search nodes are scanned.

Returns: The lowest cost node, or null when none is open.

### Nav_CloseSearchNode

```c
void Nav_CloseSearchNode(void *object);
```

Marks a search node as closed, state 2.

Behavior:

- The search treats this node as expanded.

Parameters:

- `object`: Search node to change.

### Nav_IsSearchNodeOpen

```c
int Nav_IsSearchNodeOpen(void *navigationSearchNode);
```

Reports whether a search node is open.

Behavior:

- A nonzero result means the search has not expanded the node yet.

Parameters:

- `navigationSearchNode`: Search node to test.

Returns: 1 when open, otherwise 0.

### Nav_IsSearchNodeClosed

```c
int Nav_IsSearchNodeClosed(void *navigationSearchNode);
```

Reports whether a search node is closed.

Behavior:

- A nonzero result means the search has already expanded the node.

Parameters:

- `navigationSearchNode`: Search node to test.

Returns: 1 when closed, otherwise 0.

### Nav_HasOpenSearchNodes

```c
s32 Nav_HasOpenSearchNodes(CNavData *cNavData);
```

Reports whether any search node of the graph is open.

Behavior:

- A nonzero result means the search still has nodes to expand, so it has not run out of routes.

Parameters:

- `cNavData`: Navigation graph whose search nodes are scanned.

Returns: 1 when a node is open, otherwise 0.

### Nav_ClearSearchNodeStatus

```c
void Nav_ClearSearchNodeStatus(void *controller);
```

Clears the state word of a record.

Behavior:

- The node is neither open nor closed afterward, as if the search had never seen it.

Parameters:

- `controller`: Record whose state is cleared.

### Nav_AdvancePickupRouteSelection

```c
s32 Nav_AdvancePickupRouteSelection(Selection *sel);
```

Advances a committed pickup route selection through its stages: counts its kind 6 links, then appends a stage, inserts the route node or computes the centroid.

Behavior:

- A committed pickup route grows by one stage per call until the route node or its centroid is ready.

Parameters:

- `sel`: Selection with the stage, match count and ids.

Returns: The result of the stage handler, or 1 when no stage applies.

### Nav_AppendDirectionalRouteStage

```c
s32 Nav_AppendDirectionalRouteStage(SelectionNavAppendDirectionalRouteStage *sel);
```

Records the next stage of a selection from its kind 6 link and stores the distance scaled by the facing term of the attached objects.

Behavior:

- The selection takes on a further route stage, and stages that face the attached objects count as shorter.

Parameters:

- `sel`: Selection with the stages and objects.

Returns: Always 0.

### Nav_InsertPickupRouteNode

```c
s32 Nav_InsertPickupRouteNode(SelectionNavAppendDirectionalRouteStage *sel);
```

Inserts the best stage's node into the selection's id list and sets the result to its point offset by the average direction.

Behavior:

- The best stage's node joins the route, and the target becomes a point shifted along the average heading.

Parameters:

- `sel`: Selection with the stages, ids and directions.

Returns: 0 when a node was inserted, otherwise 1.

### Nav_ComputeScaledPointCentroid

```c
s32 Nav_ComputeScaledPointCentroid(ObjNavComputeScaledPointCentroid *request);
```

Computes the scaled centroid of the request's points offset from its info point and stores it in the result.

Behavior:

- The request gets one aim point at the weighted middle of its points.

Parameters:

- `request`: Request with the points, count and info index.

Returns: Always 1.

### Nav_FindSpecialLinkedCandidate

```c
int Nav_FindSpecialLinkedCandidate(ObjNavFindSpecialLinkedCandidate *request);
```

Finds the first of the request's four nodes that starts a kind 6 link and records it.

Behavior:

- The request notes which of its four nodes starts a special link, and a nonzero result means one was found.

Parameters:

- `request`: Request with the candidate nodes.

Returns: 0 when a node was found, otherwise 1.

### Nav_RefineBallisticAim

```c
s32 Nav_RefineBallisticAim(ActorRec *actor);
```

Refines a launch angle by testing a ballistic arc against the destination, initializing the bounds on the first call and bisecting on later calls.

Behavior:

- Each call narrows the launch angle for a thrown or lobbed shot until its arc reaches the destination.

Parameters:

- `actor`: Actor record with the trajectory state and destination.

Returns: The iteration state result.

### Nav_IsBallisticArcObstructed

```c
s32 Nav_IsBallisticArcObstructed(ActorRec *actor, f32 scale, f32 lateral);
```

Samples a ballistic arc at a launch scale and sweeps each segment for obstructions.

Behavior:

- A nonzero result means geometry blocks the shot's arc, so the computer player will not fire it.

Parameters:

- `actor`: Actor record with the instance, destination and pitch.
- `scale`: Launch speed scale.
- `lateral`: Vertical acceleration of the arc.

Returns: 1 when the arc is obstructed, otherwise 0.

### Nav_ShouldSeekUnclaimedTeamMarker

```c
s32 Nav_ShouldSeekUnclaimedTeamMarker(void **controller);
```

Decides by a random roll against the aggression whether to seek the team marker when no player holds it.

Behavior:

- A more aggressive computer player more often goes for a team marker that nobody holds.

Parameters:

- `controller`: Pointer to the controller whose player is tested.

Returns: 1 when the marker should be sought, otherwise 0.

### Nav_EvaluateCaptureFlagMarkerSearch

```c
s32 Nav_EvaluateCaptureFlagMarkerSearch(void **controller);
```

Evaluates the marker search when capture the flag is on.

Behavior:

- In capture the flag a computer player decides whether to go after a marker or to stay with its current goal.

Parameters:

- `controller`: Pointer to the controller whose player is tested.

Returns: Always 1.

### Nav_RebuildRequestedGoalRoute

```c
s32 Nav_RebuildRequestedGoalRoute(void *controller);
```

Rebuilds the search for the requested goal node unless it is already reached or committed, and runs the path search.

Behavior:

- The computer player gets a fresh route to the goal it asked for, unless it is already there or committed to one.

Parameters:

- `controller`: Route controller with the current, requested and committed nodes.

Returns: Always 1.

### Nav_SetPickupGoalWeights

```c
void Nav_SetPickupGoalWeights(void *arg);
```

Sets the goal weight of the nodes near effects of other players that have pickup value.

Behavior:

- Pickups near other players' effects weigh more as goals, which draws computer players toward them.

Parameters:

- `arg`: Pointer to the controller's player.

### Nav_UpdateRouteIntermediateGoal

```c
s32 Nav_UpdateRouteIntermediateGoal(NavigationRouteControllerView *owner);
```

Searches for an intermediate goal toward the destination when the current node has no direct route to it.

Behavior:

- A computer player with no direct route aims for a stepping stone node on the way to its destination.

Parameters:

- `owner`: Route controller with the current and destination nodes.

Returns: Always 1.

### Nav_SetLinkedActorNodeCosts

```c
void Nav_SetLinkedActorNodeCosts(char *actor);
```

Sets the cost of the search node of each of the ten listed actors to the default cost.

Behavior:

- Nodes of the listed actors go back to the standard path cost.

Parameters:

- `actor`: Controller with the actor list.

### Nav_AccumulateNodeTickCosts

```c
void Nav_AccumulateNodeTickCosts(struct AiController *controller);
```

Adds the tick count times 30 times the cost scale to the extra cost of each pickup goal node.

Behavior:

- Pickup goals that sit unused grow costlier with time, which steers computer players toward fresher goals.

Parameters:

- `controller`: AI controller, unused.

### Nav_AddPickupCategoryCosts

```c
void Nav_AddPickupCategoryCosts(struct AiController *controller);
```

Adds the pickup category cost to the extra cost of each search node whose object is in a pickup category.

Behavior:

- Nodes with pickups of costly categories become harder to route through.

Parameters:

- `controller`: AI controller, unused.

### Nav_SelectPickupGoal

```c
s32 Nav_SelectPickupGoal(PickupGoalControllerView *controller);
```

Selects the pickup goal for the controller's goal set, searches a route to it and stores the route and goal.

Behavior:

- The computer player picks a pickup to chase and receives a route to it. A nonzero result means a route exists.

Parameters:

- `controller`: Pickup goal controller with the goal set and route state.

Returns: Always 1.

### Nav_SelectPickupGoalEu

```c
int Nav_SelectPickupGoalEu(void *self);
```

Selects the pickup goal for the controller's goal set, searches a route to it and stores the route and goal.

Behavior:

- The computer player picks a pickup to chase and receives a route to it. A nonzero result means a route exists.

Parameters:

- `self`: Pickup goal controller with the goal set and route state.

Returns: Always 1.

### Nav_AddPickupGoalsByObjectIds

```c
s32 Nav_AddPickupGoalsByObjectIds(s32 *ids);
```

Adds the nodes whose object id is in the list as goals, preferring active objects, and counts them.

Behavior:

- Every node holding a listed object becomes a goal, active objects first. The caller learns how many were added.

Parameters:

- `ids`: Array of 30 object ids.

Returns: The number of goals added.

### Nav_SelectCloseAttackPickupGoal

```c
s32 Nav_SelectCloseAttackPickupGoal(CloseAttackBrain *closeAttackBrain);
```

Searches a route to a flag pickup for a close attack brain and stores the route and object.

Behavior:

- A close attack bot gets a route to the nearest flag pickup. A nonzero result means one was found.

Parameters:

- `closeAttackBrain`: Brain whose route and object are set.

Returns: Always 1.

### Nav_SelectChaseObjectGoal

```c
s32 Nav_SelectChaseObjectGoal(void *controller);
```

Searches a route to the chase object and stores the goal and the route queue.

Behavior:

- The computer player gets a route to the object it is chasing. A nonzero result means one was found.

Parameters:

- `controller`: Route chase controller whose target and goal are set.

Returns: Always 1.

### Nav_SelectStationaryObjectGoal

```c
s32 Nav_SelectStationaryObjectGoal(AiController *controller);
```

Adds the stationary object nodes as goals, searches a route and stores the route and object.

Behavior:

- The computer player gets a route to an object that stays in place. A nonzero result means one was found.

Parameters:

- `controller`: AI controller whose route is set.

Returns: Always 1.

### Nav_IsPickupObjectInPairCategory

```c
s32 Nav_IsPickupObjectInPairCategory(s32 objectId);
```

Reports whether an object id is within 1722 to 1723.

Behavior:

- A nonzero result means the object belongs to the two item pickup category.

Parameters:

- `objectId`: Object id to test.

Returns: 1 when in the range, otherwise 0.

### Nav_IsPickupObjectInSixEntryCategory

```c
s32 Nav_IsPickupObjectInSixEntryCategory(s32 objectId);
```

Reports whether an object id is within 3012 to 3017.

Behavior:

- A nonzero result means the object belongs to the six item pickup category.

Parameters:

- `objectId`: Object id to test.

Returns: 1 when in the range, otherwise 0.

### Nav_PickupGoalReturnZero

```c
int Nav_PickupGoalReturnZero(void);
```

Returns the empty result used by callers.

Behavior:

- Always reports no pickup goal, so a goal source that uses it never finds anything.

Returns: Always 0.

### Nav_GetWeaponPickupGoalClass

```c
s32 Nav_GetWeaponPickupGoalClass(void **pickupHandle);
```

Maps the weapon class of a pickup to a goal class from 4 to 7.

Behavior:

- Weapon pickups fall into four goal classes, and the caller gets the class the pickup belongs to.

Parameters:

- `pickupHandle`: Pointer to the pickup object.

Returns: The goal class.

### Nav_AddInactiveObjectGoals

```c
s32 Nav_AddInactiveObjectGoals(void);
```

Adds the nodes of inactive objects with id 1614 as goals and counts them.

Behavior:

- Spent pickups that will respawn become goals, and the caller learns how many were added.

Returns: The number of goals added.

### setSelectedTarget

```c
static inline AiTarget *setSelectedTarget(AiController *controller, AiTarget *target);
```

Stores a target in the controller and returns it.

Parameters:

- `controller`: AI controller to change.
- `target`: Target to store.

Returns: The target.

### Target_UpdateTargetSelection

```c
s32 Target_UpdateTargetSelection(void *object);
```

Drops a dead, stunned or same team target, then keeps, picks the preferred or the nearest target and copies its position.

Behavior:

- A computer player drops a target that is dead, stunned or on its own team, and then keeps or picks the best one.

Parameters:

- `object`: AI controller whose target is updated.

Returns: The result flag of the update.

### Target_IsPreferredTargetAccepted

```c
s32 Target_IsPreferredTargetAccepted(AiController *controller);
```

Reports whether the preferred target is one of the accepted candidates.

Behavior:

- A nonzero result means the computer player may attack its favorite target.

Parameters:

- `controller`: AI controller with the candidates.

Returns: 1 when accepted, otherwise 0.

### Target_CountAcceptedTargets

```c
s32 Target_CountAcceptedTargets(AiController *controller);
```

Counts the candidate slots that hold an accepted target.

Behavior:

- The caller learns how many targets the computer player may attack.

Parameters:

- `controller`: AI controller with the candidates.

Returns: The number of accepted targets.

### Target_FindNearestFlaggedTarget

```c
s32 Target_FindNearestFlaggedTarget(AiController *controller);
```

Returns the index of the nearest accepted candidate whose flags allow targeting.

Behavior:

- The caller gets the closest target the computer player is allowed to attack.

Parameters:

- `controller`: AI controller with the candidates.

Returns: The candidate index, or -1 when none.

### Nav_SelectPlayerState

```c
s32 Nav_SelectPlayerState(AiController *controller);
```

Chooses the next behavior state from the player's health, ammo, markers and target.

Behavior:

- A computer player picks what to do next, such as attack, grab pickups or seek a marker, from its health, ammo and target.

Parameters:

- `controller`: AI controller whose behavior state is set.

Returns: Always 1.

### Nav_SelectAvailableWeapon

```c
void Nav_SelectAvailableWeapon(WeaponSelectBrain *brain, s32 *ammo);
```

Selects a weapon for a computer player from the ammo group slots that have ammo, by difficulty.

Behavior:

- A computer player equips a weapon it has ammo for, and the difficulty setting shapes the choice.

Parameters:

- `brain`: Weapon select brain whose player's weapon is set.
- `ammo`: Ammo group slot table of the character.

### Nav_SelectWeaponFromFirstAmmoGroup

```c
int Nav_SelectWeaponFromFirstAmmoGroup(void *controller);
```

Selects a weapon from the character's first ammo group.

Behavior:

- The computer player equips a weapon from its character's first ammo group.

Parameters:

- `controller`: Weapon select brain.

Returns: Always 1.

### Nav_SelectWeaponFromSecondAmmoGroup

```c
int Nav_SelectWeaponFromSecondAmmoGroup(void *controller);
```

Selects a weapon from the character's second ammo group.

Behavior:

- The computer player equips a weapon from its character's second ammo group.

Parameters:

- `controller`: Weapon select brain.

Returns: Always 1.

### Nav_SelectWeaponFromThirdAmmoGroup

```c
int Nav_SelectWeaponFromThirdAmmoGroup(void *controller);
```

Selects a weapon from the character's third ammo group.

Behavior:

- The computer player equips a weapon from its character's third ammo group.

Parameters:

- `controller`: Weapon select brain.

Returns: Always 1.

### Nav_SelectSecondAmmoGroupVariantOne

```c
int Nav_SelectSecondAmmoGroupVariantOne(void *controller);
```

Selects a weapon from the character's second ammo group.

Behavior:

- The computer player equips a weapon from its character's second ammo group, using the first selection order.

Parameters:

- `controller`: Weapon select brain.

Returns: Always 1.

### Nav_SelectSecondAmmoGroupVariantTwo

```c
int Nav_SelectSecondAmmoGroupVariantTwo(void *controller);
```

Selects a weapon from the character's second ammo group.

Behavior:

- The computer player equips a weapon from its character's second ammo group, using the second selection order.

Parameters:

- `controller`: Weapon select brain.

Returns: Always 1.

### Nav_RequestRandomArmedWeapon

```c
void Nav_RequestRandomArmedWeapon(void *brain);
```

With a one in five chance picks a random armed weapon below 16 and clears the action delay when it differs.

Behavior:

- Now and then a computer player swaps to a random weapon it has ammo for, which varies its play.

Parameters:

- `brain`: AI controller whose player's weapon is set.

### Nav_CheckCloseAttackRoute

```c
s32 Nav_CheckCloseAttackRoute(Brain *brain);
```

Updates the close attack when the target is in line of sight or the destination node is within 100.

Behavior:

- A close attack bot keeps attacking while its target is visible or its route end is near. A nonzero result means it did.

Parameters:

- `brain`: AI brain with the target and destination.

Returns: Always 1.

### Nav_UpdatePursuitStrafe

```c
void Nav_UpdatePursuitStrafe(Player *actor);
```

Runs the behavior handler, tracks line of sight and the target's route and switches behavior states for a pursuit with strafing.

Behavior:

- A computer player chases its target while strafing, and changes behavior when sight or the route changes.

Parameters:

- `actor`: Player whose brain pursues its target.

### Nav_UpdateRangedCombat

```c
void Nav_UpdateRangedCombat(CloseAttackActor *actor);
```

Runs the behavior handler, tracks line of sight, distance and the target's route and switches behavior states or fires during ranged combat.

Behavior:

- A computer player fights from a distance, firing when it has a shot and changing behavior as sight and range change.

Parameters:

- `actor`: Actor whose brain fights at range.

### Nav_UpdateCloseCombat

```c
void Nav_UpdateCloseCombat(CloseAttackActor *actor);
```

Runs the behavior handler, tracks line of sight, distance and the target's route and switches behavior states or attacks during close combat.

Behavior:

- A computer player fights up close, attacking when in reach and changing behavior as sight and range change.

Parameters:

- `actor`: Actor whose brain fights at close range.

### Nav_UpdateVisiblePursuit

```c
void Nav_UpdateVisiblePursuit(Self *actor);
```

Runs the behavior handler and pursues a visible target by line of sight and its route, switching behavior states.

Behavior:

- A computer player follows a target it can see along its route, and changes behavior when the target is lost.

Parameters:

- `actor`: Actor whose brain pursues its target.

### Nav_InitPursuitStrafe

```c
void Nav_InitPursuitStrafe(void *closeAttackActor);
```

Resets the brain's behavior state and rolls a random timer and strafe pattern for a pursuit.

Behavior:

- A new pursuit starts with a random timer and strafe pattern, so each chase moves a little differently.

Parameters:

- `closeAttackActor`: Actor whose brain is reset.

### Nav_InitRangedCombat

```c
void Nav_InitRangedCombat(CloseAttackActor *actor);
```

Resets the brain's behavior state and rolls a timer, pattern and distance for ranged combat.

Behavior:

- Ranged combat starts with a random timer, pattern and distance, so each fight plays out a little differently.

Parameters:

- `actor`: Actor whose brain is reset.

### Nav_InitCloseCombat

```c
void Nav_InitCloseCombat(CloseAttackActor *actor);
```

Rolls a timer, pattern and distance and resets the behavior state for close combat.

Behavior:

- Close combat starts with a random timer, pattern and distance, so each fight plays out a little differently.

Parameters:

- `actor`: Actor whose brain is reset.

### Nav_InitVisiblePursuit

```c
void Nav_InitVisiblePursuit(CloseAttackActor *actor);
```

Resets the brain's behavior state and rolls a random timer and pattern for a visible pursuit.

Behavior:

- A new pursuit of a visible target starts with a random timer and pattern.

Parameters:

- `actor`: Actor whose brain is reset.

### Nav_SelectFarthestReachableNeighbor

```c
void Nav_SelectFarthestReachableNeighbor(AiController *object);
```

Chooses the farthest neighbor of the current node, reached by link kinds 1, 2 or 7, from the actor that this state follows.

Behavior:

- The computer player picks the neighbor node that lies farthest from the one it follows, to move away from it.

Parameters:

- `object`: AI controller whose destination is set.

### Nav_InitCombatTargetApproach

```c
void Nav_InitCombatTargetApproach(void *actor);
```

Resets the brain's handler index, behavior state and reset flag for approaching a combat target.

Behavior:

- The computer player starts its approach to a combat target from a clean behavior state.

Parameters:

- `actor`: Level actor whose controller owns the brain.

### Nav_ApproachCombatTargetAlongRoute

```c
void Nav_ApproachCombatTargetAlongRoute(CloseAttackActor *actor);
```

Follows the target's route node, steering along the route, or runs only the handler without a target.

Behavior:

- The computer player walks along the node route toward its target, and stays put when it has no target.

Parameters:

- `actor`: Actor whose brain approaches its target.

### Nav_InitRetreatMovement

```c
void Nav_InitRetreatMovement(LevelActor *actor);
```

Resets the brain's behavior state and sets its reset word and destination for a retreat.

Behavior:

- The computer player starts a retreat from a clean behavior state with a destination to run to.

Parameters:

- `actor`: Level actor whose controller owns the brain.

### Nav_UpdateRetreatMovement

```c
void Nav_UpdateRetreatMovement(void *actorObject);
```

Picks the farthest reachable neighbor as the retreat destination and steers there, changing state when none is found or the target is far enough.

Behavior:

- A retreating computer player runs to the farthest node it can reach and changes behavior when it is far enough away or cornered.

Parameters:

- `actorObject`: Actor whose brain retreats.

### Nav_InitNearbyUnrestrictedGoal

```c
void Nav_InitNearbyUnrestrictedGoal(LevelActor *actor);
```

Resets the brain's destination and behavior state for a nearby goal search.

Behavior:

- A search for any goal close by starts with a cleared destination and behavior state.

Parameters:

- `actor`: Level actor whose controller owns the brain.

### Nav_SeekNearbyUnrestrictedGoal

```c
void Nav_SeekNearbyUnrestrictedGoal(Shared_Actor *actor);
```

Adds the nodes within the distance limit as goals, searches a route and steers along it.

Behavior:

- The computer player heads for any goal node within range and steers along the route it finds.

Parameters:

- `actor`: Actor whose controller seeks the goal.

### Nav_InitUnclaimedMarkerSearch

```c
void Nav_InitUnclaimedMarkerSearch(void *actor);
```

Resets the brain's handler index, behavior state and reset flag for the marker search.

Behavior:

- A marker search starts from a clean behavior state.

Parameters:

- `actor`: Level actor whose controller owns the brain.

### Nav_SeekUnclaimedMarker

```c
void Nav_SeekUnclaimedMarker(void *actorStorage);
```

Seeks an unclaimed marker: switches state when it is held, otherwise runs the handler and steers toward it.

Behavior:

- The computer player walks to a marker nobody holds, and changes behavior once someone takes it.

Parameters:

- `actorStorage`: Level actor whose controller seeks the marker.

### Nav_InitCarrierRoute

```c
void Nav_InitCarrierRoute(AiTarget *aiTarget);
```

Resets the brain's state and behavior state for following the marker carrier.

Behavior:

- Following a marker carrier starts from a clean behavior state.

Parameters:

- `aiTarget`: Target whose controller is reset.

### Nav_FollowMarkerCarrierRoute

```c
void Nav_FollowMarkerCarrierRoute(AiTarget *aiTarget);
```

Follows the marker carrier's route while this player carries it, otherwise returns to state 2.

Behavior:

- A computer player escorts its marker carrier along the carrier's route, and stops escorting once it carries the marker itself.

Parameters:

- `aiTarget`: Target whose controller follows the route.

### Nav_UpdateObjectArrivalChase

```c
void Nav_UpdateObjectArrivalChase(RouteChaseActor *actor);
```

Chases an object by its goal node, steering along the route until it arrives and then following the object.

Behavior:

- A computer player runs to an object's node by the route and then stays with the object.

Parameters:

- `actor`: Route chase actor whose bot chases the object.

### Nav_ResetObjectArrivalChase

```c
void Nav_ResetObjectArrivalChase(void *actor);
```

Clears the bot's target, arrival flag and close attack state and resets its behavior state.

Behavior:

- The computer player forgets its target and its arrival, so the chase starts over.

Parameters:

- `actor`: Level actor whose controller owns the bot.

### Nav_InitTimedJumpRoute

```c
void Nav_InitTimedJumpRoute(LevelActor *actor);
```

Resets the brain's handler index, behavior state and jump timer.

Behavior:

- A route that jumps on a timer starts from a clean behavior state with the jump timer cleared.

Parameters:

- `actor`: Level actor whose controller owns the brain.

### Nav_UpdateTransientJumpRoute

```c
void Nav_UpdateTransientJumpRoute(LevelActor *actor);
```

Runs the handler, counts down the jump timer and jumps when it expires unless the player is airborne or in state 15.

Behavior:

- The computer player jumps when its jump timer runs out, unless it is already in the air.

Parameters:

- `actor`: Level actor whose controller owns the brain.

### Nav_SelectFlaggedRoamingGoal

```c
void Nav_SelectFlaggedRoamingGoal(void *controller);
```

Picks a random node with flag 0x800 as the roaming goal and searches a route to it.

Behavior:

- The computer player picks a random flagged node to wander to and gets a route there.

Parameters:

- `controller`: AI controller whose roaming goal is set.

### Nav_UpdateRoamingWithJumps

```c
void Nav_UpdateRoamingWithJumps(Shared_Actor *actorContext);
```

Chooses a new roaming goal when the current one is reached, jumps on a random timer, then runs the behavior handler and steering.

Behavior:

- A wandering computer player picks a new goal on arrival and jumps now and then along the way.

Parameters:

- `actorContext`: Actor whose controller roams.

### Nav_InitRoamingWithJumps

```c
void Nav_InitRoamingWithJumps(Shared_Actor *actorStorage);
```

Resets the handler index and chooses the first roaming goal.

Behavior:

- Wandering starts with a first random goal.

Parameters:

- `actorStorage`: Actor whose controller roams.

### Nav_ChooseNewRoamingGoal

```c
void Nav_ChooseNewRoamingGoal(void *controller);
```

Chooses a new random roaming goal node that differs from the current one, with up to ten tries.

Behavior:

- The computer player picks a random node as its next wandering goal, never the one it already has.

Parameters:

- `controller`: AI controller whose roaming goal is set.

---

## Related

- Uses: [farthest](../../Include/Ai/Nav/farthest.md), [roam](../../Include/Ai/Nav/roam.md), [searchnode](../../Include/Ai/Nav/searchnode.md), [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [shared_pickupgoalnode](../../Include/Ai/shared_pickupgoalnode.md), [gameplay_reaction_rules](../../Include/Common/gameplay_reaction_rules.md), [output](../../Include/Common/output.md), [player_sequence_state](../../Include/Common/player_sequence_state.md), [weaponselect](../../Include/Game/weaponselect.md), [doublebits](../../Include/Math/doublebits.md), [rangenode](../../Include/Render/rangenode.md), [defs](../Engine/defs.md), [events](../Engine/events.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
