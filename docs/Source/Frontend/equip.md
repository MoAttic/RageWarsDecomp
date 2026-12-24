<!-- cakeunbake:generated, do not edit by hand -->

[Prev](achievement.md) | [Up](../../Home.md) | [Next](focus.md)

# equip

Source: `Source/Frontend/equip.c`

## Data

### struct EquipEntry

```c
struct EquipEntry
```

No docblock yet.

## Functions

### Equip_MoveEquipmentColumn

```c
void Equip_MoveEquipmentColumn(s32 player, s32 direction);
```

Moves a player's column cursor on the equipment screen one step, dimming the old column, wrapping at the ends and skipping columns 3 to 4 in mode 1, then redraws it.

Behavior:

- Shifts the player's highlighted equipment column by one step and redraws it. The cursor wraps at both ends.

Parameters:

- `player`: index of the player whose cursor moves.
- `direction`: 1 steps back, any other value steps forward.

### Equip_CycleEquipmentChoice

```c
void Equip_CycleEquipmentChoice(s32 player, s32 step);
```

Steps the selected column's equipment choice by the given amount, skipping values another column in the group already holds and the locked weapon 15.

Behavior:

- Changes the item picked in the highlighted column. Items already chosen in another column of the group and the locked weapon are never offered.

Parameters:

- `player`: index of the player whose loadout changes.
- `step`: amount added to the choice, negative to go back.

### Equip_ActivateEquipmentPanel

```c
void Equip_ActivateEquipmentPanel(s32 player);
```

Opens a player's loadout panel: hides the panel and option widgets, dims every column label, redraws the column choices for the panel's mode and highlights the selected column.

Behavior:

- Opens the player's loadout panel with the first column highlighted and every column showing its current choice.

Parameters:

- `player`: index of the player whose panel opens.

### Equip_ShowEquipChoice

```c
void Equip_ShowEquipChoice(s32 player, s32 category, s32 choice);
```

Redraws a player's equipment row for one column, picking the item table by mode and category, setting the badge model and panel label, or clearing both for column 5 or an unknown category.

Behavior:

- Shows the chosen item of one column as a badge model with a text label. A column with no valid item is shown blank.

Parameters:

- `player`: index of the player whose row is drawn.
- `category`: column whose table is used.
- `choice`: row index inside that table.

### Equip_LoadEquipmentSelections

```c
void Equip_LoadEquipmentSelections(s32 player);
```

Fills a player's column values with the table rows whose weapons the player already owns, for the bonus, special and main weapon columns.

Behavior:

- Presets each column of the player to the table entry whose weapon the player already owns.

Parameters:

- `player`: index of the player whose selections are loaded.

### Equip_ApplySelectedPlayerLoadouts

```c
void Equip_ApplySelectedPlayerLoadouts(void);
```

Rebuilds the weapon ownership and loadout levels of every enabled player in mode 2 from their chosen column values, always keeping item 0 owned.

Behavior:

- Turns the column picks of every enabled player into the weapons they own and the levels they start with. The first item stays owned.

### Frontend_ConfirmEquipmentSelection

```c
s32 Frontend_ConfirmEquipmentSelection(void *element, void *eventId, s32 event);
```

Confirms a player's equipment: shows the option widgets, starts the preview transform and, once every panel is confirmed, applies all loadouts and sets the start delay by controller mode.

Behavior:

- Locks in one player's equipment. When every player has confirmed, the loadouts are applied and the match start countdown begins.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `event`: event word whose low 16 bits give the player index.

Returns: always zero.

---

## Related

- Uses: [player_join_requests](../../Include/Common/player_join_requests.md), [frontend_drawmodelpreview](../../Include/Frontend/frontend_drawmodelpreview.md), [ovl1_j](../../Include/Pakinterfacescreen/ovl1_j.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
