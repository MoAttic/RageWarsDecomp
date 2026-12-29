<!-- cakeunbake:generated, do not edit by hand -->

[Prev](preview.md) | [Up](../../Home.md) | [Next](random.md)

# profilereset

Source: `Source/Frontend/profilereset.c`

## Data

None.

## Functions

### Frontend_CreateProfileResetScreenExtended

```c
s32 Frontend_CreateProfileResetScreenExtended(MenuWidget *tree);
```

Builds the EU-X profile reset screen, which clears all match and local profile state.

Behavior:

- Allocates g_profileResetScreen, resets the actor and player pools, loads level 0, requests screen mode 0, deactivates controller input, disables all eight player slots, sets laps and players to 10, clears the four local profiles and the idle timer.

Parameters:

- `tree`: root widget of the screen; MUST contain widget 923.

Returns: always 0.

### Frontend_CreateProfileResetScreen

```c
s32 Frontend_CreateProfileResetScreen(MenuWidget *tree);
```

Builds the US profile reset screen, which clears all match and local profile state.

Behavior:

- Allocates g_profileResetScreen, resets the actor and player pools, loads level 0, requests screen mode 0, deactivates controller input, disables all eight player slots, sets laps and players to 10, clears the four local profiles and the idle timer.

Parameters:

- `tree`: root widget of the screen; MUST contain widget 919.

Returns: always 0.

### Frontend_CreateProfileResetScreenGerman

```c
s32 Frontend_CreateProfileResetScreenGerman(MenuWidget *tree);
```

Builds the German profile reset screen, which clears all match and local profile state.

Behavior:

- Allocates g_profileResetScreen, resets the actor and player pools, loads level 0, requests screen mode 0, deactivates controller input, disables all eight player slots, sets laps and players to 10, clears the four local profiles and the idle timer.

Parameters:

- `tree`: root widget of the screen; MUST contain widget 913.

Returns: always 0.

### Frontend_FreeProfileResetScreen

```c
s32 Frontend_FreeProfileResetScreen(void);
```

Releases the profile reset screen.

Behavior:

- Frees g_profileResetScreen and clears the pointer.

Returns: always 0.

### Frontend_PulseProfileResetWidget

```c
s32 Frontend_PulseProfileResetWidget(s32 element, s32 eventId, s32 phaseStep);
```

Fades the reset screen's highlight widget in and out.

Behavior:

- Does nothing while a screen mode change is pending. Otherwise activates controller input, adds phaseStep to the pulse phase and sets the widget alpha to 150 + 100 * cos(phase * 0.005), a range of 50 to 250.

Parameters:

- `element`: unused.
- `eventId`: unused.
- `phaseStep`: amount added to the pulse phase.

Returns: always 0.

### Frontend_HandleProfileResetConfirm

```c
s32 Frontend_HandleProfileResetConfirm(void *first, void *second, u32 event, s32 value);
```

Leaves the reset screen for screen 3 when the confirm input arrives.

Behavior:

- For an event of kind 3 with value 13, consumes the menu event and switches to screen 3. Every other input does nothing.

Parameters:

- `first`: unused.
- `second`: unused.
- `event`: event word whose high 16 bits give the event kind.
- `value`: input code; only 13 acts.

Returns: always 0.

### Frontend_AcknowledgeProfileResetEvent

```c
s32 Frontend_AcknowledgeProfileResetEvent(void);
```

Consumes a menu event on the reset screen without acting on it.

Behavior:

- Marks the current menu event as handled.

Returns: always 0.

### ProfileReset_ReturnUnhandledEvent

```c
s32 ProfileReset_ReturnUnhandledEvent(void);
```

Fills a handler slot that takes no action.

Behavior:

- Changes no state and does not mark the event as handled.

Returns: always 0.

### Frontend_DispatchProfileResetEvent

```c
s32 Frontend_DispatchProfileResetEvent(MenuWidget *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes a profile reset screen event to the first table handler that matches it.

Behavior:

- Walks the parallel event id, actor kind and handler tables until a null handler. A row matches on equal event id and on the widget's kind or the wildcard 30000; its handler is called, with that handler's side effects.

Parameters:

- `widget`: widget the event targets; MUST NOT be null.
- `eventId`: event identifier to match.
- `eventData0`: first argument forwarded to the handler.
- `eventData1`: second argument forwarded to the handler.
- `eventData2`: third argument forwarded to the handler.

Returns: the handler's result, or 0 when no row matches.

Note: The EU build reads its event ids from g_profileResetEventIdsEu.

---

## Related

- Uses: [menu_model_preview](../../Include/Common/menu_model_preview.md)
- Used By: none
- Related Blobs: none
