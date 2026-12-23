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

Dispatches the actor's current action mode through its per type behavior table to the matching action burst update.

Behavior:

- Each call advances one computer actor's attack pacing, so the actor holds fire or fires in bursts according to its mode and action type.

Parameters:

- `controller`: Behavior state whose first field is the actor, ignored when null.

### Portal_UpdateAlternatingActionBursts

```c
void Portal_UpdateAlternatingActionBursts(AiController *controller, AiConfig *aiConfig);
```

Counts down the alternating burst timers, rolls the next delay and duration, and requests fire when the target is within the angle limit.

Behavior:

- A computer player alternates between a primary and an alternate attack rhythm and fires only when its target sits inside the aim angle.

Parameters:

- `controller`: AI controller whose countdowns and fire request are updated.
- `aiConfig`: Action configuration with the delay, duration and countdown bases and spreads.

### Portal_UpdateCountedEffectAction

```c
void Portal_UpdateCountedEffectAction(CountedEffectActionState *controller, CountedEffectActionConfig *config);
```

Waits for the owner's effect count to reach its target, then counts down toward the target's range and starts the action.

Behavior:

- A computer player waits until enough of its effects exist, then closes on its target and fires once the effects reach it.

Parameters:

- `controller`: Counted effect action state with the phase countdown and timers.
- `config`: Action configuration with the wait bases and spreads.

### Portal_UpdateMeterGatedActionBurst

```c
void Portal_UpdateMeterGatedActionBurst(void *object, void *settings);
```

Rolls the meter chance when no foreign effect is near, then runs the action delay and requests fire when the target is within the engagement angle.

Behavior:

- A computer player starts a burst only after a random meter roll passes and fires once its target is inside the engagement angle.

Parameters:

- `object`: AI controller to update, ignored when null.
- `settings`: Action configuration with the meter threshold and cooldown values.

### Portal_LoadCollisionTable

```c
void Portal_LoadCollisionTable(void *resourcePack);
```

Copies 22 pairs of 28 byte collision queries from the resource pack into the actor behavior action config table.

Behavior:

- Level load fills the action configuration table that every computer player reads, so it must run before any actor behavior update.

Parameters:

- `resourcePack`: Resource pack whose sections hold the query records.

### Portal_UpdateTimedActionBurst

```c
void Portal_UpdateTimedActionBurst(void *controller, void *settings);
```

Runs the random action pulse, then counts down the delay and requests fire when the target is within the engagement angle.

Behavior:

- A computer player fires after a randomized delay for a randomized duration, but only while its target is inside the engagement angle.

Parameters:

- `controller`: AI controller to update, ignored when null.
- `settings`: Action configuration.

### Portal_UpdateHeldActionBurst

```c
void Portal_UpdateHeldActionBurst(void *controller, void *settings);
```

Runs the random action pulse, holds the fire request for the action duration and then renews the action settings.

Behavior:

- A computer player keeps its fire request held for the whole burst and rerolls the next burst once the duration ends.

Parameters:

- `controller`: AI controller to update, ignored when null.
- `settings`: Action configuration.

### Portal_UpdateRandomActionPulse

```c
void Portal_UpdateRandomActionPulse(void *controller, void *settings);
```

Counts down the pulse timer and, by the pulse chance, sets an action flag and rerolls the action settings.

Behavior:

- Now and then a computer player gets an extra action flag and fresh random timing, which makes its attacks vary.

Parameters:

- `controller`: AI controller whose pulse countdown is updated.
- `settings`: Action configuration with the pulse chance and countdown values.

### Portal_InitializeRandomActionSettings

```c
void Portal_InitializeRandomActionSettings(void *object, void *settings);
```

Rolls the action delay and duration from their bases and spreads and sets the action flag for a 100 percent pulse chance.

Behavior:

- After this call the controller has a new random attack delay and duration and raises its action flag.

Parameters:

- `object`: AI controller whose action timers are set.
- `settings`: Action configuration with the delay and duration values.

### Portal_GetEngagementDistance

```c
f32 Portal_GetEngagementDistance(AiController *controller);
```

Returns the scaled engagement distance from the difficulty adjustment.

Behavior:

- The distance a computer player treats as close enough to attack grows or shrinks with the difficulty setting.

Parameters:

- `controller`: AI controller whose difficulty adjustment is used.

Returns: The engagement distance.

### Portal_LinkNavigationObjects

```c
void Portal_LinkNavigationObjects(Shared_Arg0 *graph);
```

Links each search node flagged for an object to the nearest matching actor, or clears the link and flag when none is close enough.

Behavior:

- Navigation nodes tied to a world object follow that object, and a node whose object is gone stops being a goal.

Parameters:

- `graph`: Navigation graph whose search nodes are linked.

### Portal_AssignPlatformEndpoints

```c
void Portal_AssignPlatformEndpoints(CNavData *graph);
```

Gives every platform flagged search node the nearest moving platform and the nearest point on it, clearing the flag when none is found.

Behavior:

- Nodes marked as platform stops are bound to the nearest moving platform, so computer players can ride it between its endpoints.

Parameters:

- `graph`: Navigation graph whose search nodes are updated.

### navigationBlocked

```c
static __inline__ s32 navigationBlocked(Player *actor, CNavData *graph, s32 index);
```

Tests the collisions an actor would meet moving to a navigation point without committing the move.

Parameters:

- `actor`: Actor whose header is saved and restored around the trial move.
- `graph`: Navigation graph holding the points.
- `index`: Index of the point to move to.

Returns: The result of the trial move.

### navigationNeighbours

```c
static __inline__ s32 navigationNeighbours(CNavData *graph, s32 current, s32 *targets, s32 *portals);
```

Collects the points one portal away from a point, with the portal joining each.

Parameters:

- `graph`: Navigation graph holding the links.
- `current`: Point to find neighbors of.
- `targets`: Receives the neighbor point indices.
- `portals`: Receives the link indices.

Returns: The number of neighbors found.

### Portal_UpdateActorCurrentNode

```c
void Portal_UpdateActorCurrentNode(CNavData *graph, Player *actor);
```

Picks the controller's current point: follows a queued point when the actor may take it, otherwise the nearest reachable neighbor.

Behavior:

- A computer player always has a current navigation point, which is its queued point when reachable and the nearest reachable one otherwise.

Parameters:

- `graph`: Navigation graph holding the points and links.
- `actor`: Player whose controller current and previous points are updated.

### Portal_CollectDirectedNeighbors

```c
s32 Portal_CollectDirectedNeighbors(CNavData *graph, s32 nodeKey, s32 preferredNodeKey, s32 *neighborsOut, s32 reverseDirection);
```

Collects the neighbor nodes of a node in one link direction and sorts them by distance to the preferred node.

Behavior:

- The caller gets the nodes one link away in the chosen direction, nearest to the preferred node first.

Parameters:

- `graph`: Navigation graph holding the links.
- `nodeKey`: Node to find neighbors of.
- `preferredNodeKey`: Node to sort by distance to, or -1 for none.
- `neighborsOut`: Receives the neighbor node keys.
- `reverseDirection`: Nonzero to follow links in reverse.

Returns: The number of neighbors found.

### Portal_SearchRelatedGoalPath

```c
s32 Portal_SearchRelatedGoalPath(CNavData *obj, s32 key, s32 requested, void *owner);
```

Resets the search state, adds the goal nodes linked to the requested node and runs a path search from the key.

Behavior:

- The caller gets the end of the cheapest path from a node to any goal tied to the requested node, and the graph remembers the pick.

Parameters:

- `obj`: Navigation graph to search.
- `key`: Key of the start node.
- `requested`: Requested node whose linked nodes become goals.
- `owner`: Owner whose pickup goal weights are set.

Returns: The result node of the search.

### navigationNeighbors

```c
static __inline__ s32 navigationNeighbors(CNavData *graph, s32 key, s32 *out, s32 *edges);
```

Collects the nodes linked to a key, with the link index of each.

Parameters:

- `graph`: Navigation graph holding the links.
- `key`: Node to find neighbors of.
- `out`: Receives the neighbor node keys.
- `edges`: Receives the link indices.

Returns: The number of neighbors found.

### Portal_FindPortalRoute

```c
s32 Portal_FindPortalRoute(CNavData *graph, s32 startNode, u8 portalKind, s32 maxDepth);
```

Returns the start node when one of its own links has the portal kind, else the portal node reached by the nearest route within the depth.

Behavior:

- The caller learns which portal node a start node reaches within the allowed number of links, or that none is reachable.

Parameters:

- `graph`: Navigation graph to search.
- `startNode`: Node to start from.
- `portalKind`: Link kind to look for.
- `maxDepth`: Maximum number of links to follow.

Returns: The portal node found, or -1 when none.

### Portal_SearchPortalRoute

```c
s32 Portal_SearchPortalRoute(CNavData *graph, s32 previousNode, s32 currentNode, u8 portalKind, s32 remainingDepth, f32 *routeDistance, f32 distanceLimit);
```

Depth limited search from a node that returns the node with a link of the portal kind on the shortest route under the distance limit.

Behavior:

- The search follows links depth first and keeps the shortest route to a portal link of the requested kind.

Parameters:

- `graph`: Navigation graph to search.
- `previousNode`: Node the search entered from.
- `currentNode`: Node to search from.
- `portalKind`: Link kind to look for.
- `remainingDepth`: Remaining number of links to follow.
- `routeDistance`: Route length so far, updated with the length of the found route.
- `distanceLimit`: Distance limit for the route.

Returns: The portal node found, or -1 when none.

### Portal_EstimateGoalDistance

```c
f32 Portal_EstimateGoalDistance(CNavData *graph, NavigationSearchNode *node);
```

Estimates the distance from a node to the nearest goal, also considering the exits of kind 9 links.

Behavior:

- The search uses this estimate to rank nodes, so a lower value pulls the path toward a closer goal.

Parameters:

- `graph`: Navigation graph holding the points, links and goal list.
- `node`: Search node to estimate from.

Returns: The smallest distance found.

### navHasOpenNode

```c
static inline s32 navHasOpenNode(CNavData *graph, s32 status);
```

Reports whether any search node has the given open status.

Parameters:

- `graph`: Navigation graph whose search nodes are scanned.
- `status`: Open status to look for.

Returns: 1 when a node matches, otherwise 0.

### navFindNode

```c
static inline NavigationSearchNode *navFindNode(CNavData *graph, s32 key);
```

Finds the search node with the given key.

Parameters:

- `graph`: Navigation graph whose search nodes are scanned.
- `key`: Node key to look for.

Returns: The search node, or null when none matches.

### Portal_SearchPath

```c
void Portal_SearchPath(CNavData *graph, NavigationSearchNode *start);
```

Runs an A* search from the start node, storing the key of the first goal reached in the graph result.

Behavior:

- After the call the graph names the first goal the search reached, or no goal when every route is blocked.

Parameters:

- `graph`: Navigation graph with the search nodes, links and goals.
- `start`: Node to start the search from.

### isTwoWay

```c
static inline int isTwoWay(Link *link);
```

Reports whether a link type is traversable in both directions (types 1, 4 and 7).

Parameters:

- `link`: Link to test.

Returns: 1 for a two way link, otherwise 0.

### Portal_PointRecordAt

```c
static inline void *Portal_PointRecordAt(s32 *table, s32 index);
```

Returns the point record at an index in a record table whose first word is the stride, after an eight byte header.

Parameters:

- `table`: Record table.
- `index`: Record index.

Returns: Pointer to the record.

### Portal_GetGraphPoint

```c
void *Portal_GetGraphPoint(void *table, int index);
```

Returns an indexed point record from the table the input references.

Behavior:

- Gives direct access to one navigation point by its index.

Parameters:

- `table`: Pointer to the record table pointer.
- `index`: Record index.

Returns: Pointer to the record.

### Portal_GetStridedTableEntry

```c
void *Portal_GetStridedTableEntry(struct CNavData_t *object, int index);
```

Returns an indexed record from the navigation link table.

Behavior:

- Gives direct access to one navigation link by its index.

Parameters:

- `object`: Navigation data holding the link table.
- `index`: Record index.

Returns: Pointer to the record.

### Portal_IsReversibleLink

```c
s32 Portal_IsReversibleLink(Link *link);
```

Reports whether a link type is reversible (types 1, 4 and 7).

Behavior:

- Path searches may walk a reversible link in both directions and all other links in one direction only.

Parameters:

- `link`: Link to test.

Returns: 1 when reversible, otherwise 0.

### Portal_InitSearchNode

```c
void Portal_InitSearchNode(void *searchNode, s32 nodeKey);
```

Initializes a search node for a point key, setting its wait, tick and delay values from the point flags.

Behavior:

- A fresh search node waits at its point as long as the point's flags ask for.

Parameters:

- `searchNode`: Search node to initialize.
- `nodeKey`: Key of the navigation point.

### Portal_FindNearestPointIndex

```c
s32 Portal_FindNearestPointIndex(struct CNavData_t *pointSet, void *point);
```

Returns the index of the point nearest to a position, keeping the first on ties.

Behavior:

- The caller gets the navigation point closest to a world position, or an invalid index when the graph has no points.

Parameters:

- `pointSet`: Navigation data holding the points.
- `point`: Position to measure from.

Returns: The nearest point index, or -1 for an empty graph.

### Portal_FindLinkIndex

```c
int Portal_FindLinkIndex(CNavData *graph, int from, int to);
```

Returns the first link joining two nodes, also matching reversed endpoints for two way links and type 6.

Behavior:

- The caller learns which link connects two nodes, or that they are not directly connected.

Parameters:

- `graph`: Navigation graph holding the links.
- `from`: Start node.
- `to`: End node.

Returns: The link index, or -1 when none matches.

### Portal_CollectIncidentLinks

```c
s32 Portal_CollectIncidentLinks(CNavData *list, s32 value, s32 *partners, s32 *indices);
```

Writes the partner node and link index of each link touching a node, in table order.

Behavior:

- The caller gets every neighbor of a node together with the link that reaches it.

Parameters:

- `list`: Navigation data holding the links.
- `value`: Node to find links of.
- `partners`: Receives the partner nodes.
- `indices`: Receives the link indices.

Returns: The number of entries written.

### Portal_IsNodeMovementBlocked

```c
s32 Portal_IsNodeMovementBlocked(s32 **nodeStorage, void *instance, s32 nodeKey);
```

Trial moves an actor to a navigation point without keeping the move and reports the result.

Behavior:

- The actor is left where it was, and the answer tells whether geometry would stop it from reaching the point.

Parameters:

- `nodeStorage`: Pointer to the point record table.
- `instance`: Actor whose header is saved and restored.
- `nodeKey`: Key of the point to move to.

Returns: 1 when the trial move result is zero, otherwise 0.

### Portal_FindSearchNode

```c
void *Portal_FindSearchNode(char *object, s32 current);
```

Finds the search node with the given key.

Behavior:

- The caller gets the live search node of a point, or nothing when the search has not reached it.

Parameters:

- `object`: Navigation graph whose search nodes are scanned.
- `current`: Node key to look for.

Returns: The search node, or null when none matches.

### Portal_ResetSearchState

```c
void Portal_ResetSearchState(struct CNavData_t *graph);
```

Resets every search node's costs, flags and parent and the graph's selected node.

Behavior:

- Clears all search progress so the next path search starts from nothing.

Parameters:

- `graph`: Navigation graph to reset.

---

## Related

- Uses: [farthest](../../../Include/Ai/Nav/farthest.md), [listheader](../../../Include/Common/listheader.md), [particle_spawninterpolatedtrail](../../../Include/Render/particle_spawninterpolatedtrail.md), [rangenode](../../../Include/Render/rangenode.md), [Source/Engine/session](../../Engine/session.md)
- Used By: none
- Related Blobs: none
