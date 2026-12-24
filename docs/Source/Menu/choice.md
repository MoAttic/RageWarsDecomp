<!-- cakeunbake:generated, do not edit by hand -->

[Prev](character_unlocks.md) | [Up](../../Home.md) | [Next](course.md)

# choice

Source: `Source/Menu/choice.c`

## Data

### enum PakScreenPhase

```c
enum PakScreenPhase
```

Screen phases the pak action menu requests from the pak interface screen.

Behavior:

- A phase MUST be passed to PAKInterface_SetScreenPhase.

### enum PakActionRow

```c
enum PakActionRow
```

Rows of the pak action menu in the order of their focused element ids.

Behavior:

- Each build MUST list the rows in its own screen order.

## Functions

### Menu_CreatePakActionMenu

```c
s32 Menu_CreatePakActionMenu(s32 root);
```

Builds the Controller Pak action menu: its state, fade, six buttons, scrolling text and label flicker.

Behavior:

- Allocates 20 bytes into g_pakActionMenuState (not freed here), activates controller handling, creates and enables the fade widget, wraps six row widgets as buttons, sets the scrolling widget to alpha 15, creates the flicker widget and sets a 3 frame scroll delay.

Parameters:

- `root`: Root widget of the screen; it MUST contain the menu's widgets.

Returns: Always 0.

Note: nextScreen is not initialised here; the choice and cancel handlers set it before starting the fade out.

### Menu_DestroyPakActionMenu

```c
s32 Menu_DestroyPakActionMenu(void);
```

Releases the Controller Pak action menu state.

Behavior:

- Frees g_pakActionMenuState and sets it to null.

Returns: Always 0.

### Menu_UpdatePakActionMenu

```c
s32 Menu_UpdatePakActionMenu(void);
```

Per-frame handler of the Pak action menu: suspends input while a selection message is up, scrolls the text and leaves after the fade.

Behavior:

- When g_selectionMessageStage is 2 or more, deactivates controller handling and does nothing else. Otherwise activates it. In transition mode 3, every third call moves the text widget up one unit and wraps it to the height of the fade widget's frame once it has left the top. In mode 4, marks the event handled and switches to nextScreen, or screen 3 when it is -1.

Returns: Always 0.

### Menu_ChoosePakActionOption

```c
s32 Menu_ChoosePakActionOption(void);
```

Confirm-button handler of the Pak action menu: requests the Pak screen phase of the focused row and leaves.

Behavior:

- Marks the event handled. For a focused element outside the six rows returns without more effect. The cancel row sets nextScreen to -1; each other row passes its phase to PAKInterface_SetScreenPhase and sets nextScreen to 19. Then starts the fade out (transition mode 2).

Returns: Always 0.

Note: Row ids start at 930 (DE 924, EU-X 934); EU-X orders the rows differently.

### Menu_CancelPakActionMenu

```c
s32 Menu_CancelPakActionMenu(void);
```

Back-button handler of the Pak action menu.

Behavior:

- Marks the event handled, sets nextScreen to -1 (screen 3) and starts the fade out (transition mode 2).

Returns: Always 0.

### Menu_DispatchPakActionEvent

```c
s32 Menu_DispatchPakActionEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree);
```

Routes a widget event to the Pak action menu's handler table.

Behavior:

- Calls the first table row whose event equals eventKind and whose actor kind equals the widget's resource id or the wildcard 30000, passing all five arguments.

Parameters:

- `menuActor`: Widget that received the event; its resource id is the actor kind.
- `eventKind`: Event code.
- `eventDataOne`: First handler argument, passed through.
- `eventDataTwo`: Second handler argument, passed through.
- `eventDataThree`: Third handler argument, passed through.

Returns: The first matching handler's result, or 0 when none matches or the table is empty.

### Menu_GetFadeMeterDone

```c
s32 Menu_GetFadeMeterDone(struct Meter *record);
```

Reports whether a fade meter has reached its end.

Behavior:

- Reads the meter without changing it.

Parameters:

- `record`: Meter to read; MUST NOT be null.

Returns: The meter's done field: 1 once finished, 0 while running.

### Menu_SetFadeMeterDirection

```c
void Menu_SetFadeMeterDirection(struct Meter *timer, s32 mode);
```

Changes a fade meter's direction and restarts it from the matching end.

Behavior:

- Does nothing when mode equals the current falling field, even if the meter is done. Otherwise stores mode, sets amount to 0 (mode 0) or 1000 and clears done. The bar widget is not touched.

Parameters:

- `timer`: Meter to change; MUST NOT be null.
- `mode`: 0 to fade the value up from 0, nonzero to fade it down from 1000.

### Menu_AdvanceFadeMeter

```c
s32 Menu_AdvanceFadeMeter(struct Meter *meter, s32 step);
```

Steps a fade meter and writes the matching 0 to 255 level to its bar widget.

Behavior:

- Does nothing once done. While amount is short of its end, writes amount scaled by the fade constant to the bar's value and then moves amount by step. On the first call that finds amount at or past the end, writes 255 (rising) or 0 (falling), sets done, activates controller handling and still moves amount.

Parameters:

- `meter`: Meter to advance; meter and its bar MUST NOT be null.
- `step`: Amount added when rising or subtracted when falling, on a 0 to 1000 scale; SHOULD be positive.

Returns: The meter's done field: 1 once finished, 0 otherwise.

### Menu_InitializeFadeMeter

```c
void Menu_InitializeFadeMeter(struct FadeMeterRecord *record, s32 value);
```

Resets a fade meter, attaches its bar and suspends controller handling.

Behavior:

- Zeroes the first three words (amount, done and direction in the meter layout), stores value, sets the word at 0x10 to 1 and deactivates controller handling.

Parameters:

- `record`: Meter storage viewed as FadeMeterRecord; MUST NOT be null.
- `value`: Word stored at offset 0x0C, the slot the fade meter layout uses for its bar widget.

---

## Related

- Uses: [archivedata](../../Include/Frontend/archivedata.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md)
- Used By: none
- Related Blobs: none
