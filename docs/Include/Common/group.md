<!-- cakeunbake:generated, do not edit by hand -->

[Prev](geometry_blend_and_instance_views.md) | [Up](../../Home.md) | [Next](heap_arena.md)

# group

Source: `Include/Common/group.h`

## Data

### struct GameState

```c
struct GameState
```

The busy and paused flags of the game state block.

Behavior:

- The cinema MUST NOT advance while either flag is set.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [collision_sweep_views](../Camera/collision_sweep_views.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md)
- Related Blobs: none
