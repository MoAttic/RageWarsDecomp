<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_action_prompt.md) | [Up](../../Home.md) | [Next](pak_load.md)

# pak_directory_views

Source: `Include/Menu/pak_directory_views.h`

## Data

### struct PakDirectoryEntryKindView

```c
struct PakDirectoryEntryKindView
```

Partial view of a pak directory entry with its kind byte at offset 0x11 and its subtype after it.

Behavior:

- Tells the pak browser what kind of note a directory entry holds.

### struct Device

```c
struct Device
```

An opaque 0x68 byte pak device record.

Behavior:

- Reserves the space of one controller pak device that the pak code passes around as one block.

### struct PakDirectory

```c
struct PakDirectory
```

A pak directory with its free note count and its 16 note states.

Behavior:

- Lists the notes on a controller pak and how many more fit, which the pak browser reads to show the directory.

## Functions

None.

---

## Related

- Uses: [note_state](../Common/note_state.md), [types](../types.md)
- Used By: [note](../../Source/Menu/Pak/note.md), [track_angles](../../Source/Menu/track_angles.md)
- Related Blobs: none
