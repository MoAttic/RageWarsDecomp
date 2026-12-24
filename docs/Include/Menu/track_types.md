<!-- cakeunbake:generated, do not edit by hand -->

[Prev](track_tables.md) | [Up](../../Home.md) | [Next](widget_records.md)

# track_types

Source: `Include/Menu/track_types.h`

## Data

### struct SharedTrackObjectPrefix

```c
struct SharedTrackObjectPrefix
```

The first 0x50 bytes of a level actor, which track playback saves and restores.

Behavior:

- Gives track playback the position of a tracked actor and a block to put back afterwards.

### struct SharedTrackObject

```c
struct SharedTrackObject
```

A level actor as track playback reads it: its saved prefix, scale, rotation and yaw.

Behavior:

- Holds the position and facing that track playback reads for an actor.

### struct SharedTrackCamera

```c
struct SharedTrackCamera
```

A tracked camera with its distance, pitch and position.

Behavior:

- Holds the camera placement that track playback writes each frame.

## Functions

None.

---

## Related

- Uses: [sharedplayer](../Common/sharedplayer.md), [vector4f](../Common/vector4f.md), [types](../types.md)
- Used By: none
- Related Blobs: none
