<!-- cakeunbake:generated, do not edit by hand -->

[Prev](RAXPlayer.md) | [Up](../../../Home.md) | [Next](audioworld.md)

# T2SoundElement

Source: `Source/Engine/Audio/T2SoundElement.c`

## Data

None.

## Functions

### SoundElement_InitializeContext

```c
void SoundElement_InitializeContext(void);
```

Brings up the game's single audio context and the audio system behind it.

Behavior:

- Passes the global context to Sound_InitializeContext, which sets up the lock, heap, synthesizer and sound player, loads the sound tables and marks audio as initialized.

### SoundElement_PlaySoundAtPosition

```c
s32 SoundElement_PlaySoundAtPosition(s16 track, CVector3 soundPosition, s32 position, s32 ownerId);
```

Pointer hazard: A followed position address MUST stay valid while the sound plays.

Plays a game sound at a world position, unless the session is blocking transitions.

Behavior:

- When blocked nothing plays. Otherwise it plays the sound on the global context, which takes a new play id and starts or queues the sound's voices.

Parameters:

- `track`: Sound id.
- `soundPosition`: Starting world position.
- `position`: Address of a CVector3 the voices follow, or 0 to stay at soundPosition.
- `ownerId`: Owner key later matched by StopAudioBySecondaryValue, or -1 for none.

Returns: The play id, or -1 when nothing plays.

### SoundElement_PlayPositionedSoundWithScale

```c
s32 SoundElement_PlayPositionedSoundWithScale(s32 trackId, CVector3 soundPosition, s32 spatialMode, s32 ownerId, f32 playbackScale);
```

Pointer hazard: A followed position address MUST stay valid while the sound plays.

Plays a game sound at a world position with its own volume scale.

Behavior:

- When the session blocks transitions nothing plays. Otherwise it plays on the global context with the gain scale set to playbackScale for the call, then restored.

Parameters:

- `trackId`: Sound id, truncated to 16 bits.
- `soundPosition`: Starting world position.
- `spatialMode`: Address of a CVector3 the voices follow, or 0.
- `ownerId`: Owner key, or -1 for none.
- `playbackScale`: Volume scale of this sound.

Returns: The play id, or -1 when nothing plays.

### SoundElement_PlayFlatSound

```c
s32 SoundElement_PlayFlatSound(s32 track);
```

Plays a sound at the origin, following nothing and with no owner, as used for interface cues.

Behavior:

- When the session blocks transitions nothing plays. Otherwise it sets the voice mix value to 1 for the call, plays the sound at the zero vector and restores the previous value.

Parameters:

- `track`: Sound id, truncated to 16 bits.

Returns: The play id, or -1 when nothing plays.

### SoundElement_PlayInstrumentAtPosition

```c
s32 SoundElement_PlayInstrumentAtPosition(s32 index, CVector3 position, s32 voiceParameter);
```

Pointer hazard: A followed position address MUST stay valid while the sound plays.

Plays an entry of the instrument table at a world position.

Behavior:

- When the session blocks transitions nothing plays. Otherwise it plays the instrument's voices on the global context.

Parameters:

- `index`: Instrument index.
- `position`: Starting world position.
- `voiceParameter`: Address of a CVector3 the voices follow, or 0.

Returns: The play id, or -1 when blocked, out of range or the entry has no voices.

### SoundElement_PlayFlatInstrument

```c
int SoundElement_PlayFlatInstrument(int index);
```

Plays an instrument table entry at the origin, following nothing.

Behavior:

- When the session blocks transitions nothing plays. Otherwise it sets the voice mix value to 1 for the call, plays the instrument at the zero vector and restores the previous value.

Parameters:

- `index`: Instrument index.

Returns: The play id, or -1 when blocked, out of range or the entry has no voices.

### SoundElement_CountOwnerVoices

```c
s32 SoundElement_CountOwnerVoices(s32 owner);
```

Counts the voices still carrying a play id, so a caller can tell when a sound has ended.

Behavior:

- Under the context lock it counts matching voice slots of the global context.

Parameters:

- `owner`: Play id returned when the sound was started.

Returns: The number of matching voices.

### SoundElement_PlayDialogGroup

```c
void SoundElement_PlayDialogGroup(s32 callback);
```

Requests a spoken line from a dialog group, unless the session is blocking transitions.

Behavior:

- Asks the global context's dialog player for a random song of the group at the dialog volume, capped at 1.

Parameters:

- `callback`: Dialog group id.

### SoundElement_StopDialog

```c
void SoundElement_StopDialog(void);
```

Silences the dialog line that is playing.

Behavior:

- Stops the dialog player's sound on the global context under its lock. A pending group is kept and MAY start again.

### SoundElement_StopSoundsByIdentifier

```c
void SoundElement_StopSoundsByIdentifier(s32 soundId);
```

Stops one started sound by its play id.

Behavior:

- Recycles pending sounds and stops the voices of the global context that carry the id. An id of -1 does nothing.

Parameters:

- `soundId`: Play id returned when the sound was started.

### SoundElement_StopAudioByKey

```c
void SoundElement_StopAudioByKey(s32 matchingKey);
```

Stops every playing or pending instance of a sound.

Behavior:

- Under the context lock it stops the matching voices and recycles the matching pending sounds.

Parameters:

- `matchingKey`: Sound id to stop.

### SoundElement_StopAudioBySecondaryValue

```c
void SoundElement_StopAudioBySecondaryValue(s32 matchingValue);
```

Stops the sounds started for an owner, for use before the owner goes away.

Behavior:

- Under the context lock it stops the matching voices and recycles the matching pending sounds.

Parameters:

- `matchingValue`: Owner key given when the sounds were started.

### SoundElement_StopAudioByMask

```c
void SoundElement_StopAudioByMask(s32 matchingFlags);
```

Stops the sounds of whole categories selected by their voice flags.

Behavior:

- Under the context lock it stops voices whose flags intersect the mask and recycles the matching pending sounds.

Parameters:

- `matchingFlags`: Flag mask.

### SoundElement_StopAudioExceptKey

```c
void SoundElement_StopAudioExceptKey(s32 retainedKey);
```

Silences all effects and dialog, optionally sparing one sound.

Behavior:

- Under the context lock it stops every voice and pending sound whose sound id differs from the key, then the dialog player.

Parameters:

- `retainedKey`: Sound id to keep, or -1 to stop everything.

### SoundElement_UpdateContext

```c
void SoundElement_UpdateContext(void);
```

Runs the per-frame upkeep of the game's audio.

Behavior:

- Calls Sound_UpdateAudioContext on the global context: volume settings, voices, pending sounds, dialog, music and the periodic track sound, and advances its frame counter.

### SoundElement_SetTrackAndPeriodicPlayback

```c
void SoundElement_SetTrackAndPeriodicPlayback(int trackId);
```

Chooses the ambient track sound that repeats at the listener, or turns it off.

Behavior:

- Stores the sound id in the global context and enables periodic playback when it is nonzero, otherwise disables it.

Parameters:

- `trackId`: Track sound id, 0 for none.

### SoundElement_SetVoiceMixValue

```c
void SoundElement_SetVoiceMixValue(s32 mixValue);
```

Sets the mix value that newly queued sounds take from the global context.

Behavior:

- Stores the value in the context; sounds queued afterwards copy it.

Parameters:

- `mixValue`: Mix value; the game passes 0 or 1.

### SoundElement_GetMusicPlaybackEnabled

```c
int SoundElement_GetMusicPlaybackEnabled(void);
```

Gets the music sequence the game has asked for, which doubles as its music on/off state.

Behavior:

- Returns the global requested sequence word of the audio context's music state. No side effects.

Returns: The sequence number, 0 after a fade-out, or -1 after music was stopped.

### SoundElement_SetMusicPlaybackEnabled

```c
void SoundElement_SetMusicPlaybackEnabled(s32 a);
```

Requests a music sequence, or fades the music out.

Behavior:

- Does nothing while the session blocks transitions or the value is unchanged. Otherwise it stores the requested sequence, which the sequencer picks up on a later frame, and for 0 starts a fade-out.

Parameters:

- `a`: Music sequence number; 0 for none.

### SoundElement_FadeOutMusic

```c
void SoundElement_FadeOutMusic(void);
```

Lets the current music die away.

Behavior:

- Starts the fade-out of the global context's music, which also clears the requested sequence.

### SoundElement_StopMusic

```c
void SoundElement_StopMusic(void);
```

Cuts the music off at once.

Behavior:

- Stops the sequence player of the global context's music and sets the requested sequence to -1.

### SoundElement_EnableMusicGainOverride

```c
void SoundElement_EnableMusicGainOverride(void);
```

Ducks the music to silence without stopping it.

Behavior:

- Turns on the gain override of the global context's music with a target gain of 0.

### SoundElement_DisableMusicGainOverride

```c
void SoundElement_DisableMusicGainOverride(void);
```

Lifts the music ducking.

Behavior:

- Clears the gain override of the global context's music and restores the default target gain.

### SoundElement_DisablePeriodicSound

```c
void SoundElement_DisablePeriodicSound(void);
```

Stops the track sound from repeating.

Behavior:

- Clears the periodic (spatial audio) enable of the global context.

### SoundElement_EnablePeriodicSound

```c
void SoundElement_EnablePeriodicSound(void);
```

Lets the track sound repeat.

Behavior:

- Sets the periodic (spatial audio) enable of the global context.

### SoundElement_SetListenerCamera

```c
void SoundElement_SetListenerCamera(s32 listenerCameraAddress);
```

Pointer hazard: The context keeps the address; the camera MUST outlive its use.

Sets the camera that positional sound is heard from.

Behavior:

- Stores the camera address in the global context. Starting and updating voices overwrite it with the camera nearest the sound.

Parameters:

- `listenerCameraAddress`: Address of a gameplay camera.

### SoundElement_SetMusicGainScalingEnabled

```c
void SoundElement_SetMusicGainScalingEnabled(s32 enabled);
```

Turns the halving of effect volume, meant for dialog, on or off.

Behavior:

- Stores the flag in the global context; while set, voices that allow gain scaling play at half volume.

Parameters:

- `enabled`: Nonzero to enable.

### SoundElement_SetClampedAudioLevel

```c
void SoundElement_SetClampedAudioLevel(f32 level);
```

Sets the extra effect (reverb) mix applied to voices.

Behavior:

- Clamps the level between 0 and the maximum and stores it, scaled to mixer units, as the global context's effect mix offset.

Parameters:

- `level`: Effect mix level.

### SoundElement_ClearVoiceFlags

```c
void SoundElement_ClearVoiceFlags(void);
```

Detaches every voice from the position it follows.

Behavior:

- Clears the tracked position address of all 17 voice slots of the global context; sounds play on where they are.

### SoundElement_AcquireContextLock

```c
void SoundElement_AcquireContextLock(void);
```

Holds off other users of the audio context.

Behavior:

- Takes the global context's counted lock, blocking while another user holds it. Each call MUST be paired with SoundElement_ReleaseContextLock.

### SoundElement_ReleaseContextLock

```c
void SoundElement_ReleaseContextLock(void);
```

Gives the audio context back after SoundElement_AcquireContextLock.

Behavior:

- Lowers the lock count of the global context and wakes the next waiter, if any.

### SoundElement_HasActiveOrPendingSound

```c
s32 SoundElement_HasActiveOrPendingSound(s32 wantedKey);
```

Tells whether a sound is already playing or waiting, to avoid stacking it.

Behavior:

- Under the context lock it searches the global context's voices and pending sounds.

Parameters:

- `wantedKey`: Sound id to find.

Returns: 1 when found, otherwise 0.

---

## Related

- Uses: [game_session](../../../Include/Common/game_session.md)
- Used By: none
- Related Blobs: none
