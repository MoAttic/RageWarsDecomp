<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Menu/Pak/snapshot_payload.md) | [Up](../../Home.md) | [Next](player_slots.md)

# initial_layouts

Source: `Include/Multi/initial_layouts.h`

## Data

### struct FlagOwnerMultiResetPlayerGameOverTimer

```c
struct FlagOwnerMultiResetPlayerGameOverTimer
```

Owner whose flags the game over timer reset changes.

Behavior:

- The timer reset clears a flag bit of the owner through this layout.

### struct HolderMultiResetPlayerGameOverTimer

```c
struct HolderMultiResetPlayerGameOverTimer
```

Holder of the game over timer owner.

Behavior:

- The timer reset reaches its owner through this layout.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [initial](../../Source/Multi/initial.md)
- Related Blobs: none
