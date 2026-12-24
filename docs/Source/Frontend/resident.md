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

Releases the resident choice screen.

Behavior:

- Frees g_residentChoiceScreen, clears the pointer and sets the menu model flag to 2.

Returns: always 0.

### Frontend_ClearPage67ModeFlag

```c
s32 Frontend_ClearPage67ModeFlag(void);
```

Restores the menu model flag used outside the resident choice screen.

Behavior:

- Sets the menu model flag to 2.

Returns: always 0.

### Frontend_UpdatePage67Exit

```c
s32 Frontend_UpdatePage67Exit(s32 element, s32 eventId, s32 event);
```

Plays the resident choice screen's exit animation and then starts the configured match.

Behavior:

- On event 1 with the menu image animating, draws and advances it. When it completes, consumes the menu event, unpauses, resets the actor and player pools, loads level 36, disables the music gain override and calls Stage_StartConfiguredMatch.

Parameters:

- `element`: unused.
- `eventId`: unused.
- `event`: menu event; only 1 acts.

Returns: always 0.

### Frontend_IgnorePage67Event

```c
s32 Frontend_IgnorePage67Event(void);
```

Fills a handler slot that takes no action.

Behavior:

- Changes no state and does not mark the event as handled.

Returns: always 0.

### Frontend_AcknowledgePage67Event

```c
s32 Frontend_AcknowledgePage67Event(void);
```

Consumes a menu event on the resident choice screen without acting on it.

Behavior:

- Marks the current menu event as handled.

Returns: always 0.

### Frontend_HandlePage67Choice

```c
s32 Frontend_HandlePage67Choice(void);
```

Acts on the focused choice of the resident choice screen.

Behavior:

- Consumes the menu event. One element switches to screen 1. The other unpauses the clock, deactivates controller input and tries a random cup stage: on success it starts the exit animation, else it requests screen mode 0 and switches to screen 20.

Returns: always 0.

Note: The two element ids are 984 and 985, on German 978 and 979, and on EU-X 988 and 989.

### Frontend_DispatchResidentActorEvent

```c
s32 Frontend_DispatchResidentActorEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree);
```

Routes a resident screen event to the first table handler that matches it.

Behavior:

- Walks the parallel tables g_residentEventEntries, g_residentActorEventKinds and g_residentActorEventHandlers until a null handler. A row matches on equal event id and on the widget's resource or the wildcard 30000; its handler is called, with that handler's side effects.

Parameters:

- `menuActor`: menu widget the event targets; MUST NOT be null.
- `eventKind`: event identifier to match.
- `eventDataOne`: first argument forwarded to the handler.
- `eventDataTwo`: second argument forwarded to the handler.
- `eventDataThree`: third argument forwarded to the handler.

Returns: the handler's result, or 0 when no row matches.

### Frontend_DispatchResidentActorTableEvent

```c
s32 Frontend_DispatchResidentActorTableEvent(ActorDefinitionHeader *actor, s32 event, s32 eventArg2, s32 eventArg3, s32 eventArg4);
```

Routes an event for an actor to the first resident table handler that matches it.

Behavior:

- Walks g_residentEventEntries until a null handler. A row matches on equal event id and on the actor's character or the wildcard 30000; its handler is called, with that handler's side effects.

Parameters:

- `actor`: actor definition the event targets; MUST NOT be null.
- `event`: event identifier to match.
- `eventArg2`: first argument forwarded to the handler.
- `eventArg3`: second argument forwarded to the handler.
- `eventArg4`: third argument forwarded to the handler.

Returns: the handler's result, or 0 when no row matches.

---

## Related

- Uses: [game_session](../../Include/Common/game_session.md), [menu_match_globals](../../Include/Common/menu_match_globals.md), [osviscale](../../Include/Common/osviscale.md), [statepair](../../Include/Common/statepair.md), [menuimage](menuimage.md)
- Used By: none
- Related Blobs: none
