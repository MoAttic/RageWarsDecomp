<!-- cakeunbake:generated, do not edit by hand -->

[Prev](stats.md) | [Up](../../Home.md) | [Next](timed_transition.md)

# timed

Source: `Source/Frontend/timed.c`

## Data

None.

## Functions

### Frontend_ResumeMatchOnInput

```c
s32 Frontend_ResumeMatchOnInput(void *first, void *second, u32 event, s32 value);
```

On event type 3 with value 13, unpauses the game clock, requests the frontend shutdown and releases the music gain override.

Behavior:

- Resumes the paused match when the confirm control is pressed. The game clock restarts and the menu closes.

Parameters:

- `first`: unused.
- `second`: unused.
- `event`: event word whose high 16 bits give the event kind.
- `value`: event value, only 13 acts.

Returns: always zero.

### Frontend_ConsumePauseMenuEvent

```c
s32 Frontend_ConsumePauseMenuEvent(void);
```

Marks the menu event as handled.

Behavior:

- Swallows the event so no other handler sees it.

Returns: always zero.

### Frontend_ActivatePauseMenuAction

```c
s32 Frontend_ActivatePauseMenuAction(void);
```

Handles the focused pause menu element: resumes the match, returns to the options screen, or switches to screen 31 or 32.

Behavior:

- Acts on the focused pause menu element. It resumes the match, returns to the options screen or opens one of the two confirmation screens.

Returns: always zero.

### Frontend_DispatchPauseMenuEvent

```c
s32 Frontend_DispatchPauseMenuEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
```

Calls the pause menu handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a pause menu event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `eventTarget`: widget the event targets.
- `eventId`: event identifier to match.
- `eventCode`: first event argument passed to the handler.
- `eventValue`: second event argument passed to the handler.
- `repeatCount`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### Frontend_CreatePauseConfirmation

```c
s32 Frontend_CreatePauseConfirmation(struct Pair14 *window);
```

Builds the pause confirmation state: allocates it, reactivates the controller state, opens its menu image and positions the window for the current screen mode.

Behavior:

- Opens the pause confirmation screen with its menu image and places the window for the current screen mode.

Parameters:

- `window`: window position pair to adjust.

Returns: always zero.

### Timed_DestroyPauseConfirmation

```c
s32 Timed_DestroyPauseConfirmation(void);
```

Frees the pause confirmation state, clears its pointer and sets the menu model flag to 2.

Behavior:

- Closes the pause confirmation screen and releases its memory.

Returns: always zero.

### Timed_SetConfirmationInputMode

```c
s32 Timed_SetConfirmationInputMode(void);
```

Sets the menu model flag to 2.

Behavior:

- Returns the menu model to its idle mode flag.

Returns: always zero.

### Timed_FinishPauseConfirmationTransition

```c
s32 Timed_FinishPauseConfirmationTransition(s32 element, s32 eventId, s32 event);
```

On event 1, advances the confirmation image transition and, when it completes, resets the pools, loads the level resources and switches to the stored screen.

Behavior:

- Runs the confirmation image animation each frame. When it completes, the level resources are loaded and the stored screen opens.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `event`: event value, only 1 acts.

Returns: always zero.

### Frontend_ReturnConfirmationEventZero

```c
s32 Frontend_ReturnConfirmationEventZero(void);
```

Event handler placeholder that ignores the event.

Behavior:

- Does nothing and reports the event as not handled.

Returns: always zero.

### Frontend_ConsumeConfirmationEvent

```c
s32 Frontend_ConsumeConfirmationEvent(void);
```

Marks the menu event as handled.

Behavior:

- Swallows the event so no other handler sees it.

Returns: always zero.

### Timed_UpdateTimedScreen

```c
s32 Timed_UpdateTimedScreen(void);
```

Handles the focused timed menu element: switches to screen 1, or sets the transition delay by controller mode and starts the menu image transition.

Behavior:

- Acts on the focused timed menu element. It returns to the first screen or starts the menu image animation with a delay that fits the controller mode.

Returns: always zero.

### Frontend_DispatchConfirmationEvent

```c
s32 Frontend_DispatchConfirmationEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
```

Calls the confirmation menu handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a confirmation menu event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `eventTarget`: widget the event targets.
- `eventId`: event identifier to match.
- `eventCode`: first event argument passed to the handler.
- `eventValue`: second event argument passed to the handler.
- `repeatCount`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### Frontend_CreateTimedMenu

```c
s32 Frontend_CreateTimedMenu(struct Pair14 *window);
```

Builds the resident choice screen state: allocates it, reactivates the controller state, opens its menu image and positions the window for the current screen mode.

Behavior:

- Opens the resident choice screen with its menu image and places the window for the current screen mode.

Parameters:

- `window`: window position pair to adjust.

Returns: always zero.

---

## Related

- Uses: [game_session](../../Include/Common/game_session.md), [Include/Menu/menu](../../Include/Menu/menu.md), [menuimage](menuimage.md), [TSMOS](../Ui/Tsmos/TSMOS.md)
- Used By: none
- Related Blobs: none
