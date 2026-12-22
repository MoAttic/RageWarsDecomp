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

No docblock yet.

### firstUnlocked_menuHandleunlockedlevelselection

```c
static inline s32 firstUnlocked_menuHandleunlockedlevelselection(void);
```

No docblock yet.

### Encoded_UpdateLevelSelectionAvailability

```c
void Encoded_UpdateLevelSelectionAvailability(LevelSelectOwner *owner);
```

No docblock yet.

### Encoded_DrawTextEntryCursor

```c
void Encoded_DrawTextEntryCursor(void *menu, MenuLocalizedTextItemView *item, void *third, MenuStyle *style);
```

No docblock yet.

### Encoded_UpdateTextEntryCursor

```c
s32 Encoded_UpdateTextEntryCursor(void *entry, CheatMenuInputView *menu);
```

No docblock yet.

### Encoded_TextEntryReturnZero

```c
s32 Encoded_TextEntryReturnZero(void);
```

No docblock yet.

### Encoded_InsertTextEntryCharacter

```c
s32 Encoded_InsertTextEntryCharacter(TextEntryBufferView *textEntry);
```

No docblock yet.

### Encoded_DeletePreviousTextEntryCharacter

```c
s32 Encoded_DeletePreviousTextEntryCharacter(void);
```

No docblock yet.

### Encoded_CheckEncodedText

```c
s32 Encoded_CheckEncodedText(u8 *input);
```

No docblock yet.

### Encoded_SetTextEntryResultLabel

```c
s32 Encoded_SetTextEntryResultLabel(MenuBuildEntry *labelItem);
```

No docblock yet.

### Encoded_FindUnlockedLevel

```c
s32 Encoded_FindUnlockedLevel(s32 index, s32 step, s32 mode);
```

No docblock yet.

### Level_GetSelectedResourceIdGerman

```c
s32 Level_GetSelectedResourceIdGerman(void);
```

No docblock yet.

### levelBit_encodedHandleunlockedlevelselection

```c
static inline s32 levelBit_encodedHandleunlockedlevelselection(s32 level);
```

No docblock yet.

### Encoded_ResetTextEntryResult

```c
void Encoded_ResetTextEntryResult(void);
```

No docblock yet.

### Encoded_ApplyCheatCode

```c
s32 Encoded_ApplyCheatCode(void);
```

Matches the entered code against the cheat table and applies each match: ors its flags into the unlocked levels word, mirrors that word into the persisted unlock flags, records the entry index and plays its sound.

Returns: Always 0; the matched index is left in g_encodedCheatCharacterIndex (-1 when none).

Note: The table is a leftover from Turok 2. Each code is stored with every character xored with its index, so a match compares code[j] ^ j with the typed character.

---

## Related

- Uses: [pak_menu_entries](../../Include/Menu/Pak/pak_menu_entries.md), [handle_unlocked_level_selection_body](../../Include/Menu/handle_unlocked_level_selection_body.md), [levelselect_types](../../Include/Menu/levelselect_types.md), [menu_createmenufromparameters](../../Include/Menu/menu_createmenufromparameters.md), [menu_item_views](../../Include/Menu/menu_item_views.md), [rangenode](../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
