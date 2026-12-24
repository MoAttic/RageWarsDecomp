<!-- cakeunbake:generated, do not edit by hand -->

[Prev](decoder.md) | [Up](../../../Home.md) | [Next](soundinfo.md)

# sequencer

Source: `Include/Engine/Audio/sequencer.h`, `Source/Engine/Audio/sequencer.c`

## Data

### struct MusicFadeState

```c
struct MusicFadeState
```

Fade state of a music track.

Behavior:

- After an 0x18 byte header it holds the playback state, the fade mode, the current MIDI volume, the base volume, the requested sequence, the volume, the fade duration and the per frame fade step.

### struct MusicStopState

```c
struct MusicStopState
```

Stop state view of a music track.

Behavior:

- Exposes the sequence player at offset 0x14 and the stop sentinel at 0x28.

### struct AudioParamsD844

```c
struct AudioParamsD844
```

Creation parameters of the music sequence player.

Behavior:

- Holds the voice and update counts, the kind, the heap context and three value words.

### struct AudioStateD844

```c
struct AudioStateD844
```

State of the music player.

Behavior:

- Holds the root, the allocation and player pointers, the mode, flags, timer, index, counter and four float parameters.

## Functions

### fade_rate

```c
static inline f32 fade_rate(Track *track,f32 time,f32 rate);
```

Stores the length of a fade and computes the volume it drops per step.

Parameters:

- `track`: Track that fades.
- `time`: Length of the fade.
- `rate`: Steps per unit of time.

Returns: Volume change per step.

### Audio_UpdateMusicPlayback

```c
void Audio_UpdateMusicPlayback(Track *queue);
```

Runs one frame of the music playback state machine.

Behavior:

- Switches on the playback state. State 64 selects the requested sequence, attaches it to the sequence player and starts it, or retries for ten frames when it is missing. State 16 follows the playing track's volume with the ducking and gain override and starts a fade when another sequence is requested. State 32 waits for the fade to finish and then moves on to the next request or to idle.

Parameters:

- `queue`: Music track state.

### Audio_InitializeMusicPlayer

```c
void Audio_InitializeMusicPlayer(struct AudioStateD844 *state, struct AudioRootD844 *root);
```

Creates the music sequence player.

Behavior:

- Stores the root, sets the mode to 16, the index to -1 and clears the flags. It allocates the player and its data from the root heap, creates the sequence player with 20 channels and sets the timer to 50, the counter to 0 and the four float parameters to their initial values.

Parameters:

- `state`: Music player state.
- `root`: Audio root that owns the heap.

### Audio_UpdateMusicFade

```c
void Audio_UpdateMusicFade(void *queue);
```

Steps the music fade or the gain override each frame.

Behavior:

- When the fade flag 2 is set it applies the volume, lowers it by the fade step and stops the sequence at zero with flag 4 set. Otherwise, with the gain override on, it moves the current gain toward the target gain and clamps it at the target.

Parameters:

- `queue`: Music track state.

### Audio_LoadMusicSequence

```c
s32 Audio_LoadMusicSequence(Track *state, s32 index);
```

Finds and selects a music sequence by index.

Behavior:

- Looks the index up in the sorted resource index, reads the song's command record and sequence data, stores the base volume and the fade duration, falling back to a default duration when it is not positive, and stores the sequence header. Returns whether it was found.

Parameters:

- `state`: Music track state.
- `index`: Music index.

Returns: Nonzero when the sequence was found.

### Audio_FadeOutMusic

```c
void Audio_FadeOutMusic(MusicFadeState *musicState);
```

Starts the fade out of the current music.

Behavior:

- Sets the fade mode to 2 and the playback state to 32 and computes the current MIDI volume. It keeps the fade duration at 0.1 or more, clears the requested sequence and sets the step so the volume reaches zero over the duration at 60 frames a second.

Parameters:

- `musicState`: Music fade state.

### Audio_EnableMusicGainOverride

```c
void Audio_EnableMusicGainOverride(Track *track);
```

Turns on the gain override of a track.

Behavior:

- Sets the override flag and clears the fade reset value.

Parameters:

- `track`: Music track.

### Audio_DisableMusicGainOverride

```c
void Audio_DisableMusicGainOverride(Track *track);
```

Clears the track's gain override and restores its fade reset value to g_defaultMusicGain.

Behavior:

- Sets the fade reset value to the default music gain and clears the override flag.

Parameters:

- `track`: Music track.

### Audio_StopMusic

```c
void Audio_StopMusic(s32 a);
```

Stops the music immediately.

Behavior:

- Sets the stop sentinel to -1 and stops the sequence player.

Parameters:

- `a`: Music stop state.

### Sequencer_SelectTrackSequence

```c
void *Sequencer_SelectTrackSequence(Track *state, s32 index);
```

Finds the sequence of a track by index.

Behavior:

- Looks the index up in the sorted resource index, stores the song's base volume and fade duration with a fallback when it is not positive, and returns the sequence data, or null when not found.

Parameters:

- `state`: Music track state.
- `index`: Sequence index.

Returns: The sequence data, or null.

### Sequencer_SetTrackVolume

```c
void Sequencer_SetTrackVolume(void *trackState, f32 volume);
```

Sets the volume of a track.

Behavior:

- Scales the volume, applies it to the sequence player and stores the unscaled value as the current volume.

Parameters:

- `trackState`: Music track.
- `volume`: Requested volume.

### Sequencer_UpdateTrackVolume

```c
void Sequencer_UpdateTrackVolume(void *trackState);
```

Recomputes and applies the effective volume of a track.

Behavior:

- With the gain override on it uses the context volume, the base volume and the current gain. Otherwise it uses the base volume times the context volume, reduced by 0.7 while dialog is enabled. It applies the volume to the sequence player when it changed.

Parameters:

- `trackState`: Music track.

### Sequencer_AttachTrackSequence

```c
void Sequencer_AttachTrackSequence(Track *track);
```

Attaches the track's sequence to its player.

Behavior:

- Creates the sequence from the MIDI header, sets it and the sound bank on the player, clears the effect mix of the 20 channels and sets the starting volume from the base volume and the context volume.

Parameters:

- `track`: Music track.

---

## Related

- Uses: [heap_arena](../../../Include/Common/heap_arena.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [soundvoicepool](../../../Include/Common/soundvoicepool.md), [vector4f](../../../Include/Common/vector4f.md), [types](../../../Include/types.md), [Source/Engine/session](../session.md)
- Used By: none
- Related Blobs: none
