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

Raises the object's "on" event when its animation reaches the point set in its definition, and runs the delayed switch to state 1 that follows a finished animation cycle.

Behavior:

- Unless the definition byte at 0x1C (`damageFactor`) is -1, the test passes when the actor's animation count (0xE6) is 1. It also passes when both the current and next animation equal the state's chosen animation (`contactTeam`, 0xCA) and either a cycle has finished (`actionPending`, 0xCB) with no blend running (actor flag 0x400), or the animation time has reached `damageFactor / 127` of the frame count (the blend time and blend frames while blending with fewer than 3 frames). On a pass it dispatches event 6 at the actor's position and sets the world state bit. If definition flag 1 is set and `actionPending` is nonzero, it raises the state delay (`speed`) to the definition value at 0x18, restarting the timer if the delay was 0; a value of 0 cancels the delay. Finally requests state 1 when the delay is nonzero and the timer has reached it.

Parameters:

- `ctx`: The level actor, viewed as a hit context.
- `hit`: The actor's state record.

Note: The threshold test is not latched: event 6 is dispatched on every call for which it passes.

### Action_ResolveBreakableHit

```c
void Action_ResolveBreakableHit(void *breakableHitContext, ActorMotionState *hitState);
```

Raises the object's "off" event when its animation reaches the point set in its definition.

Behavior:

- Returns when the definition byte at 0x1D (`damageScale`) is -1. The test passes when the actor's animation count (0xE6) is 1, or when both the current and next animation equal the state's chosen animation (`contactTeam`) and either a cycle has finished (`actionPending`) with no blend running (actor flag 0x400), or the animation time has reached `damageScale * k_breakableDamageScale` of the frame count (blend time against blend frames while blending with fewer than 3 frames). On a pass it dispatches event 7 at the actor's position and clears the world state bit.

Parameters:

- `breakableHitContext`: The level actor, viewed as a hit context.
- `hitState`: The actor's state record.

### Action_SetEnterHandler

```c
void Action_SetEnterHandler(void *ownerActor, Dest *dispatchState);
```

Installs the state table and enter handler of an action object.

Behavior:

- Stores `g_actionEnterDispatchTable` in `table` and `g_actionEnterRomEntry` in `enter`.

Parameters:

- `ownerActor`: Unused.
- `dispatchState`: State record that receives both.

### Action_ToggleActorState

```c
void Action_ToggleActorState(void *actor, void *requestContext);
```

Toggles an action object according to its saved state bit.

Behavior:

- Requests state 0 when the world state bit is set, otherwise state 1. Does not write the bit itself.

Parameters:

- `actor`: Actor to toggle.
- `requestContext`: The actor's state record.

### Action_InvokeOwnerCallback

```c
void Action_InvokeOwnerCallback(void *callbackContext, Shared_CallbackOwner *callbackOwner);
```

Runs the update callback of the actor's current state.

Behavior:

- Calls `callbackOwner->hook->callback(callbackContext, callbackOwner)` when both pointers are set.

Parameters:

- `callbackContext`: Actor passed to the callback.
- `callbackOwner`: State record whose current state entry holds the callback.

### Action_ActivateActorAndClearMotion

```c
void Action_ActivateActorAndClearMotion(void *actor, ActorMotionState *motionState);
```

Pointer hazard: Only `active` of the event parameter pair is initialized; `count` is passed with stack contents.

Switches an object on, fires its links and cancels any pending state delay.

Behavior:

- Sets the world state bit, dispatches links with event 0x4000, zeroes the state record's delay (`speed`) and recycles the actor's particles. When `g_world.mode` is not 4 it also dispatches event 6 at the actor's position and sets actor flag 0x08000000.

Parameters:

- `actor`: Level actor to switch on.
- `motionState`: The actor's state record.

### Action_DeactivateBreakable

```c
void Action_DeactivateBreakable(BreakableHitContext *breakableHitContext);
```

Pointer hazard: Only `active` of the event parameter pair is initialized; `count` is passed with stack contents.

Switches an object off and fires its deactivation links.

Behavior:

- Clears the world state bit, dispatches links with event 0x8000 and recycles the actor's particles. When `g_world.mode` is not 4 it also dispatches event 7 at the actor's position and sets actor flag 0x08000000.

Parameters:

- `breakableHitContext`: Level actor to switch off.

### Action_RequestInactiveState

```c
void Action_RequestInactiveState(void *actor, void *eventSource);
```

Requests the inactive state.

Behavior:

- Calls Actor_RequestActorState with state 0.

Parameters:

- `actor`: Actor to change.
- `eventSource`: The actor's state record.

### Action_EnableTriggerActor

```c
void Action_EnableTriggerActor(Trigger *trigger);
```

Pointer hazard: The level and actor indices are not range checked here.

Sets the saved state bit of the actor a trigger targets.

Behavior:

- Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 1.

Parameters:

- `trigger`: Trigger naming the target level and actor.

### Action_RequestActiveState

```c
void Action_RequestActiveState(void *actor, void *eventSource);
```

Requests the active state.

Behavior:

- Calls Actor_RequestActorState with state 1.

Parameters:

- `actor`: Actor to change.
- `eventSource`: The actor's state record.

### Action_DisableTriggerActor

```c
void Action_DisableTriggerActor(Trigger *trigger);
```

Pointer hazard: The level and actor indices are not range checked here.

Clears the saved state bit of the actor a trigger targets.

Behavior:

- Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 0.

Parameters:

- `trigger`: Trigger naming the target level and actor.

### Action_IsActorStateActive

```c
int Action_IsActorStateActive(int actor);
```

Reports whether an actor's saved state bit is set.

Behavior:

- Reads the bit with Rumble_TestActorStateBit on `g_world`.

Parameters:

- `actor`: Address of the level actor.

Returns: 1 when the bit is set, otherwise 0.

### Action_NotifyActorActivated

```c
void Action_NotifyActorActivated(LevelActor *actor);
```

Pointer hazard: Only `active` of the event parameter pair is initialized; `count` is passed with stack contents.

Raises the activation event of an actor and records it as on.

Behavior:

- Dispatches event 6 at the actor's position with the actor as source and target, then sets its world state bit.

Parameters:

- `actor`: Actor that was activated.

### Action_NotifyActorDeactivated

```c
void Action_NotifyActorDeactivated(LevelActor *actor);
```

Pointer hazard: Only `active` of the event parameter pair is initialized; `count` is passed with stack contents.

Raises the deactivation event of an actor and records it as off.

Behavior:

- Dispatches event 7 at the actor's position with the actor as source and target, then clears its world state bit.

Parameters:

- `actor`: Actor that was deactivated.

### Action_RaiseMotionSpeed

```c
void Action_RaiseMotionSpeed(void *ownerActor, char *object, float value);
```

Lengthens or cancels the delay of the current state.

Behavior:

- When `value` is 0 or greater than the state record's delay (`speed`, 0x64), stores `value` there; if the old delay was 0 it first zeroes the state timer. A smaller nonzero value changes nothing.

Parameters:

- `ownerActor`: Unused.
- `object`: State record to change.
- `value`: New delay in state timer units; 0 cancels the delay.

### Action_TestScaledTriggerRange

```c
int Action_TestScaledTriggerRange(BreakableHitContext *actor, Cell *cell, float scale);
```

Tests whether the actor's current animation has reached a given fraction of its length.

Behavior:

- Passes when `actor->forced` (the animation count at 0xE6) is 1. Otherwise both the current and next animation (`teamIdFirst`, `teamIdSecond`) must equal `cell->motion.contactTeam` (the state's chosen animation), and then either `cell->motion.actionPending` (finished cycles) is nonzero with no blend running (flag 0x400), or the scaled frame count is not above the animation time (blend frames against blend time while blending with fewer than 3 frames).

Parameters:

- `actor`: The level actor, viewed as a hit context.
- `cell`: The actor's state record, viewed at offsets 0xCA and 0xCB.
- `scale`: Fraction of the frame count to reach.

Returns: 1 when the test passes, otherwise 0.

---

## Related

- Uses: [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [game_session](../../../Include/Common/game_session.md), [listheader](../../../Include/Common/listheader.md), [shared_voidcallback](../../../Include/Common/shared_voidcallback.md), [world](../../../Include/Common/world.md), [types](../../../Include/types.md), [events](../../Engine/events.md)
- Used By: none
- Related Blobs: none
