<!-- cakeunbake:generated, do not edit by hand -->

[Prev](encoded.md) | [Up](../../Home.md) | [Next](floatconvert.md)

# extraoptions

Source: `Source/Menu/extraoptions.c`

## Data

None.

## Functions

### Menu_ApplyExtraOptionFlags

```c
void Menu_ApplyExtraOptionFlags(void);
```

Copies the extra option buttons into the game flags.

Behavior:

- Sets or clears each game flag to match the selection of its button.

### Menu_RefreshExtraOptionLocks

```c
void Menu_RefreshExtraOptionLocks(void);
```

Refreshes which extra options are locked.

Behavior:

- Counts the profile slots in use and shows or hides the locked options to match.

### Menu_OpenOptionsKeypad

```c
void Menu_OpenOptionsKeypad(void);
```

Opens the keypad of the extra options screen.

Behavior:

- Shows the keypad, hides the option panel and starts the scroll in.

### Menu_AdvanceTextRows

```c
void Menu_AdvanceTextRows(void);
```

Moves the entered text up by a row.

Behavior:

- Shifts each text row to the one above it and clears the last row.

### Menu_OpenRuleToggleScreen

```c
s32 Menu_OpenRuleToggleScreen(void *window);
```

Opens the rule toggle screen.

Behavior:

- Allocates the screen state, builds the toggle buttons from the current game flags and starts the transition in.

Parameters:

- `window`: window that hosts the screen.

Returns: zero.

### Menu_ShowExtraOptionsPanel

```c
void Menu_ShowExtraOptionsPanel(void);
```

Shows the panel of extra options.

Behavior:

- Hides the keypad and shows the option panel for the current build.

### Menu_ScrollOptionsKeypad

```c
void Menu_ScrollOptionsKeypad(void);
```

Scrolls the keypad of the extra options screen.

Behavior:

- Steps the scroll one frame and wraps the pad into place at the end.

### Menu_DestroyExtraOptionsMenu

```c
s32 Menu_DestroyExtraOptionsMenu(void);
```

Destroys the extra options screen.

Behavior:

- Frees the screen state so no state remains.

Returns: zero.

### Menu_UpdateExtraOptionsMenu

```c
s32 Menu_UpdateExtraOptionsMenu(void);
```

Updates the extra options screen each frame.

Behavior:

- Runs the transition and scrolls the keypad when the panel is not open.

Returns: zero.

### Menu_HandleEuxExtraOptionsChoice

```c
s32 Menu_HandleEuxExtraOptionsChoice(void);
```

Handles a choice on the extra options screen of the extended European build.

Behavior:

- Opens the option panel first. Once it is open, the focused row confirms or cancels the screen.

Returns: zero.

### Menu_HandleGermanExtraOptionsChoice

```c
s32 Menu_HandleGermanExtraOptionsChoice(void);
```

Handles a choice on the extra options screen of the German build.

Behavior:

- Ignores input until the transition has finished, opens the panel first, and then confirms or cancels from the focused row.

Returns: zero.

### Menu_HandleExtraOptionsChoice

```c
s32 Menu_HandleExtraOptionsChoice(void);
```

Handles a choice on the extra options screen.

Behavior:

- Opens the option panel first. Once it is open, the focused row confirms or cancels the screen.

Returns: zero.

### Menu_ConfirmExtraOptions

```c
s32 Menu_ConfirmExtraOptions(void);
```

Confirms the extra options.

Behavior:

- Opens the panel when it is not ready and otherwise applies the option flags and starts the fade out.

Returns: zero.

### Menu_DispatchExtraOptionsEvent

```c
s32 Menu_DispatchExtraOptionsEvent(void *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

Routes an event to the extra options handlers.

Behavior:

- Looks for a handler that matches the actor and event kind and passes the event to the first match.

Parameters:

- `object`: actor that received the event.
- `event`: event kind.
- `eventData`: first event value.
- `eventValue`: second event value.
- `eventContext`: third event value.

Returns: the result of the handler that took the event, or zero.

---

## Related

- Uses: [Include/Achieve/achieve](../../Include/Achieve/achieve.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md), [scroll](../../Include/Menu/scroll.md), [state](../../Include/Menu/state.md), [teammenu](../../Include/Menu/teammenu.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
