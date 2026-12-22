<!-- cakeunbake:generated, do not edit by hand -->

[Prev](T2SoundElement.md) | [Up](../../../Home.md) | [Next](audqueue.md)

# audioworld

Source: `Include/Engine/Audio/audioworld.h`, `Source/Engine/Audio/audioworld.c`

## Data

### struct AudioWeightedVariantView

```c
struct AudioWeightedVariantView
```

No docblock yet.

### struct SortTable

```c
struct SortTable
```

No docblock yet.

### struct AudioLevelSettingView

```c
struct AudioLevelSettingView
```

No docblock yet.

### struct AudioBankHeader

```c
struct AudioBankHeader
```

No docblock yet.

### struct VoiceMix

```c
struct VoiceMix
```

No docblock yet.

### struct SoundVoiceGroup

```c
struct SoundVoiceGroup
```

No docblock yet.

## Functions

### Sound_RetireCompletedSampleWindows

```c
void Sound_RetireCompletedSampleWindows(void);
```

No docblock yet.

### Sound_GetCachedAudioBlockAddress

```c
u32 Sound_GetCachedAudioBlockAddress(void *block, s32 size);
```

No docblock yet.

### Sound_GetSampleDmaWindowAddress

```c
u32 Sound_GetSampleDmaWindowAddress(s32 offset, s32 length);
```

No docblock yet.

### LockEnter

```c
static inline void LockEnter(MenuRules *lock);
```

No docblock yet.

### LockLeave

```c
static inline void LockLeave(MenuRules *lock);
```

No docblock yet.

### Sound_InitializeContext

```c
void Sound_InitializeContext(GameAudioContext *ctx);
```

No docblock yet.

### Sound_LoadSoundAndSequenceTables

```c
void Sound_LoadSoundAndSequenceTables(GameAudioContext *ctx);
```

No docblock yet.

### findVoiceById

```c
static inline s32 findVoiceById(GameAudioContext *context, s32 id);
```

No docblock yet.

### Sound_UpdateSoundSlot

```c
s32 Sound_UpdateSoundSlot(GameAudioContext *context, s32 id, s32 updateFlags, CVector3 *position);
```

No docblock yet.

### Sound_StopSoundsByIdentifier

```c
s32 Sound_StopSoundsByIdentifier(void *context, s32 id);
```

No docblock yet.

### Sound_StartSoundRecord

```c
s32 Sound_StartSoundRecord(void *context, SoundVoiceGroupRecord *soundRecord, CVector3 *position, s32 playbackValue, s32 voiceUserData, s32 extra, s32 trackedPosition);
```

No docblock yet.

### soundAcquireLock

```c
static inline void soundAcquireLock(MenuRules *lock);
```

No docblock yet.

### soundReleaseLock

```c
static inline void soundReleaseLock(MenuRules *lock);
```

No docblock yet.

### voiceGroupRecord

```c
static inline SoundVoiceGroupRecord *voiceGroupRecord(SoundVoiceGroup *group, u32 index);
```

No docblock yet.

### selectSoundVariant

```c
static inline s32 selectSoundVariant(GameAudioContext *context, s32 sound, s16 avoidPrevious);
```

No docblock yet.

### soundVoiceLimitReached

```c
static inline s32 soundVoiceLimitReached(GameAudioContext *context, s32 sound);
```

No docblock yet.

### Sound_PlaySoundAtPosition

```c
s32 Sound_PlaySoundAtPosition(GameAudioContext *context, s32 sound, CVector3 position, s32 spatialMode, s32 owner);
```

No docblock yet.

### Sound_PlayInstrumentAtPosition

```c
s32 Sound_PlayInstrumentAtPosition(GameAudioContext *self, s32 index, CVector3 position, s32 voiceParameter);
```

No docblock yet.

### Sound_UpdateAudioContext

```c
s32 Sound_UpdateAudioContext(void *context);
```

No docblock yet.

### Sound_HasActiveOrPendingSound

```c
s32 Sound_HasActiveOrPendingSound(struct GameAudioContext *context, s32 queryValue);
```

No docblock yet.

### Sound_AcquireContextLock

```c
void Sound_AcquireContextLock(s32 *engine);
```

No docblock yet.

### Sound_ReleaseContextLock

```c
void Sound_ReleaseContextLock(s32 *engine);
```

No docblock yet.

### Audio_StopAudioByKey

```c
void Audio_StopAudioByKey(GameAudioContext *context, s32 matchValue);
```

No docblock yet.

### Audio_StopAudioBySecondaryValue

```c
void Audio_StopAudioBySecondaryValue(GameAudioContext *context, s32 matchValue);
```

No docblock yet.

### Audio_StopAudioByMask

```c
void Audio_StopAudioByMask(GameAudioContext *context, s32 matchMask);
```

No docblock yet.

### Audio_PlayPositionedSoundWithScale

```c
s32 Audio_PlayPositionedSoundWithScale(GameAudioContext *context, s32 track, CVector3 position, s32 spatialMode, s32 owner, f32 volumeScale);
```

No docblock yet.

### Audio_PlayPeriodicTrackSound

```c
void Audio_PlayPeriodicTrackSound(GameAudioContext *context);
```

No docblock yet.

### Audio_SetVolumeSettingOne

```c
void Audio_SetVolumeSettingOne(GameAudioContext *audioContext, float volume);
```

No docblock yet.

### Audio_SetVolumeSettingZero

```c
void Audio_SetVolumeSettingZero(GameAudioContext *audioContext, int volume);
```

No docblock yet.

### Audio_SetDialogVolume

```c
void Audio_SetDialogVolume(GameAudioContext *audioContext, float value);
```

Set the dialog volume of the audio context.

### Audio_GetMetadataSectionThreeEntry

```c
char *Audio_GetMetadataSectionThreeEntry(GameAudioContext *audioContext, int index);
```

Return the indexed 12-byte record of metadata section three.

### Audio_GetMetadataSectionFourEntry

```c
void *Audio_GetMetadataSectionFourEntry(GameAudioContext *audioContext, int entryIndex);
```

Return the indexed 12-byte record of metadata section four.

### Audio_GetMetadataSectionFiveEntry

```c
void *Audio_GetMetadataSectionFiveEntry(GameAudioContext *audioContext, int entryIndex);
```

Return the indexed 12-byte record of metadata section five.

### Audio_StopAudioExceptKey

```c
void Audio_StopAudioExceptKey(void *context, s32 matchValue);
```

No docblock yet.

### Audio_FadeOutContextMusic

```c
void Audio_FadeOutContextMusic(int contextAddress);
```

Calls Audio_FadeOutMusic on the panel of the audio context at the given address.

### Audio_SetVoiceMixValue

```c
void Audio_SetVoiceMixValue(GameAudioContext *context, int mixValue);
```

Set the voice mix value of the audio context.

### Audio_GetVoiceMixValue

```c
int Audio_GetVoiceMixValue(GameAudioContext *context);
```

No docblock yet.

### Audio_SetPeriodicSoundEnabled

```c
void Audio_SetPeriodicSoundEnabled(GameAudioContext *audioContext, int value);
```

Enable or disable spatial audio for the context.

### Audio_SetListenerCamera

```c
void Audio_SetListenerCamera(GameAudioContext *object, int value);
```

Set the camera that spatial audio listens from.

### Audio_GetSpatialPanMode

```c
int Audio_GetSpatialPanMode(GameAudioContext *audioContext);
```

Return the spatial pan mode of the context.

### Audio_SetSpatialPanMode

```c
void Audio_SetSpatialPanMode(GameAudioContext *audioContext, int panMode);
```

Set the spatial pan mode of the context.

### Audio_GetSoundPlayer

```c
void *Audio_GetSoundPlayer(void *audioContext);
```

No docblock yet.

### Audio_SetMusicGainScalingEnabled

```c
void Audio_SetMusicGainScalingEnabled(GameAudioContext *object, int value);
```

Enable or disable music gain scaling for dialog.

### Audio_CountSoundVoices

```c
s32 Audio_CountSoundVoices(char *obj, s32 owner);
```

No docblock yet.

### Audio_StopContextMusic

```c
void Audio_StopContextMusic(int contextAddress);
```

Calls Audio_StopMusic on the panel of the audio context at the given address.

### Audio_SetClampedAudioLevel

```c
void Audio_SetClampedAudioLevel(AudioLevelSettingView *obj, float value);
```

No docblock yet.

### Audio_EnableContextMusicGainOverride

```c
void Audio_EnableContextMusicGainOverride(int contextAddress);
```

Calls Audio_EnableMusicGainOverride on the panel of the audio context at the given address.

### Audio_DisableContextMusicGainOverride

```c
void Audio_DisableContextMusicGainOverride(int contextAddress);
```

Calls Audio_DisableMusicGainOverride on the panel of the audio context at the given address.

### Audio_ClearContextVoiceFlags

```c
void Audio_ClearContextVoiceFlags(int contextAddress);
```

Calls Audio_ClearVoiceFlags on the panel of the audio context at the given address.

### Audio_PlayDialogGroup

```c
int Audio_PlayDialogGroup(GameAudioContext *audioContext, int group);
```

No docblock yet.

### Audio_StopContextDialog

```c
void Audio_StopContextDialog(int contextAddress);
```

Calls Audio_StopDialogPlayer on the panel of the audio context at the given address.

### Audio_SortTableEntries

```c
void Audio_SortTableEntries(SortTable *table);
```

Sort the table's word entries into ascending unsigned order.

### Audio_FindVoiceSlotById

```c
int Audio_FindVoiceSlotById(char *context, int id);
```

No docblock yet.

### Audio_ChooseWeightedSoundVariant

```c
s32 Audio_ChooseWeightedSoundVariant(AudioWeightedVariantView *scene, s16 id, s16 avoid);
```

No docblock yet.

### Audio_ResolveInstrumentSectionZero

```c
void Audio_ResolveInstrumentSectionZero(void *audioContext, s16 index);
```

No docblock yet.

### Audio_ResolveInstrumentSectionOne

```c
void Audio_ResolveInstrumentSectionOne(void *audioContext, s16 index);
```

No docblock yet.

### Audio_IsSoundInstanceLimitReached

```c
int Audio_IsSoundInstanceLimitReached(AudioInstanceLimitOwner *obj, int id);
```

No docblock yet.

### append

```c
static inline void append(ListHead *head, EntryAudioWorldDispatchPendingSounds *entry);
```

No docblock yet.

### AudioWorld_QueuePrioritizedSound

```c
s32 AudioWorld_QueuePrioritizedSound(AudioPriorityQueueManagerView *manager, void *desc, Vec3Words *position, s32 volume, s32 extra);
```

No docblock yet.

### AudioWorld_DispatchPendingSounds

```c
void AudioWorld_DispatchPendingSounds(Cache *cache);
```

No docblock yet.

### AudioWorld_InitializeVoiceListSentinel

```c
void AudioWorld_InitializeVoiceListSentinel(void *sentinel, s32 owner);
```

No docblock yet.

### AudioWorld_UnlinkChannelNode

```c
void *AudioWorld_UnlinkChannelNode(LinkPair *channelNode);
```

No docblock yet.

### AudioWorld_InitializeListLink

```c
static inline void AudioWorld_InitializeListLink(ListLink *link);
```

No docblock yet.

### AudioWorld_InsertLinkAfter

```c
static inline void AudioWorld_InsertLinkAfter(ListLink *at, ListLink *link);
```

No docblock yet.

### AudioWorld_InitializePoolVoice

```c
static inline void AudioWorld_InitializePoolVoice(AudioChannelVoiceNode *voice, s32 owner);
```

No docblock yet.

### AudioWorld_InitializePendingSoundPool

```c
void AudioWorld_InitializePendingSoundPool(ChannelSet *set, s32 owner);
```

No docblock yet.

### AudioWorld_StartSpatialVoice

```c
void AudioWorld_StartSpatialVoice(AudioSpatialVoiceManagerView *manager, s32 index, s32 owner, CVector3 *position);
```

No docblock yet.

### AudioWorld_RecyclePendingSoundsByIdentifier

```c
void AudioWorld_RecyclePendingSoundsByIdentifier(ChannelSet *channelSet, s32 soundId);
```

No docblock yet.

### AudioWorld_RecyclePendingSoundsExceptKey

```c
void AudioWorld_RecyclePendingSoundsExceptKey(AudioPendingSoundListOwner *channelOwner, s32 retainedKey);
```

No docblock yet.

### AudioWorld_RecyclePendingSoundsByKey

```c
void AudioWorld_RecyclePendingSoundsByKey(void *channelOwner, s32 matchingKey);
```

No docblock yet.

### AudioWorld_RecyclePendingSoundsByTrack

```c
void AudioWorld_RecyclePendingSoundsByTrack(AudioPendingSoundListOwner *listNode, s32 matchingValue);
```

No docblock yet.

### AudioWorld_RecyclePendingSoundsByFlags

```c
void AudioWorld_RecyclePendingSoundsByFlags(Lists *lists, s32 matchingFlags);
```

No docblock yet.

### AudioWorld_HasPendingSoundWithKey

```c
int AudioWorld_HasPendingSoundWithKey(void *channelOwner, int wantedKey);
```

No docblock yet.

---

## Related

- Uses: [audio_chooseweightedsoundvariant](../../../Include/Audio/audio_chooseweightedsoundvariant.md), [list_and_channel_views](../../../Include/Audio/list_and_channel_views.md), [gameplay_round_rules](../../../Include/Common/gameplay_round_rules.md), [listnode](../../../Include/Common/listnode.md), [music_track_volume](../../../Include/Common/music_track_volume.md), [self](../../../Include/Common/self.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [small_records](../../../Include/Common/small_records.md), [cartridge_dma_and_audio_timing_views](../../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [types](../../../Include/types.md), [RAXPlayer](RAXPlayer.md), [loader](../Cache/loader.md), [defs](../defs.md), [Source/Engine/session](../session.md)
- Used By: none
- Related Blobs: none
