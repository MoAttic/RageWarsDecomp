<!-- cakeunbake:generated, do not edit by hand -->

[Prev](audioworld.md) | [Up](../../../Home.md) | [Next](decoder.md)

# channel

Source: `Include/Engine/Audio/channel.h`, `Source/Engine/Audio/channel.c`

## Data

### struct AudioVolumeMix

```c
struct AudioVolumeMix
```

Volume mix record of one sound voice.

Behavior:

- Holds the frame, the left and right levels, the distance attenuation, the base attenuation, the priority and channel, the sound position and tracked position pointer, and the attenuation curve id.

### struct AudioVolumeControl

```c
struct AudioVolumeControl
```

Volume envelope of one sound voice.

Behavior:

- Holds the three envelope levels, the frames of the ramp and the delay before it starts.

### struct AudioVolumeVoice

```c
struct AudioVolumeVoice
```

Sound voice as the volume update reads it.

Behavior:

- Holds the voice keys, the volume mix, the volume envelope, the pan envelope, the playback state, the audio context and the volume scale.

### struct Channel

```c
struct Channel
```

One camera shake channel.

Behavior:

- Holds a mode word, a level and three state words.

### struct Wave

```c
struct Wave
```

Shake wave descriptor.

Behavior:

- Holds the wave kind, then the amplitude and phase at offsets 0xC and 0x10.

### struct SoundEnvelopeControl

```c
struct SoundEnvelopeControl
```

No docblock yet.

### struct SoundPlayer

```c
struct SoundPlayer
```

No docblock yet.

## Functions

### Channel_ComputeListenerRelativePan

```c
s16 Channel_ComputeListenerRelativePan(CVector3 *position, GameplayCamera *listener);
```

Computes the stereo pan of a sound as heard by a listener.

Behavior:

- Returns the center value 64 without a listener or when the horizontal distance is inside the center radius. Otherwise it puts the offset in the listener's frame, takes the angle to the forward direction and maps it onto the pan range.

Parameters:

- `position`: Sound position.
- `listener`: Listener camera.

Returns: The pan value.

### Channel_InitializeVoicePitchMotion

```c
void Channel_InitializeVoicePitchMotion(ViewChannelUpdateVoicePitch *view, SoundDescriptor *controller, s32 flags);
```

Sets up the pitch envelope of a new voice.

Behavior:

- Reads the pitch envelope of the sound descriptor, picks a random start in its range and the step per frame from the envelope, and stores the result as the voice's heading through the pitch ratio curve.

Parameters:

- `view`: Voice record that receives the pitch motion.
- `controller`: Sound descriptor.
- `flags`: Voice flags.

### lookupPanValue

```c
static inline s32 lookupPanValue(s32 panAngle);
```

Reads the attenuation table for a pan angle, which is symmetric around zero.

Parameters:

- `panAngle`: Angle in table steps, of either sign.

Returns: The attenuation of the angle.

### Channel_InitializeVoiceMix

```c
void Channel_InitializeVoiceMix(Voice *voice, SoundDescriptor *control, s32 voiceFlags);
```

Sets up the volume and pan of a new voice.

Behavior:

- Reads the descriptor's gain and pan settings, randomizing within their ranges, and fills the voice mix with the left and right levels from the pan lookup and the gain. A descriptor with a spatial setting computes the pan from the listener.

Parameters:

- `voice`: Voice record to fill.
- `control`: Sound descriptor.
- `voiceFlags`: Voice flags.

### apply_volume

```c
static inline void apply_volume(AudioVolumeVoice *voice, f32 level);
```

Applies a level to the sound of a voice after truncating it and scaling it by the voice's volume.

Parameters:

- `voice`: Voice whose sound is changed.
- `level`: Attenuated level.

### Channel_UpdateVoiceVolume

```c
void Channel_UpdateVoiceVolume(AudioVolumeVoice *voice);
```

Updates a voice's volume for the current frame.

Behavior:

- Uses the listener's far plane as the audible radius with a minimum of 3072 and computes the distance attenuation by the sound's curve. It applies the volume envelope and fades, and sets the voice volume to the left level times the attenuation times the master gain.

Parameters:

- `voice`: Voice to update.

### apply_pan

```c
static inline void apply_pan(VoiceChannelUpdateVoicePan *voice, u8 pan);
```

Applies a pan to the owner sound of a voice.

Behavior:

- Selects the voice sound on the owner player and sets its pan.

Parameters:

- `voice`: Voice that holds the owner and the sound index.
- `pan`: Pan to apply.

### Channel_UpdateVoicePan

```c
void Channel_UpdateVoicePan(VoiceChannelUpdateVoicePan *voice);
```

Updates a voice's pan for the current frame.

Behavior:

- With spatial panning off it centers the voice at 64. Otherwise a sweeping pan counts down its delay and steps along its envelope. A positioned voice that is not fixed takes its pan from the listener. The pan is applied to the sound player.

Parameters:

- `voice`: Voice to update.

### Channel_UpdateDistancePitchFactor

```c
void Channel_UpdateDistancePitchFactor(Emitter *emitter);
```

Updates the distance pitch factor of the emitter with id 2220.

Behavior:

- Does nothing for other ids. It resets the level when asked, then moves the level by the change in distance to the listener and clamps it to the allowed bounds.

Parameters:

- `emitter`: Emitter to update.

### selectChannel

```c
static inline char *selectChannel(VoicePitchChannelContext *context, s32 slot);
```

Selects the sound of a slot on its player.

Parameters:

- `context`: Context that holds the player and its slots.
- `slot`: Slot to select.

Returns: The sound player.

### apply

```c
static inline void apply(VoicePitchChannelContext *context, s32 slot, f32 value, ViewChannelUpdateVoicePitch *view);
```

Scales a pitch by the voice's motion factor and pitch scale and sets it on the sound of a slot.

Parameters:

- `context`: Context that holds the player and its slots.
- `slot`: Slot whose sound is changed.
- `value`: Unscaled pitch.
- `view`: Voice that supplies the two factors.

### Channel_UpdateVoicePitch

```c
void Channel_UpdateVoicePitch(ViewChannelUpdateVoicePitch *view);
```

Updates a voice's pitch for the current frame.

Behavior:

- Steps the pitch motion along its envelope and refreshes the heading. When it changed it applies the new pitch to the voice's player slot.

Parameters:

- `view`: Voice to update.

### selectChannel_channel_startnotevoice

```c
static inline char *selectChannel_channel_startnotevoice(GameAudioContext *context, s32 slot);
```

Selects the sound of a voice slot on the context player.

Behavior:

- Binds the slot's sound handle to the player and returns the player.

Parameters:

- `context`: Audio context.
- `slot`: Slot index.

Returns: The sound player of the context.

### Channel_UpdateVoicePlayback

```c
void Channel_UpdateVoicePlayback(ViewChannelUpdateVoicePlayback *view);
```

Runs one frame of a voice.

Behavior:

- Finds the nearest camera and the player state. It marks the voice done when its time runs out, when a flagged voice has finished, or when its followed track changed. A playing finished voice is stopped, and live voices copy their tracked position and update volume, pan and pitch.

Parameters:

- `view`: Voice to update.

### Channel_SelectVoiceSlot

```c
s16 Channel_SelectVoiceSlot(VoicePool *record, s32 variant, s32 count, s16 priority, s32 soundFlags);
```

Picks a voice slot for a new sound.

Behavior:

- Scans the 16 slots for a free one or the lowest priority voice that is below the new priority and not protected, releases it and returns its index. Returns -1 when none can be taken, or when the extra slot 16 is in use.

Parameters:

- `record`: Voice pool record.
- `variant`: Sound variant.
- `count`: Voice count of the sound.
- `priority`: Priority of the new sound.
- `soundFlags`: Flags of the new sound.

Returns: The slot index, or -1.

### Channel_StartNoteVoice

```c
SoundVoice *Channel_StartNoteVoice(SoundPlayer *player, SoundDescriptor *note, s32 variant, s32 userData);
```

Starts a note voice for a sound descriptor.

Behavior:

- Under the engine lock it selects a voice slot and allocates a sound on the player, then stores the descriptor, the variant, the user data, the effect and the pan and flags in the voice. It returns the voice or null when no slot is free.

Parameters:

- `player`: Sound player that owns the voices.
- `note`: Sound descriptor.
- `variant`: Sound variant.
- `userData`: User data for the voice.

Returns: The started voice, or null.

### Audio_StopVoicesExceptKey

```c
void Audio_StopVoicesExceptKey(VoicePool *record, s32 value);
```

Stops every voice whose key differs from a value.

Behavior:

- For each used slot except the local one whose value is not the key, or for every such slot when the key is -1, it marks the voice active and flag clear and stops its sound when it was started with another key.

Parameters:

- `record`: Voice pool record.
- `value`: Key to keep, or -1.

### Audio_InitializeVoiceRecord

```c
void Audio_InitializeVoiceRecord(void *voiceRecord, int owner, int slotIndex);
```

Resets one voice record.

Behavior:

- Sets the key fields to -1, stores the owner and slot index, clears the counters and flags and sets the scale fields to the initial unit.

Parameters:

- `voiceRecord`: Record to reset.
- `owner`: Owner value.
- `slotIndex`: Slot index.

### Audio_InitializeVoicePool

```c
void Audio_InitializeVoicePool(s32 *voicePool, s32 ownerAddress);
```

Resets every voice record of a pool.

Behavior:

- Initializes the 17 records of 204 bytes each with the owner, the attenuation input and output scales, and -1 keys.

Parameters:

- `voicePool`: Voice pool to reset.
- `ownerAddress`: Owner value.

### Audio_GetVoiceSoundState

```c
s32 Audio_GetVoiceSoundState(VoicePool *voicePool, s16 slotIndex);
```

Returns the player state of a voice slot.

Behavior:

- Selects the slot's sound on its player and returns the player state.

Parameters:

- `voicePool`: Voice pool.
- `slotIndex`: Slot index.

Returns: The sound player state.

### Audio_PlayVoiceSound

```c
void Audio_PlayVoiceSound(VoicePool *base, s16 index);
```

Starts the sound of a voice slot.

Behavior:

- Plays the slot's sound on its player and sets flag 8 on the slot.

Parameters:

- `base`: Voice pool.
- `index`: Slot index.

### Audio_ReleaseMatchingExclusiveVoice

```c
s32 Audio_ReleaseMatchingExclusiveVoice(VoicePool *record, s16 value, s16 id);
```

Releases the voice that holds an exclusive key.

Behavior:

- Scans the 16 slots, skipping the local one, for a used slot with the value and id whose mode has flag 0x40. It releases the first match and returns its index, or -1.

Parameters:

- `record`: Voice pool record.
- `value`: Sound value to match.
- `id`: Exclusive id to match.

Returns: The released slot index, or -1.

### Audio_HasVoiceWithKey

```c
s32 Audio_HasVoiceWithKey(VoicePool *record, s32 value);
```

Tests whether a voice has a key.

Behavior:

- Scans the 16 slots, skipping the local one, for a used slot whose value equals the key.

Parameters:

- `record`: Voice pool record.
- `value`: Key to find.

Returns: 1 when found, otherwise 0.

### Audio_StopVoiceSlot

```c
void Audio_StopVoiceSlot(s32 voicePoolAddress, s16 slotIndex);
```

Stops the sound of one voice slot.

Behavior:

- Marks the slot done and clears its tracked position. When the slot's frame differs from the player key it selects the sound, stops it when it plays and clears the handle.

Parameters:

- `voicePoolAddress`: Address of the voice pool.
- `slotIndex`: Slot index.

### Audio_ClearVoiceFlags

```c
void Audio_ClearVoiceFlags(s32 a);
```

Clears the flag word of every voice slot.

Behavior:

- Writes zero to the flag of each slot of the pool.

Parameters:

- `a`: Address of the voice pool.

### Audio_SetVoicePositionTracking

```c
void Audio_SetVoicePositionTracking(void *voiceRecord, void *initialPosition, int trackedPositionAddress);
```

Sets the position of a voice and the pointer that it tracks.

Behavior:

- Copies the initial position into the voice and stores the tracked position address.

Parameters:

- `voiceRecord`: Voice record.
- `initialPosition`: Starting position.
- `trackedPositionAddress`: Address of a position to follow.

### Audio_SetVoiceTrackId

```c
void Audio_SetVoiceTrackId(void *voiceRecord, int newTrackId);
```

Sets the track id of a voice.

Behavior:

- Stores the id in the voice.

Parameters:

- `voiceRecord`: Voice record.
- `newTrackId`: Track id.

### Audio_InitializeVoiceParameters

```c
void Audio_InitializeVoiceParameters(void *voiceRecord, void *desc, s32 extra);
```

Initializes the pitch, mix, priority and envelope of a new voice.

Behavior:

- Sets up the pitch motion and the mix, sets the default priority 64 and, for a descriptor with an envelope, loads it from metadata section five with its step. A voice that is not fixed takes its pan from the listener when spatial panning is on.

Parameters:

- `voiceRecord`: Voice record.
- `desc`: Sound descriptor.
- `extra`: Voice flags.

### Audio_UpdateVoicePool

```c
void Audio_UpdateVoicePool(void **voicePool);
```

Updates every voice of a pool.

Behavior:

- Runs Channel_UpdateVoicePlayback on each used slot of the 16 other than the local one, counts them and records the active and peak voice counts.

Parameters:

- `voicePool`: Voice pool.

### Audio_FindVoiceByKeyPair

```c
int Audio_FindVoiceByKeyPair(VoicePool *obj, int keyA, int keyB);
```

Finds the voice with two keys.

Behavior:

- Scans the 16 slots, skipping the local one, for a used slot with both keys. Returns its index or -1.

Parameters:

- `obj`: Voice pool.
- `keyA`: First key.
- `keyB`: Second key.

Returns: The slot index, or -1.

### Audio_StopVoicesByKey

```c
void Audio_StopVoicesByKey(VoicePool *record, s32 value);
```

Stops every voice whose key matches.

Behavior:

- For each used slot of the 17 other than the local one whose value equals the key, it marks the slot active, clears its flag and stops its sound when it was started with another player key.

Parameters:

- `record`: Voice pool record.
- `value`: Key to match.

### Audio_StopVoicesBySecondaryValue

```c
void Audio_StopVoicesBySecondaryValue(VoicePool *record, s32 value);
```

Stops every voice whose secondary key matches.

Behavior:

- For each used slot of the 17 other than the local one whose value equals the key, it marks the slot active, clears its flag and stops its sound when it was started with another player key.

Parameters:

- `record`: Voice pool record.
- `value`: Secondary key to match.

### Audio_StopVoicesByFlags

```c
void Audio_StopVoicesByFlags(VoicePool *record, s32 value);
```

Stops every voice whose mask matches.

Behavior:

- For each used slot of the 17 other than the local one whose mask intersects the value, it marks the slot active, clears its flag and stops its sound when it was started with another player key.

Parameters:

- `record`: Voice pool record.
- `value`: Mask to match.

### Audio_ComputeDistanceAttenuation

```c
f32 Audio_ComputeDistanceAttenuation(f32 *a, f32 *b);
```

Computes the attenuation of a sound from squared distance.

Behavior:

- Returns zero at or beyond the spatial range, otherwise one minus the squared distance over the squared range.

Parameters:

- `a`: Sound position.
- `b`: Listener position.

Returns: The attenuation from 0 to 1.

### Audio_HasVoiceOrReservedSlotWithKey

```c
s32 Audio_HasVoiceOrReservedSlotWithKey(VoicePool *record, s32 value);
```

Tests whether a voice or the reserved slot has a key.

Behavior:

- Scans the 17 slots, skipping the local one, for a used slot whose value equals the key.

Parameters:

- `record`: Voice pool record.
- `value`: Key to find.

Returns: 1 when found, otherwise 0.

### Audio_InterpolatePitchTable

```c
f32 Audio_InterpolatePitchTable(f32 pitch);
```

Looks up a pitch ratio with linear interpolation.

Behavior:

- Scales the pitch into table coordinates and interpolates between the two neighbouring table entries.

Parameters:

- `pitch`: Pitch value.

Returns: The pitch ratio.

### Audio_RandomizeSignedRange

```c
s16 Audio_RandomizeSignedRange(s16 center, s16 range);
```

Returns a value randomly offset from a center.

Behavior:

- Draws a random value from the range and adds it to the center, or subtracts it when it is negative.

Parameters:

- `center`: Center value.
- `range`: Largest offset.

Returns: The randomized value.

### Audio_RandomizeScaledByteRange

```c
f32 Audio_RandomizeScaledByteRange(u8 minimum, u8 maximum);
```

Returns a random scaled value between two bytes.

Behavior:

- Scales both bytes. A zero minimum returns zero and equal values return the minimum, otherwise it returns a random value between them.

Parameters:

- `minimum`: Lower byte.
- `maximum`: Upper byte.

Returns: The scaled random value.

### Audio_ComputeSpatialAttenuationCurve

```c
f32 Audio_ComputeSpatialAttenuationCurve(char *source, char *listener);
```

Computes the distance attenuation of a spatial sound by its curve.

Behavior:

- Measures the squared distance to the listener and returns a power of the remaining fraction selected by the sound's curve, or zero for an unknown curve.

Parameters:

- `source`: Spatial sound source.
- `listener`: Listener camera.

Returns: The attenuation.

### Audio_SetScaledVoiceVolume

```c
void Audio_SetScaledVoiceVolume(void *voiceRecord, s32 volume);
```

Sets the volume of a voice scaled by its factor.

Behavior:

- Selects the voice's sound on its player and sets the volume to the value times the voice scale.

Parameters:

- `voiceRecord`: Voice record.
- `volume`: Base volume.

### Audio_SetScaledVoicePitch

```c
void Audio_SetScaledVoicePitch(void *voiceRecord, f32 pitch);
```

Sets the pitch of a voice scaled by its factors.

Behavior:

- Selects the voice's sound on its player and sets the pitch to the value times the two pitch factors of the voice.

Parameters:

- `voiceRecord`: Voice record.
- `pitch`: Base pitch.

### Audio_SetVoicePan

```c
void Audio_SetVoicePan(Voice *voiceRecord, s32 panValue);
```

Sets the pan of a voice.

Behavior:

- Selects the voice's sound on its player and sets the pan to the low byte of the value.

Parameters:

- `voiceRecord`: Voice record.
- `panValue`: Pan value.

### Audio_QueryVoicePlaybackState

```c
void Audio_QueryVoicePlaybackState(Voice *voiceRecord);
```

Reads the playback state of a voice.

Behavior:

- Selects the voice's sound on its player and queries its state, which it discards.

Parameters:

- `voiceRecord`: Voice record.

### Audio_StartSelectedVoice

```c
void Audio_StartSelectedVoice(Voice *voiceRecord);
```

Starts the voice's player.

Behavior:

- Plays the owner's sound player.

Parameters:

- `voiceRecord`: Voice record.

### Audio_StopVoiceForDifferentKey

```c
void Audio_StopVoiceForDifferentKey(Voice *voiceRecord);
```

Stops a voice that was started with a different key.

Behavior:

- Marks the voice active, clears its flag and, when its key differs from the player key, stops its sound and clears its state.

Parameters:

- `voiceRecord`: Voice record.

### Audio_DeallocateVoiceSlot

```c
void Audio_DeallocateVoiceSlot(Voice *voiceRecord);
```

Frees the sound of a voice slot.

Behavior:

- Deallocates the sound on its player, clears the slot id and resets the slot's priority, markers, used flag, value and channel.

Parameters:

- `voiceRecord`: Voice record.

### Audio_InitVoiceVolume

```c
void Audio_InitVoiceVolume(VoicePanEnvelopeState *voiceRecord, SoundPanEnvelopeDescriptor *soundDescriptor);
```

Sets up the pan of a voice: starts at the center (64), then either loads the pan envelope selected by the sound descriptor and starts it sweeping from its start value, or takes the context's random pan or the pan relative to the listener camera when the voice has no fixed pan.

Behavior:

- Sets the pan to the center 64. A descriptor with a pan envelope loads it from metadata section five and starts its stepping. Otherwise a voice that is not fixed takes its pan from the listener when spatial panning is on.

Parameters:

- `voiceRecord`: Voice whose pan and envelope fields are set.
- `soundDescriptor`: Sound descriptor that holds the pan envelope index, or -1 for none.

### slot_id

```c
static inline short slot_id(SoundBankState *bank, int index);
```

Reads the sound handle of a slot.

Behavior:

- Returns the handle stored for the slot index in the sound bank state.

Parameters:

- `bank`: Sound bank state of the context.
- `index`: Slot index.

Returns: The sound handle.

### Audio_DeallocatePoolVoice

```c
int Audio_DeallocatePoolVoice(VoicePool *pool, short index);
```

Frees the sound of a pool voice.

Behavior:

- Deallocates the sound on its player, clears the slot id and resets the slot's priority, markers, used flag, value and channel.

Parameters:

- `pool`: Voice pool.
- `index`: Voice index.

Returns: Zero.

### SoundVoicePool_ResetNode

```c
void SoundVoicePool_ResetNode(void *cLoopingSoundData);
```

Reset a looping-sound voice node: its state and value become -1.

Behavior:

- Sets the state and value to -1.

Parameters:

- `cLoopingSoundData`: Node to reset.

### SoundVoicePool_ResetNodeNoOp

```c
void SoundVoicePool_ResetNodeNoOp(void);
```

Does nothing.

Behavior:

- Returns at once.

### SoundVoicePool_Initialize

```c
void SoundVoicePool_Initialize(void *soundVoicePool, CLoopingSoundData *availableNodes, s32 nodeCount);
```

Initializes a looping sound pool.

Behavior:

- Creates the available and playing lists, appends every node to the available list and sets the state to 0.

Parameters:

- `soundVoicePool`: Pool to initialize.
- `availableNodes`: Array of nodes.
- `nodeCount`: Number of nodes.

### SoundVoicePool_PlaySpatialSound

```c
void *SoundVoicePool_PlaySpatialSound(void *voicePool, s32 soundId, CVector3 *soundPosition, void *position, s32 fallback);
```

Starts a tracked spatial sound from the pool.

Behavior:

- Takes the first available node, moves it to the playing list, plays the sound at the position and stores the handle, id, position and position pointer in the node. Returns the node, or null when the pool is empty.

Parameters:

- `voicePool`: Pool to use.
- `soundId`: Sound id.
- `soundPosition`: Sound position.
- `position`: Position pointer that the sound follows.
- `fallback`: Fallback owner value.

Returns: The node, or null.

### SoundVoicePool_StopNode

```c
s32 SoundVoicePool_StopNode(void *work, void *wantedNode);
```

Stops one playing node.

Behavior:

- Finds the node in the playing list, stops its sound, records the handle and returns the node to the available list.

Parameters:

- `work`: Pool.
- `wantedNode`: Node to stop.

Returns: 1 when stopped, otherwise 0.

### SoundVoicePool_Pause

```c
void SoundVoicePool_Pause(void *voicePool);
```

Pauses every playing sound of a pool.

Behavior:

- Stops the sound of each playing node, records the last handle and sets the pool state to 1.

Parameters:

- `voicePool`: Pool to pause.

### SoundVoicePool_Resume

```c
void SoundVoicePool_Resume(SoundVoicePool *soundVoicePool);
```

Resumes every paused sound of a pool.

Behavior:

- Starts each playing node's sound again at its stored position and stores the new handles. The pool state returns to 0.

Parameters:

- `soundVoicePool`: Pool to resume.

### SoundVoicePool_RetireFinishedSounds

```c
void SoundVoicePool_RetireFinishedSounds(void *soundVoicePool);
```

Clears the nodes whose sounds ended.

Behavior:

- When the pool is not paused, it clears the state and value of each playing node that has no voices left.

Parameters:

- `soundVoicePool`: Pool to update.

### SoundVoicePool_StopAll

```c
void SoundVoicePool_StopAll(void *soundVoicePool);
```

Stops every sound of a pool.

Behavior:

- Stops the sound of each playing node, clears the node and moves it to the available list.

Parameters:

- `soundVoicePool`: Pool to stop.

### SoundVoicePool_GetGlobalState

```c
s32 *SoundVoicePool_GetGlobalState(void);
```

Return the address of the global state word at g_soundVoicePoolGlobalState.

Behavior:

- Returns the address of the global state word.

Returns: The address of the global state.

### SoundVoicePool_GetGlobalStateNoOp

```c
void SoundVoicePool_GetGlobalStateNoOp(void);
```

Deliberately perform no work.

Behavior:

- Returns at once.

---

## Related

- Uses: [externs](../../../Include/Audio/externs.md), [aiprofile](../../../Include/Common/aiprofile.md), [gameplay_camera](../../../Include/Common/gameplay_camera.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [channel_layouts](../../../Include/Engine/Audio/channel_layouts.md), [engine_data_source](../../../Include/System/engine_data_source.md), [types](../../../Include/types.md)
- Used By: [game_session](../../../Include/Common/game_session.md), [cteamselect](../../Ai/cteamselect.md), [weaponai](../../Ai/weaponai.md), [gsky](../../Camera/gsky.md), [audioworld](audioworld.md)
- Related Blobs: none
