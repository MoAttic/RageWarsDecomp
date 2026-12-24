<!-- cakeunbake:generated, do not edit by hand -->

[Prev](movingai.md) | [Up](../../../Home.md) | [Next](spawnai.md)

# playermatrix

Source: `Source/Ai/Devices/playermatrix.c`

## Data

None.

## Functions

### Device_BuildPlayerMatrix

```c
void Device_BuildPlayerMatrix(void *object, void *state);
```

Builds an actor's model matrix from its pose, scale and position.

Behavior:

- Composes roll from `state->pitch`, pitch from `state->yaw` and yaw from the actor's heading into the actor's matrix, applies its scale, limits the actor's position vector to length 20000 (writing it back), translates by it and swaps the up and forward axes.

Parameters:

- `object`: Actor whose matrix is written and whose position may be clamped.
- `state`: The actor's state record.

### PlayerMatrix_UpdateTriggeredMotion

```c
void PlayerMatrix_UpdateTriggeredMotion(Player *mover, ActorMotionState *rider);
```

Pointer hazard: The definition pointer is not NULL checked.

Runs one frame of a triggered platform while its state bit is set.

Behavior:

- With the bit clear, clears actor flags 0x10000 and 0x100 and returns. Otherwise sets flag 0x10000, calls the current state's update callback, adds `progressScale * g_frameElapsedTime` to `progress`, runs Triggered_UpdateTriggeredMotion and, unless `mode` is 4, Triggered_PositionPlatformRider.

Parameters:

- `mover`: Platform actor.
- `rider`: The actor's state record.

### PlayerMatrix_ClearUnsupportedOpenFlag

```c
void PlayerMatrix_ClearUnsupportedOpenFlag(void *actor, s32 *stateFlags);
```

Drops the open request of a mover whose definition does not keep it.

Behavior:

- Clears bit 0x10000 of `*stateFlags` unless transition flag 0x40 is set.

Parameters:

- `actor`: Actor whose definition is read.
- `stateFlags`: First word of the actor's state record.

### PlayerMatrix_UpdateOpeningDelay

```c
void PlayerMatrix_UpdateOpeningDelay(void *object, void *state);
```

Starts a mover opening once its conditions have held for the open delay.

Behavior:

- Conditions from the transition flags: 0x10 needs state flag 0x10000, 0x100 needs movement flag 0x40, 0x400 needs that flag clear. When they hold and the state timer reaches `openThreshold`, requests state 1. When they fail, zeroes the timer.

Parameters:

- `object`: Mover actor.
- `state`: The actor's state record.

### PlayerMatrix_DispatchOpenLinks

```c
void PlayerMatrix_DispatchOpenLinks(void *object, u32 *stateFlags);
```

Fires a mover's open links and drops the open request unless the definition keeps it.

Behavior:

- Dispatches links with event 0x10000, then clears bit 0x10000 of `*stateFlags` unless transition flag 0x40 is set.

Parameters:

- `object`: Mover actor.
- `stateFlags`: First word of the actor's state record.

### PlayerMatrix_AdvanceOpening

```c
void PlayerMatrix_AdvanceOpening(void *object, void *state);
```

Pointer hazard: `transitionTime` is not checked for 0.

Advances a mover's open fraction and switches it to the open state when complete.

Behavior:

- Unless blocked (transition flag 0x10000 with movement flag 0x40 set, 0x4000 with it clear, or movement flag 8), adds `g_frameElapsedTime / transitionTime` to `speed`. Requests state 2 once `speed` reaches `k_motionOpenCompletionSpeed`. The value is not clamped.

Parameters:

- `object`: Mover actor.
- `state`: The actor's state record.

### PlayerMatrix_ClearUnsupportedCloseFlag

```c
void PlayerMatrix_ClearUnsupportedCloseFlag(void *actor, s32 *stateFlags);
```

Drops the close request of a mover whose definition does not keep it.

Behavior:

- Clears bit 0x20000 of `*stateFlags` unless transition flag 0x80 is set.

Parameters:

- `actor`: Actor whose definition is read.
- `stateFlags`: First word of the actor's state record.

### PlayerMatrix_UpdateClosingDelay

```c
void PlayerMatrix_UpdateClosingDelay(void *object, void *state);
```

Starts a mover closing once its conditions have held for the close delay.

Behavior:

- Conditions from the transition flags: 0x20 needs state flag 0x20000, 0x200 needs movement flag 0x40, 0x800 needs that flag clear. When they hold and the state timer reaches `closeThreshold`, requests state 3. When they fail, zeroes the timer.

Parameters:

- `object`: Mover actor.
- `state`: The actor's state record.

### PlayerMatrix_DispatchCloseLinks

```c
void PlayerMatrix_DispatchCloseLinks(void *object, u32 *stateFlags);
```

Fires a mover's close links and drops the close request unless the definition keeps it.

Behavior:

- Dispatches links with event 0x20000, then clears bit 0x20000 of `*stateFlags` unless transition flag 0x80 is set.

Parameters:

- `object`: Mover actor.
- `stateFlags`: First word of the actor's state record.

### PlayerMatrix_AdvanceClosing

```c
void PlayerMatrix_AdvanceClosing(void *object, void *state);
```

Pointer hazard: `transitionTime` is not checked for 0.

Lowers a mover's open fraction and returns it to the rest state when closed.

Behavior:

- Unless blocked (transition flag 0x20000 with movement flag 0x40 set, 0x8000 with it clear, or movement flag 8), subtracts `g_frameElapsedTime / transitionTime` from `speed`. Requests state 0 once `speed` is 0 or less. The value is not clamped.

Parameters:

- `object`: Mover actor.
- `state`: The actor's state record.

### PlayerMatrix_RequestOpen

```c
void PlayerMatrix_RequestOpen(struct Shared_Actor *actor, int *motionFlags);
```

Asks a mover to open.

Behavior:

- Sets actor flags 0x2100, sets request bit 0x10000 in the state record and requests state 1.

Parameters:

- `actor`: Mover actor.
- `motionFlags`: The actor's state record, whose first word holds the request bits.

### PlayerMatrix_RequestClose

```c
void PlayerMatrix_RequestClose(struct Shared_Actor *actor, int *motionFlags);
```

Asks a mover to close.

Behavior:

- Sets actor flags 0x2100, sets request bit 0x20000 in the state record and requests state 3.

Parameters:

- `actor`: Mover actor.
- `motionFlags`: The actor's state record, whose first word holds the request bits.

### PlayerMatrix_ActivateMotion

```c
void PlayerMatrix_ActivateMotion(struct Shared_Actor *actor);
```

Switches a mover on.

Behavior:

- Sets the actor's world state bit and actor flag 0x100.

Parameters:

- `actor`: Mover actor.

### PlayerMatrix_EnableEventActor

```c
void PlayerMatrix_EnableEventActor(void *event);
```

Pointer hazard: The level and actor indices are not range checked here.

Sets the saved state bit of the actor an event targets.

Behavior:

- Calls Scene_SetLevelActorStateBit with level `id`, actor index `key` and value 1.

Parameters:

- `event`: Actor motion event naming the target.

### PlayerMatrix_DeactivateMotion

```c
void PlayerMatrix_DeactivateMotion(struct Shared_Actor *actor);
```

Switches a mover off.

Behavior:

- Clears the actor's world state bit and actor flag 0x100.

Parameters:

- `actor`: Mover actor.

### PlayerMatrix_DisableEventActor

```c
void PlayerMatrix_DisableEventActor(void *event);
```

Pointer hazard: The level and actor indices are not range checked here.

Clears the saved state bit of the actor an event targets.

Behavior:

- Calls Scene_SetLevelActorStateBit with level `id`, actor index `key` and value 0.

Parameters:

- `event`: Actor motion event naming the target.

### PlayerMatrix_EnableCollisionFlags

```c
void PlayerMatrix_EnableCollisionFlags(void *object);
```

Sets an actor's presence flags.

Behavior:

- Sets actor flags 0x2100.

Parameters:

- `object`: Actor to change.

### PlayerMatrix_MarkOpenAndResetTimer

```c
void PlayerMatrix_MarkOpenAndResetTimer(LevelActor *actor, ActorMotionState *motionState);
```

Records an open request and restarts the open timer without changing state.

Behavior:

- Sets state flag 0x10000 and actor flags 0x2100 and zeroes `openTimer`.

Parameters:

- `actor`: Mover actor.
- `motionState`: The actor's state record.

### PlayerMatrix_MarkCloseRequested

```c
void PlayerMatrix_MarkCloseRequested(char *object, unsigned int *flags);
```

Records a close request without changing state.

Behavior:

- Sets bit 0x20000 of `*flags` and actor flags 0x2100.

Parameters:

- `object`: Mover actor.
- `flags`: First word of the actor's state record.

### PlayerMatrix_ClearCollisionBit

```c
s32 PlayerMatrix_ClearCollisionBit(void *player);
```

Clears actor flag 0x2000.

Behavior:

- Clears only that bit of the actor's flags word.

Parameters:

- `player`: Actor to change.

Returns: The updated flags word.

---

## Related

- Uses: [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [world](../../../Include/Common/world.md), [actor_motion_event](../../../Include/World/actor_motion_event.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
