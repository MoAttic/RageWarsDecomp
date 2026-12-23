<!-- cakeunbake:generated, do not edit by hand -->

[Prev](session.md) | [Up](../../Home.md) | [Next](tengine.md)

# simppool

Source: `Source/Engine/simppool.c`

## Data

None.

## Functions

### Simppool_CheckSequencePromptRequest

```c
s32 Simppool_CheckSequencePromptRequest(struct SequencePromptRequestView *request);
```

Opens the idle-time prompt when allowed and reports whether the pause input remains active.

Behavior:

- When no match message is live and the cinema sequence window is open with request 120, it opens the prompt once unless the request suppresses it, and asks the camera to refresh. It returns 1 when the playback pause state is set and the prompt step or the settings counter allows it.

Parameters:

- `request`: Sequence prompt request holding the suppress flag.

Returns: 1 when the pause input remains active, otherwise 0.

### Simppool_ResetEffectsAndControllers

```c
void Simppool_ResetEffectsAndControllers(void);
```

Clears the rumble pool and resets every player controller.

Behavior:

- Frees all nodes of the controller rumble pool, then resets the player controllers against the player view render context.

---

## Related

- Uses: [resident_texture_menu_views](../../Include/Render/resident_texture_menu_views.md), [Source/Engine/session](session.md)
- Used By: none
- Related Blobs: none
