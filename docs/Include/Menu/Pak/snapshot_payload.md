<!-- cakeunbake:generated, do not edit by hand -->

[Prev](save_snapshot.md) | [Up](../../../Home.md) | [Next](../../Multi/initial_layouts.md)

# snapshot_payload

Source: `Include/Menu/Pak/snapshot_payload.h`

## Data

### struct PakSnapshotHeader

```c
struct PakSnapshotHeader
```

A snapshot payload starts with its total length, the last word of which is the checksum, then the number of note bytes saved.

Behavior:

- A reader MUST verify both before using the payload.

### struct PreviewTextValue

```c
struct PreviewTextValue
```

A saved snapshot up to its respawn health, printed beside a preview.

Behavior:

- The pak menu MUST show the value as a number.

### struct ControllerPakPayload

```c
struct ControllerPakPayload
```

The block the Controller Pak menus work on, read as bytes, header, snapshot or preview.

Behavior:

- Readers MUST choose the view that matches what was loaded.

## Functions

None.

---

## Related

- Uses: [save_snapshot](save_snapshot.md), [pak_preview_views](../pak_preview_views.md), [types](../../types.md)
- Used By: [snapshot](../../../Source/Menu/Pak/snapshot.md), [timer](../../../Source/Menu/Pak/timer.md)
- Related Blobs: none
