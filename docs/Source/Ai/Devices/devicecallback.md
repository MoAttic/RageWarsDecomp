<!-- cakeunbake:generated, do not edit by hand -->

[Prev](damageai.md) | [Up](../../../Home.md) | [Next](movingai.md)

# devicecallback

Source: `Source/Ai/Devices/devicecallback.c`

## Data

None.

## Functions

### Device_RespondToActivation

```c
void Device_RespondToActivation(LevelActor *actor, void *responseContext);
```

Pointer hazard: The definition pointer is not NULL checked.

Fires the links and effects of a device that has been activated.

Behavior:

- Clears actor flag 0x10000, dispatches links with event 0x40000, and clears flags 0x2000 and 0x100 when the activation mode is 0. When `g_world.mode` is 4 it plays the definition sound at the actor unless it is -1, spawns the effect kind unless it is -1 and plays the flagged effect masks once (emission flag 8).

Parameters:

- `actor`: Activated device actor.
- `responseContext`: State record whose first word takes the emission flags.

### Device_ClearCollisionFlagsOnHit

```c
void Device_ClearCollisionFlagsOnHit(void *levelActor, void *hitState);
```

Removes a device once an animation cycle of its state has finished, if its definition asks for it.

Behavior:

- When the state record's `animationPlayed` (finished cycles) is nonzero and definition flag 0x20 is set, clears actor flags 0x2000 and 0x100.

Parameters:

- `levelActor`: Level actor to change.
- `hitState`: The actor's state record.

### Device_DrawSpawnedModel

```c
void Device_DrawSpawnedModel(void *levelActor, void *spawnDispatchOwner, void *modelLookup);
```

Pointer hazard: The shift count `owner->motion.animation` is not range checked.

Draws an actor's model with the part selected by its state record.

Behavior:

- Sets the actor's `mask` to `1 << owner->motion.animation`. When `lookup->drawModel` is nonzero, queues one model instance with the current lighting buffer and `owner->motion.remainingCount` as the last argument.

Parameters:

- `levelActor`: Actor being drawn.
- `spawnDispatchOwner`: The actor's state record.
- `modelLookup`: Draw settings with the draw flag and model.

### Device_RequestAndSetActiveState

```c
void Device_RequestAndSetActiveState(void *actor, void *requestContext);
```

Switches a device to its active state and saves that in its state bit.

Behavior:

- Requests state 1, then sets the actor's world state bit.

Parameters:

- `actor`: Actor to change.
- `requestContext`: The actor's state record.

### Device_EnableTriggerActor

```c
void Device_EnableTriggerActor(Trigger *trigger);
```

Pointer hazard: The level and actor indices are not range checked here.

Sets the saved state bit of the actor a trigger targets.

Behavior:

- Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 1.

Parameters:

- `trigger`: Trigger naming the target level and actor.

### Device_GetHitStateBit

```c
unsigned int Device_GetHitStateBit(void *object);
```

Extracts bit 0x200 of a hit's flags.

Behavior:

- Reads the flags word at offset 0x0C of the hit record.

Parameters:

- `object`: Hit record to read.

Returns: 0x200 when the bit is set, otherwise 0.

### Device_IsHitStateBitClear

```c
int Device_IsHitStateBitClear(Hit *hitRecord);
```

Reports whether bit 0x200 of a hit's flags is clear.

Behavior:

- Reads the flags word of the hit record without changing it.

Parameters:

- `hitRecord`: Hit record to read.

Returns: 1 when the bit is clear, otherwise 0.

---

## Related

- Uses: [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [breakable_hits](../../../Include/Common/breakable_hits.md), [listheader](../../../Include/Common/listheader.md)
- Used By: none
- Related Blobs: none
