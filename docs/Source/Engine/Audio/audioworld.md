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

Finishes the sample reads of one audio frame and frees old sample windows.

Behavior:

- Receives one completion message for every pending DMA read. Then it walks the used window list and frees each window last used more than one frame ago. It clears the pending count and advances the frame index.

### Sound_GetCachedAudioBlockAddress

```c
u32 Sound_GetCachedAudioBlockAddress(void *block, s32 size);
```

Returns the physical address of an audio block copied to the audio cache.

Behavior:

- Looks for the block among the cache entries. A hit is marked in use, and its data is copied again when the size changed. A miss takes a free entry or allocates one, copies the block and writes the cache back. The entry is marked in use and its physical address is returned.

Parameters:

- `block`: Source block to cache.
- `size`: Block size in bytes.

Returns: Physical address of the cached copy.

### Sound_GetSampleDmaWindowAddress

```c
u32 Sound_GetSampleDmaWindowAddress(s32 offset, s32 length);
```

Returns the physical address of a sample inside a loaded DMA window.

Behavior:

- Adds the sample ROM base to the offset and looks for a used window of 768 bytes that already covers the range, which it reuses. Otherwise it takes a free window, aligns the start to an even byte and queues a cartridge read of 768 bytes. The returned address points into the window plus the odd byte.

Parameters:

- `offset`: Sample offset in the sample ROM.
- `length`: Number of bytes needed.

Returns: Physical address of the data in a window.

### LockEnter

```c
static inline void LockEnter(MenuRules *lock);
```

Enters a lock: the first user passes and every later user waits on the lock's queue.

Parameters:

- `lock`: Lock to enter.

### LockLeave

```c
static inline void LockLeave(MenuRules *lock);
```

Leaves a lock and wakes the next waiting user, if any.

Parameters:

- `lock`: Lock to leave.

### Sound_InitializeContext

```c
void Sound_InitializeContext(GameAudioContext *ctx);
```

Initializes the audio context and the audio library behind it.

Behavior:

- Takes the context lock, sets up the heap and the synthesizer with 37 voices and 256 updates, and starts the sound player. It loads the sound tables, sets the volumes from the game settings, enables spatial audio, creates the dialog player and marks audio as initialized.

Parameters:

- `ctx`: Audio context to initialize.

### Sound_LoadSoundAndSequenceTables

```c
void Sound_LoadSoundAndSequenceTables(GameAudioContext *ctx);
```

Loads the sound and sequence tables of the audio context.

Behavior:

- Allocates the sound data from the resource range, locates the metadata sections and records the counts and pointers of the sound, instrument and sequence tables and the sequence index.

Parameters:

- `ctx`: Audio context to fill.

### findVoiceById

```c
static inline s32 findVoiceById(GameAudioContext *context, s32 id);
```

Finds the voice that holds a sound id.

Behavior:

- Scans the 17 voices of the pool for the one whose secondary key equals the id.

Parameters:

- `context`: Audio context.
- `id`: Sound id to find.

Returns: The voice index, or -1 when no voice holds the id.

### Sound_UpdateSoundSlot

```c
s32 Sound_UpdateSoundSlot(GameAudioContext *context, s32 id, s32 updateFlags, CVector3 *position);
```

Updates a playing sound slot with new flags and position.

Behavior:

- Returns -1 for id -1 or an unknown id. Slot 16 is started as a spatial voice. Otherwise it recomputes the voice's volume from its mix, gain and attenuation and starts the voice if it is not pending. The selected handle is cleared.

Parameters:

- `context`: Audio context.
- `id`: Sound id to update.
- `updateFlags`: Flags selecting what changes.
- `position`: Sound position.

Returns: The slot id, or -1 when not found.

### Sound_StopSoundsByIdentifier

```c
s32 Sound_StopSoundsByIdentifier(void *context, s32 id);
```

Stops every sound with an identifier.

Behavior:

- Takes the context lock and recycles the pending sounds with the id. It then clears voice slot 16 when it plays the id, and for any other voice slot that plays it cancels the pending start and stops the voice. It releases the lock and returns how many slots matched.

Parameters:

- `context`: Audio context.
- `id`: Identifier to stop, -1 does nothing.

Returns: The number of matching voice slots.

### Sound_StartSoundRecord

```c
s32 Sound_StartSoundRecord(void *context, SoundVoiceGroupRecord *soundRecord, CVector3 *position, s32 playbackValue, s32 voiceUserData, s32 extra, s32 trackedPosition);
```

Starts one voice of a sound record.

Behavior:

- Finds the nearest listener camera. Records with flag 1 are skipped when the sound already plays or its distance attenuation is zero. Records with flag 0x1000 are skipped when the same sound and owner pair plays. A record with a priority is queued as a prioritized sound. Otherwise it releases a matching exclusive voice for flag 0x40, starts a note voice, sets its position tracking, track id and parameters and updates its sound slot under the context lock.

Parameters:

- `context`: Audio context.
- `soundRecord`: Voice record to start.
- `position`: Sound position.
- `playbackValue`: Playback value stored on the voice.
- `voiceUserData`: User data stored on the voice.
- `extra`: Extra parameter.
- `trackedPosition`: Spatial mode for the voice.

Returns: The voice handle, or -1 when no voice started.

### soundAcquireLock

```c
static inline void soundAcquireLock(MenuRules *lock);
```

Enters the sound lock: the first user passes and every later user waits on the lock's queue.

Parameters:

- `lock`: Lock to enter.

### soundReleaseLock

```c
static inline void soundReleaseLock(MenuRules *lock);
```

Leaves the sound lock and wakes the next waiting user, if any.

Parameters:

- `lock`: Lock to leave.

### voiceGroupRecord

```c
static inline SoundVoiceGroupRecord *voiceGroupRecord(SoundVoiceGroup *group, u32 index);
```

Finds a voice record of a group. The records follow the group header back to back, one stride apart.

Parameters:

- `group`: Group whose records are read.
- `index`: Record number.

Returns: Address of the record.

### selectSoundVariant

```c
static inline s32 selectSoundVariant(GameAudioContext *context, s32 sound, s16 avoidPrevious);
```

Picks one variant of a sound at random by its signed weight. The range of variants is inclusive.

Parameters:

- `context`: Audio context that holds the instrument table and the weights.
- `sound`: Sound whose variants are searched.
- `avoidPrevious`: Nonzero to avoid the variant picked last.

Returns: Index of the picked variant, or -1 when there is none.

### soundVoiceLimitReached

```c
static inline s32 soundVoiceLimitReached(GameAudioContext *context, s32 sound);
```

Tells whether a new voice of a sound may not start.

Behavior:

- Returns 1 while a handle is selected, or when a sound effect below 256 already plays on six voices. Otherwise it returns 0.

Parameters:

- `context`: Audio context.
- `sound`: Sound id to start.

Returns: 1 when the limit is reached, otherwise 0.

### Sound_PlaySoundAtPosition

```c
s32 Sound_PlaySoundAtPosition(GameAudioContext *context, s32 sound, CVector3 position, s32 spatialMode, s32 owner);
```

Plays a sound at a position.

Behavior:

- Returns -1 when the voice limit is reached. It picks a variant, a random pan for ids below 256, takes a new play id under the lock and starts every voice record of the variant at the position.

Parameters:

- `context`: Audio context.
- `sound`: Sound id.
- `position`: Sound position.
- `spatialMode`: Spatial mode.
- `owner`: Owner key of the sound.

Returns: The play id, or -1 when nothing started.

### Sound_PlayInstrumentAtPosition

```c
s32 Sound_PlayInstrumentAtPosition(GameAudioContext *self, s32 index, CVector3 position, s32 voiceParameter);
```

Plays an instrument sound at a position.

Behavior:

- Returns -1 for an index past the instrument count. Otherwise it selects the instrument entry, takes a new play id under the lock when it has voices and starts each voice record.

Parameters:

- `self`: Audio context.
- `index`: Instrument index.
- `position`: Sound position.
- `voiceParameter`: Spatial mode passed to each voice.

Returns: The play id, or -1 when it has no voices.

### Sound_UpdateAudioContext

```c
s32 Sound_UpdateAudioContext(void *context);
```

Runs one frame of audio context maintenance.

Behavior:

- Copies the volume settings into the context. Under the lock it updates the voice pool, then it dispatches the pending sounds, updates the dialog player and runs the music fade and playback updates. When audio and spatial sound are enabled it plays the track sound at the nearest camera every fourth frame. It returns the frame counter after the increment.

Parameters:

- `context`: Audio context.

Returns: The frame counter after the increment.

### Sound_HasActiveOrPendingSound

```c
s32 Sound_HasActiveOrPendingSound(struct GameAudioContext *context, s32 queryValue);
```

Tests whether a sound is active or waiting to play.

Behavior:

- Takes the context lock and checks the voice pool for a voice or reserved slot with the key, then the pending sound list for a pending sound with it. It releases the lock and returns 1 on the first hit, otherwise 0.

Parameters:

- `context`: Audio context.
- `queryValue`: Sound key to find.

Returns: Nonzero when found.

### Sound_AcquireContextLock

```c
void Sound_AcquireContextLock(s32 *engine);
```

Takes the audio context lock.

Behavior:

- Counts the claim with interrupts off and waits on the lock queue when another user holds it.

Parameters:

- `engine`: Audio context.

### Sound_ReleaseContextLock

```c
void Sound_ReleaseContextLock(s32 *engine);
```

Releases the audio context lock.

Behavior:

- Lowers the claim count with interrupts off and wakes the next waiter when there is one.

Parameters:

- `engine`: Audio context.

### Audio_StopAudioByKey

```c
void Audio_StopAudioByKey(GameAudioContext *context, s32 matchValue);
```

Stops every voice whose key matches.

Behavior:

- Under the context lock it stops the voices with the key and recycles the pending sounds with the key.

Parameters:

- `context`: Audio context.
- `matchValue`: Key to match.

### Audio_StopAudioBySecondaryValue

```c
void Audio_StopAudioBySecondaryValue(GameAudioContext *context, s32 matchValue);
```

Stops every voice whose secondary key matches.

Behavior:

- Under the context lock it stops the voice records whose secondary key equals the value.

Parameters:

- `context`: Audio context.
- `matchValue`: Secondary key to match.

### Audio_StopAudioByMask

```c
void Audio_StopAudioByMask(GameAudioContext *context, s32 matchMask);
```

Stops every voice whose flags match a mask.

Behavior:

- Under the context lock it stops the voice records whose flags intersect the mask.

Parameters:

- `context`: Audio context.
- `matchMask`: Flag mask to match.

### Audio_PlayPositionedSoundWithScale

```c
s32 Audio_PlayPositionedSoundWithScale(GameAudioContext *context, s32 track, CVector3 position, s32 spatialMode, s32 owner, f32 volumeScale);
```

Plays a sound with a temporary volume scale.

Behavior:

- Sets the context gain scale, plays the sound at the position, resets the scale to its default and returns the handle.

Parameters:

- `context`: Audio context.
- `track`: Sound id.
- `position`: Sound position.
- `spatialMode`: Spatial mode.
- `owner`: Owner key.
- `volumeScale`: Gain scale for this sound.

Returns: The play handle.

### Audio_PlayPeriodicTrackSound

```c
void Audio_PlayPeriodicTrackSound(GameAudioContext *context);
```

Replays the context's track sound while it is enabled.

Behavior:

- When audio is initialized, spatial audio is on, the mode test passes and a track is set, it plays the track at the nearest camera every fourth frame.

Parameters:

- `context`: Audio context.

### Audio_SetVolumeSettingOne

```c
void Audio_SetVolumeSettingOne(GameAudioContext *audioContext, float volume);
```

Sets the first volume setting.

Behavior:

- Stores the value in the red volume field.

Parameters:

- `audioContext`: Audio context.
- `volume`: Volume value.

### Audio_SetVolumeSettingZero

```c
void Audio_SetVolumeSettingZero(GameAudioContext *audioContext, int volume);
```

Sets the second volume setting from an integer.

Behavior:

- Converts the integer to a float, correcting for the unsigned range, and stores it in the green field.

Parameters:

- `audioContext`: Audio context.
- `volume`: Volume value.

### Audio_SetDialogVolume

```c
void Audio_SetDialogVolume(GameAudioContext *audioContext, float value);
```

Set the dialog volume of the audio context.

Behavior:

- Stores the value in the blue field.

Parameters:

- `audioContext`: Audio context.
- `value`: Volume value.

### Audio_GetMetadataSectionThreeEntry

```c
char *Audio_GetMetadataSectionThreeEntry(GameAudioContext *audioContext, int index);
```

Return the indexed 12-byte record of metadata section three.

Behavior:

- Returns the address of the entry at the index.

Parameters:

- `audioContext`: Audio context.
- `index`: Entry index.

Returns: The entry address.

### Audio_GetMetadataSectionFourEntry

```c
void *Audio_GetMetadataSectionFourEntry(GameAudioContext *audioContext, int entryIndex);
```

Return the indexed 12-byte record of metadata section four.

Behavior:

- Returns the address of the entry at the index.

Parameters:

- `audioContext`: Audio context.
- `entryIndex`: Entry index.

Returns: The entry address.

### Audio_GetMetadataSectionFiveEntry

```c
void *Audio_GetMetadataSectionFiveEntry(GameAudioContext *audioContext, int entryIndex);
```

Return the indexed 12-byte record of metadata section five.

Behavior:

- Returns the address of the entry at the index.

Parameters:

- `audioContext`: Audio context.
- `entryIndex`: Entry index.

Returns: The entry address.

### Audio_StopAudioExceptKey

```c
void Audio_StopAudioExceptKey(void *context, s32 matchValue);
```

Stops every voice except those with a key, and the dialog.

Behavior:

- Under the context lock it stops all voice records whose key differs from the value, then stops the dialog player.

Parameters:

- `context`: Audio context.
- `matchValue`: Key to keep.

### Audio_FadeOutContextMusic

```c
void Audio_FadeOutContextMusic(int contextAddress);
```

Calls Audio_FadeOutMusic on the panel of the audio context at the given address.

Behavior:

- Forwards the context's music panel to Audio_FadeOutMusic.

Parameters:

- `contextAddress`: Audio context address.

### Audio_SetVoiceMixValue

```c
void Audio_SetVoiceMixValue(GameAudioContext *context, int mixValue);
```

Set the voice mix value of the audio context.

Behavior:

- Stores the value in the context.

Parameters:

- `context`: Audio context.
- `mixValue`: Mix value.

### Audio_GetVoiceMixValue

```c
int Audio_GetVoiceMixValue(GameAudioContext *context);
```

Returns the voice mix value.

Behavior:

- Reads the value from the context.

Parameters:

- `context`: Audio context.

Returns: The mix value.

### Audio_SetPeriodicSoundEnabled

```c
void Audio_SetPeriodicSoundEnabled(GameAudioContext *audioContext, int value);
```

Enable or disable spatial audio for the context.

Behavior:

- Stores the value in the spatial audio enabled field.

Parameters:

- `audioContext`: Audio context.
- `value`: Nonzero to enable.

### Audio_SetListenerCamera

```c
void Audio_SetListenerCamera(GameAudioContext *object, int value);
```

Set the camera that spatial audio listens from.

Behavior:

- Stores the value in the listener camera field.

Parameters:

- `object`: Audio context.
- `value`: Camera value.

### Audio_GetSpatialPanMode

```c
int Audio_GetSpatialPanMode(GameAudioContext *audioContext);
```

Return the spatial pan mode of the context.

Behavior:

- Reads the pan mode field.

Parameters:

- `audioContext`: Audio context.

Returns: The pan mode.

### Audio_SetSpatialPanMode

```c
void Audio_SetSpatialPanMode(GameAudioContext *audioContext, int panMode);
```

Set the spatial pan mode of the context.

Behavior:

- Stores the value in the pan mode field.

Parameters:

- `audioContext`: Audio context.
- `panMode`: Pan mode.

### Audio_GetSoundPlayer

```c
void *Audio_GetSoundPlayer(void *audioContext);
```

Returns the sound player of a context.

Behavior:

- Returns the address of the first entry of the player list.

Parameters:

- `audioContext`: Audio context.

Returns: The sound player.

### Audio_SetMusicGainScalingEnabled

```c
void Audio_SetMusicGainScalingEnabled(GameAudioContext *object, int value);
```

Enable or disable music gain scaling for dialog.

Behavior:

- Stores the value in the dialog enabled field.

Parameters:

- `object`: Audio context.
- `value`: Nonzero to enable.

### Audio_CountSoundVoices

```c
s32 Audio_CountSoundVoices(char *obj, s32 owner);
```

Counts the voices of an owner.

Behavior:

- Under the context lock it counts the voice records whose owner matches.

Parameters:

- `obj`: Audio context.
- `owner`: Owner to match.

Returns: The number of voices.

### Audio_StopContextMusic

```c
void Audio_StopContextMusic(int contextAddress);
```

Calls Audio_StopMusic on the panel of the audio context at the given address.

Behavior:

- Forwards the context's music panel to Audio_StopMusic.

Parameters:

- `contextAddress`: Audio context address.

### Audio_SetClampedAudioLevel

```c
void Audio_SetClampedAudioLevel(GameAudioContext *obj, float value);
```

Sets the audio level from a float clamped to the maximum.

Behavior:

- Clamps the value between zero and the maximum and stores it times the integer scale.

Parameters:

- `obj`: Audio context view.
- `value`: Level value.

### Audio_EnableContextMusicGainOverride

```c
void Audio_EnableContextMusicGainOverride(int contextAddress);
```

Calls Audio_EnableMusicGainOverride on the panel of the audio context at the given address.

Behavior:

- Forwards the context's music panel to Audio_EnableMusicGainOverride.

Parameters:

- `contextAddress`: Audio context address.

### Audio_DisableContextMusicGainOverride

```c
void Audio_DisableContextMusicGainOverride(int contextAddress);
```

Calls Audio_DisableMusicGainOverride on the panel of the audio context at the given address.

Behavior:

- Forwards the context's music panel to Audio_DisableMusicGainOverride.

Parameters:

- `contextAddress`: Audio context address.

### Audio_ClearContextVoiceFlags

```c
void Audio_ClearContextVoiceFlags(int contextAddress);
```

Calls Audio_ClearVoiceFlags on the panel of the audio context at the given address.

Behavior:

- Forwards the context's menu voice list to Audio_ClearVoiceFlags.

Parameters:

- `contextAddress`: Audio context address.

### Audio_PlayDialogGroup

```c
int Audio_PlayDialogGroup(GameAudioContext *audioContext, int group);
```

Plays a dialog group at the dialog volume.

Behavior:

- Starts the dialog group with the dialog volume capped at 1 and a priority of 64.

Parameters:

- `audioContext`: Audio context.
- `group`: Dialog group.

Returns: The result of starting the dialog.

### Audio_StopContextDialog

```c
void Audio_StopContextDialog(int contextAddress);
```

Calls Audio_StopDialogPlayer on the panel of the audio context at the given address.

Behavior:

- Forwards the context's dialog player to Audio_StopDialogPlayer.

Parameters:

- `contextAddress`: Audio context address.

### Audio_SortTableEntries

```c
void Audio_SortTableEntries(SortTable *table);
```

Sort the table's word entries into ascending unsigned order.

Behavior:

- Exchanges entries that are out of order until the table is sorted, with a quadratic pass.

Parameters:

- `table`: Table to sort.

### Audio_FindVoiceSlotById

```c
int Audio_FindVoiceSlotById(char *context, int id);
```

Finds the voice slot with a secondary key.

Behavior:

- Scans the 17 voice slots and returns the index of the first whose secondary key equals the id, or -1.

Parameters:

- `context`: Audio context.
- `id`: Secondary key to find.

Returns: The slot index, or -1.

### Audio_ChooseWeightedSoundVariant

```c
s32 Audio_ChooseWeightedSoundVariant(GameAudioContext *scene, s16 id, s16 avoid);
```

Picks one variant of a sound by weight.

Behavior:

- Finds the range of entries with the id in the sorted id list and returns -1 when there is none. It sums the weights times ten, skipping the avoided variant, draws a random value and walks to the entry that covers it.

Parameters:

- `scene`: Sound table view.
- `id`: Sound id.
- `avoid`: Variant to avoid.

Returns: The chosen entry, or -1.

### Audio_ResolveInstrumentSectionZero

```c
void Audio_ResolveInstrumentSectionZero(void *audioContext, s16 index);
```

Resolves section zero of an instrument.

Behavior:

- Looks up the instrument pack entry and its first section and discards the result.

Parameters:

- `audioContext`: Audio context.
- `index`: Instrument index.

### Audio_ResolveInstrumentSectionOne

```c
void Audio_ResolveInstrumentSectionOne(void *audioContext, s16 index);
```

Resolves section one of an instrument.

Behavior:

- Looks up the instrument pack entry and its second section and discards the result.

Parameters:

- `audioContext`: Audio context.
- `index`: Instrument index.

### Audio_IsSoundInstanceLimitReached

```c
int Audio_IsSoundInstanceLimitReached(AudioInstanceLimitOwner *obj, int id);
```

Tests whether a sound has too many instances playing.

Behavior:

- Returns 1 when an owner is already set. For ids below 256 it counts the voice slots playing the id and returns 1 at six or more. Otherwise it returns 0.

Parameters:

- `obj`: Audio context view.
- `id`: Sound id.

Returns: 1 when the limit is reached, otherwise 0.

### append

```c
static inline void append(ListHead *head, EntryAudioWorldDispatchPendingSounds *entry);
```

Links an entry in at the tail of a circular list.

Parameters:

- `head`: List head.
- `entry`: Entry to link.

### AudioWorld_QueuePrioritizedSound

```c
s32 AudioWorld_QueuePrioritizedSound(ChannelSet *manager, void *desc, Vec3Words *position, s32 volume, s32 extra);
```

Queues a sound in the priority ordered pending list.

Behavior:

- Returns -1 when the free list is empty. Otherwise it takes a node under the context lock, gives it the next sound handle, fills it from the descriptor, position and volume and inserts it in priority order.

Parameters:

- `manager`: Queue manager.
- `desc`: Sound descriptor.
- `position`: Sound position.
- `volume`: Volume of the sound.
- `extra`: Extra parameter.

Returns: The handle of the queued sound, or -1.

### AudioWorld_DispatchPendingSounds

```c
void AudioWorld_DispatchPendingSounds(Cache *cache);
```

Starts the pending sounds that are ready.

Behavior:

- Under the context lock it walks the pending list and updates the sound slot of each ready entry. Handled entries are moved to the done list.

Parameters:

- `cache`: Pending sound queue.

### AudioWorld_InitializeVoiceListSentinel

```c
void AudioWorld_InitializeVoiceListSentinel(void *sentinel, s32 owner);
```

Initializes the sentinel of a voice list.

Behavior:

- Links the sentinel to itself and initializes its voice record with the owner and -1.

Parameters:

- `sentinel`: List sentinel.
- `owner`: Owner value.

### AudioWorld_UnlinkChannelNode

```c
void *AudioWorld_UnlinkChannelNode(LinkPair *channelNode);
```

Unlinks a node from its list.

Behavior:

- Joins the node's previous and next neighbours.

Parameters:

- `channelNode`: Node to unlink.

Returns: The node.

### AudioWorld_InitializeListLink

```c
static inline void AudioWorld_InitializeListLink(ListLink *link);
```

Makes a link point at itself, which is an empty circular list.

Parameters:

- `link`: Link to reset.

### AudioWorld_InsertLinkAfter

```c
static inline void AudioWorld_InsertLinkAfter(ListLink *at, ListLink *link);
```

Inserts a link right after another one in a circular list.

Parameters:

- `at`: Link that stays in front.
- `link`: Link to insert.

### AudioWorld_InitializePoolVoice

```c
static inline void AudioWorld_InitializePoolVoice(AudioChannelVoiceNode *voice, s32 owner);
```

Resets a pooled voice: its list link stands alone and its record has no slot.

Parameters:

- `voice`: Voice node to reset.
- `owner`: Audio context that owns the voice.

### AudioWorld_InitializePendingSoundPool

```c
void AudioWorld_InitializePendingSoundPool(ChannelSet *set, s32 owner);
```

Sets up a pending sound pool.

Behavior:

- Stores the owner, initializes the free and active lists with their headers and links 32 pool voices into the active list.

Parameters:

- `set`: Pool to initialize.
- `owner`: Owner value.

### AudioWorld_StartSpatialVoice

```c
void AudioWorld_StartSpatialVoice(ChannelSet *manager, s32 index, s32 owner, CVector3 *position);
```

Starts a spatial voice from a scene entry.

Behavior:

- Does nothing when the entry is busy. Otherwise it takes a node from the free list, copies the 204 byte entry descriptor, fills it from the owner and position and inserts it in priority order. It then clears the selection fields.

Parameters:

- `manager`: Voice manager.
- `index`: Entry index.
- `owner`: Owner value.
- `position`: Sound position.

### AudioWorld_RecyclePendingSoundsByIdentifier

```c
void AudioWorld_RecyclePendingSoundsByIdentifier(ChannelSet *channelSet, s32 soundId);
```

Moves the pending sounds with an identifier to the active list.

Behavior:

- Walks the free list and moves each node whose value equals the id to the active list.

Parameters:

- `channelSet`: Pool to process.
- `soundId`: Identifier to match.

### AudioWorld_RecyclePendingSoundsExceptKey

```c
void AudioWorld_RecyclePendingSoundsExceptKey(AudioPendingSoundListOwner *channelOwner, s32 retainedKey);
```

Moves the pending sounds without a key to the other list.

Behavior:

- Walks the active list and moves every node whose key differs from the retained key, or every node when the key is -1.

Parameters:

- `channelOwner`: List owner.
- `retainedKey`: Key to keep, or -1.

### AudioWorld_RecyclePendingSoundsByKey

```c
void AudioWorld_RecyclePendingSoundsByKey(void *channelOwner, s32 matchingKey);
```

Moves the pending sounds with a key to the other list.

Behavior:

- Walks the active list and moves each node whose key equals the value to the end of the other list.

Parameters:

- `channelOwner`: List owner.
- `matchingKey`: Key to match.

### AudioWorld_RecyclePendingSoundsByTrack

```c
void AudioWorld_RecyclePendingSoundsByTrack(AudioPendingSoundListOwner *listNode, s32 matchingValue);
```

Moves the pending sounds of a track to the other list.

Behavior:

- Walks the active list and moves each node whose track value equals the value to the end of the other list.

Parameters:

- `listNode`: List owner.
- `matchingValue`: Track value to match.

### AudioWorld_RecyclePendingSoundsByFlags

```c
void AudioWorld_RecyclePendingSoundsByFlags(Lists *lists, s32 matchingFlags);
```

Moves the pending sounds that match flags to the second list.

Behavior:

- Walks the first list and moves every node whose flags intersect the mask to the end of the second list.

Parameters:

- `lists`: Pair of lists.
- `matchingFlags`: Flag mask.

### AudioWorld_HasPendingSoundWithKey

```c
int AudioWorld_HasPendingSoundWithKey(void *channelOwner, int wantedKey);
```

Tests whether a pending sound has a key.

Behavior:

- Walks the active list and returns 1 when a node's key equals the value.

Parameters:

- `channelOwner`: List owner.
- `wantedKey`: Key to find.

Returns: 1 when found, otherwise 0.

### Audio_InsertChannelLink

```c
void Audio_InsertChannelLink(void **listHead, ListLink *channelLink);
```

Links an audio channel at the front of a doubly linked list.

Behavior:

- The channel's first word points to the old head, its second word points back to the list head slot, the old head's back pointer points to the channel, and the head slot now holds the channel.

Parameters:

- `listHead`: Slot holding the first node of the list.
- `channelLink`: Channel node to insert.

---

## Related

- Uses: [list_and_channel_views](../../../Include/Audio/list_and_channel_views.md), [listnode](../../../Include/Common/listnode.md), [self](../../../Include/Common/self.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [small_records](../../../Include/Common/small_records.md), [vector4f](../../../Include/Common/vector4f.md), [channel_layouts](../../../Include/Engine/Audio/channel_layouts.md), [cartridge_dma_and_audio_timing_views](../../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [types](../../../Include/types.md), [RAXPlayer](RAXPlayer.md), [channel](channel.md), [loader](../Cache/loader.md), [Source/Engine/session](../session.md)
- Used By: none
- Related Blobs: none
