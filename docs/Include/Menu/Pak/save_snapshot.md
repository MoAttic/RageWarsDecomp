<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Misc/cmenuprofile_opentimedplayerdialog.md) | [Up](../../../Home.md) | [Next](snapshot_payload.md)

# save_snapshot

Source: `Include/Menu/Pak/save_snapshot.h`

## Data

### struct Copy70

```c
struct Copy70
```

The 0x70 byte player block of a snapshot, and the notes on how the snapshot is laid out. The Controller Pak game snapshot Snapshot_CreateSaveSnapshot fills: a header, the 0x70-byte player block, the 0x584-byte world copy and a 4-byte name. g_worldSnapshotNoteBytes bytes of note data follow it, so a saved snapshot note is g_worldSnapshotNoteBytes + sizeof(SaveSnapshot) bytes (Snapshot_SaveSnapshotAndClose, Snapshot_CheckControllerPak).

Behavior:

- Holds the saved game state of a snapshot, its sizes, view, player block, world copy and name, which the pak menus write to and read from a note.

### struct Copy584

```c
struct Copy584
```

The 0x584 byte world block of a snapshot.

Behavior:

- Holds the world state copied into a saved snapshot.

### struct SaveSnapshot

```c
struct SaveSnapshot
```

The Controller Pak game snapshot, a header, the player block, the world copy and a name.

Behavior:

- Holds one saved game state that Snapshot_CreateSaveSnapshot fills and the note browser restores.

### struct SaveSnapshotTrailer

```c
struct SaveSnapshotTrailer
```

The checksum word that follows a snapshot and its note data.

Behavior:

- Holds the checksum the pak menus store after the note bytes of a saved snapshot.

## Functions

None.

---

## Related

- Uses: [types](../../types.md)
- Used By: [snapshot_payload](snapshot_payload.md)
- Related Blobs: none
