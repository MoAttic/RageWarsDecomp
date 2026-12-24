<!-- cakeunbake:generated, do not edit by hand -->

[Prev](actionhit.md) | [Up](../../../Home.md) | [Next](devicecallback.md)

# damageai

Source: `Source/Ai/Devices/damageai.c`

## Data

None.

## Functions

### DamageAI_ApplyHitEuropeanExtended

```c
void DamageAI_ApplyHitEuropeanExtended(Damageable *damageable, Health *health, Hit *hit);
```

Pointer hazard: `health->maxHealth` is not checked for 0 before the division.

Applies a hit to a damageable object, picks its damage stage and requests the destroyed state at zero health.

Behavior:

- Accepts a hit without flag 0x200 when damage flag 1 is set, and one with 0x200 when damage flag 2 is set. It subtracts the damage from the health, floored at 0, and takes the stage with the lowest nonzero threshold (below 100) above the remaining percentage, or stage 0 if none. It writes that stage's `model` byte to `health->model` and `damageable->actor.team`, and its `time` byte to `health->time`. At zero health it requests state 2 when damage flag 0x40 is set, else state 1. Compiled for the US, US rev 1 and EU X builds.

Parameters:

- `damageable`: Level actor whose definition holds the damage descriptor.
- `health`: The actor's state record.
- `hit`: Hit with the damage amount and flags.

### DamageAI_ApplyHitEuropean

```c
void DamageAI_ApplyHitEuropean(Damageable *damageable, Health *health, Hit *hit);
```

Pointer hazard: `health->maxHealth` is not checked for 0 before the division.

Applies a hit to a damageable object, picks its damage stage and requests the destroyed state at zero health.

Behavior:

- Accepts a hit without flag 0x200 when damage flag 1 is set, and one with 0x200 when damage flag 2 is set. It subtracts the damage from the health, floored at 0, and takes the stage with the lowest nonzero threshold (below 100) above the remaining percentage, or stage 0 if none. It writes that stage's `model` byte to `health->model` and `damageable->actor.team`, and its `time` byte to `health->time`. At zero health it requests state 2 when damage flag 0x40 is set, else state 1. Compiled for the EU build.

Parameters:

- `damageable`: Level actor whose definition holds the damage descriptor.
- `health`: The actor's state record.
- `hit`: Hit with the damage amount and flags.

### DamageAI_ApplyHitGerman

```c
void DamageAI_ApplyHitGerman(Damageable *damageable, Health *health, Hit *hit);
```

Pointer hazard: `health->maxHealth` is not checked for 0 before the division.

Applies a hit to a damageable object, picks its damage stage and requests the destroyed state at zero health.

Behavior:

- Accepts a hit without flag 0x200 when damage flag 1 is set, and one with 0x200 when damage flag 2 is set. It subtracts the damage from the health, floored at 0, and takes the stage with the lowest nonzero threshold (below 100) above the remaining percentage, or stage 0 if none. It writes that stage's `model` byte to `health->model` and `damageable->actor.team`, and its `time` byte to `health->time`. At zero health it requests state 2 when damage flag 0x40 is set, else state 1. Compiled for the DE build.

Parameters:

- `damageable`: Level actor whose definition holds the damage descriptor.
- `health`: The actor's state record.
- `hit`: Hit with the damage amount and flags.

### DamageAI_InitializeDispatch

```c
void DamageAI_InitializeDispatch(LevelActor *source, void *dest);
```

Installs the handlers of a damageable actor and resets its draw selectors.

Behavior:

- Stores the damage state table and the update, draw and hit entries in the state record, sets its `spawn` word (0x124) to 0 and copies the actor's `renderPass` to `remaining` (0x128).

Parameters:

- `source`: Level actor whose render pass is copied.
- `dest`: The actor's state record.

### DamageAI_RequestCurrentActorState

```c
void DamageAI_RequestCurrentActorState(LevelActor *actor, void *requestContext);
```

Restores a damageable actor to the state saved in its world state bit.

Behavior:

- Requests state 1 when the bit is set. Otherwise requests state 0 and sets actor flag 0x10000.

Parameters:

- `actor`: Actor to restore.
- `requestContext`: The actor's state record.

### DamageAI_InvokeOwnerCallback

```c
void DamageAI_InvokeOwnerCallback(void *callbackContext, Shared_CallbackOwner *callbackOwner);
```

Runs the update callback of the actor's current state.

Behavior:

- Calls `callbackOwner->hook->callback(callbackContext, callbackOwner)` when both pointers are set.

Parameters:

- `callbackContext`: Actor passed to the callback.
- `callbackOwner`: State record whose current state entry holds the callback.

### DamageAI_GetActivationSound

```c
int DamageAI_GetActivationSound(void *owner);
```

Pointer hazard: The definition pointer is not NULL checked.

Returns the actor definition's activation sound, with a default.

Behavior:

- Reads the word at definition offset 0x24.

Parameters:

- `owner`: Actor whose definition is read.

Returns: That word when nonzero, otherwise 21300.

### DamageAI_GetActivationMode

```c
int DamageAI_GetActivationMode(void *actor);
```

Pointer hazard: The definition pointer is not NULL checked.

Returns the activation mode from the actor's definition.

Behavior:

- Reads `activationMode` at definition offset 0x2C.

Parameters:

- `actor`: Actor whose definition is read.

Returns: The mode word; DamageAI_ActivateActor treats 0 as "clear flags 0x2000 and 0x100".

### DamageAI_ActivateActor

```c
void DamageAI_ActivateActor(Obj5324 *actor, s32 *activationContext);
```

Activates a damageable actor: saves its state bit, fires its links and plays its activation effects.

Behavior:

- Sets the world state bit and dispatches links with event 0x40000. Clears actor flag 0x10000 when `activationContext[1]` (health) is 0, and flags 0x2000 and 0x100 when the activation mode is 0. When `g_world.mode` is 4 it plays the definition sound unless it is -1, spawns the effect kind unless it is -1, plays the flagged effect masks once (emission flag 4) and recycles the actor's particles. Otherwise, or if the mode is no longer 4 afterwards, it clears flag 0x100 and sets flag 0x08000000.

Parameters:

- `actor`: Actor to activate.
- `activationContext`: The actor's state record: word 0 takes the emission flags, word 1 is the health.

### DamageAI_ClearCollisionFlagsOnHit

```c
void DamageAI_ClearCollisionFlagsOnHit(BreakableHitContext *breakableHitContext, ActorMotionState *hitState);
```

Removes a damageable actor once an animation cycle of its state has finished, if its definition asks for it.

Behavior:

- When `hitState->actionPending` (finished cycles) is nonzero and damage flag 4 is set, clears actor flags 0x2000 and 0x100.

Parameters:

- `breakableHitContext`: Level actor, viewed as a hit context.
- `hitState`: The actor's state record.

### DamageAI_GetDefinitionValue

```c
int DamageAI_GetDefinitionValue(void *object);
```

Pointer hazard: The definition pointer is not NULL checked.

Returns the word at offset 0x40 of the actor's definition.

Behavior:

- Reads and returns that word without changing anything.

Parameters:

- `object`: Actor whose definition is read.

Returns: The 32-bit value.

---

## Related

- Uses: [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [breakable_hits](../../../Include/Common/breakable_hits.md), [game_session](../../../Include/Common/game_session.md), [shared_voidcallback](../../../Include/Common/shared_voidcallback.md), [world](../../../Include/Common/world.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
