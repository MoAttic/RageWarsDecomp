<!-- cakeunbake:generated, do not edit by hand -->

[Prev](batch.md) | [Up](../../../Home.md) | [Next](game.md)

# character

Source: `Source/Menu/Items/character.c`

## Data

### struct CharacterPreviewMenuContext

```c
struct CharacterPreviewMenuContext
```

No docblock yet.

## Functions

### Items_HandleCharacterPreviewSelectionGerman

```c
s32 Items_HandleCharacterPreviewSelectionGerman(s32 widget, CharacterPreviewMenuContext *menuContext, s32 owner);
```

Handles input on the character preview row of the German build.

Behavior:

- Confirming plays the character sound and opens the next menu. Otherwise left and right pick another character and the preview model follows.

Parameters:

- `widget`: preview widget.
- `menuContext`: menu context that holds the player.
- `owner`: menu owner.

Returns: one when the player confirms, otherwise zero.

### Items_SelectToggleRowTextGerman

```c
s32 Items_SelectToggleRowTextGerman(TextBoundsText *textRow);
```

Chooses the enabled or disabled label of a toggle row in the German build.

Behavior:

- Points the row text at the enabled or disabled label of the toggle that the row value names.

Parameters:

- `textRow`: row whose text is set.

Returns: the row result.

---

## Related

- Uses: [rg](../../../Include/Common/rg.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [teammenu](../../../Include/Menu/teammenu.md), [scene_dispatchandrecyclequeuedtriggers](../../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md)
- Used By: none
- Related Blobs: none
