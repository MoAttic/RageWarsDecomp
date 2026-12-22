<!-- cakeunbake:generated, do not edit by hand -->

[Prev](actionai.md) | [Up](../../../Home.md) | [Next](damageai.md)

# actionhit

Source: `Source/Ai/Devices/actionhit.c`

## Data

### struct BreakableContactRule

```c
struct BreakableContactRule
```

No docblock yet.

## Functions

### Action_UpdateBreakableHit

```c
void Action_UpdateBreakableHit(BreakableHitContext *ctx, ActorMotionState *hit);
```

No docblock yet.

### Action_ResolveBreakableHit

```c
void Action_ResolveBreakableHit(void *breakableHitContext, BreakableHitStateView *hitState);
```

No docblock yet.

### Action_SetEnterHandler

```c
void Action_SetEnterHandler(void *ownerActor, Dest *dispatchState);
```

No docblock yet.

### Action_ToggleActorState

```c
void Action_ToggleActorState(void *actor, void *requestContext);
```

No docblock yet.

### Action_InvokeOwnerCallback

```c
void Action_InvokeOwnerCallback(void *callbackContext, Shared_CallbackOwner *callbackOwner);
```

No docblock yet.

### Action_ActivateActorAndClearMotion

```c
void Action_ActivateActorAndClearMotion(void *actor, ActorMotionState *motionState);
```

No docblock yet.

### Action_DeactivateBreakable

```c
void Action_DeactivateBreakable(BreakableHitContext *breakableHitContext);
```

No docblock yet.

### Action_RequestInactiveState

```c
void Action_RequestInactiveState(void *actor, void *eventSource);
```

No docblock yet.

### Action_EnableTriggerActor

```c
void Action_EnableTriggerActor(Trigger *trigger);
```

No docblock yet.

### Action_RequestActiveState

```c
void Action_RequestActiveState(void *actor, void *eventSource);
```

No docblock yet.

### Action_DisableTriggerActor

```c
void Action_DisableTriggerActor(Trigger *trigger);
```

No docblock yet.

### Action_IsActorStateActive

```c
int Action_IsActorStateActive(int actor);
```

No docblock yet.

### Action_NotifyActorActivated

```c
void Action_NotifyActorActivated(LevelActor *actor);
```

Submit an object's three-word record, then attach it in mode one.

### Action_NotifyActorDeactivated

```c
void Action_NotifyActorDeactivated(LevelActor *actor);
```

Submit an object's three-word record, then attach it to the global owner.

### Action_RaiseMotionSpeed

```c
void Action_RaiseMotionSpeed(void *ownerActor, char *object, float value);
```

Update the floating state under its range rules.

### Action_TestScaledTriggerRange

```c
int Action_TestScaledTriggerRange(ActorTriggerRangeView *actor, Cell *cell, float scale);
```

Report whether the actor on the given cell is within the scaled trigger distance.

---

## Related

- Uses: [Include/Ai/Devices/Actionhit/actionhit](../../../Include/Ai/Devices/Actionhit/actionhit.md), [game_session](../../../Include/Common/game_session.md), [listheader](../../../Include/Common/listheader.md), [shared_voidcallback](../../../Include/Common/shared_voidcallback.md)
- Used By: none
- Related Blobs: none
