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

Pointer hazard: An option value above 6 makes the percentage negative, and 2^32 is then added to it; 6 gives a delay of 0.

Picks the random wait before a triggered spawner next fires.

Behavior:

- Stores a random value between the definition's `intervalMinimum` and `intervalMaximum` in the state delay (`speed`). When `g_gameSettings.local` is nonzero and the session option `sessionOptionResetMode` is `n >= 3`, replaces it with `delay * k_triggerDelayPercentScale * (100 - (n - 2) * 25)`.

Parameters:

- `levelActor`: Actor whose definition is read.
- `actorMotionState`: The actor's state record.

### MovingAI_UpdateTriggerDelay

```c
void MovingAI_UpdateTriggerDelay(LevelActor *actor, ActorMotionState *motionState);
```

Fires a triggered spawner once its wait has elapsed and it is allowed to spawn.

Behavior:

- Zeroes the state timer and returns when the generator `kind` is 0 and either id field is -1, when the live spawn count (`motionState->animation`) equals the definition's `maxActive` limit, or when definition flag 2 and actor flag 0x200 are both set. Returns without touching the timer when definition flag 1 is clear and `remainingCount` is not above 0. Otherwise requests state 1 once the timer reaches the delay (`speed`).

Parameters:

- `actor`: Actor whose definition and flags are read.
- `motionState`: The actor's state record.

### MovingAI_RequestInactiveOnEvent

```c
void MovingAI_RequestInactiveOnEvent(void *actor, struct WeaponEventSource *eventSource);
```

Returns an actor to state 0 once an animation cycle of its current state has finished.

Behavior:

- Requests state 0 when the byte at offset 0xCB (`eventEnabled`, the finished cycle count) is nonzero.

Parameters:

- `actor`: Actor to change.
- `eventSource`: The actor's state record.

### MovingAI_IsActorStateActive

```c
int MovingAI_IsActorStateActive(int actor);
```

Reports whether an actor's saved state bit is set.

Behavior:

- Reads the bit with Rumble_TestActorStateBit on `g_world`.

Parameters:

- `actor`: Address of the level actor.

Returns: 1 when the bit is set, otherwise 0.

### MovingAI_SetActorStateActive

```c
void MovingAI_SetActorStateActive(void *actor);
```

Sets an actor's saved state bit.

Behavior:

- Calls Rumble_SetActorStateBit on `g_world` with value 1.

Parameters:

- `actor`: Level actor to mark.

### MovingAI_EnableTriggerActor

```c
void MovingAI_EnableTriggerActor(Trigger *trigger);
```

Pointer hazard: The level and actor indices are not range checked here.

Sets the saved state bit of the actor a trigger targets.

Behavior:

- Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 1.

Parameters:

- `trigger`: Trigger naming the target level and actor.

### MovingAI_ClearActorStateActive

```c
void MovingAI_ClearActorStateActive(void *actor);
```

Clears an actor's saved state bit.

Behavior:

- Calls Rumble_SetActorStateBit on `g_world` with value 0.

Parameters:

- `actor`: Level actor to unmark.

### MovingAI_DisableTriggerActor

```c
void MovingAI_DisableTriggerActor(Trigger *trigger);
```

Pointer hazard: The level and actor indices are not range checked here.

Clears the saved state bit of the actor a trigger targets.

Behavior:

- Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 0.

Parameters:

- `trigger`: Trigger naming the target level and actor.

### MovingAI_SpawnConfiguredModelEffect

```c
void MovingAI_SpawnConfiguredModelEffect(LevelActor *actor, ActorMotionState *owner, Params params, s32 kind);
```

Spawns one model effect for a spawner and charges it against the spawner's budget.

Behavior:

- Skips kind 3031 while CTF is on and a player carries the flag. In controller mode 1, kind 5000 becomes `g_currentStagePreset->recorded + 5000`, and nothing spawns if that is 5000. Spawns through SetN64_SpawnModelEffect with `owner->animation` as the live counter and the actor's `position1` as rotation. On success it zeroes the new effect's state, decrements `owner->remainingCount` and spawns effect group 285 on it.

Parameters:

- `actor`: Spawning actor.
- `owner`: The spawner's state record.
- `params`: Spawn position (`v`) and effect owner (`owner`).
- `kind`: Model id to spawn.

### MovingAI_SpawnConfiguredSceneEffect

```c
void MovingAI_SpawnConfiguredSceneEffect(LevelActor *actor, ActorMotionState *spawnState, Triple spawnPosition, Triple spawnColor, struct Node75 *spawnOwner, s32 spawnId, struct ActorDefinitionHeader *definition);
```

Spawns one scene effect for a spawner and charges it against the spawner's budget.

Behavior:

- Calls Animpool_SpawnSceneEffect with variant 0, the actor's `yaw` as scale, its `position1` as direction and `spawnState->animation` as the live counter; decrements `remainingCount` when an effect results.

Parameters:

- `actor`: Spawning actor.
- `spawnState`: The spawner's state record.
- `spawnPosition`: Spawn position.
- `spawnColor`: Color (velocity) vector of the effect.
- `spawnOwner`: Owner word of the effect.
- `spawnId`: Effect model id.
- `definition`: Actor definition of the effect; null spawns nothing.

### MovingAI_SpawnSceneEffectAtPosition

```c
void MovingAI_SpawnSceneEffectAtPosition(void *actor, ActorMotionState *spawnState, Triple effectPosition, s32 spawnFlags, s32 effectKind);
```

Spawns a particle group for a spawner and charges each particle against the spawner's budget.

Behavior:

- Calls Particle_SpawnEffectGroup on the actor particle system with `spawnState->animation` as the live counter, the actor's `position1` as inherited velocity and its rotation, then subtracts the returned count from `remainingCount`.

Parameters:

- `actor`: Level actor that is the source and owner.
- `spawnState`: The spawner's state record.
- `effectPosition`: Spawn position.
- `spawnFlags`: Unused.
- `effectKind`: Effect group id.

### MovingAI_CanSpawnActorKind

```c
s32 MovingAI_CanSpawnActorKind(s32 actorKind);
```

Gates the spawning of kind 2127; every other kind is always allowed.

Behavior:

- For 2127, refuses when any actor in `g_spawnedActorList` has definition kind 4, or when any human player holds ammo in slot 5.

Parameters:

- `actorKind`: Kind about to be spawned.

Returns: 1 when the spawn is allowed, otherwise 0.

### MovingAI_RequestMotionAnimation

```c
void MovingAI_RequestMotionAnimation(void *actor, ActorMotionState *motionState, s32 animation);
```

Starts an animation of a given kind on a moving device from the beginning.

Behavior:

- Sets the state record's `ai.modeLastFrame` to -1, zeroes `animationPlayed`, stores `animation`, requests a variant of that animation kind (allowed during a blend) and advances the actor's root motion once.

Parameters:

- `actor`: Actor to animate.
- `motionState`: The actor's state record.
- `animation`: Animation kind.

### MovingAI_InitializeMotionDispatch

```c
void MovingAI_InitializeMotionDispatch(LevelActor *actor, ActorMotionState *motionState);
```

Installs the handlers and actor flags of a moving device.

Behavior:

- Stores the moving state table and update entry, sets actor flags 0x01000000, 0x02000000 and 0x20000, and also 0x10000000 when `g_gameSettings.local` is 0. For actor type 1107 during sequence request 111 it installs `g_triggeredVariantDrawRomEntry` at offset 0x10C (`secondaryUpdate`, the draw slot).

Parameters:

- `actor`: Actor being initialized.
- `motionState`: The actor's state record.

### MovingAI_InitializeDeviceHealth

```c
void MovingAI_InitializeDeviceHealth(LevelActor *actor, Dest *deviceState);
```

Pointer hazard: The definition pointer is not NULL checked.

Initializes the health and charge of a device.

Behavior:

- Copies the definition's health to the state record, requests state 0, sets `charge` and `initialCharge` to `k_deviceInitialCharge`, and clears actor flags 0x2000 and 0x100 when the world state bit is set.

Parameters:

- `actor`: Actor whose definition is read.
- `deviceState`: The actor's state record.

### MovingAI_InvokeOwnerCallback

```c
void MovingAI_InvokeOwnerCallback(void *callbackContext, ActorMotionState *callbackOwner);
```

Runs the update callback of the actor's current state.

Behavior:

- Calls `callbackOwner->ai.modeInfo->update(callbackContext, callbackOwner)` when both pointers are set.

Parameters:

- `callbackContext`: Actor passed to the callback.
- `callbackOwner`: State record whose current state entry holds the callback.

### MovingAI_GetDeviceHealth

```c
int MovingAI_GetDeviceHealth(void *ownerActor, Dest *deviceState);
```

Returns the definition health cached in a device's state record.

Behavior:

- Reads `definitionHealth` without changing anything.

Parameters:

- `ownerActor`: Unused.
- `deviceState`: State record to read.

Returns: The value stored by MovingAI_InitializeDeviceHealth.

### MovingAI_DeviceHealthNoOp

```c
void MovingAI_DeviceHealthNoOp(void);
```

Empty handler used where a device needs no health step.

Behavior:

- Does nothing.

### Triggered_StartTriggerAnimation

```c
void Triggered_StartTriggerAnimation(void *actor, void *motionState, Trigger *trigger);
```

Plays the animation a trigger names on its target and marks the target off.

Behavior:

- Starts animation kind `trigger->trackArgument` through MovingAI_RequestMotionAnimation, sets actor flags 0x2100, advances the root motion a second time and clears the actor's world state bit.

Parameters:

- `actor`: Target actor.
- `motionState`: The target's state record.
- `trigger`: Trigger whose argument selects the animation.

### Triggered_ClearCollisionAndActivate

```c
void Triggered_ClearCollisionAndActivate(LevelActor *actor);
```

Removes a triggered actor and records it as activated.

Behavior:

- Clears actor flags 0x2000 and 0x100 and sets the actor's world state bit.

Parameters:

- `actor`: Actor to change.

### Triggered_EnableTriggeredActorState

```c
void Triggered_EnableTriggeredActorState(Trigger *trigger);
```

Pointer hazard: The level and actor indices are not range checked here.

Sets the saved state bit of the actor a trigger targets.

Behavior:

- Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 1.

Parameters:

- `trigger`: Trigger naming the target level and actor.

### Triggered_DeactivateForSequence

```c
void Triggered_DeactivateForSequence(LevelActor *actor, s32 *sequenceFlags);
```

Makes an actor present and marks it off, flagging its state record while a cinematic sequence runs.

Behavior:

- Sets actor flags 0x2100, sets bit 0x200 of `*sequenceFlags` when Cinema_IsSequenceInWindow is true, advances the root motion and clears the actor's world state bit.

Parameters:

- `actor`: Actor to change.
- `sequenceFlags`: First word of the actor's state record.

### Triggered_DisableTriggeredActorState

```c
void Triggered_DisableTriggeredActorState(Trigger *trigger);
```

Pointer hazard: The level and actor indices are not range checked here.

Clears the saved state bit of the actor a trigger targets.

Behavior:

- Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 0.

Parameters:

- `trigger`: Trigger naming the target level and actor.

### Triggered_RequestTrackAndDeactivate

```c
void Triggered_RequestTrackAndDeactivate(struct LevelActor *actor, s32 unusedContext, s32 trackRequest);
```

Requests an actor's track resources, makes the actor present and marks it off.

Behavior:

- Calls Track_RequestTrackByIds for the actor, sets actor flags 0x2100 and clears its world state bit.

Parameters:

- `actor`: Track owner.
- `unusedContext`: Unused.
- `trackRequest`: Address of the track request ids.

### Triggered_RequestTrackById

```c
void Triggered_RequestTrackById(s32 trackRequest);
```

Requests track resources that have no owning actor.

Behavior:

- Calls Track_RequestTrackByIds with a NULL owner.

Parameters:

- `trackRequest`: Address of the track request ids.

### Triggered_SetPairedDefinitionBytes

```c
void Triggered_SetPairedDefinitionBytes(LevelActor *actor, int unusedContext, Trigger *triggerRecord);
```

Pointer hazard: The definition pointer is not NULL checked.

Overwrites both paired selector bytes of an actor's definition with a trigger's argument.

Behavior:

- Writes the low byte of `triggerRecord->trackArgument` to the definition's `first` (0x0E) and `second` (0x10) bytes. The write changes the definition data, not a per-actor copy.

Parameters:

- `actor`: Actor whose definition is changed.
- `unusedContext`: Unused.
- `triggerRecord`: Trigger that supplies the byte.

### Triggered_DrawAnimatedVariants

```c
void Triggered_DrawAnimatedVariants(char *actor, void *renderContext, Rec *info);
```

Draws every model variant of a multi-variant actor with its shadow.

Behavior:

- For each index below the signed count at `modelCount`, requests that model variant; when it is available, stores it in `info->first` and `info->second`, draws the shadow and draws the model with the actor's matrices, lighting and render pass.

Parameters:

- `actor`: Level actor to draw.
- `renderContext`: Passed to the shadow draw.
- `info`: Draw settings, overwritten per variant.

### Triggered_UpdateTriggeredMotion

```c
void Triggered_UpdateTriggeredMotion(LevelActor *actor, ActorMotionState *motion);
```

Runs the wait, shake, move and return stages of a triggered platform and records its vertical offset.

Behavior:

- Stage (`motion->ai.action`) 0: if segment flags 0x400000 or 0x800000 are set, accumulates `triggerTime` (with flag 0x04000000 only while `motionState` bit 0x40 holds, else after bit 0x20 first starts it) and at `triggerDelay` picks stage 3 (flag 0x01000000), 1 (0x400000) or 4. Stage 3 sets random shake of up to 0.512 per axis for more than 45 time units, then goes to 1 or 4. Stage 1 moves toward `-displacement` over `duration` with cosine easing; at the end flag 0x02000000 clears actor flag 0x2000, otherwise it goes to stage 2 subject to flags 0x08000000 and 0x10000000 and bit 0x40. Stage 2 moves back and returns to 0. Stage 4 moves and stays, clearing actor flag 0x2000 if flag 0x02000000 is set. A stage change sets `motion->ai.modeLastFrame` to -1.

Parameters:

- `actor`: Platform actor with the definition segment and input bits.
- `motion`: The actor's state record; `shake` receives the offset.

Note: The x and z shake values from stage 3 are never cleared here, so the platform keeps the last random horizontal offset through the later stages.

### Triggered_PositionPlatformRider

```c
void Triggered_PositionPlatformRider(LevelActor *actor, ActorMotionState *rider);
```

Computes a platform's position and facing for this frame from its progress along its motion segment.

Behavior:

- Clamps `rider->ai.speed` to 0..1 (cosine eased unless `linear`), builds the end point from `base` plus `rise` and, if `radial`, a `radius`/`heading` circle offset, and interpolates into `rider->ai.carried`. Adds a height bob (`bobMode` 0: one sine; 1: four detuned sines) and the shake offsets. `yawMode` 0 sets the yaw from the progress; 2, and 1 unless path option 0x400 is set, spins it by `yaw / 15` per call. When `radial` is 0 it also sets the height of the region node group from the offset.

Parameters:

- `actor`: Platform actor whose yaw and region height are written.
- `rider`: The actor's state record; `carried` receives the position.

### Triggered_AdvancePathMotion

```c
void Triggered_AdvancePathMotion(LevelActor *actor, PathMotionInterpolationState *pathState);
```

Pointer hazard: The route cursor's point pointers are not NULL checked.

Steers a path-following actor toward its route point, blending direction, speed and angles, and computes its next position.

Behavior:

- Within 10.24 times the target's arrival radius (at least 3), advances the route cursor, saves the current direction and angles as blend origins and returns. Otherwise blends the direction (curved when next point flag 2 is set) and normalizes it. With point flag 1 the actor brakes, pauses for `pauseDuration * 15` and accelerates again; without it the speed eases toward `targetSpeed`. actor `motionState` bit 8 forces speed 0. Writes `motion.ai.carried` (position plus direction, speed and frame time). Point flag 8 sets the yaw toward its heading, else the actor turns toward `motion.ai.carried`; flags 4 and 0x10 drive the two other angles.

Parameters:

- `actor`: Path actor; only its yaw is written here directly or through the turn helper.
- `pathState`: Path interpolation state of the actor.

Note: Angle interpolation toward the point's degrees values does not wrap the difference.

### Triggered_PathMotionNoOp

```c
void Triggered_PathMotionNoOp(u8 *platform, void *player);
```

Empty handler used where a platform needs no extra rider step.

Behavior:

- Does nothing.

Parameters:

- `platform`: Unused.
- `player`: Unused.

### Triggered_SelectMotionSound

```c
s32 Triggered_SelectMotionSound(void *context, struct TriggeredMotionSoundOption *option);
```

Chooses the sound of a triggered motion from its stage and mode.

Behavior:

- Reads the stage `motion.ai.action` (offset 0x37) and mode `motion.ai.mode` (offset 0x34) of the option record.

Parameters:

- `context`: Unused.
- `option`: The actor's state record viewed as sound options.

Returns: For stage 0: 21110 when the mode is 1 or 3, else 21100. Stages 1 and 2: 21140. Stage 3: 21120. Stage 4: 21130. Any other stage: 21100.

### Triggered_TestActorStateCallback

```c
void Triggered_TestActorStateCallback(int actorHandle);
```

Callback that reads an actor's state bit and ignores it.

Behavior:

- Calls Rumble_TestActorStateBit and discards the result; it changes nothing.

Parameters:

- `actorHandle`: Address of the level actor.

### Triggered_InitializeMotionState

```c
void Triggered_InitializeMotionState(void *object, void *state);
```

Initializes the state record of a triggered motion actor.

Behavior:

- Installs the triggered state table and the update and transform entries, zeroes the yaw, pitch, counters and `openTimer`, sets `speed` to the definition speed and `progress` to that speed times `k_triggeredInitialMotionScale`, and clears actor flag 0x2000 when motion definition flag 4 is set.

Parameters:

- `object`: Actor whose definition is read.
- `state`: The actor's state record.

### Triggered_ResetMotionState

```c
void Triggered_ResetMotionState(void *object, void *state);
```

Returns a triggered motion actor to rest.

Behavior:

- Sets `ai.action` (stage) to 0 and requests state 0. When `routeMode` is 1 it sets `destination` to `start` and requests state 4. Clears actor flag 0x100 when the world state bit is clear.

Parameters:

- `object`: Actor to reset.
- `state`: The actor's state record.

---

## Related

- Uses: [Include/Ai/Devices/Movingai/movingai](../../../Include/Ai/Devices/Movingai/movingai.md), [movingai_layouts](../../../Include/Ai/Devices/movingai_layouts.md), [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [listheader](../../../Include/Common/listheader.md), [rec](../../../Include/Common/rec.md), [Include/Common/results](../../../Include/Common/results.md), [world](../../../Include/Common/world.md), [pak_load](../../../Include/Menu/pak_load.md), [Include/Render/movingai](../../../Include/Render/movingai.md), [track_drawtrackoverlay](../../../Include/Track/track_drawtrackoverlay.md), [types](../../../Include/types.md), [gregion](../../Engine/gregion.md), [Source/Engine/session](../../Engine/session.md)
- Used By: none
- Related Blobs: none
