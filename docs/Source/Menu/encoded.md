<!-- cakeunbake:generated, do not edit by hand -->

[Prev](course.md) | [Up](../../Home.md) | [Next](extraoptions.md)

# encoded

Source: `Source/Menu/encoded.c`

## Data

None.

## Functions

### levelBit

```c
static inline s32 levelBit(s32 level);
```

Maps a level number to its bit in the unlocked level mask.

Behavior:

- Pure computation.

Parameters:

- `level`: level number 0 to 10.

Returns: 0x10000 shifted by the level, except that level 6 gives 0x800000 and level 7 gives 0x400000; other numbers give 0x10000.

### firstUnlocked_menuHandleunlockedlevelselection

```c
static inline s32 firstUnlocked_menuHandleunlockedlevelselection(void);
```

Finds the lowest numbered unlocked level.

Behavior:

- Reads g_gameSettings.unlockedLevels only.

Returns: the level 0 to 10, or -1 when none of them is unlocked.

### Encoded_UpdateLevelSelectionAvailability

```c
void Encoded_UpdateLevelSelectionAvailability(LevelSelectOwner *owner);
```

Selects the first unlocked level and enables or disables the level selection widget to match.

Behavior:

- Stores the level, or -1, in g_encodedSelectedLevelIndex. Sets entry 18 flag bits 0x01800000 when a level is unlocked and clears them when none is, and always clears them when g_gameSettings.local is set.

Parameters:

- `owner`: level select menu whose entry 18 flags are changed.

### Encoded_DrawTextEntryCursor

```c
void Encoded_DrawTextEntryCursor(void *menu, SetupScreenModel *item, void *third, MenuStyle *style);
```

Draws the code entry text with a blinking cursor bar at the insert position.

Behavior:

- While the blink timer is at most 6, draws a white bar one character wide at the cursor column and sets g_multiplayerItemRenderState to -1. Always draws the item text.

Parameters:

- `menu`: menu that owns the item.
- `item`: text item; initial.second.y gives the text x and initial.rotation.y the cursor row.
- `third`: passed unchanged to Menu_DrawLocalizedMenuItemText.
- `style`: menu style; supplies alpha and fade.

### Encoded_UpdateTextEntryCursor

```c
s32 Encoded_UpdateTextEntryCursor(void *entry, NameSpinnerMenu *menu);
```

Advances the cursor blink and moves the cursor with left and right input.

Behavior:

- Adds g_frameElapsedTime to the blink timer and subtracts the period g_encodedTextCursorTiming[1] once reached. While cursor row 2 is selected, left moves the cursor down to no less than 0 and right up to no more than the text length; a move restarts the blink.

Parameters:

- `entry`: not used.
- `menu`: menu whose cursor row and input are read.

Returns: always 0.

### Encoded_TextEntryReturnZero

```c
s32 Encoded_TextEntryReturnZero(void);
```

Code entry callback that does nothing.

Behavior:

- No side effects.

Returns: always 0.

### Encoded_InsertTextEntryCharacter

```c
s32 Encoded_InsertTextEntryCharacter(PakNoteTextEntry *textEntry);
```

Inserts the character of the pressed key at the cursor.

Behavior:

- Sets g_encodedCheatCharacterIndex to -1 and the blink timer to 0. Unless the text already holds 22 characters, shifts the tail right, stores the character, advances cursor and length and writes a NUL terminator.

Parameters:

- `textEntry`: key whose first text character is inserted; the EU and EU-X builds use the current language's string.

Returns: always 0.

### Encoded_DeletePreviousTextEntryCharacter

```c
s32 Encoded_DeletePreviousTextEntryCharacter(void);
```

Deletes the character before the cursor.

Behavior:

- Sets g_encodedCheatCharacterIndex to -1 and the blink timer to 0. Unless the text is empty or the cursor is at 0, shifts the buffer from the deleted position left and lowers cursor and length.

Returns: always 0.

### Encoded_CheckEncodedText

```c
s32 Encoded_CheckEncodedText(u8 *input);
```

Tests whether a stored code, obfuscated by XOR with the character index, matches the typed text.

Behavior:

- Reads both strings only.

Parameters:

- `input`: NUL terminated obfuscated code.

Returns: 1 when its length equals that of g_encodedCheatCode and every input[i] XOR i equals g_encodedCheatCode[i], otherwise 0.

### Encoded_SetTextEntryResultLabel

```c
s32 Encoded_SetTextEntryResultLabel(MenuBuildEntry *labelItem);
```

Points a label at the message for the last code entry result.

Behavior:

- Uses g_encodedCheatLabelTable[index] when g_encodedCheatCharacterIndex is below 12, otherwise (including -1, compared as unsigned) g_unlockedLevelResultLabel.

Parameters:

- `labelItem`: menu entry whose resource field receives the text pointer.

Returns: always 0.

### Encoded_FindUnlockedLevel

```c
s32 Encoded_FindUnlockedLevel(s32 index, s32 step, s32 mode);
```

Searches the level list cyclically for an unlocked level.

Behavior:

- Reads g_gameSettings.unlockedLevels only.

Parameters:

- `index`: level to start from; MUST be 0 to 10 when mode is nonzero.
- `step`: amount added per try, normally 1 or -1; passing either end wraps to the other end.
- `mode`: 0 steps before testing, so the start is skipped; nonzero tests the start first.

Returns: the first unlocked level found, or -1 after 11 tries.

Note: With nonzero mode an index outside 0 to 10 is tested against level 0's bit and can be returned unchanged.

### Level_GetSelectedResourceIdGerman

```c
s32 Level_GetSelectedResourceIdGerman(void);
```

Maps the selected level index to its number; compiled for every build except US revision 1.

Behavior:

- Reads g_encodedSelectedLevelIndex only.

Returns: 1000, 2000, 3000, 4000, 5000, 6000, 7401, 7501, 7601, 7602 or 8000 for indices 0 to 10, and 1000 for any other index.

### levelBit_encodedHandleunlockedlevelselection

```c
static inline s32 levelBit_encodedHandleunlockedlevelselection(s32 level);
```

Maps a level number to its bit in the unlocked level mask, a second copy of levelBit.

Behavior:

- Pure computation.

Parameters:

- `level`: level number 0 to 10.

Returns: 0x10000 shifted by the level, except that level 6 gives 0x800000 and level 7 gives 0x400000; other numbers give 0x10000.

### Encoded_ResetTextEntryResult

```c
void Encoded_ResetTextEntryResult(void);
```

Clears the result of the last code entry.

Behavior:

- Sets g_encodedCheatCharacterIndex to -1.

### Encoded_ApplyCheatCode

```c
s32 Encoded_ApplyCheatCode(void);
```

Checks the typed text against all 12 cheat codes and applies every one that matches.

Behavior:

- Sets the index to -1. For each match ORs the entry's flags into g_gameSettings.unlockedLevels, copies that word to g_persistedOptionUnlockFlags[0], records the index and plays the entry's sound if it is nonzero.

Returns: always 0; the last matching index is left in g_encodedCheatCharacterIndex, or -1 when none matched.

Note: Each stored code holds every character XORed with its position, so code[j] XOR j is compared with the typed character.

### Level_GetSelectedResourceId

```c
s32 Level_GetSelectedResourceId(void);
```

Maps the selected level index to its number; compiled for US revision 1 only.

Behavior:

- Reads g_encodedSelectedLevelIndex only.

Returns: 1000, 2000, 3000, 4000, 5000, 6000, 7401, 7501, 7601, 7602 or 8000 for indices 0 to 10, and 1000 for any other index.

---

## Related

- Uses: [pak_menu_entries](../../Include/Menu/Pak/pak_menu_entries.md), [handle_unlocked_level_selection_body](../../Include/Menu/handle_unlocked_level_selection_body.md), [levelselect_types](../../Include/Menu/levelselect_types.md), [menu_createmenufromparameters](../../Include/Menu/menu_createmenufromparameters.md), [menu_item_views](../../Include/Menu/menu_item_views.md), [rangenode](../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
