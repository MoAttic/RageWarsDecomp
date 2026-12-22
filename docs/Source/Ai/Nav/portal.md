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

No docblock yet.

### Portal_UpdateAlternatingActionBursts

```c
void Portal_UpdateAlternatingActionBursts(AiController *controller, AiConfig *aiConfig);
```

No docblock yet.

### Portal_UpdateCountedEffectAction

```c
void Portal_UpdateCountedEffectAction(CountedEffectActionState *controller, CountedEffectActionConfig *config);
```

No docblock yet.

### Portal_UpdateMeterGatedActionBurst

```c
void Portal_UpdateMeterGatedActionBurst(void *object, void *settings);
```

No docblock yet.

### Portal_LoadCollisionTable

```c
void Portal_LoadCollisionTable(void *resourcePack);
```

No docblock yet.

### Portal_UpdateTimedActionBurst

```c
void Portal_UpdateTimedActionBurst(void *controller, void *settings);
```

No docblock yet.

### Portal_UpdateHeldActionBurst

```c
void Portal_UpdateHeldActionBurst(void *controller, void *settings);
```

No docblock yet.

### Portal_UpdateRandomActionPulse

```c
void Portal_UpdateRandomActionPulse(void *controller, void *settings);
```

No docblock yet.

### Portal_InitializeRandomActionSettings

```c
void Portal_InitializeRandomActionSettings(void *object, void *settings);
```

No docblock yet.

### Portal_GetEngagementDistance

```c
f32 Portal_GetEngagementDistance(AiController *controller);
```

No docblock yet.

### Portal_LinkNavigationObjects

```c
void Portal_LinkNavigationObjects(Shared_Arg0 *graph);
```

No docblock yet.

### Portal_AssignPlatformEndpoints

```c
void Portal_AssignPlatformEndpoints(CNavData *graph);
```

No docblock yet.

### navigationBlocked

```c
static __inline__ s32 navigationBlocked(Player *actor, CNavData *graph, s32 index);
```

No docblock yet.

### navigationNeighbours

```c
static __inline__ s32 navigationNeighbours(CNavData *graph, s32 current, s32 *targets, s32 *portals);
```

No docblock yet.

### Portal_UpdateActorCurrentNode

```c
void Portal_UpdateActorCurrentNode(CNavData *graph, Player *actor);
```

No docblock yet.

### Portal_CollectDirectedNeighbors

```c
s32 Portal_CollectDirectedNeighbors(CNavData *graph, s32 nodeKey, s32 preferredNodeKey, s32 *neighborsOut, s32 reverseDirection);
```

No docblock yet.

### Portal_SearchRelatedGoalPath

```c
s32 Portal_SearchRelatedGoalPath(CNavData *obj, s32 key, s32 requested, void *owner);
```

No docblock yet.

### navigationNeighbors

```c
static __inline__ s32 navigationNeighbors(CNavData *graph, s32 key, s32 *out, s32 *edges);
```

No docblock yet.

### Portal_FindPortalRoute

```c
s32 Portal_FindPortalRoute(CNavData *graph, s32 startNode, u8 portalKind, s32 maxDepth);
```

No docblock yet.

### Portal_SearchPortalRoute

```c
s32 Portal_SearchPortalRoute(CNavData *graph, s32 previousNode, s32 currentNode, u8 portalKind, s32 remainingDepth, f32 *routeDistance, f32 distanceLimit);
```

No docblock yet.

### Portal_EstimateGoalDistance

```c
f32 Portal_EstimateGoalDistance(CNavData *graph, NavigationSearchNode *node);
```

No docblock yet.

### navHasOpenNode

```c
static inline s32 navHasOpenNode(CNavData *graph, s32 status);
```

No docblock yet.

### navFindNode

```c
static inline NavigationSearchNode *navFindNode(CNavData *graph, s32 key);
```

No docblock yet.

### Portal_SearchPath

```c
void Portal_SearchPath(CNavData *graph, NavigationSearchNode *start);
```

No docblock yet.

### isTwoWay

```c
static inline int isTwoWay(Link *link);
```

No docblock yet.

### Portal_PointRecordAt

```c
static inline void *Portal_PointRecordAt(s32 *table, s32 index);
```

No docblock yet.

### Portal_GetGraphPoint

```c
void *Portal_GetGraphPoint(void *table, int index);
```

Return an indexed record from the table referenced by the input.

### Portal_GetStridedTableEntry

```c
void *Portal_GetStridedTableEntry(struct CNavData_t *object, int index);
```

Return an indexed record from the table at object offset 0x8.

### Portal_IsReversibleLink

```c
s32 Portal_IsReversibleLink(Link *link);
```

No docblock yet.

### Portal_InitSearchNode

```c
void Portal_InitSearchNode(void *searchNode, s32 nodeKey);
```

No docblock yet.

### Portal_FindNearestPointIndex

```c
s32 Portal_FindNearestPointIndex(struct CNavData_t *pointSet, void *point);
```

No docblock yet.

### Portal_FindLinkIndex

```c
int Portal_FindLinkIndex(CNavData *graph, int from, int to);
```

No docblock yet.

### Portal_CollectIncidentLinks

```c
s32 Portal_CollectIncidentLinks(CNavData *list, s32 value, s32 *partners, s32 *indices);
```

No docblock yet.

### Portal_IsNodeMovementBlocked

```c
s32 Portal_IsNodeMovementBlocked(s32 **nodeStorage, void *instance, s32 nodeKey);
```

No docblock yet.

### Portal_FindSearchNode

```c
void *Portal_FindSearchNode(char *object, s32 current);
```

No docblock yet.

### Portal_ResetSearchState

```c
void Portal_ResetSearchState(struct CNavData_t *graph);
```

No docblock yet.

---

## Related

- Uses: [farthest](../../../Include/Ai/Nav/farthest.md), [listheader](../../../Include/Common/listheader.md), [particle_spawninterpolatedtrail](../../../Include/Render/particle_spawninterpolatedtrail.md), [rangenode](../../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
