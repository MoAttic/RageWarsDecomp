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

Finds the unlock bit of a level. Levels 6 and 7 hold swapped bits, and an unknown level gives the bit of level 0.

Parameters:

- `level`: Level number.

Returns: The bit in the unlocked level mask.

### firstUnlocked_menuHandleunlockedlevelselection

```c
static inline s32 firstUnlocked_menuHandleunlockedlevelselection(void);
```

Finds the first unlocked level.

Returns: The level number, or -1 when no level is unlocked.

### Encoded_UpdateLevelSelectionAvailability

```c
void Encoded_UpdateLevelSelectionAvailability(LevelSelectOwner *owner);
```

Refreshes whether the level selection is available.

Behavior:

- Picks the first unlocked level and turns the selection on when one exists and off when none does.

Parameters:

- `owner`: level select owner.

### Encoded_DrawTextEntryCursor

```c
void Encoded_DrawTextEntryCursor(void *menu, SetupScreenModel *item, void *third, MenuStyle *style);
```

Draws the blinking cursor of the code entry field.

Behavior:

- Draws the cursor bar after the entered text for the first part of each blink and hides it for the rest.

Parameters:

- `menu`: menu that owns the field.
- `item`: text item.
- `third`: draw argument passed on.
- `style`: menu style.

### Encoded_UpdateTextEntryCursor

```c
s32 Encoded_UpdateTextEntryCursor(void *entry, NameSpinnerMenu *menu);
```

Advances the blink timer of the code entry cursor.

Behavior:

- Adds the frame time and restarts the blink once the period is over.

Parameters:

- `entry`: menu entry, not used.
- `menu`: menu input view.

Returns: zero.

### Encoded_TextEntryReturnZero

```c
s32 Encoded_TextEntryReturnZero(void);
```

Placeholder text entry hook.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Encoded_InsertTextEntryCharacter

```c
s32 Encoded_InsertTextEntryCharacter(PakNoteTextEntry *textEntry);
```

Adds the selected character to the code entry.

Behavior:

- Clears the last result and restarts the cursor blink. A full entry of 22 characters takes no more.

Parameters:

- `textEntry`: entry buffer.

Returns: zero.

### Encoded_DeletePreviousTextEntryCharacter

```c
s32 Encoded_DeletePreviousTextEntryCharacter(void);
```

Removes the last character of the code entry.

Behavior:

- Clears the last result and restarts the cursor blink. An empty entry stays empty.

Returns: zero.

### Encoded_CheckEncodedText

```c
s32 Encoded_CheckEncodedText(u8 *input);
```

Compares entered text with the stored code.

Behavior:

- Requires the same length and the same characters.

Parameters:

- `input`: entered text.

Returns: one when the text equals the code, otherwise zero.

### Encoded_SetTextEntryResultLabel

```c
s32 Encoded_SetTextEntryResultLabel(MenuBuildEntry *labelItem);
```

Sets the result label of the code entry.

Behavior:

- Shows the label of the matched code, and the level unlocked label when the result is out of the code table.

Parameters:

- `labelItem`: label row.

Returns: zero.

### Encoded_FindUnlockedLevel

```c
s32 Encoded_FindUnlockedLevel(s32 index, s32 step, s32 mode);
```

Finds the next unlocked level in a direction.

Behavior:

- Checks up to 11 levels in a row and wraps around the list.

Parameters:

- `index`: level to start from.
- `step`: direction of the search.
- `mode`: search mode.

Returns: the level index, or -1 when none is unlocked.

### Level_GetSelectedResourceIdGerman

```c
s32 Level_GetSelectedResourceIdGerman(void);
```

Returns the resource id of the selected level in the German build.

Behavior:

- Maps the selected level index to its resource id in steps of 1000 and falls back to 1000 for index 0 or an unknown index.

Returns: the resource id for the selected level index.

### levelBit_encodedHandleunlockedlevelselection

```c
static inline s32 levelBit_encodedHandleunlockedlevelselection(s32 level);
```

Finds the unlock bit of a level. Levels 6 and 7 hold swapped bits, and an unknown level gives the bit of level 0.

Parameters:

- `level`: Level number.

Returns: The bit in the unlocked level mask.

### Encoded_ResetTextEntryResult

```c
void Encoded_ResetTextEntryResult(void);
```

Clears the result of the code entry.

Behavior:

- Marks that no code matched.

### Encoded_ApplyCheatCode

```c
s32 Encoded_ApplyCheatCode(void);
```

Applies the entered code when it matches a known code.

Behavior:

- Compares the entry with each of the 12 codes, switches on the matching option, and plays the sound of the code.

Returns: one when a code matched, otherwise zero.

### Level_GetSelectedResourceId

```c
s32 Level_GetSelectedResourceId(void);
```

Returns the resource id of the level chosen on the level select screen.

Behavior:

- Maps the selected level index to its resource id in steps of 1000 and falls back to 1000 for index 0 or an unknown index.

Returns: the resource id for the selected level index.

---

## Related

- Uses: [pak_menu_entries](../../Include/Menu/Pak/pak_menu_entries.md), [handle_unlocked_level_selection_body](../../Include/Menu/handle_unlocked_level_selection_body.md), [levelselect_types](../../Include/Menu/levelselect_types.md), [menu_createmenufromparameters](../../Include/Menu/menu_createmenufromparameters.md), [menu_item_views](../../Include/Menu/menu_item_views.md), [rangenode](../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
