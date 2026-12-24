<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_player_panel.md) | [Up](../../Home.md) | [Next](pak_save_text.md)

# pak_profile_load

Source: `Include/Common/pak_profile_load.h`

## Data

### struct OwnerPakBeginProfileLoad

```c
struct OwnerPakBeginProfileLoad
```

No docblock yet.

Behavior:

- Views the owner of a profile load and exposes its flags word at offset 0x328.

### struct PakRecord

```c
struct PakRecord
```

No docblock yet.

Behavior:

- Holds one pak slot record with a present flag and a 104 byte pak status block.

## Functions

None.

---

## Related

- Uses: [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [pak_load](../Menu/pak_load.md), [Source/Engine/session](../../Source/Engine/session.md), [note](../../Source/Menu/Pak/note.md)
- Related Blobs: none
