<!-- cakeunbake:generated, do not edit by hand -->

[Prev](character.md) | [Up](../../Home.md) | [Next](choice.md)

# character_unlocks

Source: `Source/Menu/character_unlocks.c`

## Data

None.

## Functions

### Menu_RenderPlayerCharacterPreviews

```c
s32 Menu_RenderPlayerCharacterPreviews(void *unusedObject, void *unusedContext, s32 event);
```

Draws each joined player's 3D character preview inside that player's screen region.

Behavior:

- When the selection phase is 3, for each player in selection state 1 or 3 whose kind is not -1, sets the scissor to the player's rectangle, sets the model fill (a red flash while tintFramesLeft is positive, decrementing it, else white) and draws the preview. Then restores a full-screen scissor and white, disabled fill. Appends to g_displayListCursor.

Parameters:

- `unusedObject`: Not used.
- `unusedContext`: Not used.
- `event`: Draw event code; only 1 has an effect.

Returns: Always 0.

### Menu_RefreshCharacterUnlocks

```c
void Menu_RefreshCharacterUnlocks(void);
```

Pointer hazard: Flag 0x100 is cleared before the widget pointer is checked for null, so all 17 widgets MUST exist on the screen.

Updates the 17 character widgets of the selection screen to show which characters can be picked.

Behavior:

- A character is available when any profile in use has its unlock bit, or for trial kinds 0 and 2 when game flag 0x08000000 is set; trial kind 1 always locks entries 11 to 14, and kinds 0 and 2 always unlock entry 1. Clears widget flag 0x100 on each widget; locked ones get it set again and are hidden. In trial kind 1, available characters with their trial bit set also get their mark widget shown at alpha 50.

Note: Hidden widgets are not made visible again here.

### Menu_CyclePlayerCharacterVariant

```c
void Menu_CyclePlayerCharacterVariant(s32 player, struct CharacterVariantSelectionEntry *entry);
```

Advances a player's highlighted costume to the next one available for the current character.

Behavior:

- Dims the current costume cell (clears flag 0x40, alpha 80), advances choice modulo the profile's unlock count for the character (at least 1), and highlights the new cell (flag 0x40, alpha 150).

Invariants:

- The unlock count MUST NOT exceed 3, the number of cells.

Parameters:

- `player`: Player index 0 to 3.
- `entry`: Not used.

### Menu_ShowPlayerCharacterSelection

```c
void Menu_ShowPlayerCharacterSelection(s32 player);
```

Activates a player's panel so the player can choose a character.

Behavior:

- Shows the player's default character in the overlay slot, places the highlight widget two units above and left of that character's frame and shows it, sets selection state 1, refreshes the costume cells and hides the panel's title widget.

Parameters:

- `player`: Player index 0 to 3.

### Menu_RefreshPlayerCharacterVariants

```c
void Menu_RefreshPlayerCharacterVariants(s32 player);
```

Resets a player's costume choice to the first and updates the costume widgets for the current character.

Behavior:

- Sets the visible flag on all three option widgets, dims the currently chosen cell and sets choice to 0. Stops there when kind is -1. Otherwise clears the visible flag on one option widget per unlocked costume (at least one) and highlights cell 0.

Parameters:

- `player`: Player index 0 to 3.

### Menu_ApplySlotValueGfx

```c
void Menu_ApplySlotValueGfx(int player, int choice);
```

Original bug: The roster loop reads players[0] to players[7] although only four exist. Indices 4 to 7 read past the array, and from 5 past the 4952 byte allocation; a stray value of 3 there would add a bogus roster entry.

Locks in a player's character and, when nobody is still choosing, builds the match roster and leaves the screen.

Behavior:

- Sets selection state 3 and a one frame flash, stores the id, marks the overlay slot locked, shows the three option widgets and stops preview pose updates. If no player is in state 1 or 2, rewrites all eight g_gameSettings roster entries from the computer players, saves the profile character in trial kind 1, and switches to screen 10 (trial kind 1) or 8.

Parameters:

- `player`: Player index 0 to 3.
- `choice`: Character id (widget resource id) the player picked.

### Menu_RandomizeCharacterPreview

```c
void Menu_RandomizeCharacterPreview(s32 player);
```

Gives a player a random unlocked character, different from the current one, with a random costume.

Behavior:

- Draws random table entries until one is not locked (flag 0x100) and differs from the current kind; after 5000 failures uses character 146 (DE 144, EU-X 150). Stores the kind, reinitialises the player's preview model and sets choice to a random unlocked costume. Advances the random generator.

Parameters:

- `player`: Player index 0 to 3.

Note: The costume cells are not updated here, so the highlighted cell MAY not match choice. A following Menu_RefreshPlayerCharacterVariants resets choice to 0.

### Menu_CountPendingCharacterSelections

```c
s32 Menu_CountPendingCharacterSelections(void);
```

Counts the players who joined but have not locked a character.

Behavior:

- Reads the selection states without changing them.

Returns: Number of players (0 to 4) whose selection state is 1 or 2.

---

## Related

- Uses: [results_text](../../Include/Common/results_text.md), [selectionscreenstate](../../Include/Common/selectionscreenstate.md), [frontend_drawmodelpreview](../../Include/Frontend/frontend_drawmodelpreview.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
