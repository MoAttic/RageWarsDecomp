<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_enter_player_options.md) | [Up](../../Home.md) | [Next](pak_player_panel.md)

# pak_menu

Source: `Include/Common/pak_menu.h`

## Data

### struct PakNotesMenuItem

```c
struct PakNotesMenuItem
```

No docblock yet.

Behavior:

- Holds one 0x28 byte Controller Pak menu item record with its flags word.

### struct Shared_PakMenu

```c
struct Shared_PakMenu
```

No docblock yet.

Behavior:

- Holds the shared menu passed to note enumeration and note selection callbacks, with its state, items, dialog data, player and owner slot.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md)
- Used By: [frontend_video_mode](frontend_video_mode.md), [runtime_declarations](runtime_declarations.md), [pak_load](../Menu/pak_load.md)
- Related Blobs: none
