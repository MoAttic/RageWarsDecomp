<!-- cakeunbake:generated, do not edit by hand -->

[Prev](decoder.md) | [Up](../../../Home.md) | [Next](soundinfo.md)

# sequencer

Source: `Include/Engine/Audio/sequencer.h`, `Source/Engine/Audio/sequencer.c`

## Data

### struct MusicFadeState

```c
struct MusicFadeState
```

No docblock yet.

### struct MusicStopState

```c
struct MusicStopState
```

No docblock yet.

### struct AudioParamsD844

```c
struct AudioParamsD844
```

No docblock yet.

### struct AudioStateD844

```c
struct AudioStateD844
```

No docblock yet.

## Functions

### fade_rate

```c
static inline f32 fade_rate(Track *track,f32 time,f32 rate);
```

No docblock yet.

### Audio_UpdateMusicPlayback

```c
void Audio_UpdateMusicPlayback(Track *queue);
```

No docblock yet.

### Audio_InitializeMusicPlayer

```c
void Audio_InitializeMusicPlayer(struct AudioStateD844 *state, struct AudioRootD844 *root);
```

No docblock yet.

### Audio_UpdateMusicFade

```c
void Audio_UpdateMusicFade(void *queue);
```

No docblock yet.

### Audio_LoadMusicSequence

```c
s32 Audio_LoadMusicSequence(Track *state, s32 index);
```

No docblock yet.

### Audio_FadeOutMusic

```c
void Audio_FadeOutMusic(MusicFadeState *musicState);
```

No docblock yet.

### Audio_EnableMusicGainOverride

```c
void Audio_EnableMusicGainOverride(Track *track);
```

No docblock yet.

### Audio_DisableMusicGainOverride

```c
void Audio_DisableMusicGainOverride(Track *track);
```

Clears the track's gain override and restores its fade reset value to g_defaultMusicGain.

### Audio_StopMusic

```c
void Audio_StopMusic(s32 a);
```

No docblock yet.

### Sequencer_SelectTrackSequence

```c
void *Sequencer_SelectTrackSequence(Track *state, s32 index);
```

No docblock yet.

### Sequencer_SetTrackVolume

```c
void Sequencer_SetTrackVolume(void *trackState, f32 volume);
```

No docblock yet.

### Sequencer_UpdateTrackVolume

```c
void Sequencer_UpdateTrackVolume(void *trackState);
```

No docblock yet.

### Sequencer_AttachTrackSequence

```c
void Sequencer_AttachTrackSequence(Track *track);
```

No docblock yet.

---

## Related

- Uses: [heap_arena](../../../Include/Common/heap_arena.md), [music_track_volume](../../../Include/Common/music_track_volume.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [soundvoicepool](../../../Include/Common/soundvoicepool.md), [vector4f](../../../Include/Common/vector4f.md), [types](../../../Include/types.md), [Source/Engine/session](../session.md)
- Used By: none
- Related Blobs: none
