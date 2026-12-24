<!-- cakeunbake:generated, do not edit by hand -->

[Prev](character.md) | [Up](../../../Home.md) | [Next](language.md)

# game

Source: `Source/Menu/Items/game.c`

## Data

### struct OptionRowEu

```c
struct OptionRowEu
```

No docblock yet.

## Functions

### Items_CopyDefaultLocalizedPlayerName

```c
void Items_CopyDefaultLocalizedPlayerName(Shared_PlayerSettingsRecord *record);
```

Gives a player record the default name of its slot in the selected language.

Behavior:

- Fills the eight byte name from the language table of the record's slot. Slots 4 to 7 keep their name.

Parameters:

- `record`: player settings record.

### Items_ResetGameOptions

```c
void Items_ResetGameOptions(COptions *options);
```

Restores the game options to their factory values.

Behavior:

- Sets sound levels, opacity, cheat flags, match limits, the multiplayer weapon set and every player's options back to their defaults.

Parameters:

- `options`: options record to reset.

### Items_ResetPlayerSettings

```c
void Items_ResetPlayerSettings(CPlayerOptions *player, s8 controller);
```

Restores one player's options to their defaults.

Behavior:

- Gives the player the same defaults as a fresh start, tied to the controller.

Parameters:

- `player`: options of the player.
- `controller`: controller number of the player.

### Items_SetDefaultPlayerName

```c
void Items_SetDefaultPlayerName(u8 *recordBytes);
```

Gives a player record the default name of its slot.

Behavior:

- Copies one of four preset eight byte names by slot. Slots 4 to 7 keep their name and unknown slots use the first preset.

Parameters:

- `recordBytes`: player settings record.

### Items_ResetScreenModeFadeCooldown

```c
void Items_ResetScreenModeFadeCooldown(void);
```

Clears the screen mode fade cooldown.

Behavior:

- Lets the screen mode row start a fade again at once.

### Items_GetPlayerSettingsText

```c
char *Items_GetPlayerSettingsText(struct PlayerSettingsTextHolder *actor);
```

Returns the name text of the player that a menu row edits.

Behavior:

- Never returns null, so a row without a player shows the fallback name.

Parameters:

- `actor`: row holder.

Returns: the player's name, or the fallback name when the row has no player.

### Items_CycleSceneMask

```c
s32 Items_CycleSceneMask(void);
```

Cycles the scene mask setting with the d-pad.

Behavior:

- Moves between the values 8, 16 and 32. Left steps back, and right or the A button steps forward, wrapping at both ends.

Returns: zero.

### Items_SelectSceneMaskText

```c
s32 Items_SelectSceneMaskText(SceneMaskLabelItem *item);
```

Refreshes the scene mask row of the options menu.

Behavior:

- Makes the row selectable only in session mode 8 and shows the label table of the current mask value.

Parameters:

- `item`: row to refresh.

Returns: zero.

### Items_AdjustPlayerOptionControlType

```c
s32 Items_AdjustPlayerOptionControlType(void *first, struct PlayerSettingsTextHolder *holder);
```

Steps the control type of the player that a row edits.

Behavior:

- Toggles between the expert and arcade control types, and edits the fallback settings when the row has no player.

Parameters:

- `first`: menu entry, not used.
- `holder`: row holder.

Returns: zero.

### Items_SelectPlayerOptionControlTypeText

```c
s32 Items_SelectPlayerOptionControlTypeText(struct Field *field, struct PlayerSettingsTextHolder *holder);
```

Shows the control type label of the player that a row edits.

Behavior:

- Sets the field to the expert or arcade label that matches the player's control type.

Parameters:

- `field`: text field to fill.
- `holder`: row holder.

Returns: zero.

### Items_AdjustPlayerOptionControlSide

```c
s32 Items_AdjustPlayerOptionControlSide(void *first, struct PlayerSettingsTextHolder *holder);
```

Steps the control side of the player that a row edits.

Behavior:

- Toggles between the left and right control side, and edits the fallback settings when the row has no player.

Parameters:

- `first`: menu entry, not used.
- `holder`: row holder.

Returns: zero.

### Items_SelectPlayerOptionControlSideText

```c
s32 Items_SelectPlayerOptionControlSideText(struct MenuBuildEntry *field, struct PlayerSettingsTextHolder *holder);
```

Shows the control side label of the player that a row edits.

Behavior:

- Sets the field to the left or right label that matches the player's control side.

Parameters:

- `field`: text field to fill.
- `holder`: row holder.

Returns: zero.

### Items_AdjustPlayerOptionLookSpring

```c
s32 Items_AdjustPlayerOptionLookSpring(void *first, struct PlayerSettingsTextHolder *holder);
```

Steps the look spring setting of the player that a row edits.

Behavior:

- Toggles look spring on or off, and edits the fallback settings when the row has no player.

Parameters:

- `first`: menu entry, not used.
- `holder`: row holder.

Returns: zero.

### Items_SelectPlayerOptionLookSpringText

```c
s32 Items_SelectPlayerOptionLookSpringText(struct Field *field, struct PlayerSettingsTextHolder *holder);
```

Shows the look spring label of the player that a row edits.

Behavior:

- Sets the field to the on or off label that matches the player's look spring setting.

Parameters:

- `field`: text field to fill.
- `holder`: row holder.

Returns: zero.

### Items_AdjustPlayerOptionAutoAim

```c
s32 Items_AdjustPlayerOptionAutoAim(void *first, struct PlayerSettingsTextHolder *holder);
```

Steps the auto aim setting of the player that a row edits.

Behavior:

- Toggles auto aim on or off, and edits the fallback settings when the row has no player.

Parameters:

- `first`: menu entry, not used.
- `holder`: row holder.

Returns: zero.

### Items_SelectPlayerOptionAutoAimText

```c
s32 Items_SelectPlayerOptionAutoAimText(struct Field *field, struct PlayerSettingsTextHolder *holder);
```

Shows the auto aim label of the player that a row edits.

Behavior:

- Sets the field to the on or off label that matches the player's auto aim setting.

Parameters:

- `field`: text field to fill.
- `holder`: row holder.

Returns: zero.

### Items_AdjustBloodColor

```c
s32 Items_AdjustBloodColor(void *first, void *second);
```

Steps the blood color setting.

Behavior:

- Moves the blood mode through off, red and green.

Parameters:

- `first`: menu entry, not used.
- `second`: row that carries the step request.

Returns: zero.

### Items_SelectBloodColorText

```c
s32 Items_SelectBloodColorText(struct MenuBuildEntry *field);
```

Shows the blood color label.

Behavior:

- Sets the field to the off, red or green label of the current blood mode.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Items_AdjustSplitScreenPreference

```c
s32 Items_AdjustSplitScreenPreference(void *first, void *second);
```

Steps the two player split screen preference.

Behavior:

- Switches between the horizontal and vertical split.

Parameters:

- `first`: menu entry, not used.
- `second`: row that carries the step request.

Returns: zero.

### Items_SelectSplitScreenPreferenceText

```c
s32 Items_SelectSplitScreenPreferenceText(MenuBuildEntry *textRow);
```

Refreshes the split screen preference row.

Behavior:

- Hides the row in the one mode that cannot split and otherwise shows the horizontal or vertical label of the preference.

Parameters:

- `textRow`: row to refresh.

Returns: zero.

### Items_FormatPackedGameOption

```c
s32 Items_FormatPackedGameOption(LayeredText *field);
```

Shows the packed game option value as text, in the selected language.

Behavior:

- Shows a zero label, an opaque label for the maximum, or the number formatted into the end of the label text.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Items_AdjustPackedGameOption

```c
s32 Items_AdjustPackedGameOption(void *first, void *second);
```

Steps the packed game option value.

Behavior:

- Moves the value in steps of 16 within 0 to 256 without wrapping, and caps the stored sprite mode at 255.

Parameters:

- `first`: menu entry, not used.
- `second`: row that carries the step request.

Returns: zero.

### Items_AdjustPlayerOptionStickHorizontal

```c
s32 Items_AdjustPlayerOptionStickHorizontal(void *first, struct PlayerSettingsTextHolder *holder);
```

Steps the horizontal stick sensitivity of the player that a row edits.

Behavior:

- Moves the value in steps of 8 between 8 and 248 without wrapping.

Parameters:

- `first`: menu entry, not used.
- `holder`: row holder.

Returns: zero.

### Items_FormatPlayerOptionStickHorizontalStep

```c
s32 Items_FormatPlayerOptionStickHorizontalStep(struct Field *field, struct PlayerSettingsTextHolder *holder);
```

Shows the horizontal stick sensitivity of the player that a row edits.

Behavior:

- Formats the sensitivity as a step number into the field text.

Parameters:

- `field`: text field to fill.
- `holder`: row holder.

Returns: zero.

### Items_AdjustPlayerOptionStickVertical

```c
s32 Items_AdjustPlayerOptionStickVertical(void *first, struct PlayerSettingsTextHolder *holder);
```

Steps the vertical stick sensitivity of the player that a row edits.

Behavior:

- Moves the value in steps of 8 between 8 and 248 without wrapping.

Parameters:

- `first`: menu entry, not used.
- `holder`: row holder.

Returns: zero.

### Items_FormatPlayerOptionStickVerticalStep

```c
s32 Items_FormatPlayerOptionStickVerticalStep(struct Field *field, struct PlayerSettingsTextHolder *holder);
```

Shows the vertical stick sensitivity of the player that a row edits.

Behavior:

- Formats the sensitivity as a step number into the field text.

Parameters:

- `field`: text field to fill.
- `holder`: row holder.

Returns: zero.

### Items_SelectQuickWeaponSelectText

```c
s32 Items_SelectQuickWeaponSelectText(struct MenuBuildEntry *field, struct PlayerSettingsTextHolder *holder);
```

Shows the weapon select style label of a player.

Behavior:

- Sets the field to the quick or normal weapon select label that matches the player's setting.

Parameters:

- `field`: text field to fill.
- `holder`: row holder.

Returns: zero.

### Items_ToggleQuickWeaponSelect

```c
s32 Items_ToggleQuickWeaponSelect(void *entry, struct PlayerSettingsTextHolder *holder);
```

Flips the quick weapon select setting of a player.

Behavior:

- Switches between quick and normal weapon select.

Parameters:

- `entry`: menu entry, not used.
- `holder`: row holder.

Returns: zero.

### Items_UpdateScreenModeMenuItem

```c
s32 Items_UpdateScreenModeMenuItem(struct MenuBuildEntry *record);
```

Refreshes the screen mode row each frame.

Behavior:

- Counts the fade cooldown down to zero, makes the row selectable only when the console has expanded memory, and shows the palette of the current screen mode.

Parameters:

- `record`: row to refresh.

Returns: zero.

### Items_RequestScreenModeFade

```c
s32 Items_RequestScreenModeFade(void);
```

Starts a screen mode change with a fade.

Behavior:

- Does nothing while the cooldown runs. Otherwise it starts the fade, remembers the current video mode and starts the cooldown.

Returns: zero.

### Items_ResetGameOverTimer

```c
void Items_ResetGameOverTimer(MenuBuildState *menuContext);
```

Restarts the game over countdown.

Behavior:

- Sets the game over timer to 120 and clears the pending flag bit on the second menu entry.

Parameters:

- `menuContext`: menu state whose second entry is updated.

---

## Related

- Uses: [game_session](../../../Include/Common/game_session.md), [pakqueuestate](../../../Include/Common/pakqueuestate.md), [game_and_player_options](../../../Include/Menu/Items/game_and_player_options.md), [built_menu](../../../Include/Menu/built_menu.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md)
- Used By: none
- Related Blobs: none
