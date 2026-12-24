<!-- cakeunbake:generated, do not edit by hand -->

[Prev](paktext.md) | [Up](../../Home.md) | [Next](sessionoptions.md)

# player

Source: `Source/Menu/player.c`

## Data

None.

## Functions

### Player_InitPlayerSettingsScreen

```c
s32 Player_InitPlayerSettingsScreen(s32 root);
```

Builds the player settings screen and loads player 0's settings into it.

Behavior:

- Allocates 100 bytes into g_playerSettingsScreen (not freed here), creates the fade, flicker, two plain buttons, three list buttons and two 248 step sliders, sets the current player to 0 and the next screen to -1, keeps the player number label widget, and calls Player_SelectPlayerSettingsEntry(0).

Parameters:

- `root`: Root widget of the screen; it MUST contain the screen's widgets.

Returns: Always 0.

### Player_SelectPlayerSettingsEntry

```c
void Player_SelectPlayerSettingsEntry(s32 entryIndex);
```

Loads one player's saved settings into the controls of the player settings screen.

Behavior:

- Writes entryIndex to that player's slot field in g_gameSettings.playerSettings, then sets the three list buttons and two sliders of g_playerSettingsScreen from the profile's saved values.

Parameters:

- `entryIndex`: Player index 0 to 3; not checked.

### Player_StorePlayerSettingsEntry

```c
void Player_StorePlayerSettingsEntry(s32 entryIndex);
```

Saves the controls of the player settings screen for one player.

Behavior:

- Copies the three list selections and two slider positions of g_playerSettingsScreen into the profile's saved settings and into bytes 121, 122, 123, 125 and 130 of g_playerSettings[entryIndex].

Parameters:

- `entryIndex`: Player index 0 to 3; not checked.

### Player_OpenAlternatePlayerSettingsScreen

```c
s32 Player_OpenAlternatePlayerSettingsScreen(void *window);
```

Builds the alternate player settings screen on EU and EU-X and loads player 0's settings into it.

Behavior:

- Allocates 80 bytes into g_alternatePlayerSettingsScreen (not freed here), creates two plain buttons, three list buttons and two 255 step sliders, keeps the player number label widget, sets the current player to 0 and calls Player_SelectAlternatePlayerSettingsEntry(0).

Parameters:

- `window`: Root widget of the screen; it MUST contain the screen's widgets.

Returns: Always 0.

### Player_SelectAlternatePlayerSettingsEntry

```c
void Player_SelectAlternatePlayerSettingsEntry(s32 entryIndex);
```

Loads one player's saved settings into the controls of the alternate player settings screen.

Behavior:

- Writes entryIndex to that player's slot field in g_gameSettings.playerSettings, then sets the three list buttons and two sliders of g_alternatePlayerSettingsScreen from the profile's saved values.

Parameters:

- `entryIndex`: Player index 0 to 3; not checked.

### Player_StoreAlternatePlayerSettingsEntry

```c
void Player_StoreAlternatePlayerSettingsEntry(s32 entryIndex);
```

Saves the controls of the alternate player settings screen for one player.

Behavior:

- Copies the three list selections and two slider positions of g_alternatePlayerSettingsScreen into the profile's saved settings and into bytes 121, 122, 123, 125 and 130 of g_playerSettings[entryIndex].

Parameters:

- `entryIndex`: Player index 0 to 3; not checked.

### Player_FreePlayerSettingsScreen

```c
s32 Player_FreePlayerSettingsScreen(void);
```

Releases the player settings screen state.

Behavior:

- Frees g_playerSettingsScreen and sets it to null.

Returns: Always 0.

### Player_EmptySettingsEntryHook

```c
s32 Player_EmptySettingsEntryHook(void);
```

Stub handler of the player settings screen that does nothing.

Behavior:

- Has no side effects.

Returns: Always 0.

### Player_UpdatePlayerSettingsExit

```c
s32 Player_UpdatePlayerSettingsExit(void);
```

Per-frame handler that leaves the player settings screen once its fade out ends.

Behavior:

- In transition mode 4, marks the event handled and switches to the stored next screen, or returns to the previous screen when it is -1. Other modes do nothing.

Returns: Always 0.

### Player_EmptySettingsConfirmHook

```c
s32 Player_EmptySettingsConfirmHook(void);
```

Stub handler of the player settings screen that does nothing.

Behavior:

- Has no side effects.

Returns: Always 0.

### Player_ConfirmPlayerSettingsEntry

```c
s32 Player_ConfirmPlayerSettingsEntry(void);
```

Confirm-button handler of the player settings screen.

Behavior:

- Marks the event handled. Only when element 96 (DE 94, EU-X 100) is focused, saves the current player's settings, sets the next screen to -1 and starts the fade out (transition mode 2).

Returns: Always 0.

### Player_CancelPlayerSettingsEntry

```c
s32 Player_CancelPlayerSettingsEntry(void);
```

Back-button handler of the player settings screen.

Behavior:

- Marks the event handled, sets the next screen to -1 and starts the fade out (transition mode 2).

Returns: Always 0.

Note: The shown player's controls are not saved; players stepped away from earlier keep what was saved then.

### Player_SelectNextPlayerSettingsEntry

```c
s32 Player_SelectNextPlayerSettingsEntry(s32 element, s32 eventId, s32 eventPayload, s32 buttonState);
```

Saves the shown player's settings and switches the player settings screen to the next player.

Behavior:

- Marks the event handled. On a press, calls Player_StorePlayerSettingsEntry for the current player, moves the index by one with wrap-around over 0 to 3, calls Player_SelectPlayerSettingsEntry, and formats the player number (index + 1) into the screen's text buffer shown by its label, then plays sound 3713.

Parameters:

- `element`: Not used.
- `eventId`: Not used.
- `eventPayload`: Not used.
- `buttonState`: The step happens only when this is 1.

Returns: Always 0.

### Player_SelectPreviousPlayerSettingsEntry

```c
s32 Player_SelectPreviousPlayerSettingsEntry(s32 element, s32 eventId, s32 eventPayload, s32 buttonState);
```

Saves the shown player's settings and switches the player settings screen to the previous player.

Behavior:

- Marks the event handled. On a press, calls Player_StorePlayerSettingsEntry for the current player, moves the index by one with wrap-around over 0 to 3, calls Player_SelectPlayerSettingsEntry, and formats the player number (index + 1) into the screen's text buffer shown by its label, then plays sound 3713.

Parameters:

- `element`: Not used.
- `eventId`: Not used.
- `eventPayload`: Not used.
- `buttonState`: The step happens only when this is 1.

Returns: Always 0.

### Player_DispatchPlayerSettingsEvent

```c
s32 Player_DispatchPlayerSettingsEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
```

Routes a widget event to the player settings screen handler table.

Behavior:

- Calls the first table row whose event equals eventId and whose actor kind equals the widget's resource id or the wildcard 30000, passing all five arguments.

Parameters:

- `eventTarget`: Widget that received the event; its resource id is the actor kind.
- `eventId`: Event code.
- `eventCode`: First handler argument, passed through.
- `eventValue`: Second handler argument, passed through.
- `repeatCount`: Third handler argument, passed through.

Returns: The first matching handler's result, or 0 when none matches or the table is empty.

### Player_BuildItemLabelList

```c
s32 Player_BuildItemLabelList(void *parent);
```

Builds the alternate player settings screen on US and DE and loads player 0's settings into it.

Behavior:

- Allocates 80 bytes into g_alternatePlayerSettingsScreen (not freed here), creates two plain buttons, three list buttons and two 255 step sliders, keeps the player number label widget, sets the current player to 0 and calls Player_SelectAlternatePlayerSettingsEntry(0).

Parameters:

- `parent`: Root widget of the screen; it MUST contain the screen's widgets.

Returns: Always 0.

### Player_FreeAlternatePlayerSettingsScreen

```c
s32 Player_FreeAlternatePlayerSettingsScreen(void);
```

Releases the alternate player settings screen state.

Behavior:

- Frees g_alternatePlayerSettingsScreen and sets it to null.

Returns: Always 0.

### Player_EmptyAlternateSettingsEntryHook

```c
s32 Player_EmptyAlternateSettingsEntryHook(void);
```

Stub handler of the alternate settings screen that does nothing.

Behavior:

- Has no side effects.

Returns: Always 0.

### Player_EmptyAlternateSettingsExitHook

```c
s32 Player_EmptyAlternateSettingsExitHook(void);
```

Stub handler of the alternate settings screen that does nothing.

Behavior:

- Has no side effects.

Returns: Always 0.

### Player_ConfirmAlternatePlayerSettingsEntry

```c
s32 Player_ConfirmAlternatePlayerSettingsEntry(void);
```

Confirm-button handler of the alternate player settings screen.

Behavior:

- Marks the event handled. Only when element 456 (DE 452, EU-X 460) is focused, saves the current player's settings, posts the menu reply -1 if the previous screen is 22 and 11 otherwise, and returns to that screen.

Returns: Always 0.

### Player_CancelAlternatePlayerSettingsEntry

```c
s32 Player_CancelAlternatePlayerSettingsEntry(void);
```

Back-button handler of the alternate player settings screen.

Behavior:

- Marks the event handled, posts the menu reply -1 if the previous screen is 22 and 11 otherwise, and returns to that screen.

Returns: Always 0.

Note: The shown player's controls are not saved.

### Player_SelectNextAlternatePlayerSettingsEntry

```c
s32 Player_SelectNextAlternatePlayerSettingsEntry(s32 element, s32 eventId, s32 eventPayload, s32 selectionPressed);
```

Saves the shown player's settings and switches the alternate settings screen to the next player.

Behavior:

- Marks the event handled. On a press, calls Player_StoreAlternatePlayerSettingsEntry for the current player, moves the index by one with wrap-around over 0 to 3, calls Player_SelectAlternatePlayerSettingsEntry, and formats the player number (index + 1) into the screen's text buffer shown by its label.

Parameters:

- `element`: Not used.
- `eventId`: Not used.
- `eventPayload`: Not used.
- `selectionPressed`: The step happens only when this is 1.

Returns: Always 0.

### Player_SelectPreviousAlternatePlayerSettingsEntry

```c
s32 Player_SelectPreviousAlternatePlayerSettingsEntry(s32 element, s32 eventId, s32 eventPayload, s32 selectionPressed);
```

Saves the shown player's settings and switches the alternate settings screen to the previous player.

Behavior:

- Marks the event handled. On a press, calls Player_StoreAlternatePlayerSettingsEntry for the current player, moves the index by one with wrap-around over 0 to 3, calls Player_SelectAlternatePlayerSettingsEntry, and formats the player number (index + 1) into the screen's text buffer shown by its label.

Parameters:

- `element`: Not used.
- `eventId`: Not used.
- `eventPayload`: Not used.
- `selectionPressed`: The step happens only when this is 1.

Returns: Always 0.

### Player_DispatchAlternatePlayerSettingsEvent

```c
s32 Player_DispatchAlternatePlayerSettingsEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Routes a widget event to the alternate settings screen handler table.

Behavior:

- Calls the first table row whose event equals eventId and whose actor kind equals the widget's resource id or the wildcard 30000, passing all five arguments.

Parameters:

- `eventObject`: Widget that received the event; its resource id is the actor kind.
- `eventId`: Event code.
- `eventPayload`: First handler argument, passed through.
- `eventValue`: Second handler argument, passed through.
- `eventExtra`: Third handler argument, passed through.

Returns: The first matching handler's result, or 0 when none matches or the table is empty.

---

## Related

- Uses: [player_join_requests](../../Include/Common/player_join_requests.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md), [scroll](../../Include/Menu/scroll.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
