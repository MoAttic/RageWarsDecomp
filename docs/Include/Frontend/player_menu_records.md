<!-- cakeunbake:generated, do not edit by hand -->

[Prev](node_layouts.md) | [Up](../../Home.md) | [Next](playmodemenu_state.md)

# player_menu_records

Source: `Include/Frontend/player_menu_records.h`

## Data

### struct MenuFrontendUpdatePlayModeMenu

```c
struct MenuFrontendUpdatePlayModeMenu
```

Fade widget that a menu screen keeps as its parent menu, in fade widget layout.

Behavior:

- Screens MUST align their list to the height of the listed widget.

### struct ControllerInitStatusBytes

```c
struct ControllerInitStatusBytes
```

Initialization status of one controller: id, team and slot.

Behavior:

- Controller startup MUST fill all members of a reported controller.

### struct FrontendKeySlotEntry

```c
struct FrontendKeySlotEntry
```

One 0x70 byte character row seen from its unlock key.

Behavior:

- Unlock lookups MUST compare the key and MUST step by the row size.

### struct PlayerRecord

```c
struct PlayerRecord
```

A 400 byte stride over the saved player profiles.

Behavior:

- Indexing MUST step by one whole profile.

### struct RecordCMenuProfileUpdateProfileModeLabel

```c
struct RecordCMenuProfileUpdateProfileModeLabel
```

Head of a player profile up to its control mode.

Behavior:

- The profile menu MUST choose its label from the mode.

### struct OwnerCMenuProfileUpdateProfileModeLabel

```c
struct OwnerCMenuProfileUpdateProfileModeLabel
```

Head of a player record up to its profile pointer.

Behavior:

- The profile menu MUST read the profile through this player.

## Functions

None.

---

## Related

- Uses: [level_actor](../Common/level_actor.md), [vector](../Common/vector.md), [types](../types.md)
- Used By: [player_item_inventory](../Common/player_item_inventory.md), [runtime_declarations](../Common/runtime_declarations.md), [frontend_address_symbols](frontend_address_symbols.md)
- Related Blobs: none
