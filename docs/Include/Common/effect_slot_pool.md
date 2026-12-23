<!-- cakeunbake:generated, do not edit by hand -->

[Prev](display.md) | [Up](../../Home.md) | [Next](effectcontribution.md)

# effect_slot_pool

Source: `Include/Common/effect_slot_pool.h`

## Data

### struct EffectSlot

```c
struct EffectSlot
```

No docblock yet.

Behavior:

- Holds one 0x1E0-byte effect with its model, position, rotation, animation, collision bounds, visibility flags, lifetime and free or live list links.

### struct EffectSlotPool

```c
struct EffectSlotPool
```

No docblock yet.

Behavior:

- Holds the fixed array of 32 effect slots together with the free list pointer and the head and tail of the live list.

## Functions

None.

---

## Related

- Uses: [vector](vector.md), [types](../types.md)
- Used By: [Include/Common/results](results.md), [world](world.md)
- Related Blobs: none
