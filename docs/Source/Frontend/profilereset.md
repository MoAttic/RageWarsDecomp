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

Builds the profile reset screen: resets the actor pools, player pool and level resources, disables all player slots, sets lap and player counts to 10 and clears the four local profiles.

Behavior:

- Builds the extended profile reset screen. Match state is cleared, every player slot is disabled and the four local profiles are wiped.

Parameters:

- `tree`: root widget of the screen.

Returns: always zero.

### Frontend_CreateProfileResetScreen

```c
s32 Frontend_CreateProfileResetScreen(MenuWidget *tree);
```

Builds the profile reset screen: resets the actor pools, player pool and level resources, disables all player slots, sets lap and player counts to 10 and clears the four local profiles.

Behavior:

- Builds the profile reset screen. Match state is cleared, every player slot is disabled and the four local profiles are wiped.

Parameters:

- `tree`: root widget of the screen.

Returns: always zero.

### Frontend_CreateProfileResetScreenGerman

```c
s32 Frontend_CreateProfileResetScreenGerman(MenuWidget *tree);
```

Builds the German profile reset screen: resets the actor pools, player pool and level resources, disables all player slots, sets lap and player counts to 10 and clears the four local profiles.

Behavior:

- Builds the German profile reset screen. Match state is cleared, every player slot is disabled and the four local profiles are wiped.

Parameters:

- `tree`: root widget of the screen.

Returns: always zero.

### Frontend_FreeProfileResetScreen

```c
s32 Frontend_FreeProfileResetScreen(void);
```

Frees the profile reset screen state and clears the pointer to it.

Behavior:

- Closes the profile reset screen and releases its memory.

Returns: always zero.

### Frontend_PulseProfileResetWidget

```c
s32 Frontend_PulseProfileResetWidget(s32 element, s32 eventId, s32 phaseStep);
```

Advances the pulse phase and sets the highlight alpha to 150 plus 100 times the cosine of the scaled phase, unless a message screen is showing.

Behavior:

- Makes the highlight on the reset widget fade in and out each frame. The pulse pauses while a message screen is showing.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `phaseStep`: amount added to the pulse phase.

Returns: always zero.

### Frontend_HandleProfileResetConfirm

```c
s32 Frontend_HandleProfileResetConfirm(void *first, void *second, u32 event, s32 value);
```

On an event of type 3 with value 13, marks the event handled and switches to screen 3.

Behavior:

- Leaves the reset screen for the main menu screen when the confirm control is pressed, and consumes the event.

Parameters:

- `first`: unused.
- `second`: unused.
- `event`: event word whose high 16 bits give the event kind.
- `value`: event value, only 13 acts.

Returns: always zero.

### Frontend_AcknowledgeProfileResetEvent

```c
s32 Frontend_AcknowledgeProfileResetEvent(void);
```

Marks the menu event as handled.

Behavior:

- Swallows the event so no other handler sees it.

Returns: always zero.

### ProfileReset_ReturnUnhandledEvent

```c
s32 ProfileReset_ReturnUnhandledEvent(void);
```

Event handler placeholder that ignores the event.

Behavior:

- Does nothing and reports the event as not handled.

Returns: always zero.

### Frontend_DispatchProfileResetEvent

```c
s32 Frontend_DispatchProfileResetEvent(Shared_Body *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Calls the profile reset handler whose event matches and whose actor kind equals the widget's kind or the 30000 wildcard.

Behavior:

- Routes a profile reset event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `widget`: widget the event targets.
- `eventId`: event identifier to match.
- `eventData0`: first event argument passed to the handler.
- `eventData1`: second event argument passed to the handler.
- `eventData2`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
