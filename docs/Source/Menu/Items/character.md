<!-- cakeunbake:generated, do not edit by hand -->

[Prev](batch.md) | [Up](../../../Home.md) | [Next](game.md)

# character

Source: `Source/Menu/Items/character.c`

## Data

None.

## Functions

### Items_HandleCharacterPreviewSelectionGerman

```c
s32 Items_HandleCharacterPreviewSelectionGerman(s32 widget, MenuBuildState *menuContext, s32 owner);
```

Handles input on the character selection row with preview model (German build).

Behavior:

- On A it starts the player's animation for the chosen character, plays its sound and opens g_characterPreviewMenuRomResource. Otherwise left or right steps profile->character in 0 to 18 with wrap, remaps it through the left or right choice table, updates the player and shows the preview model for selection 11 and the chosen character.

Parameters:

- `widget`: Menu entry of the preview row, as an address.
- `menuContext`: Menu state holding the player and the controller input. MUST be valid, with a player that has a profile.
- `owner`: Message list address that receives the next menu.

Returns: 1 when A confirms the choice, otherwise 0.

Note: The A test in the right choice remap can never be true, because A has already returned.

### Items_SelectToggleRowTextGerman

```c
s32 Items_SelectToggleRowTextGerman(TextBoundsText *textRow);
```

Shows the enabled or disabled label of a weapon toggle row (German build).

Behavior:

- Reads g_gameSettings.menuToggles[0..6] for rows 2 to 8 and menuToggles[8] for row 9 (other rows act as row 2) and points the row text at that weapon's enabled or disabled label.

Parameters:

- `textRow`: Row whose entry index (value) names the toggle: 2 to 9. MUST be valid.

Returns: Always 0.

---

## Related

- Uses: [rg](../../../Include/Common/rg.md), [built_menu](../../../Include/Menu/built_menu.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [teammenu](../../../Include/Menu/teammenu.md), [scene_dispatchandrecyclequeuedtriggers](../../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md)
- Used By: none
- Related Blobs: none
