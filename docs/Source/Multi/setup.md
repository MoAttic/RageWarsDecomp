<!-- cakeunbake:generated, do not edit by hand -->

[Prev](item.md) | [Up](../../Home.md) | [Next](variable.md)

# setup

Source: `Source/Multi/setup.c`

## Data

None.

## Functions

### Setup_LoadNameEditBuffer

```c
void Setup_LoadNameEditBuffer(NameSpinnerMenu *menu);
```

Highlights the player's model part for the menu, resets the spinner timer and loads the player's name into the name entry, dropping trailing blanks and the default name.

Behavior:

- The name editor shows the player's current name, without trailing blanks or the default name, with the player's model part highlighted.

Parameters:

- `menu`: Name spinner menu whose model parts and entry state are updated.

### Setup_SetupNameSpinner

```c
void Setup_SetupNameSpinner(NameSpinnerMenu *menu);
```

Highlights the player's model part for the menu, resets the spinner timer and loads the player's name into the name entry, dropping trailing blanks and the default name.

Behavior:

- The name editor shows the player's current name, without trailing blanks or the default name, with the player's model part highlighted.

Parameters:

- `menu`: Name spinner menu whose model parts and entry state are updated.

### Setup_UpdateNameCursor

```c
s32 Setup_UpdateNameCursor(void *owner, NameSpinnerMenu *menu);
```

Advances the name cursor blink timer and moves the cursor left or right while the menu is active.

Behavior:

- The cursor blinks and a left or right press moves it within the entered name.

Parameters:

- `owner`: Menu owner, unused.
- `menu`: Name spinner menu with the input and player id.

Returns: Always 0.

### Setup_AppendNameCharacter

```c
s32 Setup_AppendNameCharacter(PakNoteTextEntry *textEntry, MenuRules *menuRules);
```

Appends the selected character to the player's eight character name entry.

Behavior:

- The chosen character joins the name until it holds eight, and the cursor stops blinking.

Parameters:

- `textEntry`: Text entry buffer holding the selected character.
- `menuRules`: Menu rules whose locked field identifies the player.

Returns: Always 0.

### Setup_CompareByteSequence

```c
s32 Setup_CompareByteSequence(u8 *a, u8 *b, s32 count);
```

Compares two byte strings and reports whether the last pair compared is equal, stopping at a difference, a terminator or a nonzero count.

Behavior:

- The caller learns whether the last compared bytes of two strings match.

Parameters:

- `a`: First byte string.
- `b`: Second byte string.
- `count`: Number of bytes to compare, where the loop continues only while the decremented count is zero.

Returns: 1 when the last pair compared is equal, otherwise 0.

### Setup_DrawNameCursor

```c
void Setup_DrawNameCursor(void *menu, SetupScreenModel *item, void *third, StyleMultiDrawNameCursor *style);
```

Draws the blinking name cursor bar under the selected character, then draws the item text.

Behavior:

- A bar blinks under the selected character of the name, followed by the item text.

Parameters:

- `menu`: Menu that owns the item.
- `item`: Localized text item being drawn.
- `third`: Third argument passed on to the item text draw.
- `style`: Draw style with the player id, alpha and fade.

### Setup_DeleteNameCharacter

```c
s32 Setup_DeleteNameCharacter(s32 owner, NameEditMenuContext *menuEntry);
```

Deletes the last character of the player's name entry and resets its cursor timer.

Behavior:

- The last character of the player's name is removed, and the cursor stops blinking.

Parameters:

- `owner`: Menu owner, unused.
- `menuEntry`: Name edit context identifying the player.

Returns: Always 0.

### Setup_CommitPlayerName

```c
s32 Setup_CommitPlayerName(s32 first, NameEditMenuContext *second, s32 third);
```

Copies the saved name into the player's settings with blanks for empty characters, restores the default name when empty, and creates the menu.

Behavior:

- The edited name becomes the player's name with blanks for empty places, or the default name when it is empty.

Parameters:

- `first`: First argument passed to Menu_TryCreateMenu.
- `second`: Name edit context holding the player.
- `third`: Third argument passed to Menu_TryCreateMenu.

Returns: Always 1.

### Setup_HasActiveGameCounters

```c
s32 Setup_HasActiveGameCounters(void);
```

Reports whether the game counters show a match in progress.

Behavior:

- A caller learns whether a match is in progress.

Returns: 1 when the round, elapsed or state counter is nonzero, otherwise 0.

---

## Related

- Uses: [menu_createmenufromparameters](../../Include/Menu/menu_createmenufromparameters.md), [menu_item_views](../../Include/Menu/menu_item_views.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
