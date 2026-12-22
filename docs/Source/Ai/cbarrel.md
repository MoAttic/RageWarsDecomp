<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Achieve/results.md) | [Up](../../Home.md) | [Next](cteamselect.md)

# cbarrel

Source: `Include/Ai/cbarrel.h`, `Source/Ai/cbarrel.c`

## Data

### struct Tracker

```c
struct Tracker
```

No docblock yet.

### struct BarrelTargetInfo

```c
struct BarrelTargetInfo
```

No docblock yet.

### struct CAIMovementInfo

```c
struct CAIMovementInfo
```

No docblock yet.

### struct CActor_t

```c
struct CActor_t
```

No docblock yet.

### struct BarrelWordPair

```c
struct BarrelWordPair
```

No docblock yet.

### struct Location

```c
struct Location
```

No docblock yet.

### struct BarrelSequenceCursor

```c
struct BarrelSequenceCursor
```

No docblock yet.

### struct SourceBarrelUpdateActorController

```c
struct SourceBarrelUpdateActorController
```

No docblock yet.

### struct DestBarrelUpdateActorController

```c
struct DestBarrelUpdateActorController
```

No docblock yet.

### struct CTeamSelectTeam_t

```c
struct CTeamSelectTeam_t (typedef CTeamSelectTeam)
```

No docblock yet.

### struct DamagePacketWords

```c
struct DamagePacketWords
```

No docblock yet.

## Functions

### Cbarrel_IsTargetInViewCone

```c
s32 Cbarrel_IsTargetInViewCone(LevelActor *viewer, LevelActor *target, f32 range, f32 across, f32 up);
```

No docblock yet.

### Cbarrel_UpdateTrackerAim

```c
s32 Cbarrel_UpdateTrackerAim(LevelActor *actor, Plan *tracker, LevelActor *candidate);
```

No docblock yet.

### Cbarrel_SelectCombatTarget

```c
LevelActor *Cbarrel_SelectCombatTarget(LevelActor *actor, Tracker *tracker, s32 lineOfSight, s32 combat);
```

No docblock yet.

### Weapons_PlaceGoalBeside

```c
static inline void Weapons_PlaceGoalBeside(LevelActor *actor, LevelActor *target, LevelActor *anchor, CVector3 *outPos, s32 *outRoom);
```

No docblock yet.

### Cbarrel_ResolveTrackGoal

```c
void Cbarrel_ResolveTrackGoal(LevelActor *actor, Tracker *tracker, s32 boost, BarrelTargetInfo *out);
```

Picks what the tracker aims at (its target, itself, a slot or home point, or the actor) and fills out with the kind, target, reach, goal position and its offset from the actor, both in 3D and flattened to the ground plane. The third parameter is overwritten: it serves as the boost flag.

### Barrel_ClassifyAnchorTarget

```c
static inline s32 Barrel_ClassifyAnchorTarget(LevelActor *self, Tracker *ctx, LevelActor *target);
```

No docblock yet.

### Barrel_FillAnchorTargetInfo

```c
void Barrel_FillAnchorTargetInfo(LevelActor *actor, Tracker *tracker, s32 boostFlag, BarrelTargetInfo *targetInfo);
```

No docblock yet.

### Weapons_ProbeHeading

```c
static inline f32 Weapons_ProbeHeading(Actor_u1 *actor, CVector3 point);
```

No docblock yet.

### Barrel_FindClearAimAngle

```c
f32 Barrel_FindClearAimAngle(Actor_u1 *actor, CVector3 point, s32 target, f32 distance);
```

No docblock yet.

### angleTo

```c
static inline f32 angleTo(LevelActor *actor, CVector3 point);
```

No docblock yet.

### Barrel_GetFacingSide

```c
s32 Barrel_GetFacingSide(LevelActor *self, void *trackerState, LevelActor *target, f32 cone);
```

No docblock yet.

### Barrel_GetImpactSlot

```c
s32 Barrel_GetImpactSlot(void *actorObject);
```

No docblock yet.

### Barrel_SpawnActorEffect

```c
void Barrel_SpawnActorEffect(void *actor, s32 kind, Triple input, s32 spawnFlags);
```

No docblock yet.

### Barrel_FillDamagePacket

```c
void Barrel_FillDamagePacket(void *packet, s32 damageSource, s32 damage, f32 radius, s32 damageFlags, s32 shield);
```

No docblock yet.

### Barrel_UpdateActorController

```c
void Barrel_UpdateActorController(SourceBarrelUpdateActorController *src, DestBarrelUpdateActorController *dst);
```

No docblock yet.

### Barrel_ComputeTargetOffset

```c
void Barrel_ComputeTargetOffset(Player *player, ActorMotionState *motionState, CAIMovementInfo *result);
```

No docblock yet.

### Cbarrel_SelectWeightedAnimation

```c
s32 Cbarrel_SelectWeightedAnimation(s32 owner, s32 trackerState, struct IntPair *table, s32 flags);
```

No docblock yet.

### Barrel_ApplyClampedTurn

```c
void Barrel_ApplyClampedTurn(void *actor, s32 motionState, f32 turnLimit, f32 desiredTurn);
```

No docblock yet.

### Cbarrel_TurnTowardClearAim

```c
void Cbarrel_TurnTowardClearAim(void *actor, s32 unusedEvent, CTeamSelectTeam *target, f32 maximumTurn);
```

No docblock yet.

### Cbarrel_ClassifyTrackTarget

```c
s32 Cbarrel_ClassifyTrackTarget(LevelActor *actor, RouteChaseBot *routeChaseBot, LevelActor *target);
```

No docblock yet.

### Cbarrel_TestFlaggedAimObstruction

```c
s32 Cbarrel_TestFlaggedAimObstruction(LevelActor *probingActor, void *trackerState, LevelActor *target);
```

No docblock yet.

### Cbarrel_TestTargetEyeObstruction

```c
s32 Cbarrel_TestTargetEyeObstruction(LevelActor *attacker, void *trackerState, LevelActor *target);
```

No docblock yet.

### Cbarrel_LockTrackerTarget

```c
void Cbarrel_LockTrackerTarget(void *ownerActor, void *trackerState, struct LevelActor *target, float lockDuration);
```

No docblock yet.

### Barrel_UpdateTrackGoals

```c
void Barrel_UpdateTrackGoals(LevelActor *actor, void *trackerState, BarrelTargetInfo *targetInfos, s32 updateTrackedTarget, s32 updateAnchorTarget);
```

No docblock yet.

### Barrel_GetSignedAngleToPoint

```c
f32 Barrel_GetSignedAngleToPoint(void *actor, CVector3 point);
```

No docblock yet.

### Barrel_AddActorYaw

```c
void Barrel_AddActorYaw(LevelActor *actor, f32 yawDelta);
```

No docblock yet.

### Barrel_SpawnFlaggedEffects

```c
void Barrel_SpawnFlaggedEffects(Player *actor, s32 *emittedFlags, s32 emissionFlag, s32 primaryEffectMask, s32 secondaryEffectMask);
```

No docblock yet.

### Barrel_FillWordPair

```c
void Barrel_FillWordPair(int *value, int word);
```

Store one word into both elements of a two-word value.

### Barrel_ReadLoopingSequenceValue

```c
s16 Barrel_ReadLoopingSequenceValue(BarrelSequenceCursor *sequence);
```

Read the next u16 from the cursor stream, wrapping back to base on the -1 sentinel.

### Barrel_RunDamageHook

```c
void Barrel_RunDamageHook(void *actor, struct ActorDamageHookView *callbackState, void *damage);
```

No docblock yet.

### Barrel_GetEyeDistanceSquared

```c
f32 Barrel_GetEyeDistanceSquared(void *candidate, CVector3 viewpoint);
```

Subtract obj->y from vectorY in-place via Graphu64_SubtractVectors, then return the squared length of (vectorX, vectorY', vectorZ).

### Barrel_GetFlatDistanceSquared

```c
f32 Barrel_GetFlatDistanceSquared(LevelActor *actor, CVector3 point);
```

No docblock yet.

### Barrel_IgnoreEffectCallback

```c
void Barrel_IgnoreEffectCallback(void *effectActor, void *effectState, BarrelWordPair effectWords);
```

No docblock yet.

### Barrel_SetLoopingSound

```c
void Barrel_SetLoopingSound(void *actor, void *stateController, s32 sixth);
```

No docblock yet.

### Barrel_StopActorLoopingSound

```c
void Barrel_StopActorLoopingSound(void *actor, void *soundState);
```

No docblock yet.

### Barrel_FindOffsetApproachPosition

```c
void Barrel_FindOffsetApproachPosition(void *actor, s32 trackerState, void *target, Player *player, void *positionOut, s32 *modelFlagsOut);
```

No docblock yet.

### Barrel_ClearTargetInfo

```c
void Barrel_ClearTargetInfo(LevelActor *actorView, void *trackerState, BarrelTargetInfo *targetInfo);
```

No docblock yet.

### Barrel_SpawnEffectsFromMask

```c
void Barrel_SpawnEffectsFromMask(Player *actor, s32 trackerState, s32 effectMask, s32 *entry);
```

No docblock yet.

---

## Related

- Uses: [output](../../Include/Common/output.md), [route_chase_records](../../Include/Common/route_chase_records.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [sharedplayer](../../Include/Common/sharedplayer.md), [audio](../../Include/Engine/Audio/audio.md), [pak_load](../../Include/Menu/pak_load.md), [teammenu](../../Include/Menu/teammenu.md), [types](../../Include/types.md), [insthdr](../Engine/Instance/insthdr.md), [lists](../Engine/lists.md)
- Used By: [collision_ray](../../Include/Anim/collision_ray.md), [Source/Ai/player](player.md), [events](../Engine/events.md), [Source/Engine/scene](../Engine/scene.md)
- Related Blobs: none
