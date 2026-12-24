<!-- cakeunbake:generated, do not edit by hand -->

[Prev](session.md) | [Up](../../Home.md) | [Next](tengine.md)

# simppool

Source: `Source/Engine/simppool.c`

## Data

None.

## Functions

### Simppool_CheckSequencePromptRequest

```c
s32 Simppool_CheckSequencePromptRequest(struct GameSession *request);
```

Ends the cinema sequence once at request 120 and reports whether paused playback holds the input.

Behavior:

- With no live match message, an open sequence window and sequence request 120: if the rules' opened flag is clear and the clock is not paused, it sets the flag and requests the sequence end. When the flag was already set, or the first settings counter is nonzero, it returns 1 if the playback pause state is nonzero.

Parameters:

- `request`: Game session whose clockPaused word suppresses the end request.

Returns: 1 when the playback pause state is nonzero and one of those conditions holds, otherwise 0.

### Simppool_ResetEffectsAndControllers

```c
void Simppool_ResetEffectsAndControllers(void);
```

Clears the rumble pool and resets every player controller.

Behavior:

- Frees all nodes of g_controllerRumblePool, then stops rumble and clears the controller state of each player in g_playerViewRenderContext.

---

## Related

- Uses: [resident_texture_menu_views](../../Include/Render/resident_texture_menu_views.md), [Source/Engine/session](session.md)
- Used By: none
- Related Blobs: none
