<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_player_panel.md) | [Up](../../Home.md) | [Next](pak_save_text.md)

# pak_profile_load

Source: `Include/Common/pak_profile_load.h`

## Data

### struct OwnerPakBeginProfileLoad

```c
struct OwnerPakBeginProfileLoad
```

The entries of the profile load menu, up to the flags of entry 20.

Behavior:

- The load handlers MUST treat the owner of the menu as its entry array.

### struct PakRecord

```c
struct PakRecord
```

One pak slot record with its present flag and motor file system handle.

Behavior:

- A probe MUST set present only when the handle was initialised.

## Functions

None.

---

## Related

- Uses: [sharedplayer](sharedplayer.md), [built_menu](../Menu/built_menu.md), [types](../types.md)
- Used By: [pak_load](../Menu/pak_load.md), [Source/Engine/session](../../Source/Engine/session.md), [note](../../Source/Menu/Pak/note.md)
- Related Blobs: none
