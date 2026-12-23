<!-- cakeunbake:generated, do not edit by hand -->

[Prev](character_unlocks.md) | [Up](../../Home.md) | [Next](course.md)

# choice

Source: `Source/Menu/choice.c`

## Data

### enum PakScreenPhase

```c
enum PakScreenPhase
```

No docblock yet.

### enum PakActionRow

```c
enum PakActionRow
```

No docblock yet.

## Functions

### Menu_CreatePakActionMenu

```c
s32 Menu_CreatePakActionMenu(s32 root);
```

Creates the pak action choice screen.

Behavior:

- Allocates the choice state, builds the fade and choice widgets and starts the transition in.

Parameters:

- `root`: root screen.

Returns: zero.

### Menu_DestroyPakActionMenu

```c
s32 Menu_DestroyPakActionMenu(void);
```

Destroys the pak action choice screen.

Behavior:

- Frees the choice state so no state remains.

Returns: zero.

### Menu_UpdatePakActionMenu

```c
s32 Menu_UpdatePakActionMenu(void);
```

Updates the pak action choice screen each frame.

Behavior:

- Runs the fade transition and moves to the chosen next screen once the fade has finished.

Returns: zero.

### Menu_ChoosePakActionOption

```c
s32 Menu_ChoosePakActionOption(void);
```

Handles a choice on the pak action screen.

Behavior:

- Marks the event handled, turns the focused row into the next screen and starts the fade out.

Returns: zero.

### Menu_CancelPakActionMenu

```c
s32 Menu_CancelPakActionMenu(void);
```

Cancels the pak action choice screen.

Behavior:

- Marks the event handled, sets no next screen and starts the fade out.

Returns: zero.

### Menu_DispatchPakActionEvent

```c
s32 Menu_DispatchPakActionEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree);
```

Routes an event to the pak action screen handlers.

Behavior:

- Looks for a handler that matches the actor and event kind, and passes the event to the first match.

Parameters:

- `menuActor`: actor that received the event.
- `eventKind`: event kind.
- `eventDataOne`: first event value.
- `eventDataTwo`: second event value.
- `eventDataThree`: third event value.

Returns: the result of the handler that took the event, or zero.

### Menu_GetFadeMeterDone

```c
s32 Menu_GetFadeMeterDone(struct Meter *record);
```

Tells whether a fade meter has finished.

Behavior:

- Reads the flag only.

Parameters:

- `record`: fade meter.

Returns: the done flag.

### Menu_SetFadeMeterDirection

```c
void Menu_SetFadeMeterDirection(struct Meter *timer, s32 mode);
```

Sets the direction of a fade meter.

Behavior:

- Changes nothing when the direction is already set. Otherwise it restarts the meter at full for a fall or empty for a rise and clears the done flag.

Parameters:

- `timer`: fade meter.
- `mode`: nonzero for falling, zero for rising.

### Menu_AdvanceFadeMeter

```c
s32 Menu_AdvanceFadeMeter(struct Meter *meter, s32 step);
```

Advances a fade meter by one step.

Behavior:

- Moves the amount between 0 and 1000 in its direction, updates the bar widget and marks the meter done at the end.

Parameters:

- `meter`: fade meter.
- `step`: amount to move.

Returns: the done flag.

### Menu_InitializeFadeMeter

```c
void Menu_InitializeFadeMeter(struct FadeMeterRecord *record, s32 value);
```

Prepares a fade meter record.

Behavior:

- Clears the reset state, stores the value, marks the record initialized and turns off the controller state.

Parameters:

- `record`: meter record.
- `value`: starting value.

---

## Related

- Uses: [archivedata](../../Include/Frontend/archivedata.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md)
- Used By: none
- Related Blobs: none
