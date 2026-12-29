<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_choice.md) | [Up](../../Home.md) | [Next](menuimage.md)

# menu_image

Source: `Source/Frontend/menu_image.c`

## Data

None.

## Functions

### Frontend_ResetEquipmentFromCharacter

```c
void Frontend_ResetEquipmentFromCharacter(void);
```

Pointer hazard: Slot ids are not bounded above; one of 1241 or more writes past the weapon flags.

Rebuilds each player's owned weapons from the chosen character.

Behavior:

- Clears all 22 weapon flags of the four players. For each enabled player, marks the weapons listed in the character model's eight slots (ids 1219 and up) and presets the equipment columns from them.

### Frontend_CountActiveEquipmentPanels

```c
s32 Frontend_CountActiveEquipmentPanels(void);
```

Counts the equipment panels still open for editing.

Behavior:

- Reads the four panels of the equipment screen, which MUST be allocated.

Returns: 0 to 4 panels in state 1.

### Frontend_SelectEquipmentColumn

```c
void Frontend_SelectEquipmentColumn(s32 player, s32 column);
```

Puts a player's equipment cursor on a column.

Behavior:

- Shows the column's primary widget (column 5 has none), sets flag 0x40 and alpha 150 on its secondary widget, stores the column and redraws its choice.

Parameters:

- `player`: player index, 0 to 3.
- `column`: column to select, 0 to 5.

### Frontend_FreeEquipmentScreen

```c
s32 Frontend_FreeEquipmentScreen(void);
```

Releases the equipment screen and hands input back.

Behavior:

- Frees the screen block, nulls the global pointer, activates controller handling and clears the menu model flag (by passing mode 2).

Returns: always 0.

### Frontend_RestoreEquipmentSelections

```c
s32 Frontend_RestoreEquipmentSelections(void *first, void *second, u32 event, s32 held);
```

Puts an open panel back to the weapons its player already owns.

Behavior:

- On event kind 3 with value 0 for an open panel, marks the event handled, reloads the owned selections, redraws all six columns and then the selected one, and plays sound 3708.

Parameters:

- `first`: unused.
- `second`: unused.
- `event`: event word; low 16 bits are the player index, high 16 bits the event kind.
- `held`: event value; only 0 acts.

Returns: always 0.

### Frontend_SelectPreviousEquipmentColumn

```c
s32 Frontend_SelectPreviousEquipmentColumn(void *first, void *second, s32 slot, s32 active);
```

Moves an open panel to the previous column.

Behavior:

- Marks the event handled. When the value is 1 and the panel is open with a nonzero mode, plays sound 3707 and steps the cursor back.

Parameters:

- `first`: unused.
- `second`: unused.
- `slot`: player index; only the low 16 bits are used.
- `active`: event value; only 1 acts.

Returns: always 0.

### Frontend_SelectNextEquipmentColumn

```c
s32 Frontend_SelectNextEquipmentColumn(void *first, void *second, s32 slot, s32 active);
```

Moves an open panel to the next column.

Behavior:

- Marks the event handled. When the value is 1 and the panel is open with a nonzero mode, plays sound 3707 and steps the cursor forward.

Parameters:

- `first`: unused.
- `second`: unused.
- `slot`: player index; only the low 16 bits are used.
- `active`: event value; only 1 acts.

Returns: always 0.

### Frontend_SelectPreviousEquipmentChoice

```c
s32 Frontend_SelectPreviousEquipmentChoice(void *first, void *second, s32 slot, s32 active);
```

Steps the selected column to its previous item.

Behavior:

- Marks the event handled. When the value is 1 and the panel is open in mode 2, plays sound 3707 and cycles the choice by -1.

Parameters:

- `first`: unused.
- `second`: unused.
- `slot`: player index; only the low 16 bits are used.
- `active`: event value; only 1 acts.

Returns: always 0.

### Frontend_SelectNextEquipmentChoice

```c
s32 Frontend_SelectNextEquipmentChoice(void *first, void *second, s32 slot, s32 active);
```

Steps the selected column to its next item.

Behavior:

- Marks the event handled. When the value is 1 and the panel is open in mode 2, plays sound 3707 and cycles the choice by 1.

Parameters:

- `first`: unused.
- `second`: unused.
- `slot`: player index; only the low 16 bits are used.
- `active`: event value; only 1 acts.

Returns: always 0.

### Frontend_CancelEquipmentSelection

```c
int Frontend_CancelEquipmentSelection(int a,int b,unsigned int player);
```

Backs out one step of a player's equipment selection.

Behavior:

- Marks the event handled. An open panel sets the screen to leave (state 5, timer 4, next screen 7). A confirmed panel is unconfirmed, restarts its preview update and reopens.

Parameters:

- `a`: unused.
- `b`: unused.
- `player`: event word; the low 16 bits are the player index.

Returns: always 0.

### Frontend_DispatchEquipmentEvent

```c
s32 Frontend_DispatchEquipmentEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
```

Routes an equipment screen event to its handler from the equipment table.

Behavior:

- Calls the first handler whose row matches the event and has the widget's resource id or the 30000 wildcard; the handler's side effects apply. A null handler ends the table.

Parameters:

- `eventTarget`: widget the event targets; MUST NOT be null when a row matches the event.
- `eventId`: event identifier to match.
- `eventCode`: first event argument, passed through.
- `eventValue`: second event argument, passed through.
- `repeatCount`: third event argument, passed through.

Returns: the handler's result, or 0 when no row matches or the table is empty.

### Frontend_DrawMenuImage

```c
void Frontend_DrawMenuImage(MenuImageState *menu);
```

Draws a menu's sprite at its current animation frame while it is animating.

Behavior:

- When `state` is 1, sets up text rendering and geometry preset 21, sets the tint as environment colour and draws the sprite at the position held in g_fallbackScreenMessageEmitter, scaled for the video mode. Otherwise draws nothing.

Parameters:

- `menu`: menu image state; MUST NOT be null.

Note: The 9 by 4 sprite scale is widened for video modes 1 and 2.

---

## Related

- Uses: [weapon_marker_and_profile_views](../../Include/Common/weapon_marker_and_profile_views.md), [archivedata](../../Include/Frontend/archivedata.md), [results_player_panels](../../Include/Frontend/results_player_panels.md), [rangenode](../../Include/Render/rangenode.md), [menuimage](menuimage.md)
- Used By: none
- Related Blobs: none
