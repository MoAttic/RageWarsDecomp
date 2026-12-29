<!-- cakeunbake:generated, do not edit by hand -->

[Prev](achievement.md) | [Up](../../Home.md) | [Next](focus.md)

# equip

Source: `Source/Frontend/equip.c`

## Data

### struct EquipEntry

```c
struct EquipEntry
```

One choice of an equipment column: its item, resource, kind and label table.

Behavior:

- The equipment screen shows the chosen entry's label in the panel widget.

## Functions

### Equip_MoveEquipmentColumn

```c
void Equip_MoveEquipmentColumn(s32 player, s32 direction);
```

Moves a player's equipment cursor one column, wrapping at the ends.

Behavior:

- Dims the old column to alpha 35, clears its flag 0x40 and hides its primary widget (none for column 5), then selects the next column through Frontend_SelectEquipmentColumn.

Parameters:

- `player`: player index, 0 to 3.
- `direction`: 1 steps back; any other value steps forward.

Note: Columns run 0 to 5. In panel mode 1 columns 3 and 4 are skipped.

### Equip_CycleEquipmentChoice

```c
void Equip_CycleEquipmentChoice(s32 player, s32 step);
```

Steps the item in the selected column to the next one that may be chosen.

Behavior:

- Only in panel mode 2: wraps within the column's table, skips items held by another column of the same group, redraws the column and stores the new row. Column 5 does nothing.

Parameters:

- `player`: player index, 0 to 3.
- `step`: rows to move, negative to go back; MUST NOT be 0.

Note: Columns 0-1 share 4 bonus weapons, columns 2-3 share 8 weapons and column 4 has 3 special weapons.
Note: Weapon 15 in columns 2-3 is skipped unless game flag 0x10000000 is set or the player's profile has unlocked it.

### Equip_ActivateEquipmentPanel

```c
void Equip_ActivateEquipmentPanel(s32 player);
```

Opens a player's loadout panel for editing.

Behavior:

- Sets the panel state to 1, hides the panel widget and the column widgets its mode uses, shows those columns dimmed with their current choices, resets the five primary widgets and highlights the stored column at alpha 150.

Parameters:

- `player`: player index, 0 to 3.

Note: Mode 0 sets up only column 5, mode 1 columns 0-2 and 5 and also hides the item label, and any other mode all six.

### Equip_ShowEquipChoice

```c
void Equip_ShowEquipChoice(s32 player, s32 category, s32 choice);
```

Pointer hazard: The column widget MUST have a kind 3 child; otherwise the sibling walk runs off the list.

Shows the item held by one equipment column as a badge model and a text label.

Behavior:

- Picks the weapon table by panel mode and column, writes the item image into the column widget's kind 3 child, sets the badge preview model and the panel's label text. A column with no table clears the model and hides the label. Mode 0 does nothing.

Parameters:

- `player`: player index, 0 to 3.
- `category`: column, 0 to 5, that selects the table.
- `choice`: row of that table; MUST be within it, as it is not checked.

Note: EU and EU-X take the label of the current language.

### Equip_LoadEquipmentSelections

```c
void Equip_LoadEquipmentSelections(s32 player);
```

Pointer hazard: The write index is not bounded: owning more rows than a group has columns spills into later columns and, past column 5, into the panel fields after `values`.

Presets a player's columns from the weapons the player already owns.

Behavior:

- For the bonus, special and main weapon tables, stores the index of each owned row in that group's consecutive columns. Columns with no owned row keep their value. Mode 0 does nothing.

Parameters:

- `player`: player index, 0 to 3.

Note: Groups start at columns 0, 4 and 2 (bonus, special, main), or 0, 2 and 1 in mode 1.

### Equip_ApplySelectedPlayerLoadouts

```c
void Equip_ApplySelectedPlayerLoadouts(void);
```

Turns the column choices of every mode 2 player into owned weapons and loadout levels.

Behavior:

- For each of the four players that is enabled and in mode 2, clears all 22 weapon flags and levels, marks the weapon of columns 0-4 owned at levels 1 to 5 by rising column, then marks weapon 0 owned at level 0.

### Frontend_ConfirmEquipmentSelection

```c
s32 Frontend_ConfirmEquipmentSelection(void *element, void *eventId, s32 event);
```

Locks in one player's equipment and, when no panel is still open, starts leaving the screen.

Behavior:

- Acts only on an open panel with column 5 selected: sets it confirmed, marks its overlay slot, shows its column widgets and stops the preview update. Once no panel is open, applies all loadouts and sets the screen to state 5 with timer 4.

Parameters:

- `element`: unused.
- `eventId`: unused.
- `event`: event word; the low 16 bits are the player index.

Returns: always 0.

Note: The next screen is 20, 15 or 10 for controller modes 0, 2 and 3.
Note: In other controller modes the next screen value is left unchanged.

---

## Related

- Uses: [player_join_requests](../../Include/Common/player_join_requests.md), [frontend_drawmodelpreview](../../Include/Frontend/frontend_drawmodelpreview.md), [results_player_panels](../../Include/Frontend/results_player_panels.md), [ovl1_j](../../Include/Pakinterfacescreen/ovl1_j.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
