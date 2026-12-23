<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_handlesessionoptionpage.md) | [Up](../../Home.md) | [Next](ovlgame_initializeplayerpool.md)

# ovlgame_initializedynamiclightpool

Source: `Include/Ovlgame/ovlgame_initializedynamiclightpool.h`

## Data

### struct CGameDynamicLight_t

```c
struct CGameDynamicLight_t
```

The dynamic-light pool: the active list, the free list holding all eight records, and the records.

Behavior:

- The dynamic lights are kept in an active list, a free list and eight light records.

## Functions

None.

---

## Related

- Uses: [objb](../Common/objb.md), [types](../types.md)
- Used By: [world](../Common/world.md), [dynlight](../../Source/Ovlgame/dynlight.md)
- Related Blobs: none
