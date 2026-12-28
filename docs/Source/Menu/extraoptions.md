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

Commits the four extra option toggle buttons of the open extra options screen to the game settings.

Behavior:

- For buttons 0 to 3 in order, clears the matching bit of g_gameSettings.flags when the button's list selection is 0 and sets it otherwise. The bits are 0x08000000, 0x10000000, 0x8 and 0x20000000.

Note: g_extraOptionsScreen MUST be allocated and its four buttons created.

### Menu_RefreshExtraOptionLocks

```c
void Menu_RefreshExtraOptionLocks(void);
```

Locks or unlocks the four extra option buttons according to the achievements earned across the profiles in use.

Behavior:

- Sums Achieve_CountEarnedAchievements over every profile 0 to 3 whose g_profileSlotIndices entry is not negative, or uses 40 when the screen's full field is 1. Sets widget flag 0x100 on the four option widgets, then clears it for buttons 0, 1, 2 and 3 when the total is at least 6, 10, 12 and 14 respectively.

Note: g_extraOptionsScreen MUST be allocated and its window MUST contain the four option widgets.

### Menu_OpenOptionsKeypad

```c
void Menu_OpenOptionsKeypad(void);
```

Starts the scrolling credits of the extra options screen (named a keypad in this code) from the beginning.

Behavior:

- Shows the screen's scroller widget and hides the option panel widget. Sets the scroll countdown to 1, the leading row count to 8, the credits line index to 0 and the panel-open flag to 0. Sets alpha 150 and a null text on the ten row widgets, then fills the first rows with Menu_AdvanceTextRows.

Note: The row widgets are resource ids 952 to 961 (946 to 955 on DE, 956 to 965 on EU-X).

### Menu_AdvanceTextRows

```c
void Menu_AdvanceTextRows(void);
```

Feeds the next credits lines into the ten row widgets of the scroller and ends the credits once the line table runs out.

Behavior:

- Starting at the row given by the screen's length field, assigns successive credits lines (from the current line index, stopping at the null terminator, after which rows get null) to the remaining rows up to row 9. If the line at the current index is not null and length is 0, advances the index by one. If it is null, hides the scroller, shows the option panel widget and sets the panel-open flag to 1. Finally decrements length when it is positive.

Invariants:

- length MUST be between 0 and 9.

Note: The line table is g_creditsLocalizedLines[g_languageIndex] on EU and EU-X and entry 0 of it elsewhere.

### Menu_OpenRuleToggleScreen

```c
s32 Menu_OpenRuleToggleScreen(void *window);
```

Builds the extra options screen: its state, the four option toggles seeded from the game flags, and the lock state.

Behavior:

- Allocates 60 bytes into g_extraOptionsScreen (not freed here), sets the height of one title widget, creates the title fade widget, wraps two plain buttons, creates four two-entry list buttons selected from flag bits 0x08000000, 0x10000000, 0x8 and 0x20000000 of g_gameSettings, creates a flicker widget, marks the option panel open and calls Menu_RefreshExtraOptionLocks.

Parameters:

- `window`: Root widget of the screen; it MUST contain the screen's widgets.

Returns: Always 0.

Note: EU and EU-X take the two list labels from the settings language; other builds use entry 0.

### Menu_ShowExtraOptionsPanel

```c
void Menu_ShowExtraOptionsPanel(void);
```

Leaves the credits scroller and returns to the option panel.

Behavior:

- Hides the scroller widget, shows the option panel widget (939, DE 933, EU-X 943) and sets the panel-open flag to 1.

### Menu_ScrollOptionsKeypad

```c
void Menu_ScrollOptionsKeypad(void);
```

Scrolls the credits of the extra options screen by one step.

Behavior:

- Decrements the scroll countdown; when it reaches 0 or less, moves the scroller widget up one unit and resets the countdown to 1. Once the widget's y plus the height of the first row widget is negative, sets y to 2 and calls Menu_AdvanceTextRows.

### Menu_DestroyExtraOptionsMenu

```c
s32 Menu_DestroyExtraOptionsMenu(void);
```

Releases the extra options screen state.

Behavior:

- Frees g_extraOptionsScreen and sets it to null.

Returns: Always 0.

### Menu_UpdateExtraOptionsMenu

```c
s32 Menu_UpdateExtraOptionsMenu(void);
```

Per-frame handler of the extra options screen: scrolls the credits, checks the unlock button combination and leaves the screen after the fade.

Behavior:

- In transition mode 3, scrolls the credits while the option panel is closed; otherwise, when g_combinedControllerProfile.buttons equals exactly 0x433, sets the screen's full field to 1 (unlocking all options) and refreshes the locks. In mode 4, marks the event handled and switches to screen 3. Other modes do nothing.

Returns: Always 0.

### Menu_HandleEuxExtraOptionsChoice

```c
s32 Menu_HandleEuxExtraOptionsChoice(void);
```

Confirm-button handler of the extra options screen on EU-X.

Behavior:

- Marks the event handled. While the credits are showing, returns to the option panel. Otherwise, focused element 954 starts the fade out (transition mode 2) and commits the option flags, element 946 starts the credits, and other elements do nothing.

Returns: Always 0.

### Menu_HandleGermanExtraOptionsChoice

```c
s32 Menu_HandleGermanExtraOptionsChoice(void);
```

Confirm-button handler of the extra options screen on DE.

Behavior:

- Does nothing, leaving the event unhandled, unless the transition mode is 3. Then marks the event handled. While the credits are showing, returns to the option panel. Otherwise, focused element 934 starts the fade out (transition mode 2) and commits the option flags, element 944 starts the credits, and other elements do nothing.

Returns: Always 0.

### Menu_HandleExtraOptionsChoice

```c
s32 Menu_HandleExtraOptionsChoice(void);
```

Confirm-button handler of the extra options screen on the US and EU builds.

Behavior:

- Marks the event handled. While the credits are showing, returns to the option panel. Otherwise, focused element 940 starts the fade out (transition mode 2) and commits the option flags, element 950 starts the credits, and other elements do nothing.

Returns: Always 0.

### Menu_ConfirmExtraOptions

```c
s32 Menu_ConfirmExtraOptions(void);
```

Back-button handler of the extra options screen: closes the credits, or saves the options and leaves.

Behavior:

- Marks the event handled. When the panel-open flag (read through the open field) is 0, returns to the option panel. Otherwise starts the fade out (transition mode 2) and commits the option flags.

Returns: Always 0.

### Menu_DispatchExtraOptionsEvent

```c
s32 Menu_DispatchExtraOptionsEvent(void *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

Routes a widget event to the extra options screen's handler table.

Behavior:

- Calls the first table row whose event code equals event and whose actor kind equals the widget's resource id or the wildcard 30000, passing all five arguments.

Parameters:

- `object`: Widget that received the event; its resource id is the actor kind matched against the table.
- `event`: Event code.
- `eventData`: First handler argument, passed through.
- `eventValue`: Second handler argument, passed through.
- `eventContext`: Third handler argument, passed through.

Returns: The first matching handler's result, or 0 when none matches or the table is empty.

---

## Related

- Uses: [Include/Achieve/achieve](../../Include/Achieve/achieve.md), [numberpadscreen](../../Include/Common/numberpadscreen.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md), [scroll](../../Include/Menu/scroll.md), [teammenu](../../Include/Menu/teammenu.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
