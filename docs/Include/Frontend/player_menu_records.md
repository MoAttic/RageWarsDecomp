<!-- cakeunbake:generated, do not edit by hand -->

[Prev](node_layouts.md) | [Up](../../Home.md) | [Next](playmodemenu_state.md)

# player_menu_records

Source: `Include/Frontend/player_menu_records.h`

## Data

### struct MenuFrontendUpdatePlayModeMenu

```c
struct MenuFrontendUpdatePlayModeMenu
```

Partial view of the play mode menu whose list widget pointer sits at offset 0x44.

Behavior:

- Gives the play mode update access to the list widget it highlights.

### struct ControllerPortView

```c
struct ControllerPortView
```

Partial view of a controller record whose port number sits at offset 4.

Behavior:

- Lets the player menus read which controller port a record belongs to.

### struct ControllerInitStatusBytes

```c
struct ControllerInitStatusBytes
```

Four bytes of controller initialization status holding an id, a team and a slot.

Behavior:

- Reports which id, team and slot a controller took when the player menus initialized it.

### struct FrontendKeySlotEntry

```c
struct FrontendKeySlotEntry
```

One 0x70 byte key unlock entry that leads with its key value.

Behavior:

- Lets the unlock screen read the key id of each entry in the key table.

### struct PlayerFrontendCountOpenPlayerSlots

```c
struct PlayerFrontendCountOpenPlayerSlots
```

Partial view of a 0x96 byte player slot whose active flag sits at offset 0x78.

Behavior:

- Lets the slot counter tell which player slots are in use.

### struct PlayerRecord

```c
struct PlayerRecord
```

One saved player profile of 400 bytes.

Behavior:

- Holds a player profile as one block that the profile menus copy to and from the controller pak.

### struct RecordCMenuProfileUpdateProfileModeLabel

```c
struct RecordCMenuProfileUpdateProfileModeLabel
```

Partial view of a profile record whose mode byte sits at offset 0x7B.

Behavior:

- Lets the profile menu read the mode that decides which label it shows.

### struct OwnerCMenuProfileUpdateProfileModeLabel

```c
struct OwnerCMenuProfileUpdateProfileModeLabel
```

Partial view of the profile menu whose profile record pointer sits at offset 0x5D8.

Behavior:

- Gives the label update access to the profile record the menu currently shows.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [player_item_inventory](../Common/player_item_inventory.md), [runtime_declarations](../Common/runtime_declarations.md), [frontend_address_symbols](frontend_address_symbols.md)
- Related Blobs: none
