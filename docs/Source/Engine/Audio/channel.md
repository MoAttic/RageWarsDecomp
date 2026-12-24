<!-- cakeunbake:generated, do not edit by hand -->

[Prev](audioworld.md) | [Up](../../../Home.md) | [Next](decoder.md)

# channel

Source: `Include/Engine/Audio/channel.h`, `Source/Engine/Audio/channel.c`

## Data

### struct AudioVolumeMix

```c
struct AudioVolumeMix
```

Volume mix of one sound voice, from the start frame to the pitch ramp.

Behavior:

- The part of a voice record that volume setup and update address as one block.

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

- Holds the voice keys, the volume mix, the volume envelope, the pan ramp, the playback state, the audio context and the volume scale.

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

Shake wave descriptor, with the layout of one shake axis.

Behavior:

- Holds the wave kind, the shake level and its peak, then the amplitude and the phase.

### struct SoundEnvelopeControl

```c
struct SoundEnvelopeControl
```

Volume envelope view of a voice.

Behavior:

- Overlays the levels, ramp frames and start delay of the voice envelope.

### struct SoundPlayer

```c
struct SoundPlayer
```

Voice pool as the note starter reads it.

Behavior:

- Holds the owning audio context followed by the voice records.

## Functions

### Channel_ComputeListenerRelativePan

```c
s16 Channel_ComputeListenerRelativePan(CVector3 *position, GameplayCamera *listener);
```

Computes the stereo pan of a sound as heard by a listener.

Behavior:

- Returns 64 without a listener, within a small horizontal radius or straight ahead or behind. Else it turns the sound-to-listener offset into the view frame and returns 64 plus or minus 64 times the sine of its horizontal angle from the forward axis, signed by the side.

Parameters:

- `position`: Sound position.
- `listener`: Listener camera, or 0.

Returns: Pan from 0 to 128, 64 being center.

### Channel_InitializeVoicePitchMotion

```c
void Channel_InitializeVoicePitchMotion(ViewChannelUpdateVoicePitch *view, SoundDescriptor *controller, s32 flags);
```

Pointer hazard: Only the upper pitch limit is checked, so a very low pitch indexes before the curve.
Pointer hazard: With no preset the ramp uses the angle values left in the voice record.

Sets up the pitch and pitch ramp of a new voice.

Behavior:

- Loads the angles from metadata section four, or only the base cents from the descriptor yaw. Adds its x offset plus or minus a random value between x and y, applies the flag raise or lower, caps the result and stores the pitch ratio from g_audioPitchRatioCurve. Descriptor flag 2 also sets the ramp step and start.

Parameters:

- `view`: Voice that receives the pitch motion.
- `controller`: Sound descriptor.
- `flags`: Voice flags; 0x40 raises and 0x80 lowers the pitch by a fixed step.

Note: The base and the random offset are independent draws, so the sign draw is not the sign of the value used.

### lookupPanValue

```c
static inline s32 lookupPanValue(s32 panAngle);
```

Reads the attenuation table for a level index of either sign.

Behavior:

- Returns g_voiceAttenuationTable at the absolute value of the index.

Parameters:

- `panAngle`: Table index, -90 to 90; 0 is loudest.

Returns: The table volume.

### Channel_InitializeVoiceMix

```c
void Channel_InitializeVoiceMix(Voice *voice, SoundDescriptor *control, s32 voiceFlags);
```

Sets up the volume levels of a new voice.

Behavior:

- Picks the volume scale and the envelope (metadata section three or the descriptor's level). Unless flag 0x800, a fixed voice or no listener, draws a gain from the variant's range and stores the distance attenuation by curve; else uses the default gain for both. Writes left and right levels from the attenuation table, starting the volume ramp for flag 4.

Invariants:

- Distance attenuation uses the g_spatialSoundRangeSquared that the last volume update left.

Parameters:

- `voice`: Voice whose position, curve, sound id and envelope are used; levels are written.
- `control`: Sound descriptor.
- `voiceFlags`: Not used.

Note: The scale table only lists sound id 1, so only that sound is scaled (0.85).

### apply_volume

```c
static inline void apply_volume(AudioVolumeVoice *voice, f32 level);
```

Applies a level to the sound of a voice after scaling it by the voice's volume.

Behavior:

- Selects the voice's sound and sets its volume to the truncated level times volumeScale.

Parameters:

- `voice`: Voice whose sound is changed.
- `level`: Attenuated level.

### Channel_UpdateVoiceVolume

```c
void Channel_UpdateVoiceVolume(AudioVolumeVoice *voice);
```

Pointer hazard: The context listener camera MUST NOT be null.

Updates a voice's volume for the current frame.

Behavior:

- Writes g_spatialSoundRangeSquared from the listener far plane (at least 3072), widened by curve. Updates the attenuation, eased during cinema sequences. With flag 4, after the delay, ramps the envelope to its target and stops the voice on reaching zero. Sets the sound volume from level, attenuation and the context gain.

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

- With spatial panning off it applies 64 without storing it. A sweeping pan counts down its delay, then steps to its target, and is applied. A positional voice that is not fixed takes and applies the listener pan. Otherwise it stores 64 without applying it.

Parameters:

- `voice`: Voice to update.

### Channel_UpdateDistancePitchFactor

```c
void Channel_UpdateDistancePitchFactor(Emitter *emitter);
```

Updates the distance driven pitch factor of the emitter with sound id 2220.

Behavior:

- Does nothing for other ids. Resets the factor when the reset word is set, stores the squared listener distance, lowers the factor a step when receding and raises it when closing, clamped to its bounds. With no change it eases one step toward the rest factor.

Parameters:

- `emitter`: Voice record in its emitter layout.

### selectChannel

```c
static inline char *selectChannel(VoicePitchChannelContext *context, s32 slot);
```

Selects the sound of a slot on its player.

Behavior:

- Binds the slot's sound handle to the player.

Parameters:

- `context`: Context that holds the player and its slots.
- `slot`: Slot to select.

Returns: The sound player.

### apply

```c
static inline void apply(VoicePitchChannelContext *context, s32 slot, f32 value, ViewChannelUpdateVoicePitch *view);
```

Scales a pitch by the voice's two factors and sets it on the sound of a slot.

Behavior:

- Selects the slot's sound and sets its pitch to value times the motion factor and the pitch scale.

Parameters:

- `context`: Context that holds the player and its slots.
- `slot`: Slot whose sound is changed.
- `value`: Unscaled pitch ratio.
- `view`: Voice that supplies the two factors.

### Channel_UpdateVoicePitch

```c
void Channel_UpdateVoicePitch(ViewChannelUpdateVoicePitch *view);
```

Updates a voice's pitch for the current frame.

Behavior:

- Positional voices refresh the distance factor every fourth frame. With flags 2 and 8, after the delay, a pitch ramp short of its target steps, looks up the ratio and applies it. Otherwise the current ratio is reapplied only on a refresh frame.

Parameters:

- `view`: Voice to update.

### selectChannel_channel_startnotevoice

```c
static inline char *selectChannel_channel_startnotevoice(GameAudioContext *context, s32 slot);
```

Selects the sound of a voice slot on the context player.

Behavior:

- Binds the slot's sound handle to the player.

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

- Sets the listener camera. Marks the voice done when inaudible, when its volume ramp is at zero or its followed track changed, and stops a done sound. Counts down a start delay and starts it. Frees a stopped voice's slot. Otherwise copies the tracked position and updates volume, pan and pitch.

Parameters:

- `view`: Voice to update.

Note: While flag 0x10 is set without flag 8, each frame only calls alSndpPlay; this path never sets flag 8.

### Channel_SelectVoiceSlot

```c
s16 Channel_SelectVoiceSlot(VoicePool *record, s32 variant, s32 count, s16 priority, s32 soundFlags);
```

Picks a voice slot for a new sound, stealing a lower priority voice if needed.

Behavior:

- Returns the first free slot of 16. Else releases the lowest priority voice below the new priority (100 is never taken) and returns 16, the spare record, unless the spare is in use.

Parameters:

- `record`: Voice pool.
- `variant`: Not used.
- `count`: Not used.
- `priority`: Priority of the new sound.
- `soundFlags`: Not used.

Returns: Slot 0 to 16, or -1.

Note: The victim is released even when -1 follows because the spare is busy.

### Channel_StartNoteVoice

```c
SoundVoice *Channel_StartNoteVoice(SoundPlayer *player, SoundDescriptor *note, s32 variant, s32 userData);
```

Original bug: A sound index equal to the bank's sound count passes the check and reads past the sound array.

Starts a note voice for a sound descriptor.

Behavior:

- Under the context lock rolls the play chance, picks a slot, allocates the bank sound and sets its priority, then fills the voice with serial, owner, id, gain, center pan and flags. Slot 16 allocates no sound. Updates the context's current slot, allocated count and serial counter.

Parameters:

- `player`: Voice pool and its context.
- `note`: Sound descriptor.
- `variant`: Sound variant.
- `userData`: User data for the voice.

Returns: The voice, or null when the roll fails, no slot or sound is free, or the index exceeds the bank.

Note: The caller MUST finish setup with Audio_InitializeVoiceParameters.

### Audio_StopVoicesExceptKey

```c
void Audio_StopVoicesExceptKey(VoicePool *record, s32 value);
```

Stops every voice whose sound id differs from a value.

Behavior:

- For each used slot of the 16, except the one being started, with another sound id (all when value is -1), marks it done, drops the tracked position and stops its sound unless it started this frame.

Parameters:

- `record`: Voice pool.
- `value`: Sound id to keep, or -1.

### Audio_InitializeVoiceRecord

```c
void Audio_InitializeVoiceRecord(void *voiceRecord, int owner, int slotIndex);
```

Resets one voice record.

Behavior:

- Sets the key, channel and owner id fields to -1, stores the context and slot index, clears counters and flags, enables music gain scaling and sets the three scale fields to 1.

Parameters:

- `voiceRecord`: Record to reset.
- `owner`: Address of the audio context.
- `slotIndex`: Slot index, or -1 for a record with no slot.

### Audio_InitializeVoicePool

```c
void Audio_InitializeVoicePool(s32 *voicePool, s32 ownerAddress);
```

Builds the attenuation table and resets every voice of a pool.

Behavior:

- Fills g_voiceAttenuationTable[0..90] with a fifth power fall from 32000 to 0, stores the context in the pool and resets all 17 voice records.

Parameters:

- `voicePool`: Voice pool to reset.
- `ownerAddress`: Address of the audio context.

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

- Plays the player's currently selected sound and sets flag 8 on the slot.

Parameters:

- `base`: Voice pool.
- `index`: Slot index.

Note: The caller MUST have selected the slot's sound, for example with Audio_GetVoiceSoundState.

### Audio_ReleaseMatchingExclusiveVoice

```c
s32 Audio_ReleaseMatchingExclusiveVoice(VoicePool *record, s16 value, s16 id);
```

Releases the voice that holds an exclusive key.

Behavior:

- Scans 16 slots, skipping the one being started, for a used voice with the sound id, flag 0x40 and the channel. Releases the first match.

Parameters:

- `record`: Voice pool.
- `value`: Sound id to match.
- `id`: Channel to match, the exclusive key of the new sound.

Returns: The released slot index, or -1.

### Audio_HasVoiceWithKey

```c
s32 Audio_HasVoiceWithKey(VoicePool *record, s32 value);
```

Tests whether a voice plays a sound id.

Behavior:

- Scans 16 slots, skipping the one being started, for a used voice with the id.

Parameters:

- `record`: Voice pool.
- `value`: Sound id to find.

Returns: 1 when found, otherwise 0.

### Audio_StopVoiceSlot

```c
void Audio_StopVoiceSlot(s32 voicePoolAddress, s16 slotIndex);
```

Stops the sound of one voice slot.

Behavior:

- Marks the voice done and drops its tracked position. Unless it started this frame it stops a playing sound and sets the sound word to -1.

Parameters:

- `voicePoolAddress`: Address of the voice pool.
- `slotIndex`: Slot index.

### Audio_ClearVoiceFlags

```c
void Audio_ClearVoiceFlags(s32 a);
```

Stops every voice from following a position.

Behavior:

- Writes 0 to the tracked position pointer of all 17 voice records.

Parameters:

- `a`: Address of the voice pool.

### Audio_SetVoicePositionTracking

```c
void Audio_SetVoicePositionTracking(void *voiceRecord, void *initialPosition, int trackedPositionAddress);
```

Pointer hazard: A followed address MUST stay valid while the voice plays.

Sets the position of a voice and the position that it follows.

Behavior:

- Copies the initial position into the voice and stores the tracked address.

Parameters:

- `voiceRecord`: Voice record.
- `initialPosition`: Starting position.
- `trackedPositionAddress`: Address of a position to follow, or 0.

### Audio_SetVoiceTrackId

```c
void Audio_SetVoiceTrackId(void *voiceRecord, int newTrackId);
```

Sets the sound id of a voice.

Behavior:

- Stores the id in the voice.

Parameters:

- `voiceRecord`: Voice record.
- `newTrackId`: Sound id.

### Audio_InitializeVoiceParameters

```c
void Audio_InitializeVoiceParameters(void *voiceRecord, void *desc, s32 extra);
```

Pointer hazard: An envelope with 0 frames divides by zero.

Sets up pitch, levels and pan of a new voice.

Behavior:

- Initializes pitch motion and levels and centers the pan at 64. A descriptor with a pan envelope loads it from metadata section five and starts the sweep. Otherwise, for a voice not fixed with spatial panning on, sound ids below 256 take the context random pan and others the listener pan.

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

- Runs Channel_UpdateVoicePlayback on each used slot of 16 except the one being started, then writes g_activeVoiceCount and raises g_peakActiveVoiceCount.

Parameters:

- `voicePool`: Voice pool.

### Audio_FindVoiceByKeyPair

```c
int Audio_FindVoiceByKeyPair(VoicePool *obj, int keyA, int keyB);
```

Finds the voice with a sound id and owner id.

Behavior:

- Scans 16 slots, skipping the one being started, for a used voice with both values.

Parameters:

- `obj`: Voice pool.
- `keyA`: Sound id.
- `keyB`: Owner id.

Returns: The slot index, or -1.

### Audio_StopVoicesByKey

```c
void Audio_StopVoicesByKey(VoicePool *record, s32 value);
```

Stops every voice that plays a sound id.

Behavior:

- For each used record of 17, except the one being started, with the id, marks it done, drops the tracked position and stops its sound unless it started this frame.

Parameters:

- `record`: Voice pool.
- `value`: Sound id to match.

### Audio_StopVoicesBySecondaryValue

```c
void Audio_StopVoicesBySecondaryValue(VoicePool *record, s32 value);
```

Stops every voice of one owner.

Behavior:

- For each used record of 17, except the one being started, with the owner id, marks it done, drops the tracked position and stops its sound unless it started this frame.

Parameters:

- `record`: Voice pool.
- `value`: Owner id to match.

### Audio_StopVoicesByFlags

```c
void Audio_StopVoicesByFlags(VoicePool *record, s32 value);
```

Stops every voice whose flags intersect a mask.

Behavior:

- For each used record of 17, except the one being started, with any mask bit, marks it done, drops the tracked position and stops its sound unless it started this frame.

Parameters:

- `record`: Voice pool.
- `value`: Flag mask.

### Audio_ComputeDistanceAttenuation

```c
f32 Audio_ComputeDistanceAttenuation(f32 *a, f32 *b);
```

Computes the linear attenuation of a sound from squared distance.

Behavior:

- Returns 0 at or beyond g_spatialSoundRangeSquared, otherwise 1 minus the squared distance over it.

Parameters:

- `a`: Sound position as three floats.
- `b`: Listener position as three floats.

Returns: The attenuation from 0 to 1.

### Audio_HasVoiceOrReservedSlotWithKey

```c
s32 Audio_HasVoiceOrReservedSlotWithKey(VoicePool *record, s32 value);
```

Tests whether a voice, the spare record included, plays a sound id.

Behavior:

- Scans 17 records, skipping the one being started, for a used voice with the id.

Parameters:

- `record`: Voice pool.
- `value`: Sound id to find.

Returns: 1 when found, otherwise 0.

### Audio_InterpolatePitchTable

```c
f32 Audio_InterpolatePitchTable(f32 pitch);
```

Pointer hazard: Pitch outside -6000 to 1200 reads outside the table.

Converts a pitch in cents to a pitch ratio.

Behavior:

- Maps cents to an index of g_audioPitchRatioCurve, reached one word past g_voicePitchTableBase, as (pitch + 6000) / 60 and interpolates linearly between neighbors.

Parameters:

- `pitch`: Pitch in cents.

Returns: The pitch ratio, 1 at 0 cents.

### Audio_RandomizeSignedRange

```c
s16 Audio_RandomizeSignedRange(s16 center, s16 range);
```

Offsets a center value by a random amount.

Behavior:

- Returns center plus or minus a random value between center and range; a first draw chooses the sign and a second draw supplies the value. Advances the random seed.

Parameters:

- `center`: Base value and one end of the random draw.
- `range`: Other end of the random draw.

Returns: The randomized value.

Note: The sign is not taken from the value used, so this is not the absolute value of one draw.

### Audio_RandomizeScaledByteRange

```c
f32 Audio_RandomizeScaledByteRange(u8 minimum, u8 maximum);
```

Draws a gain between two percentages.

Behavior:

- Scales both bytes by 0.01. A minimum of 100 percent returns 1, equal values return the minimum, otherwise a random value between them is drawn.

Parameters:

- `minimum`: Lower bound in percent.
- `maximum`: Upper bound in percent, not below the minimum.

Returns: The gain.

### Audio_ComputeSpatialAttenuationCurve

```c
f32 Audio_ComputeSpatialAttenuationCurve(char *source, char *listener);
```

Computes the distance attenuation of a spatial sound by its curve.

Behavior:

- Takes 1 minus squared distance over g_spatialSoundRangeSquared, or 0 beyond it. Curve 2 returns it, curve 1 its square, curve 0 its eighth power and others 0.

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

- Selects the voice's sound and sets the volume to the value times volumeScale.

Parameters:

- `voiceRecord`: Voice record.
- `volume`: Base volume.

### Audio_SetScaledVoicePitch

```c
void Audio_SetScaledVoicePitch(void *voiceRecord, f32 pitch);
```

Sets the pitch of a voice scaled by its factors.

Behavior:

- Selects the voice's sound and sets the pitch to the value times its two pitch factors.

Parameters:

- `voiceRecord`: Voice record.
- `pitch`: Base pitch ratio.

### Audio_SetVoicePan

```c
void Audio_SetVoicePan(Voice *voiceRecord, s32 panValue);
```

Sets the pan of a voice's sound.

Behavior:

- Selects the voice's sound and sets the pan to the low byte of the value. The record pan is unchanged.

Parameters:

- `voiceRecord`: Voice record.
- `panValue`: Pan value.

### Audio_QueryVoicePlaybackState

```c
void Audio_QueryVoicePlaybackState(Voice *voiceRecord);
```

Queries the playback state of a voice and discards it.

Behavior:

- Selects the voice's sound on its player and queries the state. Only the selection persists.

Parameters:

- `voiceRecord`: Voice record.

### Audio_StartSelectedVoice

```c
void Audio_StartSelectedVoice(Voice *voiceRecord);
```

Starts the sound currently selected on a voice's player.

Behavior:

- Calls alSndpPlay on the context player without selecting the voice's sound first.

Parameters:

- `voiceRecord`: Voice record.

### Audio_StopVoiceForDifferentKey

```c
void Audio_StopVoiceForDifferentKey(Voice *voiceRecord);
```

Stops one voice.

Behavior:

- Marks the voice done and drops its tracked position. Unless it started this frame it stops a playing sound and sets the sound word to -1.

Parameters:

- `voiceRecord`: Voice record.

### Audio_DeallocateVoiceSlot

```c
void Audio_DeallocateVoiceSlot(Voice *voiceRecord);
```

Frees the sound of a voice.

Behavior:

- Deallocates the slot's sound, sets the slot id to -1 and resets the priority, keys, sound id, channel and owner id.

Parameters:

- `voiceRecord`: Voice record with a valid slot.

### Audio_InitVoiceVolume

```c
void Audio_InitVoiceVolume(VoicePanEnvelopeState *voiceRecord, SoundPanEnvelopeDescriptor *soundDescriptor);
```

Pointer hazard: An envelope with 0 duration divides by zero.

Sets up the pan of a voice.

Behavior:

- Sets the pan to 64. A descriptor with a pan envelope loads it from metadata section five and starts the sweep. Otherwise, for a voice not fixed with spatial panning on, sound ids below 256 take the context random pan and others the listener pan.

Parameters:

- `voiceRecord`: Voice whose pan and envelope fields are set.
- `soundDescriptor`: Sound descriptor that holds the pan envelope index, or -1 for none.

### slot_id

```c
static inline short slot_id(SoundBankState *bank, int index);
```

Reads the sound handle of a slot.

Behavior:

- Returns the handle stored for the slot index.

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

- Deallocates the slot's sound, sets the slot id to -1 and resets the priority, keys, sound id, channel and owner id.

Parameters:

- `pool`: Voice pool.
- `index`: Voice index.

Returns: Zero.

### SoundVoicePool_ResetNode

```c
void SoundVoicePool_ResetNode(void *cLoopingSoundData);
```

Marks a looping sound node empty.

Behavior:

- Sets the sound id and play id of the node to -1. List membership is unchanged.

Parameters:

- `cLoopingSoundData`: Node to reset.

### SoundVoicePool_ResetNodeNoOp

```c
void SoundVoicePool_ResetNodeNoOp(void);
```

Serves as an empty hook.

Behavior:

- Returns at once and touches no state.

### SoundVoicePool_Initialize

```c
void SoundVoicePool_Initialize(void *soundVoicePool, CLoopingSoundData *availableNodes, s32 nodeCount);
```

Initializes a looping sound pool.

Behavior:

- Creates the available and playing lists, appends every node to the available list and marks the pool running.

Parameters:

- `soundVoicePool`: Pool to initialize.
- `availableNodes`: Array of nodes.
- `nodeCount`: Number of nodes.

### SoundVoicePool_PlaySpatialSound

```c
void *SoundVoicePool_PlaySpatialSound(void *voicePool, s32 soundId, CVector3 *soundPosition, void *position, s32 fallback);
```

Pointer hazard: The followed address MUST stay valid until the node is stopped.

Starts a tracked spatial sound from the pool.

Behavior:

- Moves the first available node to the playing list, plays the sound and stores the play id, sound id, position and followed address in it. Writes g_lastStartedPoolSoundHandle.

Parameters:

- `voicePool`: Pool to use.
- `soundId`: Sound id, truncated to 16 bits for playback.
- `soundPosition`: Sound position.
- `position`: Position address that the sound follows.
- `fallback`: Owner id passed to the sound.

Returns: The node, or null when the pool is empty.

Note: The node stays taken until stopped, even when nothing played.

### SoundVoicePool_StopNode

```c
s32 SoundVoicePool_StopNode(void *work, void *wantedNode);
```

Stops one playing node.

Behavior:

- When the node is on the playing list, stops its sound, writes g_lastStoppedPoolSoundHandle and moves the node to the available list.

Parameters:

- `work`: Pool.
- `wantedNode`: Node to stop, or 0.

Returns: 1 when stopped, otherwise 0.

### SoundVoicePool_Pause

```c
void SoundVoicePool_Pause(void *voicePool);
```

Pauses every playing sound of a pool.

Behavior:

- Stops the sound of each playing node, keeps the nodes listed, writes g_lastPausedPoolSoundHandle and marks the pool paused.

Parameters:

- `voicePool`: Pool to pause.

### SoundVoicePool_Resume

```c
void SoundVoicePool_Resume(SoundVoicePool *soundVoicePool);
```

Pointer hazard: Nodes retired by SoundVoicePool_RetireFinishedSounds are replayed with sound id -1.

Resumes every paused sound of a pool.

Behavior:

- Plays each playing node's sound again at its stored position with owner -1, stores the new play ids, writes g_lastResumedPoolSoundHandle and marks the pool running.

Parameters:

- `soundVoicePool`: Pool to resume.

### SoundVoicePool_RetireFinishedSounds

```c
void SoundVoicePool_RetireFinishedSounds(void *soundVoicePool);
```

Empties the nodes whose sounds ended.

Behavior:

- Unless the pool is paused, sets the ids of each playing node with no voices left to -1.

Parameters:

- `soundVoicePool`: Pool to update.

Note: The node stays on the playing list; only a stop returns it to the available list.

### SoundVoicePool_StopAll

```c
void SoundVoicePool_StopAll(void *soundVoicePool);
```

Stops every sound of a pool.

Behavior:

- Stops the sound of each playing node, empties the node and moves it to the available list.

Parameters:

- `soundVoicePool`: Pool to stop.

### SoundVoicePool_GetGlobalState

```c
s32 *SoundVoicePool_GetGlobalState(void);
```

Returns the game's looping sound pool.

Behavior:

- Returns the address of g_soundVoicePoolGlobalState. Changes nothing.

Returns: The pool address.

### SoundVoicePool_GetGlobalStateNoOp

```c
void SoundVoicePool_GetGlobalStateNoOp(void);
```

Serves as an empty hook.

Behavior:

- Returns at once and touches no state.

---

## Related

- Uses: [externs](../../../Include/Audio/externs.md), [aiprofile](../../../Include/Common/aiprofile.md), [cartridgereadworker](../../../Include/Common/cartridgereadworker.md), [gameplay_camera](../../../Include/Common/gameplay_camera.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [channel_layouts](../../../Include/Engine/Audio/channel_layouts.md), [engine_data_source](../../../Include/System/engine_data_source.md), [types](../../../Include/types.md)
- Used By: [game_session](../../../Include/Common/game_session.md), [cteamselect](../../Ai/cteamselect.md), [weaponai](../../Ai/weaponai.md), [gsky](../../Camera/gsky.md), [audioworld](audioworld.md)
- Related Blobs: none
