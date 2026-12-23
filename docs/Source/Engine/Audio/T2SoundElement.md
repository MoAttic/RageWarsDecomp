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

Calls Sound_InitializeContext with &g_soundElementContext as its argument.

Behavior:

- Calls Sound_InitializeContext on the global context.

### SoundElement_PlaySoundAtPosition

```c
s32 SoundElement_PlaySoundAtPosition(s16 track, CVector3 soundPosition, s32 position, s32 ownerId);
```

Plays a sound at a position through the global context.

Behavior:

- Returns -1 while the session blocks transitions, otherwise plays the sound at the position.

Parameters:

- `track`: Sound id.
- `soundPosition`: Sound position.
- `position`: Spatial mode.
- `ownerId`: Owner key.

Returns: The play id, or -1.

### SoundElement_PlayPositionedSoundWithScale

```c
s32 SoundElement_PlayPositionedSoundWithScale(s32 trackId, CVector3 soundPosition, s32 spatialMode, s32 ownerId, f32 playbackScale);
```

Plays a sound at a position with a volume scale.

Behavior:

- Returns -1 while the session blocks transitions, otherwise plays the sound with the scale.

Parameters:

- `trackId`: Sound id.
- `soundPosition`: Sound position.
- `spatialMode`: Spatial mode.
- `ownerId`: Owner key.
- `playbackScale`: Volume scale.

Returns: The play id, or -1.

### SoundElement_PlayFlatSound

```c
s32 SoundElement_PlayFlatSound(s32 track);
```

Plays a sound without position at the origin.

Behavior:

- Returns -1 while the session blocks transitions. Otherwise it sets the voice mix value to 1, plays the sound at the zero vector and restores the previous mix value.

Parameters:

- `track`: Sound id.

Returns: The play id, or -1.

### SoundElement_PlayInstrumentAtPosition

```c
s32 SoundElement_PlayInstrumentAtPosition(s32 index, CVector3 position, s32 voiceParameter);
```

Plays an instrument sound at a position.

Behavior:

- Returns -1 while the session blocks transitions, otherwise plays the instrument.

Parameters:

- `index`: Instrument index.
- `position`: Sound position.
- `voiceParameter`: Spatial mode for the voices.

Returns: The play id, or -1.

### SoundElement_PlayFlatInstrument

```c
int SoundElement_PlayFlatInstrument(int index);
```

Plays an instrument at the origin.

Behavior:

- Returns -1 while the session blocks transitions. Otherwise it sets the voice mix value to 1, plays the instrument at the zero vector and restores the previous mix value.

Parameters:

- `index`: Instrument index.

Returns: The play id, or -1.

### SoundElement_CountOwnerVoices

```c
s32 SoundElement_CountOwnerVoices(s32 owner);
```

Counts the voices of an owner.

Behavior:

- Counts the voices that belong to the owner in the global context.

Parameters:

- `owner`: Owner key.

Returns: The number of voices.

### SoundElement_PlayDialogGroup

```c
void SoundElement_PlayDialogGroup(s32 callback);
```

Plays a dialog group.

Behavior:

- Does nothing while the session blocks transitions, otherwise starts the group.

Parameters:

- `callback`: Dialog group id.

### SoundElement_StopDialog

```c
void SoundElement_StopDialog(void);
```

Stops the dialog.

Behavior:

- Stops the dialog player of the global context.

### SoundElement_StopSoundsByIdentifier

```c
void SoundElement_StopSoundsByIdentifier(s32 soundId);
```

Stops the sounds of an identifier.

Behavior:

- Stops every voice and pending sound with the id in the global context.

Parameters:

- `soundId`: Sound identifier.

### SoundElement_StopAudioByKey

```c
void SoundElement_StopAudioByKey(s32 matchingKey);
```

Stops the audio with a key.

Behavior:

- Stops the voices and pending sounds with the key.

Parameters:

- `matchingKey`: Key to match.

### SoundElement_StopAudioBySecondaryValue

```c
void SoundElement_StopAudioBySecondaryValue(s32 matchingValue);
```

Stops the audio with a secondary key.

Behavior:

- Stops the voices with the secondary key.

Parameters:

- `matchingValue`: Secondary key to match.

### SoundElement_StopAudioByMask

```c
void SoundElement_StopAudioByMask(s32 matchingFlags);
```

Stops the audio that matches flags.

Behavior:

- Stops the voices whose flags intersect the mask.

Parameters:

- `matchingFlags`: Flag mask.

### SoundElement_StopAudioExceptKey

```c
void SoundElement_StopAudioExceptKey(s32 retainedKey);
```

Stops all audio except a key.

Behavior:

- Stops every voice without the key and the dialog.

Parameters:

- `retainedKey`: Key to keep.

### SoundElement_UpdateContext

```c
void SoundElement_UpdateContext(void);
```

Runs the per-frame update of the global audio context.

Behavior:

- Calls Sound_UpdateAudioContext.

### SoundElement_SetTrackAndPeriodicPlayback

```c
void SoundElement_SetTrackAndPeriodicPlayback(int trackId);
```

Sets the repeating track sound.

Behavior:

- Stores the track id and enables periodic sound when it is not zero, or disables periodic sound when it is zero.

Parameters:

- `trackId`: Track sound id, 0 for none.

### SoundElement_SetVoiceMixValue

```c
void SoundElement_SetVoiceMixValue(s32 mixValue);
```

Sets the voice mix value.

Behavior:

- Stores the value in the global context.

Parameters:

- `mixValue`: Mix value.

### SoundElement_GetMusicPlaybackEnabled

```c
int SoundElement_GetMusicPlaybackEnabled(void);
```

Returns whether music playback is enabled.

Behavior:

- Returns the global music playback flag.

Returns: Nonzero when music is enabled.

### SoundElement_SetMusicPlaybackEnabled

```c
void SoundElement_SetMusicPlaybackEnabled(s32 a);
```

Enables or disables music playback.

Behavior:

- Does nothing while the session blocks transitions or the value is unchanged. It stores the value and fades the music out when it is turned off.

Parameters:

- `a`: Nonzero to enable.

### SoundElement_FadeOutMusic

```c
void SoundElement_FadeOutMusic(void);
```

Fades out the music.

Behavior:

- Fades out the music of the global context.

### SoundElement_StopMusic

```c
void SoundElement_StopMusic(void);
```

Stops the music.

Behavior:

- Stops the music of the global context.

### SoundElement_EnableMusicGainOverride

```c
void SoundElement_EnableMusicGainOverride(void);
```

Turns on the music gain override.

Behavior:

- Enables the override on the global context.

### SoundElement_DisableMusicGainOverride

```c
void SoundElement_DisableMusicGainOverride(void);
```

Turns off the music gain override.

Behavior:

- Disables the override on the global context.

### SoundElement_DisablePeriodicSound

```c
void SoundElement_DisablePeriodicSound(void);
```

Disables the periodic sound.

Behavior:

- Sets the periodic sound flag of the global context to 0.

### SoundElement_EnablePeriodicSound

```c
void SoundElement_EnablePeriodicSound(void);
```

Enables the periodic sound.

Behavior:

- Sets the periodic sound flag of the global context to 1.

### SoundElement_SetListenerCamera

```c
void SoundElement_SetListenerCamera(s32 listenerCameraAddress);
```

Sets the listener camera.

Behavior:

- Stores the camera in the global context.

Parameters:

- `listenerCameraAddress`: Camera address.

### SoundElement_SetMusicGainScalingEnabled

```c
void SoundElement_SetMusicGainScalingEnabled(s32 enabled);
```

Enables or disables music gain scaling.

Behavior:

- Stores the flag in the global context.

Parameters:

- `enabled`: Nonzero to enable.

### SoundElement_SetClampedAudioLevel

```c
void SoundElement_SetClampedAudioLevel(f32 level);
```

Sets the clamped audio level.

Behavior:

- Stores the level in the global context after clamping it to the maximum.

Parameters:

- `level`: Level value.

### SoundElement_ClearVoiceFlags

```c
void SoundElement_ClearVoiceFlags(void);
```

Clears the voice flags.

Behavior:

- Clears the flag word of every voice of the global context.

### SoundElement_AcquireContextLock

```c
void SoundElement_AcquireContextLock(void);
```

Takes the audio context lock.

Behavior:

- Takes the lock of the global context.

### SoundElement_ReleaseContextLock

```c
void SoundElement_ReleaseContextLock(void);
```

Releases the audio context lock.

Behavior:

- Releases the lock of the global context.

### SoundElement_HasActiveOrPendingSound

```c
s32 SoundElement_HasActiveOrPendingSound(s32 wantedKey);
```

Tests whether a sound with a key is playing or pending.

Behavior:

- Asks the global context whether a voice or pending sound has the key.

Parameters:

- `wantedKey`: Key to find.

Returns: Nonzero when found.

---

## Related

- Uses: [game_session](../../../Include/Common/game_session.md)
- Used By: none
- Related Blobs: none
