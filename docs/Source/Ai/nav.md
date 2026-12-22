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

No docblock yet.

### Nav_AddGoalNode

```c
void Nav_AddGoalNode(CNavData *obj, int id);
```

No docblock yet.

### Nav_OpenSearchNode

```c
int Nav_OpenSearchNode(void *navigationSearchNode);
```

No docblock yet.

### Nav_TakeLowestCostOpenNode

```c
void *Nav_TakeLowestCostOpenNode(void *cNavData);
```

No docblock yet.

### Nav_CloseSearchNode

```c
void Nav_CloseSearchNode(void *object);
```

Set the word to the state value two.

### Nav_IsSearchNodeOpen

```c
int Nav_IsSearchNodeOpen(void *navigationSearchNode);
```

No docblock yet.

### Nav_IsSearchNodeClosed

```c
int Nav_IsSearchNodeClosed(void *navigationSearchNode);
```

Report whether the word equals two.

### Nav_HasOpenSearchNodes

```c
s32 Nav_HasOpenSearchNodes(CNavData *cNavData);
```

No docblock yet.

### Nav_ClearSearchNodeStatus

```c
void Nav_ClearSearchNodeStatus(void *controller);
```

Clear the word.

### Nav_AdvancePickupRouteSelection

```c
s32 Nav_AdvancePickupRouteSelection(Selection *sel);
```

No docblock yet.

### Nav_AppendDirectionalRouteStage

```c
s32 Nav_AppendDirectionalRouteStage(SelectionNavAppendDirectionalRouteStage *sel);
```

No docblock yet.

### Nav_InsertPickupRouteNode

```c
s32 Nav_InsertPickupRouteNode(SelectionNavAppendDirectionalRouteStage *sel);
```

No docblock yet.

### Nav_ComputeScaledPointCentroid

```c
s32 Nav_ComputeScaledPointCentroid(ObjNavComputeScaledPointCentroid *request);
```

Find the first of an object's four nodes that starts a type-6 link, record it and return 0; return 1 when none does.

### Nav_FindSpecialLinkedCandidate

```c
int Nav_FindSpecialLinkedCandidate(ObjNavFindSpecialLinkedCandidate *request);
```

No docblock yet.

### Nav_RefineBallisticAim

```c
s32 Nav_RefineBallisticAim(ActorRec *actor);
```

No docblock yet.

### Nav_IsBallisticArcObstructed

```c
s32 Nav_IsBallisticArcObstructed(ActorRec *actor, f32 scale, f32 lateral);
```

No docblock yet.

### Nav_ShouldSeekUnclaimedTeamMarker

```c
s32 Nav_ShouldSeekUnclaimedTeamMarker(void **controller);
```

No docblock yet.

### Nav_EvaluateCaptureFlagMarkerSearch

```c
s32 Nav_EvaluateCaptureFlagMarkerSearch(void **controller);
```

No docblock yet.

### Nav_RebuildRequestedGoalRoute

```c
s32 Nav_RebuildRequestedGoalRoute(void *controller);
```

No docblock yet.

### Nav_SetPickupGoalWeights

```c
void Nav_SetPickupGoalWeights(void *arg);
```

No docblock yet.

### Nav_UpdateRouteIntermediateGoal

```c
s32 Nav_UpdateRouteIntermediateGoal(NavigationRouteControllerView *owner);
```

Reset the float field of each occupied player slot's table entry to the default value.

### Nav_SetLinkedActorNodeCosts

```c
void Nav_SetLinkedActorNodeCosts(char *actor);
```

No docblock yet.

### Nav_AccumulateNodeTickCosts

```c
void Nav_AccumulateNodeTickCosts(struct AiController *controller);
```

No docblock yet.

### Nav_AddPickupCategoryCosts

```c
void Nav_AddPickupCategoryCosts(struct AiController *controller);
```

No docblock yet.

### Nav_SelectPickupGoal

```c
s32 Nav_SelectPickupGoal(PickupGoalControllerView *controller);
```

No docblock yet.

### Nav_SelectPickupGoalEu

```c
int Nav_SelectPickupGoalEu(void *self);
```

No docblock yet.

### Nav_AddPickupGoalsByObjectIds

```c
s32 Nav_AddPickupGoalsByObjectIds(s32 *ids);
```

No docblock yet.

### Nav_SelectCloseAttackPickupGoal

```c
s32 Nav_SelectCloseAttackPickupGoal(CloseAttackBrain *closeAttackBrain);
```

No docblock yet.

### Nav_SelectChaseObjectGoal

```c
s32 Nav_SelectChaseObjectGoal(void *controller);
```

No docblock yet.

### Nav_SelectStationaryObjectGoal

```c
s32 Nav_SelectStationaryObjectGoal(AiController *controller);
```

No docblock yet.

### Nav_IsPickupObjectInPairCategory

```c
s32 Nav_IsPickupObjectInPairCategory(s32 objectId);
```

Return whether objectId is within the range [0x6BA, 0x6BC).

### Nav_IsPickupObjectInSixEntryCategory

```c
s32 Nav_IsPickupObjectInSixEntryCategory(s32 objectId);
```

Return whether objectId is within the range [0xBC4, 0xBCA).

### Nav_PickupGoalReturnZero

```c
int Nav_PickupGoalReturnZero(void);
```

Return the empty result used by callers.

### Nav_GetWeaponPickupGoalClass

```c
s32 Nav_GetWeaponPickupGoalClass(void **pickupHandle);
```

No docblock yet.

### Nav_AddInactiveObjectGoals

```c
s32 Nav_AddInactiveObjectGoals(void);
```

No docblock yet.

### setSelectedTarget

```c
static inline AiTarget *setSelectedTarget(AiController *controller, AiTarget *target);
```

No docblock yet.

### Target_UpdateTargetSelection

```c
s32 Target_UpdateTargetSelection(void *object);
```

No docblock yet.

### Target_IsPreferredTargetAccepted

```c
s32 Target_IsPreferredTargetAccepted(AiController *controller);
```

No docblock yet.

### Target_CountAcceptedTargets

```c
s32 Target_CountAcceptedTargets(AiController *controller);
```

No docblock yet.

### Target_FindNearestFlaggedTarget

```c
s32 Target_FindNearestFlaggedTarget(AiController *controller);
```

No docblock yet.

### Nav_SelectPlayerState

```c
s32 Nav_SelectPlayerState(AiController *controller);
```

No docblock yet.

### Nav_SelectAvailableWeapon

```c
void Nav_SelectAvailableWeapon(WeaponSelectBrain *brain, s32 *ammo);
```

No docblock yet.

### Nav_SelectWeaponFromFirstAmmoGroup

```c
int Nav_SelectWeaponFromFirstAmmoGroup(void *controller);
```

No docblock yet.

### Nav_SelectWeaponFromSecondAmmoGroup

```c
int Nav_SelectWeaponFromSecondAmmoGroup(void *controller);
```

No docblock yet.

### Nav_SelectWeaponFromThirdAmmoGroup

```c
int Nav_SelectWeaponFromThirdAmmoGroup(void *controller);
```

No docblock yet.

### Nav_SelectSecondAmmoGroupVariantOne

```c
int Nav_SelectSecondAmmoGroupVariantOne(void *controller);
```

No docblock yet.

### Nav_SelectSecondAmmoGroupVariantTwo

```c
int Nav_SelectSecondAmmoGroupVariantTwo(void *controller);
```

No docblock yet.

### Nav_RequestRandomArmedWeapon

```c
void Nav_RequestRandomArmedWeapon(void *brain);
```

No docblock yet.

### Nav_CheckCloseAttackRoute

```c
s32 Nav_CheckCloseAttackRoute(Brain *brain);
```

No docblock yet.

### Nav_UpdatePursuitStrafe

```c
void Nav_UpdatePursuitStrafe(Player *actor);
```

No docblock yet.

### Nav_UpdateRangedCombat

```c
void Nav_UpdateRangedCombat(CloseAttackActor *actor);
```

No docblock yet.

### Nav_UpdateCloseCombat

```c
void Nav_UpdateCloseCombat(CloseAttackActor *actor);
```

No docblock yet.

### Nav_UpdateVisiblePursuit

```c
void Nav_UpdateVisiblePursuit(Self *actor);
```

No docblock yet.

### Nav_InitPursuitStrafe

```c
void Nav_InitPursuitStrafe(void *closeAttackActor);
```

No docblock yet.

### Nav_InitRangedCombat

```c
void Nav_InitRangedCombat(CloseAttackActor *actor);
```

No docblock yet.

### Nav_InitCloseCombat

```c
void Nav_InitCloseCombat(CloseAttackActor *actor);
```

No docblock yet.

### Nav_InitVisiblePursuit

```c
void Nav_InitVisiblePursuit(CloseAttackActor *actor);
```

No docblock yet.

### Nav_SelectFarthestReachableNeighbor

```c
void Nav_SelectFarthestReachableNeighbor(AiController *object);
```

No docblock yet.

### Nav_InitCombatTargetApproach

```c
void Nav_InitCombatTargetApproach(void *actor);
```

No docblock yet.

### Nav_ApproachCombatTargetAlongRoute

```c
void Nav_ApproachCombatTargetAlongRoute(CloseAttackActor *actor);
```

No docblock yet.

### Nav_InitRetreatMovement

```c
void Nav_InitRetreatMovement(LevelActor *actor);
```

Reset the inner record via Scaled_ResetBehaviorState, then override two of its fields.

### Nav_UpdateRetreatMovement

```c
void Nav_UpdateRetreatMovement(void *actorObject);
```

No docblock yet.

### Nav_InitNearbyUnrestrictedGoal

```c
void Nav_InitNearbyUnrestrictedGoal(LevelActor *actor);
```

Reset the inner record's flag fields, then clear its state via Scaled_ResetBehaviorState.

### Nav_SeekNearbyUnrestrictedGoal

```c
void Nav_SeekNearbyUnrestrictedGoal(Shared_Actor *actor);
```

No docblock yet.

### Nav_InitUnclaimedMarkerSearch

```c
void Nav_InitUnclaimedMarkerSearch(void *actor);
```

No docblock yet.

### Nav_SeekUnclaimedMarker

```c
void Nav_SeekUnclaimedMarker(void *actorStorage);
```

No docblock yet.

### Nav_InitCarrierRoute

```c
void Nav_InitCarrierRoute(AiTarget *aiTarget);
```

No docblock yet.

### Nav_FollowMarkerCarrierRoute

```c
void Nav_FollowMarkerCarrierRoute(AiTarget *aiTarget);
```

No docblock yet.

### Nav_UpdateObjectArrivalChase

```c
void Nav_UpdateObjectArrivalChase(RouteChaseActor *actor);
```

No docblock yet.

### Nav_ResetObjectArrivalChase

```c
void Nav_ResetObjectArrivalChase(void *actor);
```

No docblock yet.

### Nav_InitTimedJumpRoute

```c
void Nav_InitTimedJumpRoute(LevelActor *actor);
```

No docblock yet.

### Nav_UpdateTransientJumpRoute

```c
void Nav_UpdateTransientJumpRoute(LevelActor *actor);
```

No docblock yet.

### Nav_SelectFlaggedRoamingGoal

```c
void Nav_SelectFlaggedRoamingGoal(void *controller);
```

No docblock yet.

### Nav_UpdateRoamingWithJumps

```c
void Nav_UpdateRoamingWithJumps(Shared_Actor *actorContext);
```

No docblock yet.

### Nav_InitRoamingWithJumps

```c
void Nav_InitRoamingWithJumps(Shared_Actor *actorStorage);
```

No docblock yet.

### Nav_ChooseNewRoamingGoal

```c
void Nav_ChooseNewRoamingGoal(void *controller);
```

No docblock yet.

---

## Related

- Uses: [farthest](../../Include/Ai/Nav/farthest.md), [roam](../../Include/Ai/Nav/roam.md), [searchnode](../../Include/Ai/Nav/searchnode.md), [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [shared_pickupgoalnode](../../Include/Ai/shared_pickupgoalnode.md), [gameplay_reaction_rules](../../Include/Common/gameplay_reaction_rules.md), [output](../../Include/Common/output.md), [player_sequence_state](../../Include/Common/player_sequence_state.md), [weaponselect](../../Include/Game/weaponselect.md), [doublebits](../../Include/Math/doublebits.md), [rangenode](../../Include/Render/rangenode.md), [defs](../Engine/defs.md), [events](../Engine/events.md)
- Used By: none
- Related Blobs: none
