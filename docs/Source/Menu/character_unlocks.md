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

Draws the character previews of all players.

Behavior:

- Draws only on event 1 while the selection is in its active phase, and draws each player's preview model with white fill.

Parameters:

- `unusedObject`: object, not used.
- `unusedContext`: context, not used.
- `event`: draw event code.

Returns: zero.

### Menu_RefreshCharacterUnlocks

```c
void Menu_RefreshCharacterUnlocks(void);
```

Refreshes which characters the selection screen offers.

Behavior:

- Shows each character that is unlocked and hides the ones that are still locked.

### Menu_CyclePlayerCharacterVariant

```c
void Menu_CyclePlayerCharacterVariant(s32 player, struct CharacterVariantSelectionEntry *entry);
```

Moves a player to the next character variant.

Behavior:

- Hides the current variant cell and shows the next one for that player.

Parameters:

- `player`: player index.
- `entry`: variant selection entry.

### Menu_ShowPlayerCharacterSelection

```c
void Menu_ShowPlayerCharacterSelection(s32 player);
```

Shows the selection frame of a player.

Behavior:

- Shows the slot of the player and moves the highlight to just outside the frame of the chosen character.

Parameters:

- `player`: player index.

### Menu_RefreshPlayerCharacterVariants

```c
void Menu_RefreshPlayerCharacterVariants(s32 player);
```

Refreshes the variant cells of a player.

Behavior:

- Hides all three variant cells and shows the ones that the chosen character has.

Parameters:

- `player`: player index.

### Menu_ApplySlotValueGfx

```c
void Menu_ApplySlotValueGfx(int player, int choice);
```

Locks in a character choice for a player.

Behavior:

- Marks the player's selection as made and updates the slot graphics to the chosen character.

Parameters:

- `player`: player index.
- `choice`: chosen slot.

### Menu_RandomizeCharacterPreview

```c
void Menu_RandomizeCharacterPreview(s32 player);
```

Picks a random unlocked character for a player.

Behavior:

- Retries until it lands on an unlocked character that no other player holds, then applies that choice.

Parameters:

- `player`: player index.

### Menu_CountPendingCharacterSelections

```c
s32 Menu_CountPendingCharacterSelections(void);
```

Counts the players who are still choosing a character.

Behavior:

- Reads the selection states only.

Returns: the number of players whose selection state is 1 or 2.

---

## Related

- Uses: [selectionscreenstate](../../Include/Common/selectionscreenstate.md), [frontend_drawmodelpreview](../../Include/Frontend/frontend_drawmodelpreview.md), [Include/Menu/menu](../../Include/Menu/menu.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [types](../../Include/types.md), [defs](../Engine/defs.md)
- Used By: none
- Related Blobs: none
