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

Original bug: The name copy indexes the tier row with the character id instead of the column; the redraw that follows overwrites the name from the correct column.

Steps the character of the selected join request to the previous one in the reward item table.

Behavior:

- On value 1 marks the event handled. Unless the screen below is owner 22, moves the entry to the previous existing item, running through the three tiers of each of the 17 columns and wrapping, stores its tier and id, copies its name, redraws the row and plays sound 3713.

Parameters:

- `element`: Unused menu element.
- `eventId`: Unused event identifier.
- `eventPayload`: Unused event data.
- `event`: Event value; only 1 acts.

Returns: Always zero.

### Frontend_SelectNextJoinModel

```c
s32 Frontend_SelectNextJoinModel(void *element, void *eventId, void *eventPayload, s32 event);
```

Original bug: The name copy indexes the tier row with the character id instead of the column; the redraw that follows overwrites the name from the correct column.

Steps the character of the selected join request to the next one in the reward item table.

Behavior:

- On value 1 marks the event handled. Unless the screen below is owner 22, moves the entry to the next existing item, running through the three tiers of each of the 17 columns and wrapping, stores its tier and id, copies its name, redraws the row and plays sound 3713.

Parameters:

- `element`: Unused menu element.
- `eventId`: Unused event identifier.
- `eventPayload`: Unused event data.
- `event`: Event value; only 1 acts.

Returns: Always zero.

### Join_UpdateJoinRequestDisplay

```c
void Join_UpdateJoinRequestDisplay(s32 index);
```

Draws one join request row from its entry.

Behavior:

- Hides the row when the index is above the used count or the entry id is negative. Otherwise it rewrites the entry name from the reward table and sets the portrait, name, tier text and the two rank images, each at alpha 125.

Invariants:

- g_courseOptionsScreen MUST be valid with its three row widgets set.

Parameters:

- `index`: Join request entry and row, 0 to 2.

Note: A hidden row is not shown again here: the visible path never sets the row visible flag.

### Join_SeatJoinRequests

```c
void Join_SeatJoinRequests(void);
```

Original bug: The free slot search stops at slot 0 without testing it, so when slots 1 to 7 are all enabled an enabled slot 0 is overwritten.

Seats the used join requests as players in free settings slots, from slot 7 downwards.

Behavior:

- For each of the three entries with an id, takes the next slot down that is not enabled, marks it computer and enabled and copies the character, difficulty, team, variant and name into its player settings.

### entryScore

```c
static inline s32 entryScore(void);
```

Totals the points of the used join request entries.

Behavior:

- Adds 5, 10 or 20 for tier 0, 1 or 2 of each entry with an id. No state changes.

Returns: The total score.

Note: An entry with another tier repeats the previous award, or adds zero when there is none.

### activeCount

```c
static inline s32 activeCount(void);
```

Counts the used join request entries.

Behavior:

- Counts entries with a non negative id. No state changes.

Returns: The number of used entries, 0 to 3.

### Join_GetJoinRequestRank

```c
s32 Join_GetJoinRequestRank(void);
```

Rates the current join request line-up against the score budget table.

Behavior:

- Finds the first of five budget rows whose threshold for the used entry count is at least the entry score. No state changes.

Returns: The row index 0 to 4, 4 when no row reaches the score, or zero with no used entry.

### Join_RandomizeJoinRequestEntries

```c
void Join_RandomizeJoinRequestEntries(s32 count, s32 level);
```

Pointer hazard: A count above 3 overruns the three element points array and the entry table.

Fills join request entries with random opponents worth up to a score budget.

Behavior:

- Does nothing when count is not positive. Otherwise gives each entry 5 points, doubles random entries up to 20 while the budget of the level and count lasts, at most 10001 picks, then sets rank 4 and tier points / 10 and draws one of 17 items of that tier until the id is not -1, copying its localized name. Advances the random generator.

Parameters:

- `count`: Number of entries to fill, 1 to 3; it MUST NOT exceed 3.
- `level`: Row of the score budget table, 0 to 4.

### Join_ResetJoinRequestEntries

```c
void Join_ResetJoinRequestEntries(void);
```

Empties the three join request entries.

Behavior:

- Sets each id to -1 and clears the tier, rank and variant words. The names are left as they are.

### Join_CountOpenPlayerSlots

```c
s32 Join_CountOpenPlayerSlots(void);
```

Counts the places left beside the players of the first four slots.

Behavior:

- Counts enabled players among the first four settings slots. No state changes.

Returns: Four minus that count for one to three enabled players, otherwise zero, including when none is enabled.

### Join_CountUsedSlots

```c
s32 Join_CountUsedSlots(void);
```

Counts the used join request entries.

Behavior:

- Counts entries with a non negative id. No state changes.

Returns: The number of used entries, 0 to 3.

### Join_GetJoinRankThreshold

```c
s32 Join_GetJoinRankThreshold(s32 column, s32 row);
```

Reads one score threshold of the reward budget table.

Behavior:

- Indexes the table by row and one based column. No state changes.

Parameters:

- `column`: One based threshold column, normally the entry count 1 to 3.
- `row`: Budget row, 0 to 4; it is not range checked.

Returns: The threshold, or zero when the column is not positive.

### Join_ScoreJoinRequestEntries

```c
s32 Join_ScoreJoinRequestEntries(void);
```

Totals the points of the used join request entries.

Behavior:

- Adds 5, 10 or 20 for tier 0, 1 or 2 of each entry with an id. No state changes.

Returns: The total score.

Note: An entry with another tier repeats the previous award, or adds zero when there is none.

### Join_FindJoinModelIndex

```c
s32 Join_FindJoinModelIndex(s32 row, s32 id);
```

Finds the column of a character id within one tier of the reward item table.

Behavior:

- Searches the 17 entries of the row. No state changes.

Parameters:

- `row`: Tier row, 0 to 2; it is not range checked.
- `id`: Character id to find.

Returns: The column of the first match, or zero when none matches.

Note: Zero is also a valid column, so a miss cannot be told apart from it.

### Join_DestroyJoinOptionsMenu

```c
s32 Join_DestroyJoinOptionsMenu(void);
```

Pointer hazard: Handlers of this screen MUST NOT run afterwards: the screen pointer is null.

Tears the join request screen down.

Behavior:

- Frees the screen block and clears g_courseOptionsScreen.

Returns: Always zero.

### Join_PulseJoinSelectionHighlight

```c
s32 Join_PulseJoinSelectionHighlight(void *element, void *eventId, s32 delta);
```

Pulses the highlight of the selected join request row.

Behavior:

- Adds delta to the screen timer and sets the highlight alpha of the selected row to 150 plus 100 times the cosine of the scaled timer, a range of 50 to 250.

Parameters:

- `element`: Unused menu element.
- `eventId`: Unused event identifier.
- `delta`: Ticks added to the pulse timer.

Returns: Always zero.

### Join_RequestJoinOptionsExit

```c
s32 Join_RequestJoinOptionsExit(void);
```

Leaves the join request screen with a result chosen by the screen below it.

Behavior:

- Marks the event handled, sends menu choice result -1 when the screen below is owner 22 and 21 otherwise, and returns to the previous screen.

Returns: Always zero.

### Join_RequestJoinOptionsExitAlternate

```c
s32 Join_RequestJoinOptionsExitAlternate(void);
```

Leaves the join request screen through the alternate event binding.

Behavior:

- Marks the event handled, sends menu choice result -1 when the screen below is owner 22 and 21 otherwise, and returns to the previous screen.

Returns: Always zero.

### Join_SelectPreviousJoinRow

```c
s32 Join_SelectPreviousJoinRow(s32 element, s32 eventId, s32 eventPayload, s32 eventValue);
```

Moves the highlight to the previous join request row.

Behavior:

- On value 1 marks the event handled, hides the old row highlight and shows the previous one at alpha 255, wrapping from the first to the last used row, restarts the pulse timer and plays sound 3712.

Parameters:

- `element`: Unused menu element.
- `eventId`: Unused event identifier.
- `eventPayload`: Unused event data.
- `eventValue`: Event value; only 1 acts.

Returns: Always zero.

### Join_SelectNextJoinRow

```c
s32 Join_SelectNextJoinRow(s32 unusedObject, s32 unusedEvent, s32 unusedEventData, s32 eventValue);
```

Pointer hazard: The used row count MUST NOT be zero: it is the divisor of the wrap.

Moves the highlight to the next join request row.

Behavior:

- On value 1 marks the event handled, hides the old row highlight and shows the next one at alpha 255, wrapping after the last used row, restarts the pulse timer and plays sound 3712.

Parameters:

- `unusedObject`: Unused menu element.
- `unusedEvent`: Unused event identifier.
- `unusedEventData`: Unused event data.
- `eventValue`: Event value; only 1 acts.

Returns: Always zero.

### Join_CycleJoinRequestRank

```c
s32 Join_CycleJoinRequestRank(s32 element, s32 eventId, u32 eventData, s32 eventValue);
```

Advances the rank of the selected join request.

Behavior:

- For event kind 3 with value 0 marks the event handled, steps the entry rank through 0 to 4 with wrap and redraws the row. When the screen below is owner 22 it also copies the rank into player settings slot 7 minus the row.

Parameters:

- `element`: Unused menu element.
- `eventId`: Unused event identifier.
- `eventData`: Event word whose high 16 bits give the event kind.
- `eventValue`: Event value; only 0 acts.

Returns: Always zero.

### Join_DispatchJoinOptionsEvent

```c
s32 Join_DispatchJoinOptionsEvent(MenuWidget *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

Routes a join options event to the first handler registered for it and this widget.

Behavior:

- Walks the handler table until a null handler. A row matches when its event id equals event and its kind is the widget resource id or the wildcard 30000; the matching handler receives all five arguments. Any side effects are those of the handler.

Parameters:

- `object`: Widget the event targets; MUST be non null when a row has the event id.
- `event`: Event identifier to match.
- `eventData`: First event argument, passed through.
- `eventValue`: Second event argument, passed through.
- `eventContext`: Third event argument, passed through.

Returns: The result of the handler, or zero when no row matches.

### Frontend_DispatchUsJoinOptionsEvent

```c
s32 Frontend_DispatchUsJoinOptionsEvent(ActorDefinitionHeader *actor, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

Routes a join options event to the first handler registered for it and this widget.

Behavior:

- Walks the handler table until a null handler. A row matches when its event id equals event and its kind is the target character field or the wildcard 30000; the matching handler receives all five arguments. Any side effects are those of the handler.

Parameters:

- `actor`: Widget the event targets; MUST be non null when a row has the event id.
- `event`: Event identifier to match.
- `eventData`: First event argument, passed through.
- `eventValue`: Second event argument, passed through.
- `eventContext`: Third event argument, passed through.

Returns: The result of the handler, or zero when no row matches.

### Join_DispatchEuJoinOptionsEvent

```c
s32 Join_DispatchEuJoinOptionsEvent(ActorDefinitionHeader *actor, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

Routes a join options event to the first handler registered for it and this widget.

Behavior:

- Walks the handler table until a null handler. A row matches when its event id equals event and its kind is the target character field or the wildcard 30000; the matching handler receives all five arguments. Any side effects are those of the handler.

Parameters:

- `actor`: Widget the event targets; MUST be non null when a row has the event id.
- `event`: Event identifier to match.
- `eventData`: First event argument, passed through.
- `eventValue`: Second event argument, passed through.
- `eventContext`: Third event argument, passed through.

Returns: The result of the handler, or zero when no row matches.

### Join_CreateUsJoinOptionsMenu

```c
s32 Join_CreateUsJoinOptionsMenu(void *root);
```

Pointer hazard: The allocation and the widget lookups are not checked for null.

Builds the join request screen with its three request rows and highlights the first one.

Behavior:

- Allocates g_courseOptionsScreen, creates the overlay node, shows resource 905 in its four slots, dims item 907 and hides it when the screen below is owner 22, records the three row widgets and the used entry count, redraws every row, activates the controller state and shows the highlight of the selected row.

Parameters:

- `root`: Root widget of the join menu; it MUST contain the resources looked up here.

Returns: Always zero.

### Join_SelectPreviousUsJoinModel

```c
s32 Join_SelectPreviousUsJoinModel(void *sender, void *context, void *argument, s32 event);
```

Original bug: The name copy indexes the tier row with the character id instead of the column; the redraw that follows overwrites the name from the correct column.

Steps the character of the selected join request to the previous one in the reward item table.

Behavior:

- On value 1 marks the event handled. Unless the screen below is owner 22, moves the entry to the previous existing item, running through the three tiers of each of the 17 columns and wrapping, stores its tier and id, copies its name, redraws the row and plays sound 3713.

Parameters:

- `sender`: Unused menu element.
- `context`: Unused event identifier.
- `argument`: Unused event data.
- `event`: Event value; only 1 acts.

Returns: Always zero.

### CJoinCharacter_CycleModelSelection

```c
s32 CJoinCharacter_CycleModelSelection(void *element, void *eventId, void *eventPayload, s32 event);
```

Original bug: The name copy indexes the tier row with the character id instead of the column; the redraw that follows overwrites the name from the correct column.

Steps the character of the selected join request to the next one in the reward item table.

Behavior:

- On value 1 marks the event handled. Unless the screen below is owner 22, moves the entry to the next existing item, running through the three tiers of each of the 17 columns and wrapping, stores its tier and id, copies its name, redraws the row and plays sound 3713.

Parameters:

- `element`: Unused menu element.
- `eventId`: Unused event identifier.
- `eventPayload`: Unused event data.
- `event`: Event value; only 1 acts.

Returns: Always zero.

### Frontend_CreateCourseOptionsMenu

```c
s32 Frontend_CreateCourseOptionsMenu(void *root);
```

Pointer hazard: The allocation and the widget lookups are not checked for null.

Builds the join request screen with its three request rows and highlights the first one.

Behavior:

- Allocates g_courseOptionsScreen, creates the overlay node, shows resource 905 in its four slots, dims item 907 and hides it when the screen below is owner 22, records the three row widgets and the used entry count, redraws every row, activates the controller state and shows the highlight of the selected row.

Parameters:

- `root`: Root widget of the join menu; it MUST contain the resources looked up here.

Returns: Always zero.

---

## Related

- Uses: [menulistscreen](../../Include/Common/menulistscreen.md), [player_join_requests](../../Include/Common/player_join_requests.md), [rangenode](../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
