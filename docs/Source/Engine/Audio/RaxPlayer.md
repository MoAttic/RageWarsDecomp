<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Decoder) | [Up](Home) | [Next](Sequencer)

# RaxPlayer

Source: `Include/Engine/Audio/RAXPlayer.h`, `Source/Engine/Audio/RAXPlayer.c`

## Data

### struct DialogPlayerState

```c
struct DialogPlayerState
```

No docblock yet.

## Functions

### Audio_UpdateDialogPlayer

```c
void Audio_UpdateDialogPlayer(DialogPlaybackPlayer *player);
```

No docblock yet.

### pick

```c
static inline s32 pick(BankAudioStartDialogGroup *bank, s32 group);
```

No docblock yet.

### restart

```c
static inline void restart(DialogGroupPlayer *player);
```

No docblock yet.

### Audio_StartDialogGroup

```c
s32 Audio_StartDialogGroup(DialogGroupPlayer *player, s32 group, f32 scale, int pan);
```

No docblock yet.

### Audio_InitializeDialogPlayer

```c
void Audio_InitializeDialogPlayer(struct DialogPlayerState *record, s32 resource);
```

No docblock yet.

### Audio_StopDialogPlayer

```c
void Audio_StopDialogPlayer(void *dialogPlayer);
```

No docblock yet.

### Audio_ChooseSequenceVariant

```c
s32 Audio_ChooseSequenceVariant(void **dialogPlayer, s16 id, s16 avoid);
```

No docblock yet.

### Audio_LoadDialogMetadata

```c
void Audio_LoadDialogMetadata(void *dialogPlayer, s32 songIndex);
```

No docblock yet.

### Audio_StopDialogPlayerUnlocked

```c
void Audio_StopDialogPlayerUnlocked(void *dialogPlayer);
```

No docblock yet.

---

## Related

- Uses: [Defs](Defs), [Self](Self), [SongPlayerViews](SongPlayerViews), [Soundvoicepool](Soundvoicepool), [Types](Types)
- Used By: [Audioworld](Audioworld), [Externs](Externs)
- Related Blobs: none
