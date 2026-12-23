<!-- cakeunbake:generated, do not edit by hand -->

[Prev](image.md) | [Up](../../Home.md) | [Next](match.md)

# join

Source: `Source/Frontend/join.c`

## Data

None.

## Functions

### Frontend_SelectPreviousJoinModel

```c
s32 Frontend_SelectPreviousJoinModel(void *element, void *eventId, void *eventPayload, s32 event);
```

Steps the edited join request back to the previous model variant, wrapping across models and skipping empty ids, then copies its name, redraws it and plays a sound.

Behavior:

- Changes the edited join request to the previous model variant, skipping empty ids and wrapping around. The name and display refresh and a sound plays.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `eventPayload`: unused event data.
- `event`: event value, only 1 acts.

Returns: always zero.

### Frontend_SelectNextJoinModel

```c
s32 Frontend_SelectNextJoinModel(void *element, void *eventId, void *eventPayload, s32 event);
```

Steps the edited join request forward to the next model variant, wrapping across models and skipping empty ids, then copies its name, redraws it and plays a sound.

Behavior:

- Changes the edited join request to the next model variant, skipping empty ids and wrapping around. The name and display refresh and a sound plays.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `eventPayload`: unused event data.
- `event`: event value, only 1 acts.

Returns: always zero.

### Join_UpdateJoinRequestDisplay

```c
void Join_UpdateJoinRequestDisplay(s32 index);
```

Refreshes one join request row: hides it when the entry is empty, otherwise sets its portrait, name, rank text and the two draw values.

Behavior:

- Redraws one join request row with its portrait, name, rank and values. An empty request is hidden.

Parameters:

- `index`: join request entry to draw.

### Join_SeatJoinRequests

```c
void Join_SeatJoinRequests(void);
```

Seats the three join requests in free player settings slots, searching down from slot 7.

Behavior:

- Places the three join requests into free player settings slots, taking the highest free slots first.

### entryScore

```c
static inline s32 entryScore(void);
```

Sums the points of the active join request entries, 5, 10 or 20 by variant, repeating the previous award for other variants.

Returns: the total score.

### activeCount

```c
static inline s32 activeCount(void);
```

Counts the join request entries that hold a non-negative id.

Returns: the number of active entries.

### Join_GetJoinRequestRank

```c
s32 Join_GetJoinRequestRank(void);
```

Compares the entry score with the per-count thresholds and finds the first of five ranks whose threshold reaches it.

Behavior:

- Returns the rank of the current join entries, found by checking their score against the thresholds for the player count.

Returns: the rank, 4 when none does, or zero with no active entry.

### Join_RandomizeJoinRequestEntries

```c
void Join_RandomizeJoinRequestEntries(s32 count, s32 level);
```

Deals random reward entries for the given count from the level's score budget, doubling entries until the budget is spent, then picks a valid item of each tier and copies its localized name.

Behavior:

- Fills the join request entries with random reward items worth up to the level's score budget, each with its localized name.

Parameters:

- `count`: number of entries to fill.
- `level`: difficulty row of the score budget table.

### Join_ResetJoinRequestEntries

```c
void Join_ResetJoinRequestEntries(void);
```

Resets the three join request entries, giving each id -1 and clearing the other fields.

Behavior:

- Empties the three join request entries so none holds an item.

### Join_CountOpenPlayerSlots

```c
s32 Join_CountOpenPlayerSlots(void);
```

Counts the enabled players among the first four.

Behavior:

- Returns how many of the first four player slots are enabled.

Returns: 3, 2 or 1 for one, two or three players, otherwise zero.

### Join_CountUsedSlots

```c
s32 Join_CountUsedSlots(void);
```

Counts the join request entries that hold a non-negative id.

Behavior:

- Returns how many join request entries hold an item.

Returns: the number of used entries.

### Join_GetJoinRankThreshold

```c
s32 Join_GetJoinRankThreshold(s32 column, s32 row);
```

Reads one threshold of the reward score budget table.

Behavior:

- Returns one score threshold of the reward budget table for a column and row.

Parameters:

- `column`: one-based threshold column.
- `row`: budget row.

Returns: the threshold at column - 1, or zero when the column is not positive.

### Join_ScoreJoinRequestEntries

```c
s32 Join_ScoreJoinRequestEntries(void);
```

Sums the points of the active join request entries, 5, 10 or 20 by variant, repeating the previous award for other variants.

Behavior:

- Returns the total score of the filled join request entries, where each entry is worth points by its variant.

Returns: the total score.

### Join_FindJoinModelIndex

```c
s32 Join_FindJoinModelIndex(s32 row, s32 id);
```

Searches one row of the reward item table for an identifier.

Behavior:

- Returns the position of an identifier within one row of the reward item table.

Parameters:

- `row`: variant row to search.
- `id`: identifier to find.

Returns: the column of the first match, or zero when none matches.

### Join_DestroyJoinOptionsMenu

```c
s32 Join_DestroyJoinOptionsMenu(void);
```

Frees the join options screen and clears the pointer to it.

Behavior:

- Closes the join options screen and releases its memory.

Returns: always zero.

### Join_PulseJoinSelectionHighlight

```c
s32 Join_PulseJoinSelectionHighlight(void *element, void *eventId, s32 delta);
```

Advances the pulse timer and sets the selected row's highlight alpha to 150 plus 100 times the cosine of the scaled timer.

Behavior:

- Makes the highlight of the selected row fade in and out each frame.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `delta`: ticks added to the pulse timer.

Returns: always zero.

### Join_RequestJoinOptionsExit

```c
s32 Join_RequestJoinOptionsExit(void);
```

Marks the event handled, sets the menu choice result to -1 or 21 by the previous screen owner and returns to the previous screen.

Behavior:

- Leaves the join options screen, reports a result chosen by the screen that opened it and returns to that screen.

Returns: always zero.

### Join_RequestJoinOptionsExitAlternate

```c
s32 Join_RequestJoinOptionsExitAlternate(void);
```

Same exit as Join_RequestJoinOptionsExit, reached through the alternate event binding.

Behavior:

- Leaves the join options screen exactly like the main exit. It is the entry used by the alternate event binding.

Returns: always zero.

### Join_SelectPreviousJoinRow

```c
s32 Join_SelectPreviousJoinRow(s32 element, s32 eventId, s32 eventPayload, s32 eventValue);
```

Moves the highlight to the previous join row, wrapping to the last, and restarts the pulse timer.

Behavior:

- Moves the highlight up to the previous join row, wrapping to the last row, and restarts the highlight pulse.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `eventPayload`: unused event data.
- `eventValue`: event value, only 1 acts.

Returns: always zero.

### Join_SelectNextJoinRow

```c
s32 Join_SelectNextJoinRow(s32 unusedObject, s32 unusedEvent, s32 unusedEventData, s32 eventValue);
```

Moves the highlight to the next join row, wrapping to the first, and restarts the pulse timer.

Behavior:

- Moves the highlight down to the next join row, wrapping to the first row, and restarts the highlight pulse.

Parameters:

- `unusedObject`: unused menu element.
- `unusedEvent`: unused event identifier.
- `unusedEventData`: unused event data.
- `eventValue`: event value, only 1 acts.

Returns: always zero.

### Join_CycleJoinRequestRank

```c
s32 Join_CycleJoinRequestRank(s32 element, s32 eventId, u32 eventData, s32 eventValue);
```

On a type 3 event with value 0, advances the selected request's rank modulo 5, redraws it and copies the rank into the player settings when the previous owner is 22.

Behavior:

- Advances the selected request to the next of five ranks and redraws it, wrapping after the last.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `eventData`: event data whose high 16 bits give the event kind.
- `eventValue`: event value, only 0 acts.

Returns: always zero.

### Join_DispatchJoinOptionsEvent

```c
s32 Join_DispatchJoinOptionsEvent(MenuWidget *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

Calls the join options handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a join options event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `object`: widget the event targets.
- `event`: event identifier to match.
- `eventData`: first event argument passed to the handler.
- `eventValue`: second event argument passed to the handler.
- `eventContext`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### Frontend_DispatchUsJoinOptionsEvent

```c
s32 Frontend_DispatchUsJoinOptionsEvent(ActorDefinitionHeader *actor, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

Calls the join options handler whose event matches and whose actor kind equals the actor's character or the 30000 wildcard.

Behavior:

- Routes a join options event to the first handler that matches the actor's character. Handlers that name the wildcard kind accept any actor.

Parameters:

- `actor`: actor the event targets.
- `event`: event identifier to match.
- `eventData`: first event argument passed to the handler.
- `eventValue`: second event argument passed to the handler.
- `eventContext`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### Join_DispatchEuJoinOptionsEvent

```c
s32 Join_DispatchEuJoinOptionsEvent(ActorDefinitionHeader *actor, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

Calls the join options handler whose event matches and whose actor kind equals the actor's character or the 30000 wildcard.

Behavior:

- Routes a join options event to the first handler that matches the actor's character. Handlers that name the wildcard kind accept any actor.

Parameters:

- `actor`: actor the event targets.
- `event`: event identifier to match.
- `eventData`: first event argument passed to the handler.
- `eventValue`: second event argument passed to the handler.
- `eventContext`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### Join_CreateUsJoinOptionsMenu

```c
s32 Join_CreateUsJoinOptionsMenu(void *root);
```

Builds the three-row join request screen, shows the overlay slots, redraws each request and highlights the selected row.

Behavior:

- Opens the three row join request screen with each request drawn and the selected row highlighted.

Parameters:

- `root`: root widget of the join menu.

Returns: always zero.

### Join_SelectPreviousUsJoinModel

```c
s32 Join_SelectPreviousUsJoinModel(void *sender, void *context, void *argument, s32 event);
```

Steps the edited join request back to the previous model variant, wrapping across models and skipping empty ids, then copies its name, redraws it and plays a sound.

Behavior:

- Changes the edited join request to the previous model variant, skipping empty ids and wrapping around. The name and display refresh and a sound plays.

Parameters:

- `sender`: unused menu element.
- `context`: unused event identifier.
- `argument`: unused event data.
- `event`: event value, only 1 acts.

Returns: always zero.

### CJoinCharacter_CycleModelSelection

```c
s32 CJoinCharacter_CycleModelSelection(void *element, void *eventId, void *eventPayload, s32 event);
```

Steps the edited join request forward to the next model variant, wrapping across models and skipping empty ids, then copies its name, redraws it and plays a sound.

Behavior:

- Changes the edited join request to the next model variant, skipping empty ids and wrapping around. The name and display refresh and a sound plays.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `eventPayload`: unused event data.
- `event`: event value, only 1 acts.

Returns: always zero.

### Frontend_CreateCourseOptionsMenu

```c
s32 Frontend_CreateCourseOptionsMenu(void *root);
```

Builds the three-row join request screen, shows the overlay slots, redraws each request and highlights the selected row.

Behavior:

- Opens the three row join request screen with each request drawn and the selected row highlighted.

Parameters:

- `root`: root widget of the join menu.

Returns: always zero.

---

## Related

- Uses: [menulistscreen](../../Include/Common/menulistscreen.md), [player_join_requests](../../Include/Common/player_join_requests.md), [rangenode](../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
