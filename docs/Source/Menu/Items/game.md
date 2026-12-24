<!-- cakeunbake:generated, do not edit by hand -->

[Prev](character.md) | [Up](../../../Home.md) | [Next](language.md)

# game

Source: `Source/Menu/Items/game.c`

## Data

None.

## Functions

### Items_CopyDefaultLocalizedPlayerName

```c
void Items_CopyDefaultLocalizedPlayerName(Shared_PlayerSettingsRecord *record);
```

Pointer hazard: g_gameSettings.language is not range checked before indexing the tables.

Gives a player settings record the default name of its controller slot in the selected language (EU builds).

Behavior:

- Copies eight bytes into record->name from a table indexed by g_gameSettings.language: slot 1 uses g_playerNamePrefixByLanguage, 2 g_localizedPlayerNameSuffixes, 3 g_playerNameSuffixByLanguage, and 0 or any value outside 1 to 7 g_playerPartnerSuffixByLanguage. Slots 4 to 7 keep their name.

Parameters:

- `record`: Record to rename. MUST be valid; its slot byte is read as signed.

### Items_ResetGameOptions

```c
void Items_ResetGameOptions(COptions *options);
```

Restores the whole game options record to its factory values.

Behavior:

- Sets stereo, volumes (music 128, sfx 250, speech 255), opacity 128, gamma 0, difficulty 16, cheatFlags 0x04000000, cheatEnabledFlags all ones, blood 0, debug, split preference and resolution 0, match limits 10, friendly fire and crosshairs on, speed scale 1.0, all ten multiplayer weapons on, training levels 0 with 3 laps, and all eight multiplayer and the single player options (active). Ends with a single player session of one player.

Parameters:

- `options`: Game settings record to reset. MUST be valid.

Note: This definition is the German build one.

### Items_ResetPlayerSettings

```c
void Items_ResetPlayerSettings(CPlayerOptions *player, s8 controller);
```

Restores one player's options to their defaults (out-of-line copy of PlayerOptions_Reset).

Behavior:

- Sets active 0, horizAnalog 134, vertAnalog 132, controlSide 0, controlType 0, lookSpring 1, autoAim 0, controller, and zeroes character, weaponSelect, handicap, characterSkin, isBoss and talsetPosse, then sets the default name.

Parameters:

- `player`: Options record to reset. MUST be valid.
- `controller`: Controller index stored in the record; it also selects the default name (0 to 3 have their own).

### Items_SetDefaultPlayerName

```c
void Items_SetDefaultPlayerName(u8 *recordBytes);
```

Gives a player settings record the default name of its controller slot (non-EU builds).

Behavior:

- Copies the eight bytes of g_defaultPlayerNames[slot] into the record name for slots 1 to 3, and g_defaultPlayerNames[0] for slot 0 or any value outside 1 to 7. Slots 4 to 7 keep their name.

Parameters:

- `recordBytes`: Shared_PlayerSettingsRecord to rename, passed as bytes. MUST be valid; its slot byte is read as signed.

### Items_ResetScreenModeFadeCooldown

```c
void Items_ResetScreenModeFadeCooldown(void);
```

Ends the screen mode cooldown so that the screen mode row can act again at once.

Behavior:

- Sets g_controllerPakProbeState, the cooldown timer of that row, to 0.

### Items_GetPlayerSettingsText

```c
char *Items_GetPlayerSettingsText(struct PlayerSettingsTextHolder *actor);
```

Returns the name text of the player whose options a menu row edits.

Behavior:

- Reads only.

Parameters:

- `actor`: Menu state holding the player pointer at offset 0x1C. MUST be valid; the player and its options MAY be null.

Returns: The text of the player's options record, or the text of g_playerPartnerNameFallback when there is no player or no record. Never null.

### Items_CycleSceneMask

```c
s32 Items_CycleSceneMask(void);
```

Steps the scene mask setting through the values 8, 16 and 32 from controller input.

Behavior:

- Reads g_combinedControllerProfile. Left steps g_gameSettings.sceneMask backwards, then right or the A button steps it forwards, both wrapping; if both occur in one call both steps apply. Any other mask value is left unchanged.

Returns: Always 0.

### Items_SelectSceneMaskText

```c
s32 Items_SelectSceneMaskText(SceneMaskLabelItem *item);
```

Refreshes the label and availability of the scene mask row.

Behavior:

- Sets row flag 0x01000000 when g_gameSession.mode is 8 and clears it otherwise (without it the cursor skips the row and it is drawn dimmed). Points item->table at g_sceneMaskLabelTables[0], [1] or [2] for a sceneMask of 8, 16 or 32; other values leave the table unchanged.

Parameters:

- `item`: Row to update. MUST be valid.

Returns: Always 0.

### Items_AdjustPlayerOptionControlType

```c
s32 Items_AdjustPlayerOptionControlType(void *first, struct PlayerSettingsTextHolder *holder);
```

Toggles the control type setting of the player that a menu row edits, from controller input.

Behavior:

- Left, right or A moves option7B between 0 and 1 with wrap. The record is the player's options, or g_playerPartnerNameFallback when there is no player or record.

Parameters:

- `first`: Menu entry; not used.
- `holder`: Menu state holding the player (offset 0x1C) and the controller input. MUST be valid.

Returns: Always 0.

### Items_SelectPlayerOptionControlTypeText

```c
s32 Items_SelectPlayerOptionControlTypeText(struct Field *field, struct PlayerSettingsTextHolder *holder);
```

Shows the current control type setting of the player that a menu row edits.

Behavior:

- Reads option7B from the player's options, or from g_playerPartnerNameFallback when there is no player or record, and shows g_playerOptionControlTypeExpertText for 0 or g_playerOptionControlTypeArcadeText for 1. Other values leave the text unchanged.

Parameters:

- `field`: Row whose text pointer is set. MUST be valid.
- `holder`: Menu state holding the player (offset 0x1C). MUST be valid.

Returns: Always 0.

### Items_AdjustPlayerOptionControlSide

```c
s32 Items_AdjustPlayerOptionControlSide(void *first, struct PlayerSettingsTextHolder *holder);
```

Toggles the control side setting of the player that a menu row edits, from controller input.

Behavior:

- Left, right or A moves option7C between 0 and 1 with wrap. The record is the player's options, or g_playerPartnerNameFallback when there is no player or record.

Parameters:

- `first`: Menu entry; not used.
- `holder`: Menu state holding the player (offset 0x1C) and the controller input. MUST be valid.

Returns: Always 0.

### Items_SelectPlayerOptionControlSideText

```c
s32 Items_SelectPlayerOptionControlSideText(struct MenuBuildEntry *field, struct PlayerSettingsTextHolder *holder);
```

Shows the current control side setting of the player that a menu row edits.

Behavior:

- Reads option7C from the player's options, or from g_playerPartnerNameFallback when there is no player or record, and shows g_playerOptionControlSideRightText for 0 or g_playerOptionControlSideLeftText for 1. Other values leave the text unchanged.

Parameters:

- `field`: Row whose text pointer is set. MUST be valid.
- `holder`: Menu state holding the player (offset 0x1C). MUST be valid.

Returns: Always 0.

### Items_AdjustPlayerOptionLookSpring

```c
s32 Items_AdjustPlayerOptionLookSpring(void *first, struct PlayerSettingsTextHolder *holder);
```

Toggles the look spring setting of the player that a menu row edits, from controller input.

Behavior:

- Left, right or A moves option7D between 0 and 1 with wrap. The record is the player's options, or g_playerPartnerNameFallback when there is no player or record.

Parameters:

- `first`: Menu entry; not used.
- `holder`: Menu state holding the player (offset 0x1C) and the controller input. MUST be valid.

Returns: Always 0.

### Items_SelectPlayerOptionLookSpringText

```c
s32 Items_SelectPlayerOptionLookSpringText(struct Field *field, struct PlayerSettingsTextHolder *holder);
```

Shows the current look spring setting of the player that a menu row edits.

Behavior:

- Reads option7D from the player's options, or from g_playerPartnerNameFallback when there is no player or record, and shows g_playerOptionLookSpringOffText for 0 or g_playerOptionLookSpringOnText for 1. Other values leave the text unchanged.

Parameters:

- `field`: Row whose text pointer is set. MUST be valid.
- `holder`: Menu state holding the player (offset 0x1C). MUST be valid.

Returns: Always 0.

### Items_AdjustPlayerOptionAutoAim

```c
s32 Items_AdjustPlayerOptionAutoAim(void *first, struct PlayerSettingsTextHolder *holder);
```

Toggles the auto aim setting of the player that a menu row edits, from controller input.

Behavior:

- Left, right or A moves option7E between 0 and 1 with wrap. The record is the player's options, or g_playerPartnerNameFallback when there is no player or record.

Parameters:

- `first`: Menu entry; not used.
- `holder`: Menu state holding the player (offset 0x1C) and the controller input. MUST be valid.

Returns: Always 0.

### Items_SelectPlayerOptionAutoAimText

```c
s32 Items_SelectPlayerOptionAutoAimText(struct Field *field, struct PlayerSettingsTextHolder *holder);
```

Shows the current auto aim setting of the player that a menu row edits.

Behavior:

- Reads option7E from the player's options, or from g_playerPartnerNameFallback when there is no player or record, and shows g_playerOptionAutoAimOffText for 0 or g_playerOptionAutoAimOnText for 1. Other values leave the text unchanged.

Parameters:

- `field`: Row whose text pointer is set. MUST be valid.
- `holder`: Menu state holding the player (offset 0x1C). MUST be valid.

Returns: Always 0.

### Items_AdjustBloodColor

```c
s32 Items_AdjustBloodColor(void *first, void *second);
```

Steps the blood color setting from controller input.

Behavior:

- Moves g_gameSettings.bloodMode through 0 (off), 1 (red) and 2 (green) with wrap: left steps down, right or A steps up.

Parameters:

- `first`: Menu entry; not used.
- `second`: Menu state that carries the controller input. MUST be valid.

Returns: Always 0.

### Items_SelectBloodColorText

```c
s32 Items_SelectBloodColorText(struct MenuBuildEntry *field);
```

Shows the label of the current blood color setting.

Behavior:

- Sets field->text to g_bloodColorOffText, g_bloodColorRedText or g_bloodColorGreenText for a bloodMode of 0, 1 or 2; other values leave it unchanged.

Parameters:

- `field`: Row whose text pointer is set. MUST be valid.

Returns: Always 0.

### Items_AdjustSplitScreenPreference

```c
s32 Items_AdjustSplitScreenPreference(void *first, void *second);
```

Toggles the two player split screen orientation from controller input.

Behavior:

- Left, right or A moves g_gameSettings.twoPlayerScreenPreference between 0 (horizontal) and 1 (vertical) with wrap.

Parameters:

- `first`: Menu entry; not used.
- `second`: Menu state that carries the controller input. MUST be valid.

Returns: Always 0.

### Items_SelectSplitScreenPreferenceText

```c
s32 Items_SelectSplitScreenPreferenceText(MenuBuildEntry *textRow);
```

Refreshes the label and availability of the split screen preference row.

Behavior:

- Clears row flag 0x01000000 (row skipped by the cursor and drawn dimmed) when the session is in mode 13 and g_gameSettings.local is 0, and sets it otherwise. Shows the horizontal label for preference 0 and the vertical label for 1.

Parameters:

- `textRow`: Row to update. MUST be valid.

Returns: Always 0.

### Items_FormatPackedGameOption

```c
s32 Items_FormatPackedGameOption(LayeredText *field);
```

Shows the packed game option as a label or as a number from 1 to 15 (EU builds).

Behavior:

- value = g_gameSettings.packedOptions >> 4. 0 shows g_packedGameOptionZeroText, 16 shows g_opacityOpaqueText, anything else selects g_packedGameOptionValueText and formats the number over the last two characters of its line for g_gameSettings.language.

Parameters:

- `field`: Layered text of the row. MUST be valid.

Returns: Always 0.

Note: The number is written into the shared label text in place.

### Items_AdjustPackedGameOption

```c
s32 Items_AdjustPackedGameOption(void *first, void *second);
```

Steps the 0 to 256 packed game option (packedOptions) from controller input and mirrors it into the byte that follows it.

Behavior:

- Moves g_gamePackedOptions.value by 16 within 0 to 256 without wrap, then stores min(value, 255) in g_gamePackedOptions.spriteMode (the byte after packedOptions, hudFade in g_gameSettings).

Parameters:

- `first`: Menu entry; not used.
- `second`: Menu state that carries the controller input. MUST be valid.

Returns: Always 0.

### Items_AdjustPlayerOptionStickHorizontal

```c
s32 Items_AdjustPlayerOptionStickHorizontal(void *first, struct PlayerSettingsTextHolder *holder);
```

Steps the horizontal stick sensitivity of the player that a menu row edits.

Behavior:

- Moves option79 by 8 within 8 to 248 without wrap, in the player's options or in g_playerPartnerNameFallback when there is no player or record.

Parameters:

- `first`: Menu entry; not used.
- `holder`: Menu state holding the player (offset 0x1C) and the controller input. MUST be valid.

Returns: Always 0.

### Items_FormatPlayerOptionStickHorizontalStep

```c
s32 Items_FormatPlayerOptionStickHorizontalStep(struct Field *field, struct PlayerSettingsTextHolder *holder);
```

Shows the horizontal stick sensitivity of a player as a signed step from the middle value 128.

Behavior:

- Computes step = (option79 - 128) / 8, truncated toward zero, from the player's options or g_playerPartnerNameFallback. Step 0 shows g_playerOptionStickHorizontalNormalText; otherwise the step text is selected and the number is formatted over the last four characters of its line (current language in EU builds).

Parameters:

- `field`: Row whose text is set. MUST be valid.
- `holder`: Menu state holding the player (offset 0x1C). MUST be valid.

Returns: Always 0.

Note: The formatted number is written into the shared label text in place. Values 121 to 135 all show the normal label.

### Items_AdjustPlayerOptionStickVertical

```c
s32 Items_AdjustPlayerOptionStickVertical(void *first, struct PlayerSettingsTextHolder *holder);
```

Steps the vertical stick sensitivity of the player that a menu row edits.

Behavior:

- Moves option7A by 8 within 8 to 248 without wrap, in the player's options or in g_playerPartnerNameFallback when there is no player or record.

Parameters:

- `first`: Menu entry; not used.
- `holder`: Menu state holding the player (offset 0x1C) and the controller input. MUST be valid.

Returns: Always 0.

### Items_FormatPlayerOptionStickVerticalStep

```c
s32 Items_FormatPlayerOptionStickVerticalStep(struct Field *field, struct PlayerSettingsTextHolder *holder);
```

Shows the vertical stick sensitivity of a player as a signed step from the middle value 128.

Behavior:

- Computes step = (option7A - 128) / 8, truncated toward zero, from the player's options or g_playerPartnerNameFallback. Step 0 shows g_playerOptionStickVerticalNormalText; otherwise the step text is selected and the number is formatted over the last four characters of its line (current language in EU builds).

Parameters:

- `field`: Row whose text is set. MUST be valid.
- `holder`: Menu state holding the player (offset 0x1C). MUST be valid.

Returns: Always 0.

Note: The formatted number is written into the shared label text in place. Values 121 to 135 all show the normal label.

### Items_SelectQuickWeaponSelectText

```c
s32 Items_SelectQuickWeaponSelectText(struct MenuBuildEntry *field, struct PlayerSettingsTextHolder *holder);
```

Pointer hazard: When there is a player, its options pointer is used without a null check.

Shows the weapon select style of the player that a menu row edits.

Behavior:

- Shows g_weaponSelectQuickText when flag82 is 1 and g_weaponSelectNormalText otherwise. Without a player, g_playerPartnerNameFallback is read.

Parameters:

- `field`: Row whose text pointer is set. MUST be valid.
- `holder`: Menu state holding the player (offset 0x1C). MUST be valid.

Returns: Always 0.

### Items_ToggleQuickWeaponSelect

```c
s32 Items_ToggleQuickWeaponSelect(void *entry, struct PlayerSettingsTextHolder *holder);
```

Pointer hazard: When there is a player, its options pointer is used without a null check.

Flips the quick weapon select setting of the player that a menu row edits.

Behavior:

- Sets flag82 to 0 if it is 1 and to 1 otherwise, in the player's options, or in g_playerPartnerNameFallback when there is no player.

Parameters:

- `entry`: Menu entry; not used.
- `holder`: Menu state holding the player (offset 0x1C). MUST be valid.

Returns: Always 0.

### Items_UpdateScreenModeMenuItem

```c
s32 Items_UpdateScreenModeMenuItem(struct MenuBuildEntry *record);
```

Per frame update of the screen mode row: runs its cooldown, sets availability and shows the current mode.

Behavior:

- Subtracts g_frameElapsedTime from g_controllerPakProbeState, clamping at 0. Sets row flag 0x01000000 when Defs_GetMemorySize is not 0x400000 and clears it on a 4 MB console. Sets the row resource to Frontend_GetScreenModePalette.

Parameters:

- `record`: Row to update. MUST be valid.

Returns: Always 0.

### Items_RequestScreenModeFade

```c
s32 Items_RequestScreenModeFade(void);
```

Starts the screen mode confirmation countdown when the screen mode row is activated and its cooldown has expired.

Behavior:

- Does nothing unless g_controllerPakProbeState is exactly 0. Otherwise calls Frontend_StartScreenModeFade, sets the cooldown to 18 and saves g_frontendCurrentVideoModeIndex in g_frontendSavedVideoModeIndex[0].

Returns: Always 0.

### Items_ResetGameOverTimer

```c
void Items_ResetGameOverTimer(MenuBuildState *menuContext);
```

Restarts the game over countdown (German build).

Behavior:

- Sets g_gameSettings.counters.m_GameOverTimer to 120.0 and clears flag 0x04000000 on entries[1].

Parameters:

- `menuContext`: Menu state. MUST have at least two entries.

---

## Related

- Uses: [game_session](../../../Include/Common/game_session.md), [pakqueuestate](../../../Include/Common/pakqueuestate.md), [game_and_player_options](../../../Include/Menu/Items/game_and_player_options.md), [built_menu](../../../Include/Menu/built_menu.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md)
- Used By: none
- Related Blobs: none
