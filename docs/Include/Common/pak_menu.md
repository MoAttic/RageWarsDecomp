<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_enter_player_options.md) | [Up](../../Home.md) | [Next](pak_player_panel.md)

# pak_menu

Source: `Include/Common/pak_menu.h`

## Data

### struct Shared_PakMenu

```c
struct Shared_PakMenu
```

The menu block of a Controller Pak screen as its callbacks see it.

Behavior:

- Note enumeration and selection callbacks reach the cursor, entries, follow-up dialog, player and controller through it.

Invariants:

- The layout is that of the head of MenuBuildState.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md)
- Used By: [frontend_video_mode](frontend_video_mode.md), [runtime_declarations](runtime_declarations.md), [pak_load](../Menu/pak_load.md)
- Related Blobs: none
