<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player.md) | [Up](../../../Home.md) | [Next](reselect.md)

# portal

Source: `Source/Ai/Nav/portal.c`

## Data

None.

## Functions

### Portal_DispatchActorBehavior

```c
void Portal_DispatchActorBehavior(void *controller);
```

Pointer hazard: selectedAction and gear index the dispatch and config tables unchecked.

Runs the attack pacing that matches the computer player's character and weapon gear, then applies the fire input.

Behavior:

- Returns while the player's cooldown is positive. Looks up g_actorBehaviorDispatchModes by selectedAction * 2 + gear - 1: 0 to 3 timed burst, 4 held burst, 5 alternating bursts, 6 meter gated burst, 7 counted effect action, 8 one frame of fire; 9 or more returns. Timed and held bursts receive the half of the g_actorBehaviorActionConfigs record chosen by gear. While actionFlagFrames is positive it sets 0x4000 in actionFlags and inputFlags and decrements the count.

Parameters:

- `controller`: AI controller, NULL does nothing. Its player MUST be valid; a target is needed by the burst updates.

### Portal_UpdateAlternatingActionBursts

```c
void Portal_UpdateAlternatingActionBursts(AiController *controller, AiConfig *aiConfig);
```

Original bug: The signed angle has only an upper bound, so any negative angle passes the aim test.

Pointer hazard: controller->target is dereferenced without a NULL check.

Paces attacks between a primary rhythm and an occasional alternate rhythm, requesting fire when aimed closely enough.

Behavior:

- A positive alternateCountdown ticks down; at 0 a random roll either starts the alternate phase (countdown -1, new alternate delay and duration) or rerolls the countdown. In the alternate phase actionDuration ticks down with actionFlagFrames held at 1, and on reaching 0 the primary timings and countdown are rerolled. A positive actionDelay then ticks down. Otherwise, if the signed angle to the target is not above the alternate or primary limit, fireRequested is set and the next delay loaded.

Parameters:

- `controller`: Controller to update. controller, its target and the target's player MUST be valid.
- `aiConfig`: Full action configuration record.

### Portal_UpdateCountedEffectAction

```c
void Portal_UpdateCountedEffectAction(Brain *controller, AiConfig *config);
```

Pointer hazard: controller->target is dereferenced without a NULL check.

Waits until enough of the player's type 1007 or 1054 effects exist, then triggers them when they reach the target.

Behavior:

- While `actionDelay` is positive it rerolls `actionDuration` from the primary wait values and decrements it. At 0 it counts the effects (a count of 3 lowers `actionDuration` to 3); below `actionDuration` it sets `waitingFlag` and returns, else it sets `actionDelay` to -1 and rolls the alternate wait. Afterwards `actionDuration` ticks down and is forced to 0 when the mean effect position, at the target's height, is within g_alternatingActionTargetRange (squared) of the target. At 0 it sets actionFlagFrames to 1 and calls Portal_InitializeRandomActionSettings.

Parameters:

- `controller`: Controller of the computer player; its player and target MUST be set.
- `config`: Action configuration record giving the two wait bases and spreads.

### Portal_UpdateMeterGatedActionBurst

```c
void Portal_UpdateMeterGatedActionBurst(void *object, void *settings);
```

Original bug: The signed angle has only an upper bound, so any negative angle passes the aim test.

Pointer hazard: controller->target is dereferenced without a NULL check while actionDelay is 0.

Arms a fire press when another owner's effect is close, and paces aimed bursts.

Behavior:

- A positive alternateCountdown ticks down. At 0, when the squared distance to the nearest foreign effect is under g_meterActionEffectDistanceLimit, a roll above meterThreshold sets actionFlagFrames from the alternate duration, and the countdown is rerolled from the meter cooldown plus actionFlagFrames. A positive actionDelay then ticks down. Delay -1 holds fireRequested and counts actionDuration down; delay 0 starts the burst once the signed target angle is not above Portal_GetEngagementDistance. When the duration reaches 0 it clears fireRequested and rerolls the timings.

Parameters:

- `object`: AI controller, NULL does nothing.
- `settings`: Full action configuration record.

### Portal_LoadCollisionTable

```c
void Portal_LoadCollisionTable(void *resourcePack);
```

Pointer hazard: Each section is read as a full 28 byte record with no size or presence check.

Loads the attack pacing configuration table from a resource pack.

Behavior:

- Despite the name, copies 44 pack sections of 28 bytes each, as 22 pairs, into g_actorBehaviorActionConfigs.

Parameters:

- `resourcePack`: Pack whose sections 0 to 43 hold the records.

### Portal_UpdateTimedActionBurst

```c
void Portal_UpdateTimedActionBurst(void *controller, void *settings);
```

Original bug: The signed angle has only an upper bound, so any negative angle passes the aim test.

Pointer hazard: The controller's target is dereferenced without a NULL check while actionDelay is 0.

Fires in bursts of a randomized duration, separated by a randomized delay and started only when aimed.

Behavior:

- Calls Portal_UpdateRandomActionPulse, then a positive actionDelay ticks down. At delay 0 it returns while the signed target angle exceeds Portal_GetEngagementDistance, else sets fireRequested and delay -1. At delay -1 it sets fireRequested and counts actionDuration down. When the duration is 0 it clears fireRequested and calls Portal_InitializeRandomActionSettings.

Parameters:

- `controller`: AI controller, NULL does nothing.
- `settings`: Action configuration half for the current gear.

### Portal_UpdateHeldActionBurst

```c
void Portal_UpdateHeldActionBurst(void *controller, void *settings);
```

Pointer hazard: The controller's target is dereferenced without a NULL check once the duration is 0.

Holds fire for a randomized duration and keeps holding afterwards while the target angle exceeds the limit.

Behavior:

- Calls Portal_UpdateRandomActionPulse, then a positive actionDelay ticks down. At delay 0 it sets fireRequested and counts actionDuration down. Once the duration is 0 it sets actionDelay to -1; while the signed target angle is above Portal_GetEngagementDistance fireRequested stays set, otherwise it is cleared and Portal_InitializeRandomActionSettings rerolls the timings.

Parameters:

- `controller`: AI controller, NULL does nothing.
- `settings`: Action configuration half for the current gear.

### Portal_UpdateRandomActionPulse

```c
void Portal_UpdateRandomActionPulse(void *controller, void *settings);
```

Occasionally injects a one-frame fire press with fresh timings between bursts.

Behavior:

- A nonzero alternateCountdown is decremented. At 0, only when fireRequested is 0 and actionFlagFrames is not positive, a random roll above pulseChancePercent sets actionFlagFrames to 1 and calls Portal_InitializeRandomActionSettings; the countdown is then rerolled from its base and spread.

Parameters:

- `controller`: AI controller to update. controller MUST NOT be NULL.
- `settings`: Action configuration giving the pulse value and countdown base and spread.

Note: The pulse happens when the roll exceeds pulseChancePercent, so a higher value makes it less likely.

### Portal_InitializeRandomActionSettings

```c
void Portal_InitializeRandomActionSettings(void *object, void *settings);
```

Rolls the timings of the next attack burst.

Behavior:

- Sets actionDelay and actionDuration to the primary base plus a random share of the primary spread. When pulseChancePercent is exactly 100 it also sets actionFlagFrames to 1.

Parameters:

- `object`: AI controller to update. object MUST NOT be NULL.
- `settings`: Action configuration.

### Portal_GetEngagementDistance

```c
f32 Portal_GetEngagementDistance(AiController *controller);
```

Gives the aim angle limit used to start a burst, narrowed by the character's engagement value.

Behavior:

- Returns (g_portalEngagementBase minus Scaled_GetDifficultyEngagementAdjustment) times g_portalEngagementScale. Callers compare it with a signed heading angle in radians, not with a distance.

Parameters:

- `controller`: Controller whose character and difficulty are read.

Returns: The angle limit in radians.

### Portal_LinkNavigationObjects

```c
void Portal_LinkNavigationObjects(Shared_Arg0 *graph);
```

Binds navigation points that stand for a world object to the nearest matching actor.

Behavior:

- For each search node whose point has flag 1 and object id other than 1619, scans g_world actors: id 1614 matches actors with that object id, other ids match the model id of actors of type 1603 or 1604. The nearest match closer than g_navigationObjectLinkDistanceLimits[2] is stored in the node; otherwise the link is cleared and point flag 1 is removed.

Parameters:

- `graph`: Navigation graph with its search nodes and point table.

### Portal_AssignPlatformEndpoints

```c
void Portal_AssignPlatformEndpoints(CNavData *graph);
```

Pointer hazard: The local platform list holds 30 entries and the count is not limited.

Binds each platform point of the graph to the nearest platform actor and the nearest stop on it.

Behavior:

- Collects actors with id 1602 from g_navigationPlatformActors. For each node whose point has flag 0x200 it measures every route point of mode 4 platforms, or the base and top (height, plus radius along heading when radial) of others, and stores the closest platform and position in the node. With no candidate it stores a NULL platform and clears flag 0x200.

Parameters:

- `graph`: Navigation graph whose nodes are updated.

### navigationBlocked

```c
static __inline__ s32 navigationBlocked(Player *actor, CNavData *graph, s32 index);
```

Trial moves an actor to a navigation point to see whether the move collides.

Behavior:

- Raises the point by 61.44, picks a collision query from the actor's flags, moves it with Unicol_MoveActorWithCollision, then restores the first 80 bytes of the actor.

Parameters:

- `actor`: Actor to move and restore.
- `graph`: Navigation graph holding the points.
- `index`: Destination point index.

Returns: The number of collisions reported, 0 when there were none or the actor did not move.

### navigationNeighbours

```c
static __inline__ s32 navigationNeighbours(CNavData *graph, s32 current, s32 *targets, s32 *portals);
```

Pointer hazard: The output arrays are not bounded.

Lists the points that share a link with a point, ignoring link direction and kind.

Behavior:

- Scans all links and records the other end and the link index for each end that equals current.

Parameters:

- `graph`: Navigation graph holding the links.
- `current`: Point whose neighbors are wanted.
- `targets`: Receives the neighbor point indices.
- `portals`: Receives the matching link indices.

Returns: The number of entries written.

### Portal_UpdateActorCurrentNode

```c
void Portal_UpdateActorCurrentNode(CNavData *graph, Player *actor);
```

Pointer hazard: The current point is not checked against -1 and the 64 entry neighbor arrays are not bounded.

Keeps the controller's current navigation point in step with where the player is.

Behavior:

- For a computer player with a queued point that is in a motion state, pose 15 or movement flag 0x2000, it takes queue[0] when nearer and less than 307.2 vertically, then returns; a motion state while inactive instead clears queue[0]. Otherwise it picks a nearer linked point whose trial move has no collision. Points reached by link kinds 3, 10 or 5, or with flag 0x20 outside flag 0x1000, take priority when vertically closer. Points with attributes 0x300000 need flag 0x1000 or 0x2000. previous is saved when current changes.

Parameters:

- `graph`: Navigation graph holding the points and links.
- `actor`: Player whose controller is updated. actor and its controller MUST be valid.

### Portal_CollectDirectedNeighbors

```c
s32 Portal_CollectDirectedNeighbors(CNavData *graph, s32 nodeKey, s32 preferredNodeKey, s32 *neighborsOut, s32 reverseDirection);
```

Pointer hazard: neighborsOut is not bounded.

Lists the points one link away in a travel direction, nearest to a preferred point first.

Behavior:

- Forward lists the second end of links starting at nodeKey (not kind 6) and the first end of links of kind 1, 4 or 7 ending there. Reverse lists the first end of all links ending at nodeKey and the second end of kind 1, 4 or 7 links starting there, and adds preferredNodeKey again when a link leads to it and its point has flag 2. With a preferred point the list is sorted by squared distance to it.

Parameters:

- `graph`: Navigation graph holding the points and links.
- `nodeKey`: Point whose neighbors are wanted.
- `preferredNodeKey`: Point to sort toward, or -1 to keep table order.
- `neighborsOut`: Receives the neighbor point indices.
- `reverseDirection`: Nonzero to collect in the reverse direction.

Returns: The number of entries written.

### Portal_SearchRelatedGoalPath

```c
s32 Portal_SearchRelatedGoalPath(CNavData *obj, s32 key, s32 requested, void *owner);
```

Original bug: result is not cleared first, so a failed search returns the value of an earlier one.

Pointer hazard: A key with no search node passes NULL to Portal_SearchPath.

Searches for a path from a point to any point related to the requested one.

Behavior:

- Resets all search nodes and the goal list, weighs pickup goals for owner, adds requested as a goal, then every point marked related to it in graph->links without attributes 0x04300000; when there is none, every related point without flag 0x400. Runs Portal_SearchPath from key and copies graph->result to selected.

Parameters:

- `obj`: Navigation graph to search.
- `key`: Start point index.
- `requested`: Point whose related points become goals.
- `owner`: Controller passed to Nav_SetPickupGoalWeights.

Returns: graph->result.

### navigationNeighbors

```c
static __inline__ s32 navigationNeighbors(CNavData *graph, s32 key, s32 *out, s32 *edges);
```

Pointer hazard: The output arrays are not bounded.

Lists the points that share a link with a point, ignoring link direction and kind.

Behavior:

- Scans all links and records the other end and the link index for each end that equals key.

Parameters:

- `graph`: Navigation graph holding the links.
- `key`: Point whose neighbors are wanted.
- `out`: Receives the neighbor point indices.
- `edges`: Receives the matching link indices.

Returns: The number of entries written.

### Portal_FindPortalRoute

```c
s32 Portal_FindPortalRoute(CNavData *graph, s32 startNode, u8 portalKind, s32 maxDepth);
```

Original bug: A later neighbor's result replaces an earlier one without a distance comparison, so a farther point can win.

Pointer hazard: The 64 entry neighbor arrays are not bounded.

Looks for a nearby point that starts a link of the wanted kind.

Behavior:

- Returns startNode when a link of portalKind starts at it. Otherwise it runs Portal_SearchPortalRoute from each linked neighbor with depth maxDepth - 1 and the squared step distance, and keeps the last result that is not -1.

Parameters:

- `graph`: Navigation graph to search.
- `startNode`: Start point index.
- `portalKind`: Link kind wanted.
- `maxDepth`: Search depth.

Returns: The point found, or -1.

### Portal_SearchPortalRoute

```c
s32 Portal_SearchPortalRoute(CNavData *graph, s32 previousNode, s32 currentNode, u8 portalKind, s32 remainingDepth, f32 *routeDistance, f32 distanceLimit);
```

Original bug: The neighbors expanded are those of previousNode, not currentNode, so the visited chain is not a link path.

Pointer hazard: The 64 entry neighbor arrays are not bounded.

Depth limited recursive search for a point that starts a link of the wanted kind.

Behavior:

- Returns currentNode when a link of portalKind starts there, or -1 at depth 0. Otherwise it expands the neighbors of previousNode, adding squared distances, recurses while under distanceLimit and keeps the shortest result, writing its length to routeDistance when under the limit.

Parameters:

- `graph`: Navigation graph to search.
- `previousNode`: Point whose neighbors are expanded.
- `currentNode`: Point tested for the link.
- `portalKind`: Link kind wanted.
- `remainingDepth`: Recursion levels left.
- `routeDistance`: Summed squared length so far, updated on success.
- `distanceLimit`: Upper bound on the summed length.

Returns: The point found, or -1.

### Portal_EstimateGoalDistance

```c
f32 Portal_EstimateGoalDistance(CNavData *graph, NavigationSearchNode *node);
```

Pointer hazard: The 64 entry neighbor arrays are not bounded.

Gives the search heuristic of a node: the straight-line distance to the closest goal.

Behavior:

- Takes the minimum distance from the node's point to every goal list entry, then also from the far end of each kind 9 link starting at the node.

Parameters:

- `graph`: Navigation graph holding the points, links and goal list.
- `node`: Search node to estimate from.

Returns: The smallest distance, or g_portalEstimateEmptyDistance when the goal list is empty.

### navHasOpenNode

```c
static inline s32 navHasOpenNode(CNavData *graph, s32 status);
```

Tests whether the search still has a node in a given open state.

Behavior:

- Walks the search node list comparing the open field.

Parameters:

- `graph`: Navigation graph to scan.
- `status`: Value of open to look for.

Returns: 1 when a node matches, otherwise 0.

### navFindNode

```c
static inline NavigationSearchNode *navFindNode(CNavData *graph, s32 key);
```

Looks up the search node of a navigation point.

Behavior:

- Walks the search node list comparing keys.

Parameters:

- `graph`: Navigation graph to scan.
- `key`: Point index.

Returns: The first matching node, or NULL.

### Portal_SearchPath

```c
void Portal_SearchPath(CNavData *graph, NavigationSearchNode *start);
```

Pointer hazard: A neighbor without a search node is dereferenced as NULL.

Runs an A* search from a node to the first reachable goal node.

Behavior:

- Repeatedly closes the open node (open 1 to 2) with the lowest total; a goal node's key is written to graph->result. Links of kind 1, 4 and 7 run both ways, others only from first to second; kinds 10 and 11 are skipped and kind 9 has zero length. A step costs the length plus the neighbor's extra, plus g_portalFlaggedNodeCost for point flag 0x400, at least 0. Cheaper routes reopen nodes.

Parameters:

- `graph`: Navigation graph with prepared search nodes and goals.
- `start`: Start node. MUST NOT be NULL.

Note: When no goal is reached graph->result is left unchanged.

### isTwoWay

```c
static inline int isTwoWay(Link *link);
```

Tests whether a link may be travelled in both directions.

Behavior:

- Matches link->type against 1, 4 and 7.

Parameters:

- `link`: Link to test.

Returns: 1 for those types, otherwise 0.

### Portal_PointRecordAt

```c
static inline void *Portal_PointRecordAt(s32 *table, s32 index);
```

Addresses a record in a table that carries its own stride.

Behavior:

- Returns table + 8 + index * table[0].

Parameters:

- `table`: Table whose first word is the record stride, followed by 4 more header bytes.
- `index`: Record index, not range checked.

Returns: Pointer to the record.

### Portal_GetGraphPoint

```c
void *Portal_GetGraphPoint(void *table, int index);
```

Pointer hazard: index is not range checked.

Gives a navigation point by index.

Behavior:

- Reads the point table pointer from the first word of table and calls Portal_PointRecordAt.

Parameters:

- `table`: Navigation graph, whose first word is the point table.
- `index`: Point index.

Returns: Pointer to the point record.

### Portal_GetStridedTableEntry

```c
void *Portal_GetStridedTableEntry(struct CNavData_t *object, int index);
```

Pointer hazard: index is not range checked.

Gives a navigation link by index.

Behavior:

- Returns the record at index in object->m_pusNavLinks, using the table's stride.

Parameters:

- `object`: Navigation graph.
- `index`: Link index.

Returns: Pointer to the link record.

### Portal_IsReversibleLink

```c
s32 Portal_IsReversibleLink(Link *link);
```

Tests whether a link may be travelled in both directions.

Behavior:

- Matches link->type against 1, 4 and 7.

Parameters:

- `link`: Link to test. link MUST NOT be NULL.

Returns: 1 for those types, otherwise 0.

### Portal_InitSearchNode

```c
void Portal_InitSearchNode(void *searchNode, s32 nodeKey);
```

Prepares the search node of one navigation point when the level is set up.

Behavior:

- Sets the key, initial value, state -1 and clears the list links, object, platform and endpoint. From the point in g_navigationGraph: flag 2 sets wait to g_portalNodeWaitAndHeightOffset, flag 0x40 sets ticks and flag 0x80 sets delay to a random 5 to 9; ticks and delay are otherwise 0.

Parameters:

- `searchNode`: Node storage to initialize.
- `nodeKey`: Index of the navigation point.

Note: wait is written only for points with flag 2.

### Portal_FindNearestPointIndex

```c
s32 Portal_FindNearestPointIndex(struct CNavData_t *pointSet, void *point);
```

Finds the navigation point closest to a world position.

Behavior:

- Compares squared 3D distances over all points; the first of equal points wins.

Parameters:

- `pointSet`: Navigation graph holding the points.
- `point`: Position as a vector.

Returns: The point index, or -1 when the graph has no points.

### Portal_FindLinkIndex

```c
int Portal_FindLinkIndex(CNavData *graph, int from, int to);
```

Finds the link that leads from one point to another.

Behavior:

- Returns the first link stored as from to to, or stored reversed with type 1, 4, 7 or 6.

Parameters:

- `graph`: Navigation graph holding the links.
- `from`: Start point index.
- `to`: End point index.

Returns: The link index, or -1 when none matches.

### Portal_CollectIncidentLinks

```c
s32 Portal_CollectIncidentLinks(CNavData *list, s32 value, s32 *partners, s32 *indices);
```

Pointer hazard: The output arrays are not bounded.

Lists every link touching a point, with the point at its other end.

Behavior:

- Scans links in table order, ignoring direction and kind, and writes the partner and link index for each end equal to value.

Parameters:

- `list`: Navigation graph holding the links.
- `value`: Point index.
- `partners`: Receives the partner point indices.
- `indices`: Receives the link indices.

Returns: The number of entries written.

### Portal_IsNodeMovementBlocked

```c
s32 Portal_IsNodeMovementBlocked(s32 **nodeStorage, void *instance, s32 nodeKey);
```

Trial moves an actor to a navigation point and reports whether the move returned no collisions.

Behavior:

- Raises the point by 61.44, picks a collision query from the actor's flags, calls Unicol_MoveActorWithCollision and then restores the actor's instance header.

Parameters:

- `nodeStorage`: Address of the point table pointer, such as a navigation graph.
- `instance`: Actor to move and restore.
- `nodeKey`: Destination point index.

Returns: 1 when the move result is 0 (no collision or no movement), otherwise 0.

Note: The result is the opposite of what the name says: collisions give 0.

### Portal_FindSearchNode

```c
void *Portal_FindSearchNode(char *object, s32 current);
```

Looks up the search node of a navigation point.

Behavior:

- Walks the graph's search node list comparing keys.

Parameters:

- `object`: Navigation graph.
- `current`: Point index.

Returns: The first matching node, or NULL.

### Portal_ResetSearchState

```c
void Portal_ResetSearchState(struct CNavData_t *graph);
```

Discards the progress of the previous path search.

Behavior:

- For every search node sets value and state to -1 and zeroes extra, cost, estimate, total, open, goal and parent; sets graph->value and graph->selected to -1. graph->result and the goal list are not changed.

Parameters:

- `graph`: Navigation graph to reset. graph MUST NOT be NULL.

---

## Related

- Uses: [farthest](../../../Include/Ai/Nav/farthest.md), [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [integerstate2c](../../../Include/Common/integerstate2c.md), [listheader](../../../Include/Common/listheader.md), [Include/Render/movingai](../../../Include/Render/movingai.md), [particle_spawninterpolatedtrail](../../../Include/Render/particle_spawninterpolatedtrail.md), [rangenode](../../../Include/Render/rangenode.md), [Source/Engine/session](../../Engine/session.md)
- Used By: none
- Related Blobs: none
