<!-- cakeunbake:generated, do not edit by hand -->

[Prev](T2SoundElement.md) | [Up](../../../Home.md) | [Next](channel.md)

# audioworld

Source: `Include/Engine/Audio/audioworld.h`, `Source/Engine/Audio/audioworld.c`

## Data

### struct SortTable

```c
struct SortTable
```

Short table of 32-bit values that is sorted in place.

Behavior:

- Skips a 14 byte header, then holds the 16-bit entry count and the entries.

### struct AudioBankHeader

```c
struct AudioBankHeader
```

Header of the loaded sound bank region.

Behavior:

- Gives the sequence table address and the bank file pointer.

### struct SoundVoiceGroup

```c
struct SoundVoiceGroup
```

Header of a variant's voice records.

Behavior:

- Holds the record stride and count; the records follow it.

## Functions

### Sound_RetireCompletedSampleWindows

```c
void Sound_RetireCompletedSampleWindows(void);
```

Waits for the frame's sample reads and frees old sample windows.

Behavior:

- Receives one completion per pending DMA read, moves every used window last touched more than one frame ago to the free list, clears the pending count and advances the audio frame index.

Note: AUDIOMGR passes its frame task; the function takes and reads no argument.

### Sound_GetCachedAudioBlockAddress

```c
u32 Sound_GetCachedAudioBlockAddress(void *block, s32 size);
```

Pointer hazard: The entry holds 128 data bytes and size is not checked; a miss leaves the copy without a data cache writeback.

Returns the physical address of a RAM copy of an audio block.

Behavior:

- Finds the cache entry keyed by the block address, or takes the last idle one, or allocates a 144-byte one from the audio heap. Copies the block on a miss or a size change and sets the entry countdown to 3. Only the size-change copy is written back from the data cache.

Parameters:

- `block`: Source block, also the cache key.
- `size`: Block size in bytes; MUST NOT exceed 128.

Returns: Physical address of the copy.

### Sound_GetSampleDmaWindowAddress

```c
u32 Sound_GetSampleDmaWindowAddress(s32 offset, s32 length);
```

Pointer hazard: The free window list is not checked for empty.

Returns the physical address of sample data in a 768-byte DMA window.

Behavior:

- Adds the sample ROM base to the offset. A used window covering the range is stamped with the frame and reused. Otherwise the first free window is linked in address order, a 768-byte cartridge read from the even address is queued and the pending count rises.

Parameters:

- `offset`: Offset in the sample ROM data.
- `length`: Bytes needed.

Returns: Physical address of the data; a new window's read may still be pending.

### LockEnter

```c
static inline void LockEnter(MenuRules *lock);
```

Enters a queue lock.

Behavior:

- Raises the lock count with interrupts masked and, unless it became 1, blocks on the lock queue.

Parameters:

- `lock`: Lock to enter.

### LockLeave

```c
static inline void LockLeave(MenuRules *lock);
```

Leaves a queue lock.

Behavior:

- Lowers the lock count with interrupts masked and, unless it reached 0, posts to the lock queue.

Parameters:

- `lock`: Lock to leave.

### Sound_InitializeContext

```c
void Sound_InitializeContext(GameAudioContext *ctx);
```

Initializes the audio context, the audio library and its worker.

Behavior:

- Creates and takes the context lock, sets up the audio heap and a 37-voice synthesizer, loads the bank and sound tables, sorts instrument 0 sounds by address, creates the players and pools, clears the handles, seeds volumes and pan mode from g_gameSettings and sets g_audioContextInitialized.

Parameters:

- `ctx`: Audio context to initialize.

### Sound_LoadSoundAndSequenceTables

```c
void Sound_LoadSoundAndSequenceTables(GameAudioContext *ctx);
```

Loads the sound and sequence pack and records its tables in the context.

Behavior:

- Allocates the pack from the ROM resource range and stores the pointers and counts of the instrument, weight, metadata and sequence tables.

Parameters:

- `ctx`: Audio context to fill.

### findVoiceById

```c
static inline s32 findVoiceById(GameAudioContext *context, s32 id);
```

Finds the voice with a handle.

Behavior:

- Scans the 17 voices for a matching secondaryKey; writes nothing.

Parameters:

- `context`: Audio context.
- `id`: Voice handle.

Returns: The voice index, or -1.

### Sound_UpdateSoundSlot

```c
s32 Sound_UpdateSoundSlot(GameAudioContext *context, s32 id, s32 updateFlags, CVector3 *position);
```

Pushes a voice's pitch, mix, pan and volume to the sound player and starts it.

Behavior:

- Slot 16 is queued as a spatial voice. A voice with zero volume and without flag 4 gets flag 8. A voice not already sounding takes pitch, FX mix plus the context offset, pan and gain (dialog or sfx volume, halved for scaled voices during dialog) and is played unless pending. Clears selectedHandle on the success paths.

Parameters:

- `context`: Audio context.
- `id`: Voice handle.
- `updateFlags`: Unused.
- `position`: Position, used only for slot 16.

Returns: -1 for id -1, an unknown id or slot 16, otherwise 0.

### Sound_StopSoundsByIdentifier

```c
s32 Sound_StopSoundsByIdentifier(void *context, s32 id);
```

Stops every sound of one play identifier.

Behavior:

- Under the context lock recycles the pending sounds with the identifier, then for each of 17 voices with it resets slot 16, or cancels a pending start and stops the voice.

Parameters:

- `context`: Audio context.
- `id`: Play identifier; -1 does nothing.

Returns: Number of matching voices.

### Sound_StartSoundRecord

```c
s32 Sound_StartSoundRecord(void *context, SoundVoiceGroupRecord *soundRecord, CVector3 *position, s32 playbackValue, s32 voiceUserData, s32 extra, s32 trackedPosition);
```

Starts one voice record of a sound.

Behavior:

- Selects the nearest camera. Flag 1 skips a sound already playing or out of range; flag 0x1000 skips a repeated sound and owner pair; a record with priority is queued. Otherwise flag 0x40 releases an exclusive match, a voice is started, set up and updated under the context lock.

Parameters:

- `context`: Audio context.
- `soundRecord`: Voice record.
- `position`: Sound position.
- `playbackValue`: Instrument index given to the voice.
- `voiceUserData`: Play identifier stored on the voice.
- `extra`: Voice flags.
- `trackedPosition`: Spatial mode.

Returns: The queued handle for a prioritized record, 0 when a voice started, or -1.

Note: The caller sets selectedSound and selectedOwner beforehand.

### soundAcquireLock

```c
static inline void soundAcquireLock(MenuRules *lock);
```

Enters the sound lock.

Behavior:

- Raises the lock count with interrupts masked and, unless it became 1, blocks on the lock queue.

Parameters:

- `lock`: Lock to enter.

### soundReleaseLock

```c
static inline void soundReleaseLock(MenuRules *lock);
```

Leaves the sound lock.

Behavior:

- Lowers the lock count with interrupts masked and, unless it reached 0, posts to the lock queue.

Parameters:

- `lock`: Lock to leave.

### voiceGroupRecord

```c
static inline SoundVoiceGroupRecord *voiceGroupRecord(SoundVoiceGroup *group, u32 index);
```

Finds a voice record of a group; the records follow the header one stride apart.

Behavior:

- Computes an address only.

Parameters:

- `group`: Voice group header.
- `index`: Record number, not range checked.

Returns: Address of the record.

### selectSoundVariant

```c
static inline s32 selectSoundVariant(GameAudioContext *context, s32 sound, s16 avoidPrevious);
```

Picks a variant of a sound at random by weight.

Behavior:

- Finds the inclusive entry range of the sound. One entry is returned as is; otherwise draws over ten times the weights and, with avoidPrevious, steps off the last pick. Advances the random generator.

Parameters:

- `context`: Audio context.
- `sound`: Sound id.
- `avoidPrevious`: Nonzero to avoid lastInstrument.

Returns: The entry index, or -1 when the sound has none.

### soundVoiceLimitReached

```c
static inline s32 soundVoiceLimitReached(GameAudioContext *context, s32 sound);
```

Tells whether a new voice of a sound may not start.

Behavior:

- Counts voices of an id below 256; writes nothing.

Parameters:

- `context`: Audio context.
- `sound`: Sound id.

Returns: 1 while selectedHandle is set or six voices already play the id, otherwise 0.

### Sound_PlaySoundAtPosition

```c
s32 Sound_PlaySoundAtPosition(GameAudioContext *context, s32 sound, CVector3 position, s32 spatialMode, s32 owner);
```

Plays a sound id at a position.

Behavior:

- Unless the voice limit is reached, picks a weighted variant (ids below 256 avoid the last one and draw a random pan), records the entry, sound and owner, takes a play id under the lock, starts every record of the variant and resets selectedOwner.

Parameters:

- `context`: Audio context.
- `sound`: Sound id.
- `position`: Sound position.
- `spatialMode`: Spatial mode of the voices.
- `owner`: Owner key, or -1.

Returns: The play id, or -1 when limited, unknown or without records.

Note: lastInstrument is passed as the avoid flag, so a last pick of 0 disables avoidance.

### Sound_PlayInstrumentAtPosition

```c
s32 Sound_PlayInstrumentAtPosition(GameAudioContext *self, s32 index, CVector3 position, s32 voiceParameter);
```

Plays one instrument entry at a position.

Behavior:

- Selects the entry as sound 256 with no owner, takes a play id under the lock when it has records and starts each of them.

Parameters:

- `self`: Audio context.
- `index`: Entry index below instrumentCount.
- `position`: Sound position.
- `voiceParameter`: Spatial mode of the voices.

Returns: The play id, or -1 for an index past the count or an entry without records.

### Sound_UpdateAudioContext

```c
s32 Sound_UpdateAudioContext(void *context);
```

Runs one frame of audio maintenance.

Behavior:

- Copies the volume settings and pan mode into the context, updates the voice pool under the lock, dispatches pending sounds, updates the dialog player, music fade and playback, and replays the track sound every fourth frame when enabled.

Parameters:

- `context`: Audio context.

Returns: The frame counter after the increment.

### Sound_HasActiveOrPendingSound

```c
s32 Sound_HasActiveOrPendingSound(struct GameAudioContext *context, s32 queryValue);
```

Tests whether a sound id is playing or waiting to play.

Behavior:

- Under the context lock checks the voices, then the pending list.

Parameters:

- `context`: Audio context.
- `queryValue`: Sound id.

Returns: 1 when found, otherwise 0.

### Sound_AcquireContextLock

```c
void Sound_AcquireContextLock(s32 *engine);
```

Takes the audio context lock.

Behavior:

- Raises the lock count with interrupts masked and, unless it became 1, blocks on the lock queue.

Parameters:

- `engine`: Audio context.

### Sound_ReleaseContextLock

```c
void Sound_ReleaseContextLock(s32 *engine);
```

Releases the audio context lock.

Behavior:

- Lowers the lock count with interrupts masked and, unless it reached 0, posts to the lock queue.

Parameters:

- `engine`: Audio context.

### Audio_StopAudioByKey

```c
void Audio_StopAudioByKey(GameAudioContext *context, s32 matchValue);
```

Stops the voices and pending sounds of a sound id.

Behavior:

- Under the context lock stops matching voices and recycles matching pending sounds.

Parameters:

- `context`: Audio context.
- `matchValue`: Sound id.

### Audio_StopAudioBySecondaryValue

```c
void Audio_StopAudioBySecondaryValue(GameAudioContext *context, s32 matchValue);
```

Stops the voices and pending sounds of an owner key.

Behavior:

- Under the context lock stops matching voices and recycles matching pending sounds.

Parameters:

- `context`: Audio context.
- `matchValue`: Owner key.

### Audio_StopAudioByMask

```c
void Audio_StopAudioByMask(GameAudioContext *context, s32 matchMask);
```

Stops the voices and pending sounds whose flags match a mask.

Behavior:

- Under the context lock stops and recycles every entry whose flags intersect the mask.

Parameters:

- `context`: Audio context.
- `matchMask`: Flag mask.

### Audio_PlayPositionedSoundWithScale

```c
s32 Audio_PlayPositionedSoundWithScale(GameAudioContext *context, s32 track, CVector3 position, s32 spatialMode, s32 owner, f32 volumeScale);
```

Plays a sound with a temporary pitch scale.

Behavior:

- Sets context alpha to the scale, plays the sound and restores the default.

Parameters:

- `context`: Audio context.
- `track`: Sound id.
- `position`: Sound position.
- `spatialMode`: Spatial mode.
- `owner`: Owner key.
- `volumeScale`: Pitch scale applied while the sound starts, despite its name.

Returns: The play id, or -1.

### Audio_PlayPeriodicTrackSound

```c
void Audio_PlayPeriodicTrackSound(GameAudioContext *context);
```

Replays the context's track sound while enabled.

Behavior:

- When audio is initialized, periodic sound is on, SetN64_IsModeThirteen passes and track is positive, plays it at the nearest camera on every fourth frame count.

Parameters:

- `context`: Audio context.

### Audio_SetVolumeSettingOne

```c
void Audio_SetVolumeSettingOne(GameAudioContext *audioContext, float volume);
```

Sets the sound effect volume.

Behavior:

- Writes the red field.

Parameters:

- `audioContext`: Audio context.
- `volume`: Gain.

### Audio_SetVolumeSettingZero

```c
void Audio_SetVolumeSettingZero(GameAudioContext *audioContext, int volume);
```

Sets the music volume from an integer.

Behavior:

- Converts the value as unsigned and writes the green field.

Parameters:

- `audioContext`: Audio context.
- `volume`: Volume, read as unsigned.

### Audio_SetDialogVolume

```c
void Audio_SetDialogVolume(GameAudioContext *audioContext, float value);
```

Sets the dialog volume.

Behavior:

- Writes the blue field.

Parameters:

- `audioContext`: Audio context.
- `value`: Gain.

### Audio_GetMetadataSectionThreeEntry

```c
char *Audio_GetMetadataSectionThreeEntry(GameAudioContext *audioContext, int index);
```

Returns a 12-byte record of metadata section three.

Behavior:

- Computes the address; writes nothing.

Parameters:

- `audioContext`: Audio context.
- `index`: Record index, not range checked.

Returns: Address of the record.

### Audio_GetMetadataSectionFourEntry

```c
void *Audio_GetMetadataSectionFourEntry(GameAudioContext *audioContext, int entryIndex);
```

Returns a 12-byte record of metadata section four.

Behavior:

- Computes the address; writes nothing.

Parameters:

- `audioContext`: Audio context.
- `entryIndex`: Record index, not range checked.

Returns: Address of the record.

### Audio_GetMetadataSectionFiveEntry

```c
void *Audio_GetMetadataSectionFiveEntry(GameAudioContext *audioContext, int entryIndex);
```

Returns a 12-byte record of metadata section five.

Behavior:

- Computes the address; writes nothing.

Parameters:

- `audioContext`: Audio context.
- `entryIndex`: Record index, not range checked.

Returns: Address of the record.

### Audio_StopAudioExceptKey

```c
void Audio_StopAudioExceptKey(void *context, s32 matchValue);
```

Stops every sound except one sound id, and the dialog.

Behavior:

- Under the context lock stops the other voices, recycles the other pending sounds and clears the FX mix offset; then stops the dialog player.

Parameters:

- `context`: Audio context.
- `matchValue`: Sound id to keep, or -1 to stop all.

### Audio_FadeOutContextMusic

```c
void Audio_FadeOutContextMusic(int contextAddress);
```

Fades out the music of an audio context.

Behavior:

- Forwards the music panel to Audio_FadeOutMusic.

Parameters:

- `contextAddress`: Audio context address.

### Audio_SetVoiceMixValue

```c
void Audio_SetVoiceMixValue(GameAudioContext *context, int mixValue);
```

Sets the mix value given to newly queued sounds.

Behavior:

- Writes voiceMixValue.

Parameters:

- `context`: Audio context.
- `mixValue`: Mix value.

### Audio_GetVoiceMixValue

```c
int Audio_GetVoiceMixValue(GameAudioContext *context);
```

Returns the mix value of newly queued sounds.

Behavior:

- Reads voiceMixValue.

Parameters:

- `context`: Audio context.

Returns: The mix value.

### Audio_SetPeriodicSoundEnabled

```c
void Audio_SetPeriodicSoundEnabled(GameAudioContext *audioContext, int value);
```

Enables or disables spatial audio and the periodic track sound.

Behavior:

- Writes spatialAudioEnabled.

Parameters:

- `audioContext`: Audio context.
- `value`: Nonzero to enable.

### Audio_SetListenerCamera

```c
void Audio_SetListenerCamera(GameAudioContext *object, int value);
```

Sets the camera that spatial audio listens from.

Behavior:

- Writes listenerCamera.

Parameters:

- `object`: Audio context.
- `value`: Camera address.

### Audio_GetSpatialPanMode

```c
int Audio_GetSpatialPanMode(GameAudioContext *audioContext);
```

Returns the spatial pan mode.

Behavior:

- Reads spatialPanMode.

Parameters:

- `audioContext`: Audio context.

Returns: The pan mode.

### Audio_SetSpatialPanMode

```c
void Audio_SetSpatialPanMode(GameAudioContext *audioContext, int panMode);
```

Sets the spatial pan mode.

Behavior:

- Writes spatialPanMode; the next context update overwrites it from the settings.

Parameters:

- `audioContext`: Audio context.
- `panMode`: Pan mode.

### Audio_GetSoundPlayer

```c
void *Audio_GetSoundPlayer(void *audioContext);
```

Returns the sound player of a context.

Behavior:

- Computes the address of the context list field.

Parameters:

- `audioContext`: Audio context.

Returns: The sound player.

### Audio_SetMusicGainScalingEnabled

```c
void Audio_SetMusicGainScalingEnabled(GameAudioContext *object, int value);
```

Turns volume ducking for dialog on or off.

Behavior:

- Writes dialogEnabled, which lowers music and flagged voices.

Parameters:

- `object`: Audio context.
- `value`: Nonzero to duck.

### Audio_CountSoundVoices

```c
s32 Audio_CountSoundVoices(char *obj, s32 owner);
```

Counts the voices of one play identifier.

Behavior:

- Scans 17 voices under the context lock.

Parameters:

- `obj`: Audio context.
- `owner`: Play identifier.

Returns: Number of matching voices.

### Audio_StopContextMusic

```c
void Audio_StopContextMusic(int contextAddress);
```

Stops the music of an audio context.

Behavior:

- Forwards the music panel to Audio_StopMusic.

Parameters:

- `contextAddress`: Audio context address.

### Audio_SetClampedAudioLevel

```c
void Audio_SetClampedAudioLevel(GameAudioContext *obj, float value);
```

Sets the global FX mix offset from a level.

Behavior:

- Clamps the value to 0 through g_audioLevelMaximum and stores it times g_audioLevelIntegerScale as effectMixOffset.

Parameters:

- `obj`: Audio context.
- `value`: Level.

### Audio_EnableContextMusicGainOverride

```c
void Audio_EnableContextMusicGainOverride(int contextAddress);
```

Fades the music override gain toward silence.

Behavior:

- Forwards the music panel to Audio_EnableMusicGainOverride.

Parameters:

- `contextAddress`: Audio context address.

### Audio_DisableContextMusicGainOverride

```c
void Audio_DisableContextMusicGainOverride(int contextAddress);
```

Ends the music gain override.

Behavior:

- Forwards the music panel to Audio_DisableMusicGainOverride.

Parameters:

- `contextAddress`: Audio context address.

### Audio_ClearContextVoiceFlags

```c
void Audio_ClearContextVoiceFlags(int contextAddress);
```

Stops every voice of an audio context from following a position.

Behavior:

- Forwards the voice pool to Audio_ClearVoiceFlags, which zeroes each voice's tracked position pointer.

Parameters:

- `contextAddress`: Audio context address.

### Audio_PlayDialogGroup

```c
int Audio_PlayDialogGroup(GameAudioContext *audioContext, int group);
```

Requests a dialog group at the dialog volume.

Behavior:

- Passes the dialog volume, capped at 1, and pan 64 to Audio_StartDialogGroup.

Parameters:

- `audioContext`: Audio context.
- `group`: Dialog group key.

Returns: The request number, or -1 when the group has no song.

### Audio_StopContextDialog

```c
void Audio_StopContextDialog(int contextAddress);
```

Stops the dialog of an audio context.

Behavior:

- Forwards the dialog player to Audio_StopDialogPlayer.

Parameters:

- `contextAddress`: Audio context address.

### Audio_SortTableEntries

```c
void Audio_SortTableEntries(SortTable *table);
```

Sorts a table of words into ascending unsigned order.

Behavior:

- Exchanges out-of-order pairs in place, quadratic in the count.

Parameters:

- `table`: Table with count and entries.

### Audio_FindVoiceSlotById

```c
int Audio_FindVoiceSlotById(char *context, int id);
```

Finds the voice slot with a voice handle.

Behavior:

- Scans the 17 slots; writes nothing.

Parameters:

- `context`: Audio context.
- `id`: Voice handle.

Returns: The first matching slot, or -1 when id is -1 or absent.

### Audio_ChooseWeightedSoundVariant

```c
s32 Audio_ChooseWeightedSoundVariant(GameAudioContext *scene, s16 id, s16 avoid);
```

Pointer hazard: A range whose weights are all zero divides by zero.

Picks a variant of a sound at random by weight.

Behavior:

- Finds the inclusive entry range of the id. One entry is returned as is; otherwise draws over ten times the weights and, with avoid set, steps off lastInstrument. Advances the random generator.

Parameters:

- `scene`: Audio context.
- `id`: Sound id.
- `avoid`: Nonzero to avoid the last pick.

Returns: The entry index, or -1 when there is none.

### Audio_ResolveInstrumentSectionZero

```c
void Audio_ResolveInstrumentSectionZero(void *audioContext, s16 index);
```

Looks up section zero of an instrument entry and discards it.

Behavior:

- Calls SetN64_GetPackSection twice; returns nothing and writes no state.

Parameters:

- `audioContext`: Audio context.
- `index`: Instrument index.

### Audio_ResolveInstrumentSectionOne

```c
void Audio_ResolveInstrumentSectionOne(void *audioContext, s16 index);
```

Looks up section one of an instrument entry and discards it.

Behavior:

- Calls SetN64_GetPackSection twice; returns nothing and writes no state.

Parameters:

- `audioContext`: Audio context.
- `index`: Instrument index.

### Audio_IsSoundInstanceLimitReached

```c
int Audio_IsSoundInstanceLimitReached(AudioInstanceLimitOwner *obj, int id);
```

Tests whether a sound may not start another instance.

Behavior:

- Counts slots of an id below 256; writes nothing.

Parameters:

- `obj`: Audio context whose selected slot and voice sound ids are tested.
- `id`: Sound id.

Returns: 1 while a slot is selected or six voices play the id, otherwise 0.

### append

```c
static inline void append(ListHead *head, EntryAudioWorldDispatchPendingSounds *entry);
```

Links an entry at the tail of a circular list.

Behavior:

- Rewrites the neighbour links of head and entry.

Parameters:

- `head`: List head.
- `entry`: Unlinked entry.

### AudioWorld_QueuePrioritizedSound

```c
s32 AudioWorld_QueuePrioritizedSound(ChannelSet *manager, void *desc, Vec3Words *position, s32 volume, s32 extra);
```

Queues a sound in the priority-ordered pending list.

Behavior:

- Takes an unused node under the context lock, assigns the next handle, fills it from the descriptor, position and context and inserts it before the first entry of lower priority.

Parameters:

- `manager`: Pending sound pool.
- `desc`: Sound descriptor.
- `position`: Sound position.
- `volume`: Stored on the node.
- `extra`: Voice flags.

Returns: The handle, or -1 when no node is free.

### AudioWorld_DispatchPendingSounds

```c
void AudioWorld_DispatchPendingSounds(Cache *cache);
```

Ticks delayed sounds and moves ready ones into voice slots.

Behavior:

- Under the context lock counts down delays. An entry 16 or more frames old is dropped. Otherwise it claims a voice slot and player handle, copies the 204-byte record there, updates the slot and recycles the entry; it stops at the first entry that cannot get one.

Parameters:

- `cache`: Pending sound pool.

### AudioWorld_InitializeVoiceListSentinel

```c
void AudioWorld_InitializeVoiceListSentinel(void *sentinel, s32 owner);
```

Initializes a voice list sentinel.

Behavior:

- Links it to itself and initializes its voice record with slot -1.

Parameters:

- `sentinel`: Sentinel node.
- `owner`: Owning audio context.

### AudioWorld_UnlinkChannelNode

```c
void *AudioWorld_UnlinkChannelNode(LinkPair *channelNode);
```

Unlinks a node from its circular list.

Behavior:

- Joins the two neighbours; the node's own links are unchanged.

Parameters:

- `channelNode`: Linked node.

Returns: The node.

### AudioWorld_InitializeListLink

```c
static inline void AudioWorld_InitializeListLink(ListLink *link);
```

Makes a link an empty circular list.

Behavior:

- Points both links at itself.

Parameters:

- `link`: Link to reset.

### AudioWorld_InsertLinkAfter

```c
static inline void AudioWorld_InsertLinkAfter(ListLink *at, ListLink *link);
```

Inserts a link after another in a circular list.

Behavior:

- Rewrites the neighbour links.

Parameters:

- `at`: Link that stays in front.
- `link`: Unlinked link.

### AudioWorld_InitializePoolVoice

```c
static inline void AudioWorld_InitializePoolVoice(AudioChannelVoiceNode *voice, s32 owner);
```

Resets a pooled voice node.

Behavior:

- Makes its link stand alone and initializes its record with slot -1.

Parameters:

- `voice`: Voice node.
- `owner`: Owning audio context.

### AudioWorld_InitializePendingSoundPool

```c
void AudioWorld_InitializePendingSoundPool(ChannelSet *set, s32 owner);
```

Sets up the pending sound pool.

Behavior:

- Stores the owner, empties the pending list (field free) and the unused list (field active) and links 32 voices into the unused list.

Parameters:

- `set`: Pool.
- `owner`: Owning audio context.

### AudioWorld_StartSpatialVoice

```c
void AudioWorld_StartSpatialVoice(ChannelSet *manager, s32 index, s32 owner, CVector3 *position);
```

Queues the voice record of a slot as a positioned pending sound.

Behavior:

- Does nothing when the slot is busy. Otherwise moves an unused node to the pending list by priority, holding a copy of the 204-byte record with the handle and position, then resets the selection fields even when no node was free.

Parameters:

- `manager`: Pending sound pool.
- `index`: Voice slot, 16 at the caller.
- `owner`: Voice handle given to the node.
- `position`: Sound position.

### AudioWorld_RecyclePendingSoundsByIdentifier

```c
void AudioWorld_RecyclePendingSoundsByIdentifier(ChannelSet *channelSet, s32 soundId);
```

Discards the pending sounds of one play identifier.

Behavior:

- Moves matching nodes from the pending list to the unused list.

Parameters:

- `channelSet`: Pending sound pool.
- `soundId`: Play identifier.

### AudioWorld_RecyclePendingSoundsExceptKey

```c
void AudioWorld_RecyclePendingSoundsExceptKey(AudioPendingSoundListOwner *channelOwner, s32 retainedKey);
```

Discards pending sounds other than one sound id.

Behavior:

- Moves every pending node with another key to the unused list.

Parameters:

- `channelOwner`: Pending sound pool.
- `retainedKey`: Sound id to keep, or -1 to discard all.

### AudioWorld_RecyclePendingSoundsByKey

```c
void AudioWorld_RecyclePendingSoundsByKey(void *channelOwner, s32 matchingKey);
```

Discards the pending sounds of a sound id.

Behavior:

- Moves matching nodes to the unused list.

Parameters:

- `channelOwner`: Pending sound pool.
- `matchingKey`: Sound id.

### AudioWorld_RecyclePendingSoundsByTrack

```c
void AudioWorld_RecyclePendingSoundsByTrack(AudioPendingSoundListOwner *listNode, s32 matchingValue);
```

Discards the pending sounds of an owner key.

Behavior:

- Moves nodes whose voice owner key matches to the unused list.

Parameters:

- `listNode`: Pending sound pool.
- `matchingValue`: Owner key.

### AudioWorld_RecyclePendingSoundsByFlags

```c
void AudioWorld_RecyclePendingSoundsByFlags(Lists *lists, s32 matchingFlags);
```

Discards the pending sounds whose flags match a mask.

Behavior:

- Moves matching nodes from the first list to the second.

Parameters:

- `lists`: Pending and unused lists.
- `matchingFlags`: Flag mask.

### AudioWorld_HasPendingSoundWithKey

```c
int AudioWorld_HasPendingSoundWithKey(void *channelOwner, int wantedKey);
```

Tests whether a sound id is pending.

Behavior:

- Walks the pending list; writes nothing.

Parameters:

- `channelOwner`: Pending sound pool.
- `wantedKey`: Sound id.

Returns: 1 when found, otherwise 0.

### Audio_InsertChannelLink

```c
void Audio_InsertChannelLink(void **listHead, ListLink *channelLink);
```

Pointer hazard: The old head is written without a null check.

Links a channel node at the front of a doubly linked list.

Behavior:

- Points the node at the old head and back at the head slot, updates the old head and stores the node in the slot.

Parameters:

- `listHead`: Slot holding the first node; MUST NOT be empty.
- `channelLink`: Node to insert.

---

## Related

- Uses: [list_and_channel_views](../../../Include/Audio/list_and_channel_views.md), [listnode](../../../Include/Common/listnode.md), [self](../../../Include/Common/self.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [small_records](../../../Include/Common/small_records.md), [vector4f](../../../Include/Common/vector4f.md), [channel_layouts](../../../Include/Engine/Audio/channel_layouts.md), [cartridge_dma_and_audio_timing_views](../../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [types](../../../Include/types.md), [RAXPlayer](RAXPlayer.md), [channel](channel.md), [loader](../Cache/loader.md), [Source/Engine/session](../session.md)
- Used By: none
- Related Blobs: none
