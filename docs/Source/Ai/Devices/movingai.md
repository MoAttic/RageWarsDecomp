<!-- cakeunbake:generated, do not edit by hand -->

[Prev](devicecallback.md) | [Up](../../../Home.md) | [Next](playermatrix.md)

# movingai

Source: `Source/Ai/Devices/movingai.c`

## Data

### struct TriggeredMotionSoundOption

```c
struct TriggeredMotionSoundOption
```

No docblock yet.

## Functions

### MovingAI_ChooseTriggerDelay

```c
void MovingAI_ChooseTriggerDelay(void *levelActor, void *actorMotionState);
```

No docblock yet.

### MovingAI_UpdateTriggerDelay

```c
void MovingAI_UpdateTriggerDelay(LevelActor *actor, ActorMotionState *motionState);
```

No docblock yet.

### MovingAI_RequestInactiveOnEvent

```c
void MovingAI_RequestInactiveOnEvent(void *actor, struct WeaponEventSource *eventSource);
```

No docblock yet.

### MovingAI_IsActorStateActive

```c
int MovingAI_IsActorStateActive(int actor);
```

No docblock yet.

### MovingAI_SetActorStateActive

```c
void MovingAI_SetActorStateActive(void *actor);
```

No docblock yet.

### MovingAI_EnableTriggerActor

```c
void MovingAI_EnableTriggerActor(Trigger *trigger);
```

No docblock yet.

### MovingAI_ClearActorStateActive

```c
void MovingAI_ClearActorStateActive(void *actor);
```

No docblock yet.

### MovingAI_DisableTriggerActor

```c
void MovingAI_DisableTriggerActor(Trigger *trigger);
```

No docblock yet.

### MovingAI_SpawnConfiguredModelEffect

```c
void MovingAI_SpawnConfiguredModelEffect(LevelActor *actor, ActorMotionState *owner, Params params, s32 kind);
```

No docblock yet.

### MovingAI_SpawnConfiguredSceneEffect

```c
void MovingAI_SpawnConfiguredSceneEffect(LevelActor *actor, ActorMotionState *spawnState, Triple spawnPosition, Triple spawnColor, s32 spawnOwner, s32 spawnId, s32 spawnCount);
```

No docblock yet.

### MovingAI_SpawnSceneEffectAtPosition

```c
void MovingAI_SpawnSceneEffectAtPosition(void *actor, ActorMotionState *spawnState, Triple effectPosition, s32 spawnFlags, s32 effectKind);
```

No docblock yet.

### MovingAI_CanSpawnActorKind

```c
s32 MovingAI_CanSpawnActorKind(s32 actorKind);
```

No docblock yet.

### MovingAI_RequestMotionAnimation

```c
void MovingAI_RequestMotionAnimation(void *actor, ActorMotionState *motionState, s32 animation);
```

No docblock yet.

### MovingAI_InitializeMotionDispatch

```c
void MovingAI_InitializeMotionDispatch(LevelActor *actor, ActorMotionState *motionState);
```

No docblock yet.

### MovingAI_InitializeDeviceHealth

```c
void MovingAI_InitializeDeviceHealth(LevelActor *actor, Dest *deviceState);
```

No docblock yet.

### MovingAI_InvokeOwnerCallback

```c
void MovingAI_InvokeOwnerCallback(void *callbackContext, Shared_CallbackOwner *callbackOwner);
```

No docblock yet.

### MovingAI_GetDeviceHealth

```c
int MovingAI_GetDeviceHealth(void *ownerActor, Dest *deviceState);
```

No docblock yet.

### MovingAI_DeviceHealthNoOp

```c
void MovingAI_DeviceHealthNoOp(void);
```

No docblock yet.

### Triggered_StartTriggerAnimation

```c
void Triggered_StartTriggerAnimation(void *actor, void *motionState, Trigger *trigger);
```

For each of the object's child slots, attach the child to the record and spawn its effect.

### Triggered_ClearCollisionAndActivate

```c
void Triggered_ClearCollisionAndActivate(Shared_Actor *actor);
```

No docblock yet.

### Triggered_EnableTriggeredActorState

```c
void Triggered_EnableTriggeredActorState(Trigger *trigger);
```

No docblock yet.

### Triggered_DeactivateForSequence

```c
void Triggered_DeactivateForSequence(Shared_Actor *actor, s32 *sequenceFlags);
```

No docblock yet.

### Triggered_DisableTriggeredActorState

```c
void Triggered_DisableTriggeredActorState(Trigger *trigger);
```

No docblock yet.

### Triggered_RequestTrackAndDeactivate

```c
void Triggered_RequestTrackAndDeactivate(struct Shared_Actor *actor, s32 unusedContext, s32 trackRequest);
```

No docblock yet.

### Triggered_RequestTrackById

```c
void Triggered_RequestTrackById(s32 trackRequest);
```

No docblock yet.

### Triggered_SetPairedDefinitionBytes

```c
void Triggered_SetPairedDefinitionBytes(LevelActor *actor, int unusedContext, Trigger *triggerRecord);
```

Copy the source byte into two fields.

### Triggered_DrawAnimatedVariants

```c
void Triggered_DrawAnimatedVariants(char *actor, void *renderContext, Rec *info);
```

No docblock yet.

### Triggered_UpdateTriggeredMotion

```c
void Triggered_UpdateTriggeredMotion(MovingPlatformActorView *actor, MovingPlatformMotionStateView *motion);
```

No docblock yet.

### Triggered_PositionPlatformRider

```c
void Triggered_PositionPlatformRider(MovingPlatformActorView *actor, MovingPlatformMotionStateView *rider);
```

No docblock yet.

### Triggered_AdvancePathMotion

```c
void Triggered_AdvancePathMotion(PathMotionActorView *actor, PathMotionInterpolationState *pathState);
```

No docblock yet.

### Triggered_PathMotionNoOp

```c
void Triggered_PathMotionNoOp(u8 *platform, void *player);
```

Empty supporting-platform hook. Both the platform and player parameters are unused.

### Triggered_SelectMotionSound

```c
s32 Triggered_SelectMotionSound(void *context, struct TriggeredMotionSoundOption *option);
```

No docblock yet.

### Triggered_TestActorStateCallback

```c
void Triggered_TestActorStateCallback(int actorHandle);
```

No docblock yet.

### Triggered_InitializeMotionState

```c
void Triggered_InitializeMotionState(void *object, void *state);
```

No docblock yet.

### Triggered_ResetMotionState

```c
void Triggered_ResetMotionState(void *object, void *state);
```

No docblock yet.

---

## Related

- Uses: [Include/Ai/Devices/Movingai/movingai](../../../Include/Ai/Devices/Movingai/movingai.md), [listheader](../../../Include/Common/listheader.md), [shared_voidcallback](../../../Include/Common/shared_voidcallback.md), [pak_load](../../../Include/Menu/pak_load.md), [Include/Render/movingai](../../../Include/Render/movingai.md), [track_drawtrackoverlay](../../../Include/Track/track_drawtrackoverlay.md), [gregion](../../Engine/gregion.md), [Source/Engine/session](../../Engine/session.md)
- Used By: none
- Related Blobs: none
