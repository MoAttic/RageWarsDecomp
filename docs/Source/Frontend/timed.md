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

Resumes the paused match when the confirm input arrives.

Behavior:

- For an event of kind 3 with value 13, unpauses the game clock, requests the frontend shutdown and releases the music gain override.

Parameters:

- `first`: unused.
- `second`: unused.
- `event`: event word whose high 16 bits give the event kind.
- `value`: input code; only 13 acts.

Returns: always 0.

### Frontend_ConsumePauseMenuEvent

```c
s32 Frontend_ConsumePauseMenuEvent(void);
```

Consumes a pause menu event without acting on it.

Behavior:

- Marks the current menu event as handled.

Returns: always 0.

### Frontend_ActivatePauseMenuAction

```c
s32 Frontend_ActivatePauseMenuAction(void);
```

Carries out the focused entry of the pause menu.

Behavior:

- Consumes the menu event, then either unpauses and shuts the frontend down (releasing the music gain override), unpauses and switches to the options screen, or switches to screen 31 or 32.

Returns: always 0.

Note: The EU-X build uses element ids 67, 62, 66 and 64 where the others use 64, 60, 65 and 62.

### Frontend_DispatchPauseMenuEvent

```c
s32 Frontend_DispatchPauseMenuEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
```

Routes a pause menu event to the first table handler that matches it.

Behavior:

- Walks the parallel tables g_pauseMenuEventIds, g_pauseMenuEventActorKinds and g_pauseMenuEventHandlers until a null handler. A row matches on equal event id and on the widget's resource or the wildcard 30000; its handler is called, with that handler's side effects.

Parameters:

- `eventTarget`: menu widget the event targets; MUST NOT be null.
- `eventId`: event identifier to match.
- `eventCode`: first argument forwarded to the handler.
- `eventValue`: second argument forwarded to the handler.
- `repeatCount`: third argument forwarded to the handler.

Returns: the handler's result, or 0 when no row matches.

### Frontend_CreatePauseConfirmation

```c
s32 Frontend_CreatePauseConfirmation(struct MenuWidget *window);
```

Builds the pause confirmation screen with no destination chosen yet.

Behavior:

- Allocates g_pauseTimedMenu, activates controller input, sets the destination to -1, initialises menu image 103 and moves the window to (98, 69) in screen mode 1 or to first coordinate 105 in mode 2.

Parameters:

- `window`: window position pair to adjust.

Returns: always 0.

### Timed_DestroyPauseConfirmation

```c
s32 Timed_DestroyPauseConfirmation(void);
```

Releases the pause confirmation screen.

Behavior:

- Frees g_pauseTimedMenu, clears the pointer and sets the menu model flag to 2.

Returns: always 0.

### Timed_SetConfirmationInputMode

```c
s32 Timed_SetConfirmationInputMode(void);
```

Sets the menu model flag used while the confirmation is up.

Behavior:

- Sets the menu model flag to 2.

Returns: always 0.

### Timed_FinishPauseConfirmationTransition

```c
s32 Timed_FinishPauseConfirmationTransition(s32 element, s32 eventId, s32 event);
```

Plays the confirmation screen's exit animation and then opens the chosen screen.

Behavior:

- On event 1 with the menu image animating, draws and advances it. When it completes, requests screen mode 0, unpauses, resets the actor and player pools, loads level 36, switches to the stored destination screen and releases the music gain override.

Parameters:

- `element`: unused.
- `eventId`: unused.
- `event`: menu event; only 1 acts.

Returns: always 0.

### Frontend_ReturnConfirmationEventZero

```c
s32 Frontend_ReturnConfirmationEventZero(void);
```

Fills a handler slot that takes no action.

Behavior:

- Changes no state and does not mark the event as handled.

Returns: always 0.

### Frontend_ConsumeConfirmationEvent

```c
s32 Frontend_ConsumeConfirmationEvent(void);
```

Consumes a confirmation screen event without acting on it.

Behavior:

- Marks the current menu event as handled.

Returns: always 0.

### Timed_UpdateTimedScreen

```c
s32 Timed_UpdateTimedScreen(void);
```

Acts on the focused choice of the pause confirmation screen.

Behavior:

- Consumes the menu event. One element switches to screen 1. The other handles music and controller input, stores a destination screen by controller mode (10 for modes 1, 3 and 4, 15 for mode 2, else 20) and starts the exit animation.

Returns: always 0.

Note: Element ids (switch, confirm) are 981 and 979, on German 975 and 973, and on EU-X 985 and 983.

### Frontend_DispatchConfirmationEvent

```c
s32 Frontend_DispatchConfirmationEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
```

Routes a confirmation menu event to the first table handler that matches it.

Behavior:

- Walks the parallel tables g_confirmationMenuEventIds, g_confirmationMenuEventActorKinds and g_confirmationMenuEventHandlers until a null handler. A row matches on equal event id and on the widget's resource or the wildcard 30000; its handler is called, with that handler's side effects.

Parameters:

- `eventTarget`: menu widget the event targets; MUST NOT be null.
- `eventId`: event identifier to match.
- `eventCode`: first argument forwarded to the handler.
- `eventValue`: second argument forwarded to the handler.
- `repeatCount`: third argument forwarded to the handler.

Returns: the handler's result, or 0 when no row matches.

### Frontend_CreateTimedMenu

```c
s32 Frontend_CreateTimedMenu(struct MenuWidget *window);
```

Builds the resident choice screen and its menu image.

Behavior:

- Allocates g_residentChoiceScreen, activates controller input, initialises menu image 103 and moves the window to (98, 69) in screen mode 1 or to first coordinate 105 in mode 2.

Parameters:

- `window`: window position pair to adjust.

Returns: always 0.

---

## Related

- Uses: [game_session](../../Include/Common/game_session.md), [osviscale](../../Include/Common/osviscale.md), [menuimage](menuimage.md), [TSMOS](../Ui/Tsmos/TSMOS.md)
- Used By: none
- Related Blobs: none
