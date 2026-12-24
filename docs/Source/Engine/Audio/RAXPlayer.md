<!-- cakeunbake:generated, do not edit by hand -->

[Prev](AUDIOMGR.md) | [Up](../../../Home.md) | [Next](T2SoundElement.md)

# RAXPlayer

Source: `Include/Engine/Audio/RAXPlayer.h`, `Source/Engine/Audio/RAXPlayer.c`

## Data

### struct DialogPlayerState

```c
struct DialogPlayerState
```

State of the dialog player.

Behavior:

- Holds the resource, the request counter, the state, the group, the song, the speed, the volume and the allocated sound id.

## Functions

### Audio_UpdateDialogPlayer

```c
void Audio_UpdateDialogPlayer(DialogPlaybackPlayer *player);
```

Advances the dialog player's state machine by one frame, starting the requested song or waiting for the current one to stop.

Behavior:

- Under the bank's context lock: state 1 resets the dialog decode stream record, loads the song's header and sequence, opens the compressed stream at 22050 Hz (its result becomes the default sample's decay time), sets pitch, volume, pan, priority and effect mix, plays the sound, clears the pending group and enters state 3. State 2 waits for the sound to stop, clears the remaining decode frames and enters state 1 when a group is pending, else state 0. States 0 and 3 change nothing.

Parameters:

- `player`: Dialog player initialized by Audio_InitializeDialogPlayer.

### pick

```c
static inline s32 pick(BankAudioStartDialogGroup *bank, s32 group);
```

Original bug: The first walk tests roll <= total, so the first entry wins one draw in (100 * entries) more than its share and the last one draw fewer.

Picks one entry of a group at random with near-equal weight.

Behavior:

- Looks up the group's index range in the bank's sorted group table. A range of one entry is returned without drawing; a wider one draws Graphu64_NextRandom, advancing the primary random seed, and walks the range in steps of 100.

Parameters:

- `bank`: Bank that holds the sorted group table and its count.
- `group`: Group key to look up.

Returns: Index of the picked entry, or -1 when the group has no entry.

### restart

```c
static inline void restart(DialogGroupPlayer *player);
```

Stops a dialog that is starting or playing so the update can start the pending one.

Behavior:

- Unless the state is 0 or 2, sets state 2 and stops the player's sound.

Parameters:

- `player`: Dialog player to stop.

### Audio_StartDialogGroup

```c
s32 Audio_StartDialogGroup(DialogGroupPlayer *player, s32 group, f32 scale, int pan);
```

Requests a random song of a dialog group on the dialog player.

Behavior:

- Picks a song of the group and returns -1, changing nothing, when there is none. Otherwise under the context lock it stores the group and song, takes the next request number, picks once more and discards the result (advancing the random seed), sets the speed field to scale times the dialog timing constant and the volume field to 64, then stops a player in state 1 or 3 for restart or else sets state 1.

Parameters:

- `player`: Dialog player.
- `group`: Dialog group key; only the low 16 bits are used for the lookup.
- `scale`: Volume scale; multiplied by the dialog timing constant into the speed field, which the update uses for the sound volume.
- `pan`: Not read; the volume field, which the update passes as the pan, is always set to 64.

Returns: The new request number, or -1 when the group has no song.

### Audio_InitializeDialogPlayer

```c
void Audio_InitializeDialogPlayer(struct DialogPlayerState *record, s32 resource);
```

Prepares an idle dialog player and reserves its sound on the sound player.

Behavior:

- Stores the resource, sets request and group to -1, state and speed to 0 and volume to 64, and allocates a sound for g_dialogDefaultSample on the resource's sound player. The song field is not written.

Parameters:

- `record`: Dialog player record to initialize.
- `resource`: Address of the audio context that owns the sound player.

### Audio_StopDialogPlayer

```c
void Audio_StopDialogPlayer(void *dialogPlayer);
```

Stops the dialog player's sound under the audio context lock.

Behavior:

- Takes the lock; unless the state is 0 or 2 it sets state 2 and stops the sound; releases the lock. A pending group is kept, so the update MAY start it again once the sound has stopped.

Parameters:

- `dialogPlayer`: Dialog player.

### Audio_ChooseSequenceVariant

```c
s32 Audio_ChooseSequenceVariant(void **dialogPlayer, s16 id, s16 avoid);
```

Original bug: The draw test total >= draw favours the first entry by one draw and disfavours the last. A one-entry group returns that entry even when it equals avoid.

Picks a random entry of a sequence group while trying not to repeat a given one.

Behavior:

- Looks up the id's index range in the context's sorted sequence table. A single entry is returned as is. A wider range draws Graphu64_NextRandom, advancing the primary random seed; when the drawn entry equals a non-zero avoid it moves to the next entry, or to the previous one from the last.

Parameters:

- `dialogPlayer`: Pointer to a field that holds the audio context with the sequence table.
- `id`: Sequence group key.
- `avoid`: Entry index to avoid; 0 disables the check.

Returns: The chosen entry index, or -1 when the id has no entry.

### Audio_LoadDialogMetadata

```c
void Audio_LoadDialogMetadata(void *dialogPlayer, s32 songIndex);
```

Loads the volume scale and effect mix of a dialog song into the player.

Behavior:

- Reads the song header from the bank's sequence pack and stores its tempo field times g_dialogTempoScale in tempoScale and its volume field in volume. The sequence section is also looked up and the result discarded.

Parameters:

- `dialogPlayer`: Dialog player with the extended playback fields.
- `songIndex`: Song index; its header is pack section songIndex * 2 and its sequence section songIndex * 2 + 1.

### Audio_StopDialogPlayerUnlocked

```c
void Audio_StopDialogPlayerUnlocked(void *dialogPlayer);
```

Stops the dialog player's sound for a caller that already holds the audio context lock.

Behavior:

- Unless the state is 0 or 2 it sets state 2 and stops the sound.

Invariants:

- The caller MUST hold the context lock or otherwise exclude the audio thread.

Parameters:

- `dialogPlayer`: Dialog player.

---

## Related

- Uses: [song_player_views](../../../Include/Audio/song_player_views.md), [audio_context](../../../Include/Common/audio_context.md), [audio_loaddecodedsamples](../../../Include/Common/audio_loaddecodedsamples.md), [lldivresult](../../../Include/Common/lldivresult.md), [self](../../../Include/Common/self.md), [soundvoicepool](../../../Include/Common/soundvoicepool.md), [rangenode](../../../Include/Render/rangenode.md), [types](../../../Include/types.md), [Source/Engine/session](../session.md)
- Used By: [externs](../../../Include/Audio/externs.md), [audioworld](audioworld.md)
- Related Blobs: none
