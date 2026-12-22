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

### SoundElement_PlaySoundAtPosition

```c
s32 SoundElement_PlaySoundAtPosition(s16 track, CVector3 soundPosition, s32 position, s32 ownerId);
```

No docblock yet.

### SoundElement_PlayPositionedSoundWithScale

```c
s32 SoundElement_PlayPositionedSoundWithScale(s32 trackId, CVector3 soundPosition, s32 spatialMode, s32 ownerId, f32 playbackScale);
```

No docblock yet.

### SoundElement_PlayFlatSound

```c
s32 SoundElement_PlayFlatSound(s32 track);
```

No docblock yet.

### SoundElement_PlayInstrumentAtPosition

```c
s32 SoundElement_PlayInstrumentAtPosition(s32 index, CVector3 position, s32 voiceParameter);
```

No docblock yet.

### SoundElement_PlayFlatInstrument

```c
int SoundElement_PlayFlatInstrument(int index);
```

No docblock yet.

### SoundElement_CountOwnerVoices

```c
s32 SoundElement_CountOwnerVoices(s32 owner);
```

No docblock yet.

### SoundElement_PlayDialogGroup

```c
void SoundElement_PlayDialogGroup(s32 callback);
```

No docblock yet.

### SoundElement_StopDialog

```c
void SoundElement_StopDialog(void);
```

No docblock yet.

### SoundElement_StopSoundsByIdentifier

```c
void SoundElement_StopSoundsByIdentifier(s32 soundId);
```

No docblock yet.

### SoundElement_StopAudioByKey

```c
void SoundElement_StopAudioByKey(s32 matchingKey);
```

No docblock yet.

### SoundElement_StopAudioBySecondaryValue

```c
void SoundElement_StopAudioBySecondaryValue(s32 matchingValue);
```

No docblock yet.

### SoundElement_StopAudioByMask

```c
void SoundElement_StopAudioByMask(s32 matchingFlags);
```

No docblock yet.

### SoundElement_StopAudioExceptKey

```c
void SoundElement_StopAudioExceptKey(s32 retainedKey);
```

No docblock yet.

### SoundElement_UpdateContext

```c
void SoundElement_UpdateContext(void);
```

No docblock yet.

### SoundElement_SetTrackAndPeriodicPlayback

```c
void SoundElement_SetTrackAndPeriodicPlayback(int trackId);
```

No docblock yet.

### SoundElement_SetVoiceMixValue

```c
void SoundElement_SetVoiceMixValue(s32 mixValue);
```

No docblock yet.

### SoundElement_GetMusicPlaybackEnabled

```c
int SoundElement_GetMusicPlaybackEnabled(void);
```

No docblock yet.

### SoundElement_SetMusicPlaybackEnabled

```c
void SoundElement_SetMusicPlaybackEnabled(s32 a);
```

No docblock yet.

### SoundElement_FadeOutMusic

```c
void SoundElement_FadeOutMusic(void);
```

No docblock yet.

### SoundElement_StopMusic

```c
void SoundElement_StopMusic(void);
```

No docblock yet.

### SoundElement_EnableMusicGainOverride

```c
void SoundElement_EnableMusicGainOverride(void);
```

No docblock yet.

### SoundElement_DisableMusicGainOverride

```c
void SoundElement_DisableMusicGainOverride(void);
```

No docblock yet.

### SoundElement_DisablePeriodicSound

```c
void SoundElement_DisablePeriodicSound(void);
```

No docblock yet.

### SoundElement_EnablePeriodicSound

```c
void SoundElement_EnablePeriodicSound(void);
```

No docblock yet.

### SoundElement_SetListenerCamera

```c
void SoundElement_SetListenerCamera(s32 listenerCameraAddress);
```

No docblock yet.

### SoundElement_SetMusicGainScalingEnabled

```c
void SoundElement_SetMusicGainScalingEnabled(s32 enabled);
```

No docblock yet.

### SoundElement_SetClampedAudioLevel

```c
void SoundElement_SetClampedAudioLevel(f32 level);
```

No docblock yet.

### SoundElement_ClearVoiceFlags

```c
void SoundElement_ClearVoiceFlags(void);
```

No docblock yet.

### SoundElement_AcquireContextLock

```c
void SoundElement_AcquireContextLock(void);
```

No docblock yet.

### SoundElement_ReleaseContextLock

```c
void SoundElement_ReleaseContextLock(void);
```

No docblock yet.

### SoundElement_HasActiveOrPendingSound

```c
s32 SoundElement_HasActiveOrPendingSound(s32 wantedKey);
```

No docblock yet.

---

## Related

- Uses: [game_session](../../../Include/Common/game_session.md)
- Used By: none
- Related Blobs: none
