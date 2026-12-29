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

Saves the match options screen's choices into the game settings.

Behavior:

- Copies the four rule widget values into `players`, `laps`, `trialOther` and `trialScore`, and the select list row into the first rule byte.

### Frontend_LoadMatchOptionWidgets

```c
void Frontend_LoadMatchOptionWidgets(void);
```

Shows the saved game settings in the match options widgets.

Behavior:

- Sets the four rule widgets and the select list from the game settings, the count widget from the used join requests capped at the open-slot cap (the default when zero), and the rank list from the join request rank.

### Frontend_SyncMatchJoinSlots

```c
void Frontend_SyncMatchJoinSlots(s32 force);
```

Keeps the join request list in step with the chosen count and rank.

Behavior:

- Empties the list when the count widget is 0 or less. Otherwise empties and re-rolls it when the count differs from the used entries or a rebuild is forced.

Parameters:

- `force`: 1 re-rolls even when the count is unchanged; 0 re-rolls only on a count change.

### Frontend_DestroyMatchOptions

```c
s32 Frontend_DestroyMatchOptions(void);
```

Releases the match options screen.

Behavior:

- Frees the screen block and nulls the global pointer to it.

Returns: always 0.

### Frontend_ReturnMatchOptionsEventZero

```c
s32 Frontend_ReturnMatchOptionsEventZero(void);
```

Ignores a match options event.

Behavior:

- Does nothing; the event is not marked handled.

Returns: always 0.

### Frontend_ResetMatchOptionOnEvent

```c
s32 Frontend_ResetMatchOptionOnEvent(s32 element, s32 eventId, u32 eventData, s32 eventValue);
```

Resets the focused numeric option when its reset input arrives.

Behavior:

- On event kind 3 with value 2, marks the event handled and sets the focused rule widget to 0, or the count widget to its default. Other focused elements are left unchanged.

Parameters:

- `element`: unused.
- `eventId`: unused.
- `eventData`: event word; the high 16 bits are the event kind.
- `eventValue`: event value; only 2 acts.

Returns: always 0.

### Frontend_ActivateMatchOptionAction

```c
s32 Frontend_ActivateMatchOptionAction(void);
```

Carries out the focused button of the match options screen.

Behavior:

- Cancel saves and replies -1. Continue, with a count above 0, saves, syncs the join list and replies 23. Start saves, syncs, seats the join requests, replies 25 and deactivates controller handling. Each then returns to the previous screen.

Returns: always 0.

Note: Nothing but marking the event handled happens while the menu image is animating.

### Frontend_ExitMatchOptions

```c
s32 Frontend_ExitMatchOptions(void);
```

Saves the match options and backs out of the screen.

Behavior:

- Marks the event handled, then, unless the menu image is animating, saves the widgets, replies -1 and returns to the previous screen.

Returns: always 0.

### Frontend_RefreshMatchSlotsOnZeroEvent

```c
s32 Frontend_RefreshMatchSlotsOnZeroEvent(void *first, void *second, void *third, s32 fourth);
```

Rebuilds the join request list after input on the rank list.

Behavior:

- When the value is 0, forces the join requests to be re-rolled for the current count and rank. Otherwise does nothing.

Parameters:

- `first`: unused.
- `second`: unused.
- `third`: unused.
- `fourth`: event value; only 0 acts.

Returns: always 0.

Note: Bound to event 7 of the rank list on US, EU and EU-X; DE does not bind it.

### Frontend_RefreshMatchSlotsOnZeroEventAlt

```c
s32 Frontend_RefreshMatchSlotsOnZeroEventAlt(void *first, void *second, void *third, s32 fourth);
```

Rebuilds the join request list after input on the rank list.

Behavior:

- When the value is 0, forces the join requests to be re-rolled for the current count and rank. Otherwise does nothing.

Parameters:

- `first`: unused.
- `second`: unused.
- `third`: unused.
- `fourth`: event value; only 0 acts.

Returns: always 0.

Note: Bound to event 8 of the rank list.

### Frontend_DispatchMatchOptionsEvent

```c
s32 Frontend_DispatchMatchOptionsEvent(void *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

Routes a match options event to its handler from the match options table.

Behavior:

- Calls the first handler whose row matches the event and has the widget's resource id or the 30000 wildcard; the handler's side effects apply. A null handler ends the table.

Parameters:

- `object`: widget the event targets; MUST NOT be null when a row matches the event.
- `event`: event identifier to match.
- `eventData`: first event argument, passed through.
- `eventValue`: second event argument, passed through.
- `eventContext`: third event argument, passed through.

Returns: the handler's result, or 0 when no row matches or the table is empty.

### Frontend_ClearEuxLoadingHints

```c
int Frontend_ClearEuxLoadingHints(void);
```

Turns the two EU-X match menu choice widgets into buttons.

Behavior:

- Wraps widgets 477 and 478 of the current menu screen in button widgets, allocating one for each.

Returns: always 0.

### Frontend_ClearEuLoadingHints

```c
s32 Frontend_ClearEuLoadingHints(void);
```

Turns the two European match menu choice widgets into buttons.

Behavior:

- Wraps widgets 473 and 474 of the current menu screen in button widgets, allocating one for each.

Returns: always 0.

### Frontend_ClearLoadingHints

```c
s32 Frontend_ClearLoadingHints(void);
```

Turns the two match menu choice widgets into buttons.

Behavior:

- Wraps widgets 473 and 474 of the current menu screen in button widgets, allocating one for each.

Returns: always 0.

### Frontend_CreateMatchOptions

```c
s32 Frontend_CreateMatchOptions(void *root);
```

Builds the match options screen and fills it from the saved settings.

Behavior:

- Allocates the screen block, sets flag 0x100 on the rule widgets chosen by the result mode kind, creates the numeric widgets, two lists and three buttons, then loads the settings and syncs the join list.

Parameters:

- `root`: root widget of the match options menu; MUST NOT be null.

Returns: always 0.

Note: Rule widgets range 0 to 100 and wrap. The count widget ranges from its default (1 when the cap is 3, else 0) to the open-slot cap.

---

## Related

- Uses: [level_goal](../../Include/Common/level_goal.md), [menu_options_and_results](../../Include/Common/menu_options_and_results.md), [menulistscreen](../../Include/Common/menulistscreen.md), [widget_tree](../../Include/Common/widget_tree.md), [archivedata](../../Include/Frontend/archivedata.md), [scroll](../../Include/Menu/scroll.md), [types](../../Include/types.md), [menuimage](menuimage.md), [options](../options.md)
- Used By: none
- Related Blobs: none
