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

Dispatches the actor's activation links and, in play mode, plays its activation sound and spawns its effects.

Behavior:

- A device that switches on tells its links, and in play it also plays its sound and shows its effect.

Parameters:

- `actor`: Activated device actor.
- `responseContext`: Context passed to the flagged effect spawn.

### Device_ClearCollisionFlagsOnHit

```c
void Device_ClearCollisionFlagsOnHit(void *levelActor, void *hitState);
```

Clears the actor's collision flags 0x2000 and 0x100 when the hit state is active and the definition flag 0x20 is set.

Behavior:

- A hit that makes the device active also makes it non solid and hidden.

Parameters:

- `levelActor`: Level actor to change.
- `hitState`: Breakable hit state view.

### Device_DrawSpawnedModel

```c
void Device_DrawSpawnedModel(void *levelActor, void *spawnDispatchOwner, void *modelLookup);
```

Sets the actor's draw mask from the owner's spawn index and queues its model instance when the lookup allows drawing.

Behavior:

- A spawned model shows the variant its spawn index selects.

Parameters:

- `levelActor`: Level actor being drawn.
- `spawnDispatchOwner`: Spawn dispatch owner with the spawn index and remaining count.
- `modelLookup`: Lookup with the draw flag and the model.

### Device_RequestAndSetActiveState

```c
void Device_RequestAndSetActiveState(void *actor, void *requestContext);
```

Requests actor state 1 and sets the actor's world state bit.

Behavior:

- The actor is asked to switch on and counts as on in the world.

Parameters:

- `actor`: Actor to change.
- `requestContext`: State controller passed to the state request.

### Device_EnableTriggerActor

```c
void Device_EnableTriggerActor(Trigger *trigger);
```

Sets the world state bit of the trigger's actor.

Behavior:

- The actor the trigger controls is switched on.

Parameters:

- `trigger`: Trigger with the owner and actor.

### Device_GetHitStateBit

```c
unsigned int Device_GetHitStateBit(void *object);
```

Returns the hit flag bit 0x200 that marks the object active.

Behavior:

- A nonzero result means a hit has marked the object active.

Parameters:

- `object`: Hit record to read.

Returns: The masked bit, nonzero when set.

### Device_IsHitStateBitClear

```c
int Device_IsHitStateBitClear(Hit *hitRecord);
```

Reports whether the hit flag bit 0x200 is clear.

Behavior:

- A nonzero result means no hit has marked the object active.

Parameters:

- `hitRecord`: Hit record to read.

Returns: 1 when the bit is clear, otherwise 0.

---

## Related

- Uses: [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [breakable_hits](../../../Include/Common/breakable_hits.md), [listheader](../../../Include/Common/listheader.md)
- Used By: none
- Related Blobs: none
