<!-- cakeunbake:generated, do not edit by hand -->

[Prev](audqueue.md) | [Up](../../../Home.md) | [Next](decoder.md)

# channel

Source: `Include/Engine/Audio/channel.h`, `Source/Engine/Audio/channel.c`

## Data

### struct AudioVolumeMix

```c
struct AudioVolumeMix
```

No docblock yet.

### struct Channel

```c
struct Channel
```

No docblock yet.

### struct CameraShakeRecordView

```c
struct CameraShakeRecordView
```

No docblock yet.

### struct Wave

```c
struct Wave
```

No docblock yet.

### struct SoundEnvelopeControl

```c
struct SoundEnvelopeControl
```

No docblock yet.

### struct VoiceScaleEntry

```c
struct VoiceScaleEntry
```

No docblock yet.

### struct AudioVolumeControl

```c
struct AudioVolumeControl
```

No docblock yet.

### struct AudioVolumeVoice

```c
struct AudioVolumeVoice
```

No docblock yet.

### struct SoundBankState

```c
struct SoundBankState
```

No docblock yet.

### struct SoundEngine

```c
struct SoundEngine
```

No docblock yet.

### struct SoundVoiceParameters

```c
struct SoundVoiceParameters
```

No docblock yet.

### struct SoundVoice

```c
struct SoundVoice
```

No docblock yet.

### struct SoundPlayer

```c
struct SoundPlayer
```

No docblock yet.

### struct VoiceEnvelopeBlock

```c
struct VoiceEnvelopeBlock
```

No docblock yet.

### struct VoicePanEnvelopeState

```c
struct VoicePanEnvelopeState
```

No docblock yet.

### struct SoundPanEnvelopeDescriptor

```c
struct SoundPanEnvelopeDescriptor
```

No docblock yet.

### struct VoicePanContextView

```c
struct VoicePanContextView
```

No docblock yet.

## Functions

### Channel_ComputeListenerRelativePan

```c
s16 Channel_ComputeListenerRelativePan(CVector3 *position, GameplayCamera *listener);
```

No docblock yet.

### Channel_InitializeVoicePitchMotion

```c
void Channel_InitializeVoicePitchMotion(ChannelPitchMotionView *view, SoundDescriptor *controller, s32 flags);
```

No docblock yet.

### lookupPanValue

```c
static inline s32 lookupPanValue(s32 panAngle);
```

No docblock yet.

### Channel_InitializeVoiceMix

```c
void Channel_InitializeVoiceMix(Voice *voice, SoundDescriptor *control, s32 voiceFlags);
```

No docblock yet.

### apply_volume

```c
static inline void apply_volume(AudioVolumeVoice *voice, f32 level);
```

No docblock yet.

### Channel_UpdateVoiceVolume

```c
void Channel_UpdateVoiceVolume(AudioVolumeVoice *voice);
```

No docblock yet.

### apply_pan

```c
static inline void apply_pan(VoiceChannelUpdateVoicePan *voice, u8 pan);
```

No docblock yet.

### Channel_UpdateVoicePan

```c
void Channel_UpdateVoicePan(VoiceChannelUpdateVoicePan *voice);
```

No docblock yet.

### Channel_UpdateDistancePitchFactor

```c
void Channel_UpdateDistancePitchFactor(Emitter *emitter);
```

No docblock yet.

### selectChannel

```c
static inline char *selectChannel(VoicePitchChannelContext *context, s32 slot);
```

No docblock yet.

### apply

```c
static inline void apply(VoicePitchChannelContext *context, s32 slot, f32 value, ViewChannelUpdateVoicePitch *view);
```

No docblock yet.

### Channel_UpdateVoicePitch

```c
void Channel_UpdateVoicePitch(ViewChannelUpdateVoicePitch *view);
```

No docblock yet.

### selectChannel_channel_startnotevoice

```c
static inline char *selectChannel_channel_startnotevoice(AudioVoiceContextView *context, s32 slot);
```

No docblock yet.

### Channel_UpdateVoicePlayback

```c
void Channel_UpdateVoicePlayback(ViewChannelUpdateVoicePlayback *view);
```

No docblock yet.

### Channel_SelectVoiceSlot

```c
s16 Channel_SelectVoiceSlot(RecordD90 *record, s32 variant, s32 count, s16 priority, s32 soundFlags);
```

No docblock yet.

### Channel_StartNoteVoice

```c
SoundVoice *Channel_StartNoteVoice(SoundPlayer *player, SoundDescriptor *note, s32 variant, s32 userData);
```

No docblock yet.

### Audio_StopVoicesExceptKey

```c
void Audio_StopVoicesExceptKey(VoiceStopKeyTable *record, s32 value);
```

No docblock yet.

### Audio_InitializeVoiceRecord

```c
void Audio_InitializeVoiceRecord(void *voiceRecord, int owner, int slotIndex);
```

No docblock yet.

### Audio_InitializeVoicePool

```c
void Audio_InitializeVoicePool(s32 *voicePool, s32 ownerAddress);
```

No docblock yet.

### Audio_GetVoiceSoundState

```c
s32 Audio_GetVoiceSoundState(AudioVoiceSoundSlotView *voicePool, s16 slotIndex);
```

No docblock yet.

### Audio_PlayVoiceSound

```c
void Audio_PlayVoiceSound(AudioVoiceSoundSlotView *base, s16 index);
```

No docblock yet.

### Audio_ReleaseMatchingExclusiveVoice

```c
s32 Audio_ReleaseMatchingExclusiveVoice(RecordD90 *record, s16 value, s16 id);
```

No docblock yet.

### Audio_HasVoiceWithKey

```c
s32 Audio_HasVoiceWithKey(VoiceKeyTable *record, s32 value);
```

No docblock yet.

### Audio_StopVoiceSlot

```c
void Audio_StopVoiceSlot(s32 voicePoolAddress, s16 slotIndex);
```

No docblock yet.

### Audio_ClearVoiceFlags

```c
void Audio_ClearVoiceFlags(s32 a);
```

No docblock yet.

### Audio_SetVoicePositionTracking

```c
void Audio_SetVoicePositionTracking(void *voiceRecord, void *initialPosition, int trackedPositionAddress);
```

No docblock yet.

### Audio_SetVoiceTrackId

```c
void Audio_SetVoiceTrackId(void *voiceRecord, int newTrackId);
```

No docblock yet.

### Audio_InitializeVoiceParameters

```c
void Audio_InitializeVoiceParameters(void *voiceRecord, void *desc, s32 extra);
```

No docblock yet.

### Audio_UpdateVoicePool

```c
void Audio_UpdateVoicePool(void **voicePool);
```

No docblock yet.

### Audio_FindVoiceByKeyPair

```c
int Audio_FindVoiceByKeyPair(VoiceKeyPairTable *obj, int keyA, int keyB);
```

No docblock yet.

### Audio_StopVoicesByKey

```c
void Audio_StopVoicesByKey(VoiceStopKeyTable *record, s32 value);
```

No docblock yet.

### Audio_StopVoicesBySecondaryValue

```c
void Audio_StopVoicesBySecondaryValue(VoiceSecondaryKeyTable *record, s32 value);
```

No docblock yet.

### Audio_StopVoicesByFlags

```c
void Audio_StopVoicesByFlags(AudioVoiceFlagsPoolView *record, s32 value);
```

No docblock yet.

### Audio_ComputeDistanceAttenuation

```c
f32 Audio_ComputeDistanceAttenuation(f32 *a, f32 *b);
```

No docblock yet.

### Audio_HasVoiceOrReservedSlotWithKey

```c
s32 Audio_HasVoiceOrReservedSlotWithKey(VoiceKeyTable *record, s32 value);
```

No docblock yet.

### Audio_InterpolatePitchTable

```c
f32 Audio_InterpolatePitchTable(f32 pitch);
```

No docblock yet.

### Audio_RandomizeSignedRange

```c
s16 Audio_RandomizeSignedRange(s16 center, s16 range);
```

No docblock yet.

### Audio_RandomizeScaledByteRange

```c
f32 Audio_RandomizeScaledByteRange(u8 minimum, u8 maximum);
```

No docblock yet.

### Audio_ComputeSpatialAttenuationCurve

```c
f32 Audio_ComputeSpatialAttenuationCurve(char *source, char *listener);
```

No docblock yet.

### Audio_SetScaledVoiceVolume

```c
void Audio_SetScaledVoiceVolume(void *voiceRecord, s32 volume);
```

No docblock yet.

### Audio_SetScaledVoicePitch

```c
void Audio_SetScaledVoicePitch(void *voiceRecord, f32 pitch);
```

No docblock yet.

### Audio_SetVoicePan

```c
void Audio_SetVoicePan(AudioVoiceControlSlotView *voiceRecord, s32 panValue);
```

No docblock yet.

### Audio_QueryVoicePlaybackState

```c
void Audio_QueryVoicePlaybackState(AudioVoiceControlSlotView *voiceRecord);
```

No docblock yet.

### Audio_StartSelectedVoice

```c
void Audio_StartSelectedVoice(AudioVoiceControlSlotView *voiceRecord);
```

No docblock yet.

### Audio_StopVoiceForDifferentKey

```c
void Audio_StopVoiceForDifferentKey(AudioVoiceControlSlotView *voiceRecord);
```

No docblock yet.

### Audio_DeallocateVoiceSlot

```c
void Audio_DeallocateVoiceSlot(AudioVoiceControlSlotView *voiceRecord);
```

No docblock yet.

### Audio_InitVoiceVolume

```c
void Audio_InitVoiceVolume(VoicePanEnvelopeState *voiceRecord, SoundPanEnvelopeDescriptor *soundDescriptor);
```

No docblock yet.

### slot_id

```c
static inline short slot_id(Slots *slots, int index);
```

No docblock yet.

### Audio_DeallocatePoolVoice

```c
int Audio_DeallocatePoolVoice(AudioVoiceFlagsPoolView *pool, short index);
```

No docblock yet.

### SoundVoicePool_ResetNode

```c
void SoundVoicePool_ResetNode(void *cLoopingSoundData);
```

Reset a looping-sound voice node: its state and value become -1.

### SoundVoicePool_ResetNodeNoOp

```c
void SoundVoicePool_ResetNodeNoOp(void);
```

No docblock yet.

### SoundVoicePool_Initialize

```c
void SoundVoicePool_Initialize(void *soundVoicePool, CLoopingSoundData *availableNodes, s32 nodeCount);
```

No docblock yet.

### SoundVoicePool_PlaySpatialSound

```c
void *SoundVoicePool_PlaySpatialSound(void *voicePool, s32 soundId, CVector3 *soundPosition, void *position, s32 fallback);
```

No docblock yet.

### SoundVoicePool_StopNode

```c
s32 SoundVoicePool_StopNode(void *work, void *wantedNode);
```

No docblock yet.

### SoundVoicePool_Pause

```c
void SoundVoicePool_Pause(void *voicePool);
```

No docblock yet.

### SoundVoicePool_Resume

```c
void SoundVoicePool_Resume(SoundVoicePool *soundVoicePool);
```

No docblock yet.

### SoundVoicePool_RetireFinishedSounds

```c
void SoundVoicePool_RetireFinishedSounds(void *soundVoicePool);
```

No docblock yet.

### SoundVoicePool_StopAll

```c
void SoundVoicePool_StopAll(void *soundVoicePool);
```

No docblock yet.

### SoundVoicePool_GetGlobalState

```c
s32 *SoundVoicePool_GetGlobalState(void);
```

Return the address of the global state word at g_soundVoicePoolGlobalState.

### SoundVoicePool_GetGlobalStateNoOp

```c
void SoundVoicePool_GetGlobalStateNoOp(void);
```

Deliberately perform no work.

---

## Related

- Uses: [externs](../../../Include/Audio/externs.md), [aiprofile](../../../Include/Common/aiprofile.md), [gameplay_camera](../../../Include/Common/gameplay_camera.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [engine_data_source](../../../Include/System/engine_data_source.md), [types](../../../Include/types.md)
- Used By: [game_session](../../../Include/Common/game_session.md), [cteamselect](../../Ai/cteamselect.md), [weaponai](../../Ai/weaponai.md), [gsky](../../Camera/gsky.md)
- Related Blobs: none
