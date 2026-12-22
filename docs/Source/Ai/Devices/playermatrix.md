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

No docblock yet.

### PlayerMatrix_UpdateTriggeredMotion

```c
void PlayerMatrix_UpdateTriggeredMotion(Player *mover, ActorMotionState *rider);
```

No docblock yet.

### PlayerMatrix_ClearUnsupportedOpenFlag

```c
void PlayerMatrix_ClearUnsupportedOpenFlag(void *actor, s32 *stateFlags);
```

No docblock yet.

### PlayerMatrix_UpdateOpeningDelay

```c
void PlayerMatrix_UpdateOpeningDelay(void *object, void *state);
```

No docblock yet.

### PlayerMatrix_DispatchOpenLinks

```c
void PlayerMatrix_DispatchOpenLinks(void *object, u32 *stateFlags);
```

No docblock yet.

### PlayerMatrix_AdvanceOpening

```c
void PlayerMatrix_AdvanceOpening(void *object, void *state);
```

No docblock yet.

### PlayerMatrix_ClearUnsupportedCloseFlag

```c
void PlayerMatrix_ClearUnsupportedCloseFlag(void *actor, s32 *stateFlags);
```

No docblock yet.

### PlayerMatrix_UpdateClosingDelay

```c
void PlayerMatrix_UpdateClosingDelay(void *object, void *state);
```

No docblock yet.

### PlayerMatrix_DispatchCloseLinks

```c
void PlayerMatrix_DispatchCloseLinks(void *object, u32 *stateFlags);
```

No docblock yet.

### PlayerMatrix_AdvanceClosing

```c
void PlayerMatrix_AdvanceClosing(void *object, void *state);
```

No docblock yet.

### PlayerMatrix_RequestOpen

```c
void PlayerMatrix_RequestOpen(struct Shared_Actor *actor, int *motionFlags);
```

No docblock yet.

### PlayerMatrix_RequestClose

```c
void PlayerMatrix_RequestClose(struct Shared_Actor *actor, int *motionFlags);
```

No docblock yet.

### PlayerMatrix_ActivateMotion

```c
void PlayerMatrix_ActivateMotion(struct Shared_Actor *actor);
```

No docblock yet.

### PlayerMatrix_EnableEventActor

```c
void PlayerMatrix_EnableEventActor(void *event);
```

No docblock yet.

### PlayerMatrix_DeactivateMotion

```c
void PlayerMatrix_DeactivateMotion(struct Shared_Actor *actor);
```

No docblock yet.

### PlayerMatrix_DisableEventActor

```c
void PlayerMatrix_DisableEventActor(void *event);
```

No docblock yet.

### PlayerMatrix_EnableCollisionFlags

```c
void PlayerMatrix_EnableCollisionFlags(void *object);
```

Set the two matrix state flags in the word.

### PlayerMatrix_MarkOpenAndResetTimer

```c
void PlayerMatrix_MarkOpenAndResetTimer(LevelActor *actor, ActorMotionState *motionState);
```

No docblock yet.

### PlayerMatrix_MarkCloseRequested

```c
void PlayerMatrix_MarkCloseRequested(char *object, unsigned int *flags);
```

Set the fixed flags on the supplied object and word.

### PlayerMatrix_ClearCollisionBit

```c
s32 PlayerMatrix_ClearCollisionBit(void *player);
```

No docblock yet.

---

## Related

- Uses: [actor_motion_event](../../../Include/World/actor_motion_event.md)
- Used By: none
- Related Blobs: none
