<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Data/Overlays/Controller/resources.md) | [Up](../../Home.md) | [Next](animpool.md)

# actor_state_bits

Source: `Source/Engine/actor_state_bits.c`

## Data

None.

## Functions

### Rumble_SetActorStateBit

```c
void Rumble_SetActorStateBit(Shared_World *world, LevelActor *actor, s32 enabled);
```

No docblock yet.

### Rumble_TestActorStateBit

```c
s32 Rumble_TestActorStateBit(Shared_World *worldState, void *actorPointer);
```

Tests the saved state bit of an actor, found by its index in the world's actor array. Actors flagged 0x80000 and pointers outside the array have no bit and return 0.

Parameters:

- `worldState`: World holding the actor array and the saved bit sections.
- `actorPointer`: Actor whose bit is tested.

Returns: 1 when the actor's bit is set, otherwise 0.

Note: Retail bug: Gobjinst_InitializePlacedActor calls this before the actor is initialized, so the flags read here are whatever the storage held.

---

## Related

- Uses: [Source/Engine/session](session.md)
- Used By: none
- Related Blobs: none
