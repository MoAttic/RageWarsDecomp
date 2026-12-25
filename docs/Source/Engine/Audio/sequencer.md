<!-- cakeunbake:generated, do not edit by hand -->

[Prev](decoder.md) | [Up](../../../Home.md) | [Next](soundinfo.md)

# sequencer

Source: `Include/Engine/Audio/sequencer.h`, `Source/Engine/Audio/sequencer.c`

## Data

### struct MusicFadeState

```c
struct MusicFadeState
```

Music track as the fade out call names it.

Behavior:

- Wraps the track record, so a fade out changes the playback state, fade flags, volumes and fade step of the track itself.

### struct AudioStateD844

```c
struct AudioStateD844
```

Music track as the player initialization names it.

Behavior:

- Wraps the track record that initialization fills with its player, sequence object and default gains.

## Functions

### fade_rate

```c
static inline f32 fade_rate(Track *track,f32 time,f32 rate);
```

Stores the length of a fade and computes the volume it drops per step.

Behavior:

- Writes time to track->fadeDuration and divides track->fadeStartVolume by time * rate.

Parameters:

- `track`: Track that fades.
- `time`: Fade length in seconds, MUST NOT be zero.
- `rate`: Steps per second.

Returns: Volume change per step.

### Audio_UpdateMusicPlayback

```c
void Audio_UpdateMusicPlayback(Track *queue);
```

Runs one frame of the music playback state machine.

Behavior:

- State 64 loads the requested sequence (16 when it is -1, 256 when it is not found); 128 attaches and starts it and records it in g_musicRequestedTrack; 256 returns to 64 after ten frames, or to 128 on flag 8; 32 waits for fade flag 4, then moves to 64 or 16. State 16 and any other state apply the track volume, ducked during dialog or scaled by the gain override, and on a new request start a fade or go to 64. A stopped player resets the request to 0.

Parameters:

- `queue`: Music track state; playbackState, flags and volumes are updated.

### Audio_InitializeMusicPlayer

```c
void Audio_InitializeMusicPlayer(struct AudioStateD844 *state, struct AudioRootD844 *root);
```

Pointer hazard: The heap allocations are not checked.

Creates the compact MIDI sequence player of a music track.

Behavior:

- Sets the playback state to 16, the requested sequence to -1 and the flags to 0. Allocates the player and its sequence object from the root heap, creates the player with 20 voices, 192 events and 20 channels, and sets base volume 50, the gain override off and the default fade and gain floats.

Parameters:

- `state`: Music track state to initialize.
- `root`: Audio root that owns the heap.

### Audio_UpdateMusicFade

```c
void Audio_UpdateMusicFade(void *queue);
```

Steps the music fade out or the override gain once per frame.

Behavior:

- With flag 2 set, sends the fade volume to the player, lowers it by fadeStep and at zero stops the player and sets flag 4. Otherwise, with the gain override on, moves overrideGain toward targetGain by g_musicFadeGainStep downward or 1/60 upward, without overshooting.

Parameters:

- `queue`: Music track state (Track).

### Audio_LoadMusicSequence

```c
s32 Audio_LoadMusicSequence(Track *state, s32 index);
```

Loads the header and settings of a music sequence into a track.

Behavior:

- Looks the index up in the context's sorted sequence list. When found it stores the base volume and fade duration, using g_musicSequenceFallbackDuration when the duration is not positive. It stores the sequence data as midiHeader, or NULL when not found. Playback is not started.

Parameters:

- `state`: Music track state.
- `index`: Music sequence index.

Returns: 1 when midiHeader was set to a non-null pointer, otherwise 0.

### Audio_FadeOutMusic

```c
void Audio_FadeOutMusic(MusicFadeState *musicState);
```

Starts the fade out of the current music.

Behavior:

- Sets fade flag 2 and playback state 32, converts the current volume to MIDI units (times 32767), raises the fade duration to at least 0.1 seconds, sets the requested sequence to 0 and sets the step that reaches zero over the duration at 60 frames a second.

Parameters:

- `musicState`: Music track state.

### Audio_EnableMusicGainOverride

```c
void Audio_EnableMusicGainOverride(Track *track);
```

Turns on the gain override of a track and aims its gain at silence.

Behavior:

- Sets gainOverride to 1 and targetGain to 0; Audio_UpdateMusicFade then ramps overrideGain toward 0.

Parameters:

- `track`: Music track.

### Audio_DisableMusicGainOverride

```c
void Audio_DisableMusicGainOverride(Track *track);
```

Turns off the gain override of a track.

Behavior:

- Sets targetGain to g_defaultMusicGain and clears gainOverride. overrideGain keeps its current value.

Parameters:

- `track`: Music track.

### Audio_StopMusic

```c
void Audio_StopMusic(Track *track);
```

Stops the music immediately.

Behavior:

- Sets the requested sequence to -1 and stops the sequence player.

Parameters:

- `track`: Music track.

### Sequencer_SelectTrackSequence

```c
void *Sequencer_SelectTrackSequence(Track *state, s32 index);
```

Fetches the data of a music sequence and applies its settings to a track.

Behavior:

- Looks the index up in the context's sorted sequence list. When found it stores the base volume and fade duration, using g_sequencerFallbackDuration when the duration is not positive. midiHeader is not changed.

Parameters:

- `state`: Music track state.
- `index`: Sequence index.

Returns: The sequence data, or NULL when the index is not listed.

### Sequencer_SetTrackVolume

```c
void Sequencer_SetTrackVolume(void *trackState, f32 volume);
```

Sets the volume of a track directly.

Behavior:

- Sends volume times g_sequencerVolumeScale to the sequence player and stores the unscaled value in currentVolume.

Parameters:

- `trackState`: Music track (Track).
- `volume`: Requested volume in track units.

### Sequencer_UpdateTrackVolume

```c
void Sequencer_UpdateTrackVolume(void *trackState);
```

Recomputes and applies the effective volume of a track.

Behavior:

- With the gain override on, uses base volume, context volume and overrideGain and always applies the result. Otherwise uses base times context volume, scaled by 0.7 while dialog is enabled, and applies it only when it differs from currentVolume. Applying sets the player volume and currentVolume.

Parameters:

- `trackState`: Music track (Track).

### Sequencer_AttachTrackSequence

```c
void Sequencer_AttachTrackSequence(Track *track);
```

Attaches the track's loaded sequence to its player.

Behavior:

- Builds the sequence from midiHeader, sets it and the sound bank on the player, clears the effect mix of 20 channels, then sets the player volume and currentVolume from the base and context volumes. It does not start playback.

Parameters:

- `track`: Music track with a non-null midiHeader.

---

## Related

- Uses: [heap_arena](../../../Include/Common/heap_arena.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [soundvoicepool](../../../Include/Common/soundvoicepool.md), [vector4f](../../../Include/Common/vector4f.md), [types](../../../Include/types.md), [Source/Engine/session](../session.md)
- Used By: [audioworld](audioworld.md)
- Related Blobs: none
