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

Runs one frame of the dialog player.

Behavior:

- Under the context lock it handles the player state. State 1 starts the song, opening the compressed stream at 22050 Hz and setting the pitch, volume, pan, priority and effect mix of the sound before it plays, and moves to state 3. State 2 waits for the sound to stop, clears the decode frames and returns to state 1 when a restart is pending or to idle otherwise.

Parameters:

- `player`: Dialog player.

### pick

```c
static inline s32 pick(BankAudioStartDialogGroup *bank, s32 group);
```

Picks one entry of a sorted group at random with equal weight.

Parameters:

- `bank`: Bank that holds the sorted group table.
- `group`: Group to pick from.

Returns: Index of the picked entry, or -1 when the group has none.

### restart

```c
static inline void restart(DialogGroupPlayer *player);
```

Stops a playing dialog so that it can start again.

Parameters:

- `player`: Dialog player to stop. One that is already stopping or idle is left alone.

### Audio_StartDialogGroup

```c
s32 Audio_StartDialogGroup(DialogGroupPlayer *player, s32 group, f32 scale, int pan);
```

Starts a dialog group.

Behavior:

- Returns -1 when no song is picked for the group. Otherwise under the lock it stores the group and song, takes a new request number, sets the speed from the scale and the volume to 64, and restarts the player when it was playing or waiting. Otherwise it sets the waiting state.

Parameters:

- `player`: Dialog player.
- `group`: Dialog group.
- `scale`: Speed scale.
- `pan`: Pan value.

Returns: The request number, or -1.

### Audio_InitializeDialogPlayer

```c
void Audio_InitializeDialogPlayer(struct DialogPlayerState *record, s32 resource);
```

Initializes the dialog player.

Behavior:

- Stores the resource, sets the request and group to -1, the state to 0, the speed to 0 and the volume to 64, and allocates the default dialog sample on the sound player.

Parameters:

- `record`: Dialog player record.
- `resource`: Audio context resource.

### Audio_StopDialogPlayer

```c
void Audio_StopDialogPlayer(void *dialogPlayer);
```

Stops the dialog under the audio lock.

Behavior:

- Takes the lock. When the player is not stopped or idle it sets the stopped state and stops the sound. It releases the lock.

Parameters:

- `dialogPlayer`: Dialog player.

### Audio_ChooseSequenceVariant

```c
s32 Audio_ChooseSequenceVariant(void **dialogPlayer, s16 id, s16 avoid);
```

Picks one variant of a sequence by random choice.

Behavior:

- Finds the range of entries for the id in the sorted table and returns -1 when there is none. It picks a random entry in the range, avoiding the one to avoid by moving to a neighbour.

Parameters:

- `dialogPlayer`: Pointer to the table holder.
- `id`: Sequence id.
- `avoid`: Variant to avoid.

Returns: The chosen entry, or -1.

### Audio_LoadDialogMetadata

```c
void Audio_LoadDialogMetadata(void *dialogPlayer, s32 songIndex);
```

Loads the tempo and volume of a dialog song.

Behavior:

- Reads the song record, converts its tempo into a tempo scale and stores the song volume.

Parameters:

- `dialogPlayer`: Dialog player.
- `songIndex`: Song index.

### Audio_StopDialogPlayerUnlocked

```c
void Audio_StopDialogPlayerUnlocked(void *dialogPlayer);
```

Stops the dialog without taking the lock.

Behavior:

- When the player is not stopped or idle it sets the stopped state and stops the sound.

Parameters:

- `dialogPlayer`: Dialog player.

---

## Related

- Uses: [song_player_views](../../../Include/Audio/song_player_views.md), [audio_context](../../../Include/Common/audio_context.md), [audio_loaddecodedsamples](../../../Include/Common/audio_loaddecodedsamples.md), [lldivresult](../../../Include/Common/lldivresult.md), [self](../../../Include/Common/self.md), [soundvoicepool](../../../Include/Common/soundvoicepool.md), [rangenode](../../../Include/Render/rangenode.md), [types](../../../Include/types.md), [Source/Engine/session](../session.md)
- Used By: [externs](../../../Include/Audio/externs.md), [audioworld](audioworld.md)
- Related Blobs: none
