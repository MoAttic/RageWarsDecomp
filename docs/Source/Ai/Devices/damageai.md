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

No docblock yet.

### DamageAI_ApplyHitEuropean

```c
void DamageAI_ApplyHitEuropean(Damageable *damageable, Health *health, Hit *hit);
```

No docblock yet.

### DamageAI_ApplyHitGerman

```c
void DamageAI_ApplyHitGerman(Damageable *damageable, Health *health, Hit *hit);
```

No docblock yet.

### DamageAI_InitializeDispatch

```c
void DamageAI_InitializeDispatch(LevelActor *source, void *dest);
```

Initialize the dest record's vtable-like fields from source's flag byte.

### DamageAI_RequestCurrentActorState

```c
void DamageAI_RequestCurrentActorState(LevelActor *actor, void *requestContext);
```

No docblock yet.

### DamageAI_InvokeOwnerCallback

```c
void DamageAI_InvokeOwnerCallback(void *callbackContext, Shared_CallbackOwner *callbackOwner);
```

No docblock yet.

### DamageAI_GetActivationSound

```c
int DamageAI_GetActivationSound(void *owner);
```

Return the nested record's field, or a fallback constant when zero.

### DamageAI_GetActivationMode

```c
int DamageAI_GetActivationMode(void *actor);
```

No docblock yet.

### DamageAI_ActivateActor

```c
void DamageAI_ActivateActor(Obj5324 *actor, s32 *activationContext);
```

No docblock yet.

### DamageAI_ClearCollisionFlagsOnHit

```c
void DamageAI_ClearCollisionFlagsOnHit(BreakableHitContext *breakableHitContext, BreakableHitStateView *hitState);
```

Clear two flags when the controlling byte and nested flag are set.

### DamageAI_GetDefinitionValue

```c
int DamageAI_GetDefinitionValue(void *object);
```

Return the word through the pointer stored.

---

## Related

- Uses: [breakable_hits](../../../Include/Common/breakable_hits.md), [game_session](../../../Include/Common/game_session.md), [shared_voidcallback](../../../Include/Common/shared_voidcallback.md)
- Used By: none
- Related Blobs: none
