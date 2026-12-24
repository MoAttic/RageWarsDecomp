<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ovlgame_initializeplayerpool.md) | [Up](../../Home.md) | [Next](render_buffer_resources.md)

# player_layouts

Source: `Include/Ovlgame/player_layouts.h`

## Data

### struct RespawnPlayer

```c
struct RespawnPlayer
```

Player fields reset on respawn.

Behavior:

- Respawn MUST restore health and clear timers, effects and the carried object. Unnamed spans belong to fields of struct Player that respawn does not touch.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [Source/Ovlgame/player](../../Source/Ovlgame/player.md)
- Related Blobs: none
