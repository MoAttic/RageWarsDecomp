<!-- cakeunbake:generated, do not edit by hand -->

[Prev](lldivresult.md) | [Up](../../Home.md) | [Next](localdecoderange.md)

# loadout

Source: `Include/Common/loadout.h`

## Data

### struct Entry190

```c
struct Entry190
```

A health bonus stored at the 0x190 byte stride of the saved profiles.

Behavior:

- Indexing by player slot MUST step by one whole profile.

### struct GlobalState

```c
struct GlobalState
```

Head of a weapon record up to its two ammo class table pointers, read as words.

Behavior:

- Fire mode lookups MUST choose by the weapon action mode.

## Functions

None.

---

## Related

- Uses: [active](active.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md)
- Related Blobs: none
