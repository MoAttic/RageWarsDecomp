<!-- cakeunbake:generated, do not edit by hand -->

[Prev](track_angles.md) | [Up](../../Home.md) | [Next](Event/slider.md)

# unlocklist

Source: `Source/Menu/unlocklist.c`

## Data

None.

## Functions

### unlockRes_menuCreateunlockgatedlistscreen

```c
static inline s32 unlockRes_menuCreateunlockgatedlistscreen(s32 id);
```

Converts a resource id of this screen to the one of the version built. Relative to the US ids, EU X adds 4 and DE subtracts 2.

Parameters:

- `id`: Resource id in the US builds.

Returns: Resource id in this build.

### Menu_CreateUnlockGatedListScreen

```c
s32 Menu_CreateUnlockGatedListScreen(void *window);
```

Builds the unlock gated list screen.

Behavior:

- Allocates the screen state and creates the fade and list widgets, showing only the rows that are unlocked.

Parameters:

- `window`: window that hosts the screen.

Returns: zero.

### Menu_FreeScrollingChoiceScreen

```c
s32 Menu_FreeScrollingChoiceScreen(void);
```

Frees the scrolling choice screen.

Behavior:

- Releases the screen state so no state remains.

Returns: zero.

### Menu_WrapScrollingChoiceNodes

```c
s32 Menu_WrapScrollingChoiceNodes(void);
```

Wraps the buttons of the scrolling choice screen.

Behavior:

- Wraps the three choice buttons so each one responds to input.

Returns: zero.

### Menu_UpdateScrollingChoiceScreen

```c
s32 Menu_UpdateScrollingChoiceScreen(void);
```

Updates the scrolling choice screen each frame.

Behavior:

- Runs the transition and switches to the chosen target screen once the fade has finished.

Returns: zero.

### Menu_CancelScrollingChoiceScreen

```c
s32 Menu_CancelScrollingChoiceScreen(void);
```

Cancels the scrolling choice screen.

Behavior:

- Marks the event handled, sets no target screen and starts the fade out.

Returns: zero.

### Menu_HandleScrollingChoice

```c
s32 Menu_HandleScrollingChoice(void);
```

Handles a choice on the scrolling choice screen.

Behavior:

- Marks the event handled, turns the focused row into the target screen and starts the fade out.

Returns: zero.

### Menu_DispatchSettingsColumnEvent

```c
s32 Menu_DispatchSettingsColumnEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Routes an event through the column handler list of the settings screen.

Behavior:

- Calls the first handler whose event and actor kind match, with the wildcard kind matching any actor.

Parameters:

- `eventObject`: object that received the event.
- `eventId`: event kind.
- `eventPayload`: first event value.
- `eventValue`: second event value.
- `eventExtra`: third event value.

Returns: the result of the handler that took the event, or zero.

### Menu_DispatchScrollingChoiceEvent

```c
s32 Menu_DispatchScrollingChoiceEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Routes an event to the scrolling choice handlers.

Behavior:

- Calls the first handler whose event and actor kind match, with the wildcard kind matching any actor.

Parameters:

- `eventObject`: object that received the event.
- `eventId`: event kind.
- `eventPayload`: first event value.
- `eventValue`: second event value.
- `eventExtra`: third event value.

Returns: the result of the handler that took the event, or zero.

### Menu_DispatchSettingsTableEvent

```c
s32 Menu_DispatchSettingsTableEvent(MenuWidget *pThis, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Routes an event through the settings handler table.

Behavior:

- Calls the first table handler whose event matches and whose actor kind matches or is the wildcard 30000.

Parameters:

- `pThis`: widget that received the event.
- `event`: event kind.
- `eventPayload`: first event value.
- `eventValue`: second event value.
- `eventExtra`: third event value.

Returns: the result of the handler that took the event, or zero.

### Menu_CreateTitleButtonScreen

```c
s32 Menu_CreateTitleButtonScreen(void *list);
```

Builds the title button screen.

Behavior:

- Allocates the screen state and creates the fade and flicker widgets of the title buttons.

Parameters:

- `list`: screen that hosts the buttons.

Returns: zero.

### Menu_FreeTitleButtonScreen

```c
s32 Menu_FreeTitleButtonScreen(void);
```

Frees the title button screen.

Behavior:

- Releases the screen state so no state remains.

Returns: zero.

### Menu_WrapTitleButtonScreenNodes

```c
s32 Menu_WrapTitleButtonScreenNodes(void);
```

Wraps the buttons of the title button screen.

Behavior:

- Wraps the two title buttons so each one responds to input.

Returns: zero.

### Menu_WrapSettingsNodePair

```c
s32 Menu_WrapSettingsNodePair(void);
```

Wraps the pair of settings buttons.

Behavior:

- Wraps the two settings buttons so each one responds to input.

Returns: zero.

---

## Related

- Uses: [menuselectionmessage](../../Include/Common/menuselectionmessage.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [g_unlockgatedlistscreen](../../Include/Data/g_unlockgatedlistscreen.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md)
- Used By: none
- Related Blobs: none
