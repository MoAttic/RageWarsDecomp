<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sound.md) | [Up](../../Home.md) | [Next](track.md)

# title

Source: `Source/Menu/title.c`

## Data

None.

## Functions

### Menu_UpdateTitleButtonScreen

```c
s32 Menu_UpdateTitleButtonScreen(void);
```

Updates the title button screen each frame.

Behavior:

- Runs the transition and switches to the chosen next screen once the fade has finished.

Returns: zero.

### Menu_CancelTitleButtonScreen

```c
s32 Menu_CancelTitleButtonScreen(void);
```

Cancels the title button screen.

Behavior:

- Marks the event handled, sets no next screen and starts the fade out.

Returns: zero.

### Menu_HandleTitleButtonChoice

```c
s32 Menu_HandleTitleButtonChoice(void);
```

Handles a choice on the title button screen.

Behavior:

- Marks the event handled, turns the focused row into the next screen and starts the fade out.

Returns: zero.

### Menu_DispatchTitleButtonTableEvent

```c
s32 Menu_DispatchTitleButtonTableEvent(ActorDefinitionHeader *actor, s32 event, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes an event through the title button event table.

Behavior:

- Calls the first table handler whose event matches and whose actor kind matches or is the wildcard 30000.

Parameters:

- `actor`: actor that received the event.
- `event`: event kind.
- `eventData0`: first event value.
- `eventData1`: second event value.
- `eventData2`: third event value.

Returns: the result of the handler that took the event, or zero.

### Menu_DispatchTitleButtonOffsetEvent

```c
s32 Menu_DispatchTitleButtonOffsetEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes an event through the offset handler list of the title buttons.

Behavior:

- Calls the first handler whose event and actor kind match, with the wildcard kind matching any actor.

Parameters:

- `widget`: widget that received the event.
- `eventId`: event kind.
- `eventData0`: first event value.
- `eventData1`: second event value.
- `eventData2`: third event value.

Returns: the result of the handler that took the event, or zero.

### Menu_DispatchTitleButtonColumnEvent

```c
s32 Menu_DispatchTitleButtonColumnEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes an event through the column handler list of the title buttons.

Behavior:

- Calls the first handler whose event and actor kind match, with the wildcard kind matching any actor.

Parameters:

- `widget`: widget that received the event.
- `eventId`: event kind.
- `eventData0`: first event value.
- `eventData1`: second event value.
- `eventData2`: third event value.

Returns: the result of the handler that took the event, or zero.

### Menu_DispatchTitleButtonEvent

```c
s32 Menu_DispatchTitleButtonEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes an event to the title button handlers.

Behavior:

- Calls the first handler whose event and actor kind match, with the wildcard kind matching any actor.

Parameters:

- `widget`: widget that received the event.
- `eventId`: event kind.
- `eventData0`: first event value.
- `eventData1`: second event value.
- `eventData2`: third event value.

Returns: the result of the handler that took the event, or zero.

---

## Related

- Uses: [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md)
- Used By: none
- Related Blobs: none
