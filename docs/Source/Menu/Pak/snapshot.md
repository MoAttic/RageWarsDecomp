<!-- cakeunbake:generated, do not edit by hand -->

[Prev](prompt.md) | [Up](../../../Home.md) | [Next](status.md)

# snapshot

Source: `Source/Menu/Pak/snapshot.c`

## Data

None.

## Functions

### Snapshot_CreateSaveSnapshot

```c
void Snapshot_CreateSaveSnapshot(u8 *player);
```

Builds a save snapshot of the world for a player.

Behavior:

- Frees any earlier snapshot buffer, allocates a new one sized for the world notes, and fills it from the player and the world state.

Parameters:

- `player`: player record to snapshot.

### getSettings_snapshotCheckstatusprompt

```c
static __inline__ Shared_Game *getSettings_snapshotCheckstatusprompt(void);
```

No docblock yet.

### Snapshot_MarkSaveNotes

```c
void Snapshot_MarkSaveNotes(Shared_PakMenu *menu);
```

Marks the pak notes that belong to the game save.

Behavior:

- Walks the notes of the selected pak and flags those whose name, company and game code match the save files of this game.

Parameters:

- `menu`: pak menu.

### pakPrompt_snapshotCheckstatusprompt

```c
static __inline__ char *pakPrompt_snapshotCheckstatusprompt(s32 *channel);
```

No docblock yet.

### Snapshot_CheckStatusPrompt

```c
s32 Snapshot_CheckStatusPrompt(MenuPakBeginProfileLoad *menu, s32 channel, s32 quiet);
```

Checks the pak status of a channel and shows the matching prompt for a problem.

Behavior:

- Probes the pak first. A healthy pak raises no prompt, and every error status maps to its own prompt text.

Parameters:

- `menu`: pak menu.
- `channel`: controller port to check.
- `quiet`: nonzero skips the prompt.

Returns: nonzero when a prompt was raised or the pak is not usable, zero when the pak is fine.

### Snapshot_BeginProfileSave

```c
void Snapshot_BeginProfileSave(Shared_PakMenu *menu);
```

Starts the save of a player profile to a controller pak.

Behavior:

- Puts the pak menu into profile save mode, picks a channel and opens either the save dialog or the pak problem dialog.

Parameters:

- `menu`: pak menu.

### Snapshot_BeginProfileLoad

```c
void Snapshot_BeginProfileLoad(Shared_PakMenu *menu);
```

Starts the load of a player profile from a controller pak.

Behavior:

- Puts the pak menu into profile load mode, hides the note entry and opens the dialog that matches the state of the pak.

Parameters:

- `menu`: pak menu.

### Pak_HasNamedNote_snapshotCheckeuropeansaveavailability

```c
static inline s32 Pak_HasNamedNote_snapshotCheckeuropeansaveavailability(char *name, s32 channel);
```

No docblock yet.

### Snapshot_EvaluateSaveChannel

```c
s32 Snapshot_EvaluateSaveChannel(void *menu, s32 ch, s32 *bestCh, s32 *bestScore);
```

Scores a controller pak channel as a place to save a profile.

Behavior:

- Prefers a pak that already holds this game's notes, then one with enough free space. It updates the best choice only for a higher score.

Parameters:

- `menu`: pak menu.
- `ch`: channel to score.
- `bestCh`: best channel so far, updated when this one is better.
- `bestScore`: best score so far, updated when this one is better.

Returns: zero when the channel is usable, otherwise a status code.

### Pak_ScanNextChannel_snapshotCheckeuropeansaveavailability

```c
static inline s32 Pak_ScanNextChannel_snapshotCheckeuropeansaveavailability(s32 currentChannel);
```

No docblock yet.

### Snapshot_CheckControllerPak

```c
void Snapshot_CheckControllerPak(Shared_PakMenu *menu);
```

Checks the controller paks for a save of this game.

Behavior:

- Looks across the paks for existing notes and free space, retries on a busy pak, and stores the chosen channel and a status for the menu to act on.

Parameters:

- `menu`: pak menu.

### pakGetChannel_snapshotCheckeuropeansaveavailability

```c
static __inline__ void pakGetChannel_snapshotCheckeuropeansaveavailability(Shared_PakMenu *menu, s32 *channel);
```

No docblock yet.

### pakSetChecksum_snapshotCheckeuropeansaveavailability

```c
static __inline__ void pakSetChecksum_snapshotCheckeuropeansaveavailability(s32 offset, s32 value);
```

Stores the snapshot checksum after the note bytes of the saved snapshot.

Behavior:

- The checksum word follows the g_worldSnapshotNoteBytes bytes of note data, as Timer_SetSaveTrailerValue does.

Parameters:

- `offset`: Address of the snapshot.
- `value`: Checksum to store.

### Snapshot_BeginSnapshotSave

```c
void Snapshot_BeginSnapshotSave(Shared_PakMenu *menu);
```

Starts the save of a world snapshot to a controller pak.

Behavior:

- Puts the pak menu into snapshot save mode, finds a channel with room and opens the save dialog or the pak problem dialog.

Parameters:

- `menu`: pak menu.

### Snapshot_BeginBlockLoad

```c
void Snapshot_BeginBlockLoad(Shared_PakMenu *menu);
```

Starts the load of a saved snapshot block from a controller pak.

Behavior:

- Puts the pak menu into block load mode and opens the dialog that matches the state of the selected pak, or the unavailable dialog.

Parameters:

- `menu`: pak menu.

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

Saves the controller record of the selected player to the pak.

Behavior:

- Checks the free pages of the channel first and writes the record only when it fits, otherwise it opens the not enough space dialog.

Parameters:

- `owner`: menu owner.
- `menu`: pak menu.
- `unusedEvent`: event code, not used.

Returns: one when the event is handled.

### pakSnapshotCapacityPrompt_snapshotSavecontrollerrecord

```c
static inline char *pakSnapshotCapacityPrompt_snapshotSavecontrollerrecord(void);
```

No docblock yet.

### Snapshot_SaveSnapshotAndClose

```c
s32 Snapshot_SaveSnapshotAndClose(void *owner, Shared_PakMenu *menu, void *event);
```

Saves the world snapshot to the pak and closes the menu.

Behavior:

- Checks the free pages and notes of the channel, writes the snapshot when it fits and otherwise shows the not enough space prompt.

Parameters:

- `owner`: menu owner.
- `menu`: pak menu.
- `event`: menu event.

Returns: one when the event is handled.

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

Moves the note selection of the pak browser.

Behavior:

- Steps to the next note that belongs to the chosen game and keeps the selection on a real note.

Parameters:

- `selection`: selection index, updated in place.
- `menu`: pak menu.

Returns: zero.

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

Refreshes the note label of the pak browser.

Behavior:

- Writes the name, extension and size of the selected note into the label, and a blank label when there is no note.

Parameters:

- `entry`: text entry to fill.
- `menu`: pak notes menu.

Returns: zero.

### Snapshot_UpdateSpaceLabel

```c
s32 Snapshot_UpdateSpaceLabel(PakNoteTextEntry *entry, PakStatusPakSaveMenu *menu);
```

Refreshes the free space label of the pak save menu.

Behavior:

- Writes the free space of the chosen channel as digits into the label, and the space needed for the save when it is known.

Parameters:

- `entry`: text entry to fill.
- `menu`: pak save menu.

Returns: zero.

### Snapshot_HandleMenuAction

```c
s32 Snapshot_HandleMenuAction(s32 entry, Shared_PakMenu *menu, s32 unusedEvent);
```

Handles the confirm action of the pak menu.

Behavior:

- Picks the channel to use, tries the next one when a pak is busy, and opens the dialog for the save or load that the menu is in.

Parameters:

- `entry`: menu entry, not used.
- `menu`: pak menu.
- `unusedEvent`: event code, not used.

Returns: one when the action is handled.

### getChannel_snapshotClosenotebrowser

```c
static inline void getChannel_snapshotClosenotebrowser(PakNoteBrowserContext *menu, s32 *channel);
```

No docblock yet.

### Snapshot_CloseNoteBrowser

```c
s32 Snapshot_CloseNoteBrowser(void *entry, PakNoteBrowserContext *menu);
```

Closes the pak note browser.

Behavior:

- Frees the snapshot and loaded note buffers and returns the player to the menu that opened the browser.

Parameters:

- `entry`: menu entry, not used.
- `menu`: note browser context.

Returns: one.

### Snapshot_RestoreSaveBlock

```c
s32 Snapshot_RestoreSaveBlock(void *menuOwner, PakPromptContext *menu);
```

Restores the world from a saved block on the pak.

Behavior:

- Reads the saved block of the chosen channel back into the world and the player, keeping the fields that must survive a restore.

Parameters:

- `menuOwner`: menu owner.
- `menu`: prompt context.

Returns: one.

### Snapshot_UpdateScoreTitle

```c
s32 Snapshot_UpdateScoreTitle(PakNoteTextEntry *item);
```

Refreshes the rank title that matches the profile score.

Behavior:

- Picks the title from score bands that start at 50, 150, 300, and so on, and copies it into the entry text.

Parameters:

- `item`: text entry to fill.

Returns: zero.

### Snapshot_UpdateThresholdLabel

```c
s32 Snapshot_UpdateThresholdLabel(struct MenuBuildEntry *label);
```

Refreshes the rank threshold label of the loaded profile.

Behavior:

- Picks the threshold text from the same score bands as the rank title and copies it into the label.

Parameters:

- `label`: label to fill.

Returns: zero.

---

## Related

- Uses: [game_session](../../../Include/Common/game_session.md), [pak_save_text](../../../Include/Common/pak_save_text.md), [snapshot_payload](../../../Include/Menu/Pak/snapshot_payload.md), [built_menu](../../../Include/Menu/built_menu.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [pak_load](../../../Include/Menu/pak_load.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
