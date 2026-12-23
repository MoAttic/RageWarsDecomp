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

Builds the player's matrix from the roll, pitch and yaw, scales it by the player's scale, translates it to the position and swaps the up and forward axes.

Behavior:

- The caller gets the player's pose as a matrix with its roll, pitch, yaw, scale and position.

Parameters:

- `object`: Player whose matrix is built.
- `state`: Motion state with the pitch and yaw.

### PlayerMatrix_UpdateTriggeredMotion

```c
void PlayerMatrix_UpdateTriggeredMotion(Player *mover, ActorMotionState *rider);
```

Advances a triggered mover while its world state bit is set, running its step hook and motion update and positioning its rider.

Behavior:

- A triggered mover runs its motion each frame while it is switched on and carries its rider along.

Parameters:

- `mover`: Player moved by the motion.
- `rider`: Motion state with the hooks and progress.

### PlayerMatrix_ClearUnsupportedOpenFlag

```c
void PlayerMatrix_ClearUnsupportedOpenFlag(void *actor, s32 *stateFlags);
```

Clears flag 0x10000 of the state word unless the actor's motion supports the open flag 0x40.

Behavior:

- A mover that cannot open drops its pending open request.

Parameters:

- `actor`: Level actor whose definition is read.
- `stateFlags`: State flag word to change.

### PlayerMatrix_UpdateOpeningDelay

```c
void PlayerMatrix_UpdateOpeningDelay(void *object, void *state);
```

Requests the open state once the timer passes the open threshold and the transition flags allow it, otherwise resets the timer.

Behavior:

- A mover starts opening after its wait, provided the transition flags allow it, and otherwise the wait restarts.

Parameters:

- `object`: Player whose definition and movement flags are read.
- `state`: Motion state with the timer and flags.

### PlayerMatrix_DispatchOpenLinks

```c
void PlayerMatrix_DispatchOpenLinks(void *object, u32 *stateFlags);
```

Dispatches the open links of the player and clears flag 0x10000 of the state unless the motion supports it.

Behavior:

- Opening tells every linked object about it, and a mover that cannot open drops its pending request.

Parameters:

- `object`: Player whose definition is read.
- `stateFlags`: State flag word to change.

### PlayerMatrix_AdvanceOpening

```c
void PlayerMatrix_AdvanceOpening(void *object, void *state);
```

Advances the opening speed by the frame time over the transition time when allowed and requests state 2 when it is complete.

Behavior:

- A mover speeds up as it opens over its transition time, and it moves on to the next state when fully open.

Parameters:

- `object`: Player whose definition and movement flags are read.
- `state`: Motion state whose speed is advanced.

### PlayerMatrix_ClearUnsupportedCloseFlag

```c
void PlayerMatrix_ClearUnsupportedCloseFlag(void *actor, s32 *stateFlags);
```

Clears flag 0x20000 of the state word unless the actor's motion supports the close flag 0x80.

Behavior:

- A mover that cannot close drops its pending close request.

Parameters:

- `actor`: Level actor whose definition is read.
- `stateFlags`: State flag word to change.

### PlayerMatrix_UpdateClosingDelay

```c
void PlayerMatrix_UpdateClosingDelay(void *object, void *state);
```

Requests the close state once the timer passes the close threshold and the transition flags allow it, otherwise resets the timer.

Behavior:

- A mover starts closing after its wait, provided the transition flags allow it, and otherwise the wait restarts.

Parameters:

- `object`: Player whose definition and movement flags are read.
- `state`: Motion state with the timer and flags.

### PlayerMatrix_DispatchCloseLinks

```c
void PlayerMatrix_DispatchCloseLinks(void *object, u32 *stateFlags);
```

Dispatches the close links of the player and clears flag 0x20000 of the state unless the motion supports it.

Behavior:

- Closing tells every linked object about it, and a mover that cannot close drops its pending request.

Parameters:

- `object`: Player whose definition is read.
- `stateFlags`: State flag word to change.

### PlayerMatrix_AdvanceClosing

```c
void PlayerMatrix_AdvanceClosing(void *object, void *state);
```

Lowers the closing speed by the frame time over the transition time when allowed and requests state 0 when it reaches zero.

Behavior:

- A mover slows down as it closes over its transition time, and it rests when it has stopped.

Parameters:

- `object`: Player whose definition and movement flags are read.
- `state`: Motion state whose speed is lowered.

### PlayerMatrix_RequestOpen

```c
void PlayerMatrix_RequestOpen(struct Shared_Actor *actor, int *motionFlags);
```

Sets the collision flags and the open request flag and requests state 1.

Behavior:

- The mover is asked to open and becomes solid for the time it moves.

Parameters:

- `actor`: Actor to open.
- `motionFlags`: Motion flag word that receives the open request.

### PlayerMatrix_RequestClose

```c
void PlayerMatrix_RequestClose(struct Shared_Actor *actor, int *motionFlags);
```

Sets the collision flags and the close request flag and requests state 3.

Behavior:

- The mover is asked to close and becomes solid for the time it moves.

Parameters:

- `actor`: Actor to close.
- `motionFlags`: Motion flag word that receives the close request.

### PlayerMatrix_ActivateMotion

```c
void PlayerMatrix_ActivateMotion(struct Shared_Actor *actor);
```

Sets the actor's world state bit and flag 0x100.

Behavior:

- The mover is switched on in the world and ready to move.

Parameters:

- `actor`: Actor to activate.

### PlayerMatrix_EnableEventActor

```c
void PlayerMatrix_EnableEventActor(void *event);
```

Sets the world state bit of the event's actor.

Behavior:

- The actor an event controls is switched on.

Parameters:

- `event`: Actor motion event with the id and key.

### PlayerMatrix_DeactivateMotion

```c
void PlayerMatrix_DeactivateMotion(struct Shared_Actor *actor);
```

Clears the actor's world state bit and flag 0x100.

Behavior:

- The mover is switched off in the world and stops moving.

Parameters:

- `actor`: Actor to deactivate.

### PlayerMatrix_DisableEventActor

```c
void PlayerMatrix_DisableEventActor(void *event);
```

Clears the world state bit of the event's actor.

Behavior:

- The actor an event controls is switched off.

Parameters:

- `event`: Actor motion event with the id and key.

### PlayerMatrix_EnableCollisionFlags

```c
void PlayerMatrix_EnableCollisionFlags(void *object);
```

Sets the matrix state flags 0x2100 of the player.

Behavior:

- The mover becomes solid and visible.

Parameters:

- `object`: Player to change.

### PlayerMatrix_MarkOpenAndResetTimer

```c
void PlayerMatrix_MarkOpenAndResetTimer(LevelActor *actor, ActorMotionState *motionState);
```

Sets the open flag of the motion state and the collision flags of the actor and resets the open timer.

Behavior:

- The mover counts as open and becomes solid, and its open timer starts over.

Parameters:

- `actor`: Level actor whose flags are set.
- `motionState`: Motion state whose flag is set and timer reset.

### PlayerMatrix_MarkCloseRequested

```c
void PlayerMatrix_MarkCloseRequested(char *object, unsigned int *flags);
```

Sets the close request flag in the word and the collision flags of the actor.

Behavior:

- A close is requested and the mover becomes solid.

Parameters:

- `object`: Player to change.
- `flags`: Flag word that receives the close request.

### PlayerMatrix_ClearCollisionBit

```c
s32 PlayerMatrix_ClearCollisionBit(void *player);
```

Clears the collision flag 0x2000 of the player.

Behavior:

- The player stops colliding.

Parameters:

- `player`: Player to change.

Returns: The updated weapon flags.

---

## Related

- Uses: [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [world](../../../Include/Common/world.md), [actor_motion_event](../../../Include/World/actor_motion_event.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
