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

Applies a hit to a damageable object, lowering its health and picking the damage stage, and requests the destroyed state at zero health.

Behavior:

- A hit lowers a damageable object's health and moves it to the matching damage stage, and a spent object is destroyed.

Parameters:

- `damageable`: Damageable object with its damage descriptor and stage.
- `health`: Health record that is lowered and given the model and time.
- `hit`: Hit with the damage and flags.

### DamageAI_ApplyHitEuropean

```c
void DamageAI_ApplyHitEuropean(Damageable *damageable, Health *health, Hit *hit);
```

Applies a hit to a damageable object, lowering its health and picking the damage stage, and requests the destroyed state at zero health.

Behavior:

- A hit lowers a damageable object's health and moves it to the matching damage stage, and a spent object is destroyed.

Parameters:

- `damageable`: Damageable object with its damage descriptor and stage.
- `health`: Health record that is lowered and given the model and time.
- `hit`: Hit with the damage and flags.

### DamageAI_ApplyHitGerman

```c
void DamageAI_ApplyHitGerman(Damageable *damageable, Health *health, Hit *hit);
```

Applies a hit to a damageable object, lowering its health and picking the damage stage, and requests the destroyed state at zero health.

Behavior:

- A hit lowers a damageable object's health and moves it to the matching damage stage, and a spent object is destroyed.

Parameters:

- `damageable`: Damageable object with its damage descriptor and stage.
- `health`: Health record that is lowered and given the model and time.
- `hit`: Hit with the damage and flags.

### DamageAI_InitializeDispatch

```c
void DamageAI_InitializeDispatch(LevelActor *source, void *dest);
```

Installs the damage callbacks, update, draw and hit entries in the dispatch owner and copies the actor's render pass.

Behavior:

- A damageable actor gets its damage, update, draw and hit handlers and keeps its render pass.

Parameters:

- `source`: Level actor whose render pass is copied.
- `dest`: Spawn dispatch owner to initialize.

### DamageAI_RequestCurrentActorState

```c
void DamageAI_RequestCurrentActorState(LevelActor *actor, void *requestContext);
```

Requests actor state 1 when its world state bit is set, otherwise state 0 and sets flag 0x10000.

Behavior:

- An actor that is on stays on, and one that is off goes idle and becomes solid.

Parameters:

- `actor`: Actor to change.
- `requestContext`: State controller passed to the state request.

### DamageAI_InvokeOwnerCallback

```c
void DamageAI_InvokeOwnerCallback(void *callbackContext, Shared_CallbackOwner *callbackOwner);
```

Calls the owner hook's callback when one is set.

Behavior:

- An owner with a callback gets it called, and an owner without one is unaffected.

Parameters:

- `callbackContext`: Context passed to the callback.
- `callbackOwner`: Callback owner holding the hook.

### DamageAI_GetActivationSound

```c
int DamageAI_GetActivationSound(void *owner);
```

Returns the activation sound of the owner's track record, or 21300 when it is zero.

Behavior:

- Callers learn which sound plays when the actor switches on, with a stock sound when none is set.

Parameters:

- `owner`: Owner whose track record is read.

Returns: The activation sound id.

### DamageAI_GetActivationMode

```c
int DamageAI_GetActivationMode(void *actor);
```

Returns the activation mode of the actor's holder record.

Behavior:

- Callers learn how the actor switches on.

Parameters:

- `actor`: Actor whose holder record is read.

Returns: The activation mode.

### DamageAI_ActivateActor

```c
void DamageAI_ActivateActor(Obj5324 *actor, s32 *activationContext);
```

Activates an actor: sets its world state bit, dispatches its links and, in play mode, plays its sound and spawns its effects.

Behavior:

- An actor switches on and tells its links, and in play it also plays its sound and shows its effect.

Parameters:

- `actor`: Actor to activate.
- `activationContext`: Activation context, its second word clears flag 0x10000 when zero.

### DamageAI_ClearCollisionFlagsOnHit

```c
void DamageAI_ClearCollisionFlagsOnHit(BreakableHitContext *breakableHitContext, ActorMotionState *hitState);
```

Clears the collision flags 0x2000 and 0x100 when the hit state is active and the descriptor damage flag 4 is set.

Behavior:

- A hit that makes the actor active also makes it non solid and hidden.

Parameters:

- `breakableHitContext`: Breakable context with the descriptor and flags.
- `hitState`: Breakable hit state view.

### DamageAI_GetDefinitionValue

```c
int DamageAI_GetDefinitionValue(void *object);
```

Returns the field of the owner's track record.

Behavior:

- Callers read one value from the track record of the owner.

Parameters:

- `object`: Owner whose track record is read.

Returns: The field value.

---

## Related

- Uses: [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [breakable_hits](../../../Include/Common/breakable_hits.md), [game_session](../../../Include/Common/game_session.md), [shared_voidcallback](../../../Include/Common/shared_voidcallback.md), [world](../../../Include/Common/world.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
