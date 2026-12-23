<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_menu.md) | [Up](../../Home.md) | [Next](pak_preview_selection.md)

# pak_player_panel

Source: `Include/Common/pak_player_panel.h`

## Data

### struct PakPlayerPanelView

```c
struct PakPlayerPanelView
```

No docblock yet.

Behavior:

- Views a 2920 byte pak player panel and exposes two state words at offsets 0x58 and 0x6C.

### struct PakSavePacketView

```c
struct PakSavePacketView
```

No docblock yet.

Behavior:

- Views a pak menu block and marks where the save packet starts at offset 0x70.

### struct LinkedProfileOwnerRecord

```c
struct LinkedProfileOwnerRecord
```

No docblock yet.

Behavior:

- Views a 400 byte profile record that is linked to an owner and exposes its id, kind, slot and place.

### struct EntryPAKInterfacePulseIdlePanelLabels

```c
struct EntryPAKInterfacePulseIdlePanelLabels
```

No docblock yet.

Behavior:

- Views a pak player panel and exposes its label phase array and window pointer, which the idle pulse animation reads.

### struct PakNameRepeatView

```c
struct PakNameRepeatView
```

No docblock yet.

Behavior:

- Views a pak panel and exposes its state at offset 0x58 and its phase and timer at offset 0xBA0.

### struct IntegerStateBC0

```c
struct IntegerStateBC0
```

No docblock yet.

Behavior:

- Views a pak menu block and exposes the saved profile index at offset 3004.

### struct StatePAKInterfaceBeginLinkedProfileTransfer

```c
struct StatePAKInterfaceBeginLinkedProfileTransfer
```

No docblock yet.

Behavior:

- Views a pak menu block and exposes the window, state, step, next, display, reset and selected fields used to begin a linked profile transfer.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [name](name.md), [archivedata](../Frontend/archivedata.md)
- Related Blobs: none
