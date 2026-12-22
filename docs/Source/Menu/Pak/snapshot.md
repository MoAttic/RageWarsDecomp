<!-- cakeunbake:generated, do not edit by hand -->

[Prev](prompt.md) | [Up](../../../Home.md) | [Next](status.md)

# snapshot

Source: `Source/Menu/Pak/snapshot.c`

## Data

### struct PakThresholdLabel

```c
struct PakThresholdLabel
```

No docblock yet.

## Functions

### Snapshot_CreateSaveSnapshot

```c
void Snapshot_CreateSaveSnapshot(u8 *player);
```

No docblock yet.

### getSettings_snapshotCheckstatusprompt

```c
static __inline__ Shared_Game *getSettings_snapshotCheckstatusprompt(void);
```

No docblock yet.

### Snapshot_MarkSaveNotes

```c
void Snapshot_MarkSaveNotes(Shared_PakMenu *menu);
```

No docblock yet.

### pakPrompt_snapshotCheckstatusprompt

```c
static __inline__ char *pakPrompt_snapshotCheckstatusprompt(s32 *channel);
```

No docblock yet.

### Snapshot_CheckStatusPrompt

```c
s32 Snapshot_CheckStatusPrompt(MenuPakBeginProfileLoad *menu, s32 channel, s32 quiet);
```

No docblock yet.

### Snapshot_BeginProfileSave

```c
void Snapshot_BeginProfileSave(Shared_PakMenu *menu);
```

No docblock yet.

### Snapshot_BeginProfileLoad

```c
void Snapshot_BeginProfileLoad(Shared_PakMenu *menu);
```

No docblock yet.

### Pak_HasNamedNote_snapshotCheckeuropeansaveavailability

```c
static inline s32 Pak_HasNamedNote_snapshotCheckeuropeansaveavailability(char *name, s32 channel);
```

No docblock yet.

### Snapshot_EvaluateSaveChannel

```c
s32 Snapshot_EvaluateSaveChannel(void *menu, s32 ch, s32 *bestCh, s32 *bestScore);
```

No docblock yet.

### Pak_ScanNextChannel_snapshotCheckeuropeansaveavailability

```c
static inline s32 Pak_ScanNextChannel_snapshotCheckeuropeansaveavailability(s32 currentChannel);
```

No docblock yet.

### Snapshot_CheckControllerPak

```c
void Snapshot_CheckControllerPak(Shared_PakMenu *menu);
```

No docblock yet.

### pakGetChannel_snapshotCheckeuropeansaveavailability

```c
static __inline__ void pakGetChannel_snapshotCheckeuropeansaveavailability(Shared_PakMenu *menu, s32 *channel);
```

No docblock yet.

### pakSetChecksum_snapshotCheckeuropeansaveavailability

```c
static __inline__ void pakSetChecksum_snapshotCheckeuropeansaveavailability(s32 offset, s32 value);
```

No docblock yet.

### Snapshot_BeginSnapshotSave

```c
void Snapshot_BeginSnapshotSave(Shared_PakMenu *menu);
```

No docblock yet.

### Snapshot_BeginBlockLoad

```c
void Snapshot_BeginBlockLoad(Shared_PakMenu *menu);
```

No docblock yet.

### pakRecordChannel_snapshotSavecontrollerrecord

```c
static inline Player *pakRecordChannel_snapshotSavecontrollerrecord(Shared_PakMenu *menu, s32 *channel);
```

No docblock yet.

### pakRecordChannelLabel_snapshotSavecontrollerrecord

```c
static inline char *pakRecordChannelLabel_snapshotSavecontrollerrecord(s32 channel);
```

No docblock yet.

### Snapshot_SaveControllerRecord

```c
s32 Snapshot_SaveControllerRecord(s32 owner, struct Shared_PakMenu *menu, s32 unusedEvent);
```

No docblock yet.

### pakSnapshotCapacityPrompt_snapshotSavecontrollerrecord

```c
static inline char *pakSnapshotCapacityPrompt_snapshotSavecontrollerrecord(void);
```

No docblock yet.

### Snapshot_SaveSnapshotAndClose

```c
s32 Snapshot_SaveSnapshotAndClose(void *owner, Shared_PakMenu *menu, void *event);
```

No docblock yet.

### pakNoteHasGameId_snapshotSelectnote

```c
static __inline__ s32 pakNoteHasGameId_snapshotSelectnote(u8 *company, u8 *code);
```

No docblock yet.

### pakBlockHasSize_snapshotSelectnote

```c
static __inline__ s32 pakBlockHasSize_snapshotSelectnote(ControllerPakPayload *data, s32 expected);
```

No docblock yet.

### Snapshot_SelectNote

```c
s32 Snapshot_SelectNote(s32 *selection, Shared_PakMenu *menu);
```

No docblock yet.

### spaceRequired_snapshotHandlemenuaction

```c
static inline int spaceRequired_snapshotHandlemenuaction(int size);
```

No docblock yet.

### pickChannel_snapshotHandlemenuaction

```c
static inline void pickChannel_snapshotHandlemenuaction(Shared_PakMenu *menu, s32 *ch);
```

No docblock yet.

### findNote_snapshotHandlemenuaction

```c
static inline s32 findNote_snapshotHandlemenuaction(s32 ch, s32 *found);
```

No docblock yet.

### Snapshot_UpdateNoteLabel

```c
s32 Snapshot_UpdateNoteLabel(PakNoteTextEntry *entry, PakNotesMenu *menu);
```

No docblock yet.

### Snapshot_UpdateSpaceLabel

```c
s32 Snapshot_UpdateSpaceLabel(PakNoteTextEntry *entry, PakStatusPakSaveMenu *menu);
```

No docblock yet.

### Snapshot_HandleMenuAction

```c
s32 Snapshot_HandleMenuAction(s32 entry, Shared_PakMenu *menu, s32 unusedEvent);
```

No docblock yet.

### getChannel_snapshotClosenotebrowser

```c
static inline void getChannel_snapshotClosenotebrowser(PakNoteBrowserContext *menu, s32 *channel);
```

No docblock yet.

### Snapshot_CloseNoteBrowser

```c
s32 Snapshot_CloseNoteBrowser(void *entry, PakNoteBrowserContext *menu);
```

No docblock yet.

### Snapshot_RestoreSaveBlock

```c
s32 Snapshot_RestoreSaveBlock(void *menuOwner, PakPromptContext *menu);
```

No docblock yet.

### Snapshot_UpdateScoreTitle

```c
s32 Snapshot_UpdateScoreTitle(PakNoteTextEntry *item);
```

No docblock yet.

### Snapshot_UpdateThresholdLabel

```c
s32 Snapshot_UpdateThresholdLabel(PakThresholdLabel *label);
```

No docblock yet.

---

## Related

- Uses: [game_session](../../../Include/Common/game_session.md), [pak_preview_selection](../../../Include/Common/pak_preview_selection.md), [pak_save_text](../../../Include/Common/pak_save_text.md), [snapshot_payload](../../../Include/Menu/Pak/snapshot_payload.md), [Include/Menu/menu](../../../Include/Menu/menu.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [pak_load](../../../Include/Menu/pak_load.md), [defs](../../Engine/defs.md)
- Used By: none
- Related Blobs: none
