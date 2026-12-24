<!-- cakeunbake:generated, do not edit by hand -->

[Prev](match.md) | [Up](../../Home.md) | [Next](menu.md)

# match_options

Source: `Source/Frontend/match_options.c`

## Data

None.

## Functions

### Frontend_StoreMatchOptionWidgets

```c
void Frontend_StoreMatchOptionWidgets(void);
```

Copies the numeric widget values and the list selection of the match options screen into the game settings.

Behavior:

- Saves what the player picked on the match options screen into the game settings.

### Frontend_LoadMatchOptionWidgets

```c
void Frontend_LoadMatchOptionWidgets(void);
```

Loads the stored game settings into the match option widgets, limiting the player count widget to the open slot cap and selecting the stored rule and current rank.

Behavior:

- Shows the saved game settings in the match options widgets. The player count cannot exceed the number of open slots.

### Frontend_SyncMatchJoinSlots

```c
void Frontend_SyncMatchJoinSlots(s32 force);
```

Clears the join request list when no entries are wanted, otherwise rebuilds it for the chosen count and rank when the count changed or a rebuild is forced.

Behavior:

- Keeps the list of joining opponents in step with the chosen player count and rank. A forced call rebuilds it even when the count is unchanged.

Parameters:

- `force`: 1 rebuilds the list even when the count is unchanged.

### Frontend_DestroyMatchOptions

```c
s32 Frontend_DestroyMatchOptions(void);
```

Frees the match options screen and clears the pointer to it.

Behavior:

- Closes the match options screen and releases its memory.

Returns: always zero.

### Frontend_ReturnMatchOptionsEventZero

```c
s32 Frontend_ReturnMatchOptionsEventZero(void);
```

Event handler placeholder that ignores the event.

Behavior:

- Does nothing and reports the event as not handled.

Returns: always zero.

### Frontend_ResetMatchOptionOnEvent

```c
s32 Frontend_ResetMatchOptionOnEvent(s32 element, s32 eventId, u32 eventData, s32 eventValue);
```

On a type 3 event with value 2, sets the numeric widget the focused element belongs to back to zero, or to its default for the count widget.

Behavior:

- Resets the numeric option under focus to its zero or default value when the reset control is pressed.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `eventData`: event data whose high 16 bits give the event kind.
- `eventValue`: event value, only 2 acts.

Returns: always zero.

### Frontend_ActivateMatchOptionAction

```c
s32 Frontend_ActivateMatchOptionAction(void);
```

Handles the focused match options element unless the screen image is busy: closes with -1, continues with 23 when entries exist, or seats the join requests and sends 25.

Behavior:

- Acts on the focused match options element. It either cancels, continues to the next screen or seats the joining opponents and starts the match. The call is ignored while the screen image is still busy.

Returns: always zero.

### Frontend_ExitMatchOptions

```c
s32 Frontend_ExitMatchOptions(void);
```

Stores the option widgets, sends menu choice result -1 and returns to the previous screen unless the screen image is busy.

Behavior:

- Saves the options, reports a cancel result and returns to the previous screen. The call is ignored while the screen image is busy.

Returns: always zero.

### Frontend_RefreshMatchSlotsOnZeroEvent

```c
s32 Frontend_RefreshMatchSlotsOnZeroEvent(void *first, void *second, void *third, s32 fourth);
```

Rebuilds the join slots when the event value is zero.

Behavior:

- Rebuilds the joining opponent list when the event carries a zero value.

Parameters:

- `first`: unused.
- `second`: unused.
- `third`: unused.
- `fourth`: event value, only 0 acts.

Returns: always zero.

### Frontend_RefreshMatchSlotsOnZeroEventAlt

```c
s32 Frontend_RefreshMatchSlotsOnZeroEventAlt(void *first, void *second, void *third, s32 fourth);
```

Rebuilds the join slots when the event value is zero, through the alternate event binding.

Behavior:

- Rebuilds the joining opponent list when the event carries a zero value. It is the entry used by the alternate event binding.

Parameters:

- `first`: unused.
- `second`: unused.
- `third`: unused.
- `fourth`: event value, only 0 acts.

Returns: always zero.

### Frontend_DispatchMatchOptionsEvent

```c
s32 Frontend_DispatchMatchOptionsEvent(void *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

Calls the match options handler whose event code matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a match options event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `object`: widget the event targets.
- `event`: event identifier to match.
- `eventData`: first event argument passed to the handler.
- `eventValue`: second event argument passed to the handler.
- `eventContext`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### Frontend_ClearEuxLoadingHints

```c
int Frontend_ClearEuxLoadingHints(void);
```

Wraps the two loading hint buttons of the EU-X screen.

Behavior:

- Wraps the two loading hint buttons of the EU-X screen so they follow the menu layout.

Returns: always zero.

### Frontend_ClearEuLoadingHints

```c
s32 Frontend_ClearEuLoadingHints(void);
```

Wraps the two loading hint buttons of the European screen.

Behavior:

- Wraps the two loading hint buttons of the European screen so they follow the menu layout.

Returns: always zero.

### Frontend_ClearLoadingHints

```c
s32 Frontend_ClearLoadingHints(void);
```

Wraps the two loading hint buttons.

Behavior:

- Wraps the two loading hint buttons so they follow the menu layout.

Returns: always zero.

### Frontend_CreateMatchOptions

```c
s32 Frontend_CreateMatchOptions(void *root);
```

Builds the match options screen: the numeric widgets for the rule values and player count, the select and rank lists, wrapped buttons, then loads and syncs the widgets.

Behavior:

- Builds the match options screen with its rule widgets, lists and buttons, filled from the saved game settings.

Parameters:

- `root`: root widget of the match options menu.

Returns: always zero.

---

## Related

- Uses: [level_goal](../../Include/Common/level_goal.md), [menulistscreen](../../Include/Common/menulistscreen.md), [widget_tree](../../Include/Common/widget_tree.md), [archivedata](../../Include/Frontend/archivedata.md), [scroll](../../Include/Menu/scroll.md), [types](../../Include/types.md), [menuimage](menuimage.md)
- Used By: none
- Related Blobs: none
