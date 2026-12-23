<!-- cakeunbake:generated, do not edit by hand -->

[Prev](snapshot_layouts.md) | [Up](../../../Home.md) | [Next](../../Multi/initial_layouts.md)

# snapshot_payload

Source: `Include/Menu/Pak/snapshot_payload.h`

## Data

### struct PakSnapshotHeader

```c
struct PakSnapshotHeader
```

A snapshot payload starts with its total length (the last word of that length is the stored checksum), followed by the number of note bytes it saved.

Behavior:

- Tells a reader how long a snapshot payload is and how many note bytes it holds.

### struct PreviewTextValue

```c
struct PreviewTextValue
```

The text value of a pak preview: a halfword shown as a number.

Behavior:

- Gives the pak menu the number it prints beside a preview.

### struct ControllerPakPayload

```c
struct ControllerPakPayload
```

The block the Controller Pak menus currently work on. Each reader sees it as one record kind: the raw bytes read from a note, its header, the saved game snapshot, or a preview shown in the menu.

Behavior:

- Lets every pak menu step read the same block as raw bytes, a header, a saved snapshot or a preview.

## Functions

None.

---

## Related

- Uses: [save_snapshot](save_snapshot.md), [pak_preview_views](../pak_preview_views.md), [types](../../types.md)
- Used By: [snapshot](../../../Source/Menu/Pak/snapshot.md), [timer](../../../Source/Menu/Pak/timer.md)
- Related Blobs: none
