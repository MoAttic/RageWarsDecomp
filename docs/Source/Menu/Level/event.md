<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Items/session.md) | [Up](../../../Home.md) | [Next](../Misc/playerstate.md)

# event

Source: `Source/Menu/Level/event.c`

## Data

None.

## Functions

### Level_GetScreenEventTable

```c
void *Level_GetScreenEventTable(s32 id);
```

Looks up the screen event handler table for a menu screen id.

Behavior:

- Answers with the same table for the same id every time and null outside the known ids.

Parameters:

- `id`: screen id from 1 to 33.

Returns: the handler table, or null for an unknown id.

---

## Related

- Uses: [navigation_graph](../../../Include/Common/navigation_graph.md), [particle_lighting](../../../Include/Common/particle_lighting.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
