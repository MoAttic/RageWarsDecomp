<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_menu.md) | [Up](../../Home.md) | [Next](pak_preview_selection.md)

# pak_player_panel

Source: `Include/Common/pak_player_panel.h`

## Data

### struct LinkedProfileOwnerRecord

```c
struct LinkedProfileOwnerRecord
```

No docblock yet.

Behavior:

- Views a 400 byte profile record that is linked to an owner and exposes its id, kind, slot and place.

### struct PakNameRepeatView

```c
struct PakNameRepeatView
```

No docblock yet.

Behavior:

- Views a pak panel and exposes its state at offset 0x58 and its phase and timer at offset 0xBA0.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [name](name.md), [archivedata](../Frontend/archivedata.md)
- Related Blobs: none
