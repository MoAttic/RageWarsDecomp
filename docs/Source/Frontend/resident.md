<!-- cakeunbake:generated, do not edit by hand -->

[Prev](random.md) | [Up](../../Home.md) | [Next](results.md)

# resident

Source: `Source/Frontend/resident.c`

## Data

None.

## Functions

### Frontend_FreePage67Screen

```c
s32 Frontend_FreePage67Screen(void);
```

Frees the resident choice screen, clears its pointer and sets the menu model flag to 2.

Behavior:

- Closes the resident choice screen and releases its memory.

Returns: always zero.

### Frontend_ClearPage67ModeFlag

```c
s32 Frontend_ClearPage67ModeFlag(void);
```

Sets the menu model flag to 2.

Behavior:

- Returns the menu model to its idle mode flag.

Returns: always zero.

### Frontend_UpdatePage67Exit

```c
s32 Frontend_UpdatePage67Exit(s32 element, s32 eventId, s32 event);
```

On event 1, advances the menu image transition and, when it completes, resets the pools, loads the level resources and starts the configured match.

Behavior:

- Runs the leaving animation each frame. When it completes, the level resources are loaded and the configured match starts.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `event`: event value, only 1 acts.

Returns: always zero.

### Frontend_IgnorePage67Event

```c
s32 Frontend_IgnorePage67Event(void);
```

Event handler placeholder that ignores the event.

Behavior:

- Does nothing and reports the event as not handled.

Returns: always zero.

### Frontend_AcknowledgePage67Event

```c
s32 Frontend_AcknowledgePage67Event(void);
```

Marks the menu event as handled.

Behavior:

- Swallows the event so no other handler sees it.

Returns: always zero.

### Frontend_HandlePage67Choice

```c
s32 Frontend_HandlePage67Choice(void);
```

Handles the focused element: switches to screen 1, or tries a random cup stage and falls back to screen 20 when none starts.

Behavior:

- Acts on the focused element. It returns to the first screen, or starts a random cup stage and falls back to another screen when none starts.

Returns: always zero.

### Frontend_DispatchResidentActorEvent

```c
s32 Frontend_DispatchResidentActorEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree);
```

Calls the resident actor handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a resident screen event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `menuActor`: widget the event targets.
- `eventKind`: event identifier to match.
- `eventDataOne`: first event argument passed to the handler.
- `eventDataTwo`: second event argument passed to the handler.
- `eventDataThree`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### Frontend_DispatchResidentActorTableEvent

```c
s32 Frontend_DispatchResidentActorTableEvent(ActorDefinitionHeader *actor, s32 event, s32 eventArg2, s32 eventArg3, s32 eventArg4);
```

Calls the resident table handler whose event matches and whose actor kind equals the actor's character or the 30000 wildcard.

Behavior:

- Routes an event to the first handler in the resident table that matches the actor's character. Handlers that name the wildcard kind accept any actor.

Parameters:

- `actor`: actor the event targets.
- `event`: event identifier to match.
- `eventArg2`: first event argument passed to the handler.
- `eventArg3`: second event argument passed to the handler.
- `eventArg4`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

---

## Related

- Uses: [game_session](../../Include/Common/game_session.md), [menu_match_globals](../../Include/Common/menu_match_globals.md), [osviscale](../../Include/Common/osviscale.md), [statepair](../../Include/Common/statepair.md), [menuimage](menuimage.md)
- Used By: none
- Related Blobs: none
