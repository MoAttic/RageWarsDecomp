<!-- cakeunbake:generated, do not edit by hand -->

[Prev](damageai.md) | [Up](../../../Home.md) | [Next](movingai.md)

# devicecallback

Source: `Source/Ai/Devices/devicecallback.c`

## Data

None.

## Functions

### Device_RespondToActivation

```c
void Device_RespondToActivation(Obj54E0 *actor, void *responseContext);
```

No docblock yet.

### Device_ClearCollisionFlagsOnHit

```c
void Device_ClearCollisionFlagsOnHit(void *levelActor, void *hitState);
```

Clear two flags when the controlling byte and nested flag are set.

### Device_DrawSpawnedModel

```c
void Device_DrawSpawnedModel(void *levelActor, void *spawnDispatchOwner, void *modelLookup);
```

No docblock yet.

### Device_RequestAndSetActiveState

```c
void Device_RequestAndSetActiveState(void *actor, void *requestContext);
```

No docblock yet.

### Device_EnableTriggerActor

```c
void Device_EnableTriggerActor(Trigger *trigger);
```

No docblock yet.

### Device_GetHitStateBit

```c
unsigned int Device_GetHitStateBit(void *object);
```

Return the object's status bit that marks it active.

### Device_IsHitStateBitClear

```c
int Device_IsHitStateBitClear(Hit *hitRecord);
```

No docblock yet.

---

## Related

- Uses: [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [breakable_hits](../../../Include/Common/breakable_hits.md), [listheader](../../../Include/Common/listheader.md)
- Used By: none
- Related Blobs: none
