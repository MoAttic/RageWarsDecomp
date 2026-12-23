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

Clears the owned weapon flags of the four players and, for each enabled player, marks the weapons their character model carries and loads their selections.

Behavior:

- Gives each enabled player the weapons their character carries and presets their equipment columns. Weapons of disabled players are cleared.

### Frontend_CountActiveEquipmentPanels

```c
s32 Frontend_CountActiveEquipmentPanels(void);
```

Counts the equipment panels that are in state 1.

Behavior:

- Returns how many equipment panels are currently open for editing.

Returns: the number of active panels.

### Frontend_SelectEquipmentColumn

```c
void Frontend_SelectEquipmentColumn(s32 player, s32 column);
```

Moves a player's cursor to a column: shows its widgets, highlights its label, stores the selection and redraws the column's choice.

Behavior:

- Moves the player's cursor to the given equipment column, highlights it and shows its current choice.

Parameters:

- `player`: index of the player whose cursor moves.
- `column`: column to select, 5 skips the primary widget.

### Frontend_FreeEquipmentScreen

```c
s32 Frontend_FreeEquipmentScreen(void);
```

Frees the equipment screen, reactivates the controller state and sets the menu model flag to 2.

Behavior:

- Closes the equipment screen, releases its memory and returns control to the menu.

Returns: always zero.

### Frontend_RestoreEquipmentSelections

```c
s32 Frontend_RestoreEquipmentSelections(void *first, void *second, u32 event, s32 held);
```

For an active panel on event type 3 with value 0, reloads the player's owned selections, redraws all six columns and plays a sound.

Behavior:

- Puts an open panel back to the weapons its player owns, redraws every column and plays a sound.

Parameters:

- `first`: unused.
- `second`: unused.
- `event`: event word, low 16 bits the player index and high 16 bits the event kind.
- `held`: event value, only 0 acts.

Returns: always zero.

### Frontend_SelectPreviousEquipmentColumn

```c
s32 Frontend_SelectPreviousEquipmentColumn(void *first, void *second, s32 slot, s32 active);
```

When the event value is 1 and the panel has a mode and is active, plays a sound and moves its column cursor back.

Behavior:

- Moves an active panel's cursor to the previous column with a sound. Inactive panels ignore the press.

Parameters:

- `first`: unused.
- `second`: unused.
- `slot`: player index.
- `active`: event value, only 1 acts.

Returns: always zero.

### Frontend_SelectNextEquipmentColumn

```c
s32 Frontend_SelectNextEquipmentColumn(void *first, void *second, s32 slot, s32 active);
```

When the event value is 1 and the panel has a mode and is active, plays a sound and moves its column cursor forward.

Behavior:

- Moves an active panel's cursor to the next column with a sound. Inactive panels ignore the press.

Parameters:

- `first`: unused.
- `second`: unused.
- `slot`: player index.
- `active`: event value, only 1 acts.

Returns: always zero.

### Frontend_SelectPreviousEquipmentChoice

```c
s32 Frontend_SelectPreviousEquipmentChoice(void *first, void *second, s32 slot, s32 active);
```

When the event value is 1 and the panel is active in mode 2, plays a sound and steps its choice back.

Behavior:

- Steps the highlighted column back to its previous item with a sound. It only acts on an active panel in loadout mode.

Parameters:

- `first`: unused.
- `second`: unused.
- `slot`: player index.
- `active`: event value, only 1 acts.

Returns: always zero.

### Frontend_SelectNextEquipmentChoice

```c
s32 Frontend_SelectNextEquipmentChoice(void *first, void *second, s32 slot, s32 active);
```

When the event value is 1 and the panel is active in mode 2, plays a sound and steps its choice forward.

Behavior:

- Steps the highlighted column to its next item with a sound. It only acts on an active panel in loadout mode.

Parameters:

- `first`: unused.
- `second`: unused.
- `slot`: player index.
- `active`: event value, only 1 acts.

Returns: always zero.

### Frontend_CancelEquipmentSelection

```c
int Frontend_CancelEquipmentSelection(int a,int b,unsigned int player);
```

Cancels a player's equipment step: from the active state it schedules the screen exit, from the confirmed state it reopens the player's panel.

Behavior:

- Backs out of a player's equipment step. An open panel starts leaving the screen and a confirmed panel opens again for editing.

Parameters:

- `a`: unused.
- `b`: unused.
- `player`: event word whose low 16 bits give the player index.

Returns: always zero.

### Frontend_DispatchEquipmentEvent

```c
s32 Frontend_DispatchEquipmentEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
```

Calls the equipment handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes an equipment screen event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `eventTarget`: widget the event targets.
- `eventId`: event identifier to match.
- `eventCode`: first event argument passed to the handler.
- `eventValue`: second event argument passed to the handler.
- `repeatCount`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### Frontend_DrawMenuImage

```c
void Frontend_DrawMenuImage(MenuImageState *menu);
```

Draws a menu's title sprite at its animation frame with the menu's tint, scaled for the current video mode, while the menu image state is 1.

Behavior:

- Draws the menu's title sprite at the current animation frame, tinted and scaled for the video mode. Nothing is drawn unless the menu image is showing.

Parameters:

- `menu`: menu image state to draw.

---

## Related

- Uses: [weapon_marker_and_profile_views](../../Include/Common/weapon_marker_and_profile_views.md), [archivedata](../../Include/Frontend/archivedata.md), [rangenode](../../Include/Render/rangenode.md), [menuimage](menuimage.md)
- Used By: none
- Related Blobs: none
