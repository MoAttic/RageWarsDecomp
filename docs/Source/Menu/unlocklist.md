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

Converts a US resource id of the unlock gated list screen to the id used by the build.

Behavior:

- Pure calculation with no side effects.

Parameters:

- `id`: Resource id as numbered in the US builds.

Returns: id + 4 on EU-X, id - 2 on DE, id unchanged otherwise.

### Menu_CreateUnlockGatedListScreen

```c
s32 Menu_CreateUnlockGatedListScreen(void *window);
```

Builds the list screen whose character selection row stays locked until profile 0 has its first level bit.

Behavior:

- Allocates 24 bytes into g_unlockGatedListScreen (not freed here) and creates its fade and flicker widgets. Sets widget flag 0x100 on row 314 when bit 0 of g_profileModePlayedLevels[0] is clear. Sets widget 312 to alpha 15 as the scrolling text, with a 3 frame scroll delay and no target screen (-1). Ids are the US ones; EU-X adds 4 and DE subtracts 2.

Parameters:

- `window`: Root widget of the screen; it MUST contain the screen's widgets.

Returns: Always 0.

### Menu_FreeScrollingChoiceScreen

```c
s32 Menu_FreeScrollingChoiceScreen(void);
```

Releases the unlock gated list screen state.

Behavior:

- Frees g_unlockGatedListScreen and sets it to null.

Returns: Always 0.

### Menu_WrapScrollingChoiceNodes

```c
s32 Menu_WrapScrollingChoiceNodes(void);
```

Turns the three choice rows of the list screen into buttons.

Behavior:

- Wraps widgets 315, 314 and 316 (DE 313, 312 and 314; EU-X 319, 318 and 320) of the current screen as button widgets, which allocates the wrappers.

Returns: Always 0.

### Menu_UpdateScrollingChoiceScreen

```c
s32 Menu_UpdateScrollingChoiceScreen(void);
```

Per-frame handler of the list screen: sets the initial focus, scrolls the text and switches screens after the fade.

Behavior:

- In transition mode 1, once per screen, focuses row 315 (DE 313, EU-X 319) if bit 0 of profile 0's first level flags is clear. In mode 3, every third call moves the text widget up one unit and, when it has fully left the top, sets its y to the height of the fade widget's frame. In mode 4, marks the event handled and switches to the target screen, or screen 3 when the target is -1.

Returns: Always 0.

### Menu_CancelScrollingChoiceScreen

```c
s32 Menu_CancelScrollingChoiceScreen(void);
```

Back-button handler of the list screen.

Behavior:

- Marks the event handled, sets the target to -1 (screen 3) and starts the fade out (transition mode 2).

Returns: Always 0.

### Menu_HandleScrollingChoice

```c
s32 Menu_HandleScrollingChoice(void);
```

Confirm-button handler of the list screen: picks the target screen from the focused row and leaves.

Behavior:

- Marks the event handled. Row 314 points g_activeProfileCharacterSelections at profile 0's selections and targets screen 10; row 315 targets screen 7, or 30 once bit 0 of g_profileModePlayedLevels[0] is set; row 316 sets -1. Any other element leaves the target unchanged. In every case starts the fade out (transition mode 2).

Returns: Always 0.

Note: Row ids are the US and EU ones; DE subtracts 2 and EU-X adds 4.

### Menu_DispatchSettingsColumnEvent

```c
s32 Menu_DispatchSettingsColumnEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Routes a widget event to the list screen's handler table on DE.

Behavior:

- Calls the first table row whose event equals eventId and whose actor kind equals the widget's resource id or the wildcard 30000, passing all five arguments.

Parameters:

- `eventObject`: Widget that received the event; its resource id is the actor kind.
- `eventId`: Event code.
- `eventPayload`: First handler argument, passed through.
- `eventValue`: Second handler argument, passed through.
- `eventExtra`: Third handler argument, passed through.

Returns: The first matching handler's result, or 0 when none matches or the table is empty.

### Menu_DispatchScrollingChoiceEvent

```c
s32 Menu_DispatchScrollingChoiceEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Routes a widget event to the list screen's handler table on the US and EU builds.

Behavior:

- Calls the first table row whose event equals eventId and whose actor kind equals the widget's resource id or the wildcard 30000, passing all five arguments.

Parameters:

- `eventObject`: Widget that received the event; its resource id is the actor kind.
- `eventId`: Event code.
- `eventPayload`: First handler argument, passed through.
- `eventValue`: Second handler argument, passed through.
- `eventExtra`: Third handler argument, passed through.

Returns: The first matching handler's result, or 0 when none matches or the table is empty.

### Menu_DispatchSettingsTableEvent

```c
s32 Menu_DispatchSettingsTableEvent(MenuWidget *pThis, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Routes a widget event to the list screen's handler table on EU-X.

Behavior:

- Walks the table up to the null handler and calls the first row whose event equals event and whose actor kind equals the widget's resource id or the wildcard 30000.

Parameters:

- `pThis`: Widget that received the event; its resource id is the actor kind.
- `event`: Event code.
- `eventPayload`: First handler argument, passed through.
- `eventValue`: Second handler argument, passed through.
- `eventExtra`: Third handler argument, passed through.

Returns: The first matching handler's result, or 0 when no row matches.

### Menu_CreateTitleButtonScreen

```c
s32 Menu_CreateTitleButtonScreen(void *list);
```

Builds the two-button title screen: its state, title fade, flicker and scrolling text.

Behavior:

- Allocates 20 bytes into g_titleButtonScreen (not freed here), creates the fade and flicker widgets, sets the scrolling widget to alpha 15 with a 3 frame scroll delay and no next screen (-1).

Parameters:

- `list`: Root widget of the screen; it MUST contain the screen's widgets.

Returns: Always 0.

Note: Widget ids start at 972 (DE 966, EU-X 976).

### Menu_FreeTitleButtonScreen

```c
s32 Menu_FreeTitleButtonScreen(void);
```

Releases the title button screen state.

Behavior:

- Frees g_titleButtonScreen and sets it to null.

Returns: Always 0.

### Menu_WrapTitleButtonScreenNodes

```c
s32 Menu_WrapTitleButtonScreenNodes(void);
```

Turns the two choice rows of the title button screen into buttons.

Behavior:

- Wraps widgets 976 and 977 of the current screen as button widgets, which allocates the wrappers.

Returns: Always 0.

### Menu_WrapSettingsNodePair

```c
s32 Menu_WrapSettingsNodePair(void);
```

Turns the two choice rows of the title button screen into buttons on DE.

Behavior:

- Wraps widgets 970 and 971 of the current screen as button widgets, which allocates the wrappers.

Returns: Always 0.

---

## Related

- Uses: [menuselectionmessage](../../Include/Common/menuselectionmessage.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [g_unlockgatedlistscreen](../../Include/Data/g_unlockgatedlistscreen.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md)
- Used By: none
- Related Blobs: none
