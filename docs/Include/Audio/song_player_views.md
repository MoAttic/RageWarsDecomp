<!-- cakeunbake:generated, do not edit by hand -->

[Prev](list_and_channel_views.md) | [Up](../../Home.md) | [Next](synth_player_and_voice_records.md)

# song_player_views

Source: `Include/Audio/song_player_views.h`

## Data

### struct SongHeader

```c
struct SongHeader
```

Tempo and volume of a song.

Behavior:

- A song starts at the tempo and volume this header holds.

### struct DialogGroupPlayer

```c
struct DialogGroupPlayer
```

Dialog player as group requests and stops use it.

Behavior:

- Dialog group playback reads and writes the bank, request, state, group, song, speed, pan and sound id through this layout.

### struct DialogPlaybackPlayer

```c
struct DialogPlaybackPlayer
```

Dialog player as the playback update uses it.

Behavior:

- Dialog playback reads and writes the bank, state, group, song, speed, pan, sound id, tempo scale and effect mix through this layout.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [RAXPlayer](../../Source/Engine/Audio/RAXPlayer.md)
- Related Blobs: none
