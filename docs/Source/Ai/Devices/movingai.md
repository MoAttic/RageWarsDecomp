<!-- cakeunbake:generated, do not edit by hand -->

[Prev](devicecallback.md) | [Up](../../../Home.md) | [Next](playermatrix.md)

# movingai

Source: `Source/Ai/Devices/movingai.c`

## Data

None.

## Functions

### MovingAI_ChooseTriggerDelay

```c
void MovingAI_ChooseTriggerDelay(void *levelActor, void *actorMotionState);
```

Picks a random trigger delay between the definition's minimum and maximum, shortened by the session option in local play.

Behavior:

- A trigger waits a random time between its limits, and the wait is shorter when the session option shortens it in local play.

Parameters:

- `levelActor`: Level actor whose trigger definition is read.
- `actorMotionState`: Motion state that receives the delay in its speed.

### MovingAI_UpdateTriggerDelay

```c
void MovingAI_UpdateTriggerDelay(LevelActor *actor, ActorMotionState *motionState);
```

Requests state 1 once the trigger timer reaches the delay, resetting the timer while the trigger is disabled, blocked or already playing.

Behavior:

- The trigger activates once its wait is over, and the wait restarts while the trigger is disabled, blocked or already playing.

Parameters:

- `actor`: Level actor with the trigger definition.
- `motionState`: Motion state with the timer and delay.

### MovingAI_RequestInactiveOnEvent

```c
void MovingAI_RequestInactiveOnEvent(void *actor, struct WeaponEventSource *eventSource);
```

Requests state 0 when the event source is enabled.

Behavior:

- An enabled event source switches the actor off.

Parameters:

- `actor`: Actor to change.
- `eventSource`: Weapon event source whose enabled flag is read.

### MovingAI_IsActorStateActive

```c
int MovingAI_IsActorStateActive(int actor);
```

Reports whether the actor's world state bit is set.

Behavior:

- A nonzero result means the actor is switched on in the world.

Parameters:

- `actor`: Actor to test.

Returns: 1 when the bit is set, otherwise 0.

### MovingAI_SetActorStateActive

```c
void MovingAI_SetActorStateActive(void *actor);
```

Sets the actor's world state bit.

Behavior:

- The actor is switched on in the world.

Parameters:

- `actor`: Actor to change.

### MovingAI_EnableTriggerActor

```c
void MovingAI_EnableTriggerActor(Trigger *trigger);
```

Sets the world state bit of the trigger's actor.

Behavior:

- The actor the trigger controls is switched on.

Parameters:

- `trigger`: Trigger with the owner and actor.

### MovingAI_ClearActorStateActive

```c
void MovingAI_ClearActorStateActive(void *actor);
```

Clears the actor's world state bit.

Behavior:

- The actor is switched off in the world.

Parameters:

- `actor`: Actor to change.

### MovingAI_DisableTriggerActor

```c
void MovingAI_DisableTriggerActor(Trigger *trigger);
```

Clears the world state bit of the trigger's actor.

Behavior:

- The actor the trigger controls is switched off.

Parameters:

- `trigger`: Trigger with the owner and actor.

### MovingAI_SpawnConfiguredModelEffect

```c
void MovingAI_SpawnConfiguredModelEffect(LevelActor *actor, ActorMotionState *owner, Params params, s32 kind);
```

Spawns a model effect of a kind at the actor, skipping a blocked flag kind and mapping kind 5000 to the stage reward, and lowers the remaining count.

Behavior:

- A model effect appears at the actor, unless its kind is blocked by a flag.

Parameters:

- `actor`: Level actor that supplies the position.
- `owner`: Motion state whose remaining count is lowered.
- `params`: Spawn parameters with the vector and value.
- `kind`: Effect kind to spawn.

### MovingAI_SpawnConfiguredSceneEffect

```c
void MovingAI_SpawnConfiguredSceneEffect(LevelActor *actor, ActorMotionState *spawnState, Triple spawnPosition, Triple spawnColor, s32 spawnOwner, s32 spawnId, s32 spawnCount);
```

Spawns a scene effect and lowers the remaining count on success.

Behavior:

- A scene effect appears, and the count of effects left to spawn drops when it does.

Parameters:

- `actor`: Level actor that supplies the yaw and position.
- `spawnState`: Motion state whose remaining count is lowered.
- `spawnPosition`: Spawn position.
- `spawnColor`: Spawn color or velocity vector.
- `spawnOwner`: Owner passed to the spawn.
- `spawnId`: Effect id.
- `spawnCount`: Effect count.

### MovingAI_SpawnSceneEffectAtPosition

```c
void MovingAI_SpawnSceneEffectAtPosition(void *actor, ActorMotionState *spawnState, Triple effectPosition, s32 spawnFlags, s32 effectKind);
```

Spawns a particle effect group at a position and lowers the remaining count by the number spawned.

Behavior:

- A group of particle effects appears at a position, and the count of effects left to spawn drops by the number that appeared.

Parameters:

- `actor`: Actor that supplies the position and rotation.
- `spawnState`: Motion state whose remaining count is lowered.
- `effectPosition`: Spawn position.
- `spawnFlags`: Spawn flags, unused.
- `effectKind`: Effect group kind.

### MovingAI_CanSpawnActorKind

```c
s32 MovingAI_CanSpawnActorKind(s32 actorKind);
```

Reports whether an actor kind may be spawned, where kind 2127 needs no existing kind 4 actor and no local active player.

Behavior:

- A nonzero result means a new actor of the kind may appear, and one special kind needs the level free of its twin and of local players.

Parameters:

- `actorKind`: Actor kind to test.

Returns: 1 when it may be spawned, otherwise 0.

### MovingAI_RequestMotionAnimation

```c
void MovingAI_RequestMotionAnimation(void *actor, ActorMotionState *motionState, s32 animation);
```

Resets the motion action, stores the animation, requests it and advances the actor's root motion.

Behavior:

- The actor plays the animation from its start and its root motion moves on with it.

Parameters:

- `actor`: Actor to animate.
- `motionState`: Motion state that receives the animation.
- `animation`: Animation id.

### MovingAI_InitializeMotionDispatch

```c
void MovingAI_InitializeMotionDispatch(LevelActor *actor, ActorMotionState *motionState);
```

Installs the motion dispatch table and update entry and sets the actor flags, with a secondary update for type 1107 in sequence 111.

Behavior:

- A moving device gets its motion handlers and its flags, and one special device type also gets a secondary update.

Parameters:

- `actor`: Level actor whose flags are set.
- `motionState`: Motion state to initialize.

### MovingAI_InitializeDeviceHealth

```c
void MovingAI_InitializeDeviceHealth(LevelActor *actor, Dest *deviceState);
```

Stores the definition health in the device state, requests state 0, sets the initial charge and clears the actor flags when it is active.

Behavior:

- A device starts with the health of its definition, idle and charged.

Parameters:

- `actor`: Level actor whose definition is read.
- `deviceState`: Device state that receives the health and charge.

### MovingAI_InvokeOwnerCallback

```c
void MovingAI_InvokeOwnerCallback(void *callbackContext, Shared_CallbackOwner *callbackOwner);
```

Calls the owner hook's callback when one is set.

Behavior:

- An owner with a callback gets it called, and an owner without one is unaffected.

Parameters:

- `callbackContext`: Context passed to the callback.
- `callbackOwner`: Callback owner holding the hook.

### MovingAI_GetDeviceHealth

```c
int MovingAI_GetDeviceHealth(void *ownerActor, Dest *deviceState);
```

Returns the definition health stored in the device state.

Behavior:

- Callers learn the health the device was built with.

Parameters:

- `ownerActor`: Owner actor, unused.
- `deviceState`: Device state to read.

Returns: The stored health.

### MovingAI_DeviceHealthNoOp

```c
void MovingAI_DeviceHealthNoOp(void);
```

Empty device health hook.

Behavior:

- Does nothing, so a device health step that uses it has no effect.

### Triggered_StartTriggerAnimation

```c
void Triggered_StartTriggerAnimation(void *actor, void *motionState, Trigger *trigger);
```

Requests the trigger's animation, sets the collision flags, advances the root motion and clears the actor's world state bit.

Behavior:

- A fired trigger plays its animation, becomes solid and switches the actor off for the duration.

Parameters:

- `actor`: Actor to animate.
- `motionState`: Motion state that receives the animation.
- `trigger`: Trigger with the track argument.

### Triggered_ClearCollisionAndActivate

```c
void Triggered_ClearCollisionAndActivate(Shared_Actor *actor);
```

Clears the actor's collision flags 0x2000 and 0x100 and sets its world state bit.

Behavior:

- The actor stops colliding and is switched on in the world.

Parameters:

- `actor`: Actor to change.

### Triggered_EnableTriggeredActorState

```c
void Triggered_EnableTriggeredActorState(Trigger *trigger);
```

Sets the world state bit of the trigger's actor.

Behavior:

- The actor the trigger controls is switched on.

Parameters:

- `trigger`: Trigger with the owner and actor.

### Triggered_DeactivateForSequence

```c
void Triggered_DeactivateForSequence(Shared_Actor *actor, s32 *sequenceFlags);
```

Sets the collision flags, marks the state flag in a sequence, advances the root motion and clears the world state bit.

Behavior:

- The actor becomes solid and is switched off, and its sequence is marked so it knows the actor stopped.

Parameters:

- `actor`: Actor to change.
- `sequenceFlags`: Flag word that receives 0x200 during a sequence.

### Triggered_DisableTriggeredActorState

```c
void Triggered_DisableTriggeredActorState(Trigger *trigger);
```

Clears the world state bit of the trigger's actor.

Behavior:

- The actor the trigger controls is switched off.

Parameters:

- `trigger`: Trigger with the owner and actor.

### Triggered_RequestTrackAndDeactivate

```c
void Triggered_RequestTrackAndDeactivate(struct Shared_Actor *actor, s32 unusedContext, s32 trackRequest);
```

Requests a track for the actor, sets its collision flags and clears its world state bit.

Behavior:

- The actor starts a scripted track, becomes solid and is switched off.

Parameters:

- `actor`: Actor to change.
- `unusedContext`: Context, unused.
- `trackRequest`: Track request passed on.

### Triggered_RequestTrackById

```c
void Triggered_RequestTrackById(s32 trackRequest);
```

Requests a track by id with no actor.

Behavior:

- A scripted track starts without any actor attached.

Parameters:

- `trackRequest`: Track request passed on.

### Triggered_SetPairedDefinitionBytes

```c
void Triggered_SetPairedDefinitionBytes(LevelActor *actor, int unusedContext, Trigger *triggerRecord);
```

Copies the trigger's track argument byte into the first and second bytes of the actor definition.

Behavior:

- The actor's definition takes the trigger's track byte twice, so both of its slots point at the same track.

Parameters:

- `actor`: Level actor whose definition is changed.
- `unusedContext`: Context, unused.
- `triggerRecord`: Trigger with the track argument.

### Triggered_DrawAnimatedVariants

```c
void Triggered_DrawAnimatedVariants(char *actor, void *renderContext, Rec *info);
```

Draws the shadow and model of each of the actor's animated variants.

Behavior:

- Every animated variant of the actor appears with its shadow.

Parameters:

- `actor`: Actor whose variants are drawn.
- `renderContext`: Render context passed to the shadow draw.
- `info`: Draw info that holds the current variant.

### Triggered_UpdateTriggeredMotion

```c
void Triggered_UpdateTriggeredMotion(MovingPlatformActorView *actor, MovingPlatformMotionStateView *motion);
```

Advances triggered shaking and vertical motion through its states, invalidating the animation on a state change.

Behavior:

- A triggered platform shakes, rises and settles through its stages, and its animation restarts at each change.

Parameters:

- `actor`: Moving platform actor with the track segment and input flags.
- `motion`: Motion state with the state, timers and shake.

### Triggered_PositionPlatformRider

```c
void Triggered_PositionPlatformRider(MovingPlatformActorView *actor, MovingPlatformMotionStateView *rider);
```

Places the platform along its path for the frame, applying the rise, bob, shake and yaw of its segment.

Behavior:

- The platform sits at its place along the path for the frame, with the rise, bob, shake and turn of its segment, and carries its rider.

Parameters:

- `actor`: Moving platform actor whose yaw and model height are set.
- `rider`: Motion state with the throttle, base and position.

### Triggered_AdvancePathMotion

```c
void Triggered_AdvancePathMotion(PathMotionActorView *actor, PathMotionInterpolationState *pathState);
```

Steers an actor along path nodes, blending direction, speed and orientation as it advances waypoints.

Behavior:

- An actor follows its path from waypoint to waypoint, with its heading and speed blending smoothly between them.

Parameters:

- `actor`: Path motion actor to move.
- `pathState`: Path interpolation state with the nodes and blend values.

### Triggered_PathMotionNoOp

```c
void Triggered_PathMotionNoOp(u8 *platform, void *player);
```

Empty supporting platform hook.

Behavior:

- Does nothing, so a platform that uses it has no extra step for its rider.

Parameters:

- `platform`: Platform, unused.
- `player`: Player, unused.

### Triggered_SelectMotionSound

```c
s32 Triggered_SelectMotionSound(void *context, struct TriggeredMotionSoundOption *option);
```

Chooses the motion sound id from the option's kind and variant.

Behavior:

- The caller gets the sound that suits the motion's kind and variant.

Parameters:

- `context`: Caller context, unused.
- `option`: Sound option with the kind and variant.

Returns: The sound id.

### Triggered_TestActorStateCallback

```c
void Triggered_TestActorStateCallback(int actorHandle);
```

Tests the actor's world state bit and discards the result.

Behavior:

- Does nothing visible, because the answer is thrown away.

Parameters:

- `actorHandle`: Actor to test.

### Triggered_InitializeMotionState

```c
void Triggered_InitializeMotionState(void *object, void *state);
```

Installs the triggered motion tables and initializes the motion state from the definition's speed.

Behavior:

- A triggered motion gets its handlers and starts at the speed of its definition.

Parameters:

- `object`: Player whose definition is read.
- `state`: Motion state to initialize.

### Triggered_ResetMotionState

```c
void Triggered_ResetMotionState(void *object, void *state);
```

Resets the motion state to 0, requests state 0 and, for a route mode of 1, requests state 4 toward the start.

Behavior:

- A triggered motion returns to rest, and a route mode of one sends the platform back toward its start.

Parameters:

- `object`: Player to reset.
- `state`: Motion state to reset.

---

## Related

- Uses: [Include/Ai/Devices/Movingai/movingai](../../../Include/Ai/Devices/Movingai/movingai.md), [movingai_layouts](../../../Include/Ai/Devices/movingai_layouts.md), [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [listheader](../../../Include/Common/listheader.md), [shared_voidcallback](../../../Include/Common/shared_voidcallback.md), [world](../../../Include/Common/world.md), [pak_load](../../../Include/Menu/pak_load.md), [Include/Render/movingai](../../../Include/Render/movingai.md), [track_drawtrackoverlay](../../../Include/Track/track_drawtrackoverlay.md), [types](../../../Include/types.md), [gregion](../../Engine/gregion.md), [Source/Engine/session](../../Engine/session.md)
- Used By: none
- Related Blobs: none
