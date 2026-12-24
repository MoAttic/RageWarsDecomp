<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Data/Overlays/Weaponslot/constants.md) | [Up](../../Home.md) | [Next](animpool.md)

# actor_state_bits

Source: `Source/Engine/actor_state_bits.c`

## Data

None.

## Functions

### Rumble_SetActorStateBit

```c
void Rumble_SetActorStateBit(Shared_World *world, LevelActor *actor, s32 enabled);
```

Sets or clears the saved state bit of an actor.

Behavior:

- Finds the actor's index in the world's actor array and returns for an actor flagged 0x80000, a pointer outside the array, a world in mode 2, or a definition of type 9 or 10 with flag 0x200. Otherwise it sets or clears the actor's bit in the saved level state bytes.

Parameters:

- `world`: World holding the actor array and the saved bit sections.
- `actor`: Actor whose bit is written.
- `enabled`: Nonzero sets the bit, 0 clears it.

### Rumble_TestActorStateBit

```c
s32 Rumble_TestActorStateBit(Shared_World *worldState, void *actorPointer);
```

Original bug: Gobjinst_InitializePlacedActor calls this before the actor is initialized, so the 0x80000 flag read here is whatever the storage held.

Tests the saved state bit of an actor, found by its index in the world's actor array.

Behavior:

- Reads the actor's bit from the saved level state bytes of the world's current level. Actors flagged 0x80000 and pointers outside the actor array have no bit and give 0. It writes nothing.

Parameters:

- `worldState`: World holding the actor array and the saved bit sections.
- `actorPointer`: Actor whose bit is tested.

Returns: 1 when the actor's bit is set, otherwise 0.

---

## Related

- Uses: [Source/Engine/session](session.md)
- Used By: none
- Related Blobs: none
