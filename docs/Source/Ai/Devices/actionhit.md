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

Applies the descriptor hit rule to a breakable, raising the hit event when the scaled count allows, then updates the contact response timer.

Behavior:

- A breakable object reacts to hits by its rule, raising its hit event when enough hits land.

Parameters:

- `ctx`: Breakable hit context with the descriptor, hit counts and limits.
- `hit`: Motion state with the contact team, speed and timer.

### Action_ResolveBreakableHit

```c
void Action_ResolveBreakableHit(void *breakableHitContext, ActorMotionState *hitState);
```

Destroys a breakable after a hit when it is forced or the scaled hit count reaches its limit for the hit's team, raising event 7.

Behavior:

- A breakable object is destroyed once forced or once enough hits land.

Parameters:

- `breakableHitContext`: Breakable hit context with the descriptor, hit counts and limits.
- `hitState`: Hit state with the team and active flag.

### Action_SetEnterHandler

```c
void Action_SetEnterHandler(void *ownerActor, Dest *dispatchState);
```

Installs the action enter dispatch table and enter entry in the dispatch state.

Behavior:

- An action actor gets its enter handlers, so it reacts when it enters a state.

Parameters:

- `ownerActor`: Owner actor, unused.
- `dispatchState`: Dispatch state that receives the table and enter handler.

### Action_ToggleActorState

```c
void Action_ToggleActorState(void *actor, void *requestContext);
```

Requests actor state 0 when its world state bit is set, otherwise state 1.

Behavior:

- An actor that is on switches off, and one that is off switches on.

Parameters:

- `actor`: Actor to toggle.
- `requestContext`: State controller passed to the state request.

### Action_InvokeOwnerCallback

```c
void Action_InvokeOwnerCallback(void *callbackContext, Shared_CallbackOwner *callbackOwner);
```

Calls the owner hook's callback when one is set.

Behavior:

- An owner with a callback gets it called, and an owner without one is unaffected.

Parameters:

- `callbackContext`: Context passed to the callback.
- `callbackOwner`: Callback owner holding the hook.

### Action_ActivateActorAndClearMotion

```c
void Action_ActivateActorAndClearMotion(void *actor, ActorMotionState *motionState);
```

Sets the actor's world state bit, dispatches its links, clears its motion speed and recycles its particles.

Behavior:

- An actor switches on, tells its links, stops moving and releases its particles.

Parameters:

- `actor`: Actor to activate.
- `motionState`: Motion state whose speed is cleared.

### Action_DeactivateBreakable

```c
void Action_DeactivateBreakable(BreakableHitContext *breakableHitContext);
```

Clears the breakable's world state bit, dispatches its deactivation links and recycles its particles.

Behavior:

- A breakable switches off, tells its links and releases its particles.

Parameters:

- `breakableHitContext`: Breakable to deactivate.

### Action_RequestInactiveState

```c
void Action_RequestInactiveState(void *actor, void *eventSource);
```

Requests actor state 0.

Behavior:

- The actor is asked to switch off.

Parameters:

- `actor`: Actor to change.
- `eventSource`: State controller passed to the state request.

### Action_EnableTriggerActor

```c
void Action_EnableTriggerActor(Trigger *trigger);
```

Sets the world state bit of the trigger's actor.

Behavior:

- The actor the trigger controls is switched on.

Parameters:

- `trigger`: Trigger with the owner and actor.

### Action_RequestActiveState

```c
void Action_RequestActiveState(void *actor, void *eventSource);
```

Requests actor state 1.

Behavior:

- The actor is asked to switch on.

Parameters:

- `actor`: Actor to change.
- `eventSource`: State controller passed to the state request.

### Action_DisableTriggerActor

```c
void Action_DisableTriggerActor(Trigger *trigger);
```

Clears the world state bit of the trigger's actor.

Behavior:

- The actor the trigger controls is switched off.

Parameters:

- `trigger`: Trigger with the owner and actor.

### Action_IsActorStateActive

```c
int Action_IsActorStateActive(int actor);
```

Reports whether the actor's world state bit is set.

Behavior:

- A nonzero result means the actor is switched on in the world.

Parameters:

- `actor`: Actor to test.

Returns: 1 when the bit is set, otherwise 0.

### Action_NotifyActorActivated

```c
void Action_NotifyActorActivated(LevelActor *actor);
```

Raises event 6 at the actor's position and sets its world state bit.

Behavior:

- Switching an actor on raises an event where it stands, and the actor counts as on.

Parameters:

- `actor`: Actor that was activated.

### Action_NotifyActorDeactivated

```c
void Action_NotifyActorDeactivated(LevelActor *actor);
```

Raises event 7 at the actor's position and clears its world state bit.

Behavior:

- Switching an actor off raises an event where it stands, and the actor counts as off.

Parameters:

- `actor`: Actor that was deactivated.

### Action_RaiseMotionSpeed

```c
void Action_RaiseMotionSpeed(void *ownerActor, char *object, float value);
```

Raises the motion speed to the value, restarting the timer from rest, when the value is zero or higher than the speed.

Behavior:

- The actor's motion speed rises to the given value, restarting from rest when needed.

Parameters:

- `ownerActor`: Owner actor, unused.
- `object`: Motion state to change.
- `value`: Speed to apply.

### Action_TestScaledTriggerRange

```c
int Action_TestScaledTriggerRange(ActorTriggerRangeView *actor, Cell *cell, float scale);
```

Reports whether the actor on the cell is within the scaled trigger range.

Behavior:

- A nonzero result means the actor is close enough to set off the trigger at the given range scale.

Parameters:

- `actor`: Trigger range view with the levels and ranges.
- `cell`: Cell with the position and open flag.
- `scale`: Scale applied to the level values.

Returns: 1 when in range, otherwise 0.

---

## Related

- Uses: [Include/Ai/Devices/Actionhit/actionhit](../../../Include/Ai/Devices/Actionhit/actionhit.md), [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [game_session](../../../Include/Common/game_session.md), [listheader](../../../Include/Common/listheader.md), [shared_voidcallback](../../../Include/Common/shared_voidcallback.md), [world](../../../Include/Common/world.md), [types](../../../Include/types.md), [events](../../Engine/events.md)
- Used By: none
- Related Blobs: none
