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

Pointer hazard: The allocation result is dereferenced without a null check.

Captures the current game into a freshly allocated Controller Pak snapshot buffer, ready to be checksummed and written as a note.

Behavior:

- Releases the previous buffer behind g_pakSnapshotResourceHandle (draining the cache first), allocates g_worldSnapshotNoteBytes + 1552 zeroed bytes, and sets g_pakSaveSnapshot and g_pakSnapshotResourceHandle. Fills it with the player state, a copy of g_gameSettings, the four game clock fields, the size, g_world.noteCount and that many bytes of g_worldSnapshotNoteData.

Parameters:

- `player`: Player record (a Player *) whose 0x70-byte state block is saved; MUST be valid.

Note: The trailing checksum word is not written here; the caller stores it.

### getSettings_snapshotCheckstatusprompt

```c
static __inline__ Shared_Game *getSettings_snapshotCheckstatusprompt(void);
```

Returns the address of the global game settings, used to read the language index when picking localised note names.

Behavior:

- No side effects.

Returns: &g_gameSettings.

### Snapshot_MarkSaveNotes

```c
void Snapshot_MarkSaveNotes(Shared_PakMenu *menu);
```

Brightens the note rows of the pak browser that hold a save relevant to the current operation and dims all others.

Behavior:

- Uses g_introSelectedItem in scan mode, else the owner's port. Sets flag 0x01000000 on a row whose slot holds a note that passes g_pakNoteTitleSelector and clears it otherwise. Selector 1 requires the profile note name and 2 the snapshot note name, both with this game's game and company codes. Any other value accepts every existing note. Empty or unreadable slots are cleared.

Parameters:

- `menu`: Pak menu; items 3 to 18 MUST be the 16 note rows, and owner MUST be valid when no scanned channel is in use.

### pakPrompt_snapshotCheckstatusprompt

```c
static __inline__ struct MenuBuildDefinition *pakPrompt_snapshotCheckstatusprompt(s32 *channel);
```

Picks the dialog definition that names a controller port.

Behavior:

- No side effects.

Parameters:

- `channel`: Address of the port number, 0 to 3; any other value selects the first port's entry. MUST be valid.

Returns: The g_pakControllerPortPrompts entry for the port.

### Snapshot_CheckStatusPrompt

```c
s32 Snapshot_CheckStatusPrompt(MenuPakBeginProfileLoad *menu, s32 channel, s32 quiet);
```

Verifies that the pak on a port can be used for the current pak operation and raises the matching problem dialog when it cannot.

Behavior:

- Always probes the port. A follow-up prompt is chosen from the save, load and scan flags; without one nothing else happens. Otherwise it consumes the port's pak-change flag, may open a dialog on g_playerViewRenderContext.dialogOwner, and sets g_pakMenuPromptAccepted for the Rumble Pak and problem dialogs.

Parameters:

- `menu`: Pak menu that supplies the player and controller for any dialog; MUST be valid.
- `channel`: Controller port, 0 to 3.
- `quiet`: Nonzero suppresses the dialog for a port without a Rumble Pak; the Rumble Pak and pak-changed dialogs are still shown.

Returns: 0 when the flow has no follow-up prompt or the pak is healthy; -1 when the pak was swapped; otherwise the pak status (-2 means no mounted pak). With quiet set and no Rumble Pak, the result is -2 or 0.

Note: A snapshot save (g_pakSaveMenuActiveDe set, g_pakProfileLoadMode_de clear) has no follow-up prompt, so this returns 0 there.

### Snapshot_BeginProfileSave

```c
void Snapshot_BeginProfileSave(Shared_PakMenu *menu);
```

Menu entry point for saving the player's profile to the Controller Pak in the player's own port.

Behavior:

- Sets the pak mode globals for a profile save. With g_pakPlayerMessagePending set it only opens the port prompt. Otherwise it probes the port: a healthy pak gets the profile copied into g_pakControllerRecord and the preview globals, checksummed, and the notes marked; a Rumble Pak, a damaged ID area or any other failure opens the matching dialog and sets g_pakMenuPromptAccepted.

Parameters:

- `menu`: Pak menu; player, its profile and slot MUST be valid.

### Snapshot_BeginProfileLoad

```c
void Snapshot_BeginProfileLoad(Shared_PakMenu *menu);
```

Menu entry point for loading a player profile from the Controller Pak in the player's own port.

Behavior:

- Sets the pak mode globals for a profile load and dims items[20]. With g_pakPlayerMessagePending set it opens the pending status dialog. Otherwise it probes the port and either marks the profile notes or opens the Rumble Pak, ID repair or not-ready dialog and sets g_pakMenuPromptAccepted.

Parameters:

- `menu`: Pak menu; items[20], player and slot MUST be valid.

### Pak_HasNamedNote_snapshotCheckeuropeansaveavailability

```c
static inline s32 Pak_HasNamedNote_snapshotCheckeuropeansaveavailability(char *name, s32 channel);
```

Pointer hazard: When the channel is not mounted Note_GetNoteGameName leaves the name pointer unset, and it is decoded anyway.

Tests whether any of the sixteen note slots of a pak has a given game name.

Behavior:

- Decodes each slot name from the cached note table. Company and game codes are not checked.

Parameters:

- `name`: Decoded game name to look for.
- `channel`: Controller port, 0 to 3; SHOULD have a mounted pak.

Returns: 1 when a slot's name matches, otherwise 0.

### Snapshot_EvaluateSaveChannel

```c
s32 Snapshot_EvaluateSaveChannel(void *menu, s32 ch, s32 *bestCh, s32 *bestScore);
```

Rates the pak on a channel as a target for the availability scan: whether it can be used at once, or should be remembered as the fallback.

Behavior:

- Updates the two outputs only as described above and never opens a dialog.

Parameters:

- `menu`: Pak menu; not used.
- `ch`: Controller port to rate, 0 to 3.
- `bestCh`: Receives ch when this pak holds a game note or becomes the fallback.
- `bestScore`: In and out score; a note match stores 123, a fallback stores the pages a snapshot needs.

Returns: 1 when the pak holds a profile or snapshot note, or reads cleanly with a free slot and enough pages; 0 when it is full or a read fails.

Note: The free space and free note queries use g_introSelectedItem, not ch; the caller in this unit passes that same value.
Note: Every full pak needs the same page count, so with a starting score of -1 only the first full pak becomes the fallback.

### Pak_ScanNextChannel_snapshotCheckeuropeansaveavailability

```c
static inline s32 Pak_ScanNextChannel_snapshotCheckeuropeansaveavailability(s32 currentChannel);
```

Finds the next port, in cyclic order, that has a mounted pak.

Behavior:

- Probes each port it examines, up to four.

Parameters:

- `currentChannel`: Port to start after, or -1 to start at port 0.

Returns: The first port whose status is not -2, or -1 when all four report -2.

### Snapshot_CheckControllerPak

```c
void Snapshot_CheckControllerPak(Shared_PakMenu *menu);
```

Runs the Controller Pak availability check: chooses a pak that already holds a game save or has room for one, and warns the player otherwise.

Behavior:

- Sets the scan mode globals and may change g_introSelectedItem. With no controller or no pak it opens that dialog and clears g_pakUsable. A Start press or probe request only re-probes the current port; otherwise all ports are rated. Without a game note, too few pages or no free slot opens a warning. Marks the notes if no prompt was raised, then clears g_pakScanActive and latches Start.

Parameters:

- `menu`: Pak menu; player and slot MUST be valid.

Note: Any error from the page or note count queries opens the ID repair dialog, whatever the error was.

### pakGetChannel_snapshotCheckeuropeansaveavailability

```c
static __inline__ void pakGetChannel_snapshotCheckeuropeansaveavailability(Shared_PakMenu *menu, s32 *channel);
```

Selects the port a pak menu works on: the scanned port in scan mode, otherwise the menu owner's.

Behavior:

- Writes only *channel.

Parameters:

- `menu`: Pak menu; owner MUST be valid outside scan mode.
- `channel`: Receives the port number.

### pakSetChecksum_snapshotCheckeuropeansaveavailability

```c
static __inline__ void pakSetChecksum_snapshotCheckeuropeansaveavailability(s32 offset, s32 value);
```

Stores a snapshot's checksum word after its note data, overlapping the snapshot's name field onwards.

Behavior:

- Writes one word at offset + offsetof(SaveSnapshot, name) + g_worldSnapshotNoteBytes. The buffer MUST be at least g_worldSnapshotNoteBytes + 1552 bytes.

Parameters:

- `offset`: Address of the snapshot buffer, passed as an integer.
- `value`: Checksum to store.

### Snapshot_BeginSnapshotSave

```c
void Snapshot_BeginSnapshotSave(Shared_PakMenu *menu);
```

Menu entry point for saving a game snapshot to the Controller Pak.

Behavior:

- Sets the pak mode globals for a snapshot save. With g_pakPlayerMessagePending set it only marks the prompt accepted. Otherwise it probes the port: a healthy pak gets a new checksummed snapshot (seed 11) and marked notes; a Rumble Pak or damaged ID area opens its dialog. Every failure sets g_pakMenuPromptAccepted.

Parameters:

- `menu`: Pak menu; player, owner and slot MUST be valid.

Note: Any other failure, including a missing pak, opens no dialog here.

### Snapshot_BeginBlockLoad

```c
void Snapshot_BeginBlockLoad(Shared_PakMenu *menu);
```

Menu entry point for loading a saved game snapshot from the Controller Pak in the player's own port.

Behavior:

- Sets the pak mode globals for a snapshot load. With g_pakPlayerMessagePending set it opens the not-ready dialog. Otherwise it dims items[20], probes the port and either marks the snapshot notes or opens the Rumble Pak, ID repair or not-ready dialog and sets g_pakMenuPromptAccepted.

Parameters:

- `menu`: Pak menu; items[20], player and slot MUST be valid.

### pakRecordChannel_snapshotSavecontrollerrecord

```c
static inline Player *pakRecordChannel_snapshotSavecontrollerrecord(Shared_PakMenu *menu, s32 *channel);
```

Selects the save port and, outside scan mode, the player that owns the menu.

Behavior:

- Writes only *channel.

Parameters:

- `menu`: Pak menu; owner and player MUST be valid outside scan mode.
- `channel`: Receives the port number.

Returns: The menu's player, or null in scan mode.

### pakRecordChannelLabel_snapshotSavecontrollerrecord

```c
static inline struct MenuBuildDefinition *pakRecordChannelLabel_snapshotSavecontrollerrecord(s32 channel);
```

Picks the dialog definition that names a controller port.

Behavior:

- No side effects.

Parameters:

- `channel`: Port number, 0 to 3; any other value selects the first port's entry.

Returns: The g_pakControllerPortPrompts entry for the port.

### Snapshot_SaveControllerRecord

```c
s32 Snapshot_SaveControllerRecord(s32 owner, struct Shared_PakMenu *menu, s32 unusedEvent);
```

Writes the profile record to the selected pak as a 24-byte note, then drops the temporary pak buffers.

Behavior:

- Saves only when g_pakSaveMenuActiveDe is set, a page and a note slot are free, and a free extension letter is found. A written or failed save opens the success or error dialog. Every return of 1 releases the snapshot and loaded-note buffers and clears their globals.

Parameters:

- `owner`: Menu entry that triggered the save; not used.
- `menu`: Pak menu; dialogData is the follow-up of the no-space dialog.
- `unusedEvent`: Not used.

Returns: 0 when the no-space dialog was opened, otherwise 1.

Note: A failed free-page query or extension search returns 1 with no dialog and nothing saved.

### pakSnapshotCapacityPrompt_snapshotSavecontrollerrecord

```c
static inline struct MenuBuildDefinition *pakSnapshotCapacityPrompt_snapshotSavecontrollerrecord(void);
```

Supplies the EU and EU X builds dialog shown when a pak lacks room for a snapshot note.

Behavior:

- No side effects.

Returns: The capacity dialog definition for this version.

### Snapshot_SaveSnapshotAndClose

```c
s32 Snapshot_SaveSnapshotAndClose(void *owner, Shared_PakMenu *menu, void *event);
```

Original bug: The result of Note_SaveNote is ignored and no success or error dialog follows. A failed free-page query or extension search also returns 1 silently.

Writes the prepared game snapshot to the selected pak and releases the temporary pak buffers.

Behavior:

- With g_pakSaveMenuActiveDe set, saves g_pakSaveSnapshot when enough pages and a note slot are free and an extension letter is found. Otherwise a capacity shortfall or failed note count opens the dialog. Every return of 1 releases both buffers and clears their globals.

Parameters:

- `owner`: Menu entry that triggered the save; not used.
- `menu`: Pak menu; player MUST be valid outside scan mode and dialogData follows the no-space dialog.
- `event`: Not used.

Returns: 0 when the no-space dialog was opened (buffers kept), otherwise 1.

### pakNoteHasGameId_snapshotSelectnote

```c
static __inline__ s32 pakNoteHasGameId_snapshotSelectnote(u8 *company, u8 *code);
```

Tests whether a note's codes identify it as belonging to this game.

Behavior:

- No side effects.

Parameters:

- `company`: Null terminated company code of the note.
- `code`: Null terminated game code of the note.

Returns: 1 when the game code has 4 characters, the company code 2, and both equal this game's codes, otherwise 0.

### pakBlockHasSize_snapshotSelectnote

```c
static __inline__ s32 pakBlockHasSize_snapshotSelectnote(ControllerPakPayload *data, s32 expected);
```

Tests whether a loaded pak payload records the expected total length.

Behavior:

- No side effects.

Parameters:

- `data`: Payload beginning with its header; MUST be valid.
- `expected`: Length in bytes.

Returns: 1 when the header length equals expected, otherwise 0.

### Snapshot_SelectNote

```c
s32 Snapshot_SelectNote(s32 *selection, Shared_PakMenu *menu);
```

Pointer hazard: A snapshot note smaller than the expected length is read into a smaller buffer, yet the checksum runs over the header's length.

Confirm handler for a note row: loads or validates the chosen note according to the current pak operation and opens the next dialog.

Behavior:

- In save and scan flows a profile or snapshot note is read and verified, and any other or unverifiable note is offered for overwrite, its name copied to the dialog text. In load flows only a matching note is read. Reading fills g_pakControllerRecord or a new loaded-note buffer; an empty slot sets menu->selected to 20 and re-marks the notes.

Parameters:

- `selection`: Address of the row's entry id; the note slot is that value minus 3. Read only.
- `menu`: Pak menu; player and slot MUST be valid.

Returns: 1 when a status or note dialog was raised, otherwise 0.

Note: In save and scan flows a corrupt profile or snapshot falls through to the other-note dialog; the load error dialog appears only in load flows.

### spaceRequired_snapshotHandlemenuaction

```c
static inline int spaceRequired_snapshotHandlemenuaction(int size);
```

Computes the pak pages needed by a snapshot note, including its 1552-byte fixed part.

Behavior:

- No side effects.

Parameters:

- `size`: Note data size in bytes, excluding the fixed part.

Returns: Number of 256-byte pages, rounded up.

### pickChannel_snapshotHandlemenuaction

```c
static inline void pickChannel_snapshotHandlemenuaction(Shared_PakMenu *menu, s32 *ch);
```

Selects the port a pak menu works on: the scanned port in scan mode, otherwise the menu owner's.

Behavior:

- Writes only *ch.

Parameters:

- `menu`: Pak menu; owner MUST be valid outside scan mode.
- `ch`: Receives the port number.

### findNote_snapshotHandlemenuaction

```c
static inline s32 findNote_snapshotHandlemenuaction(s32 ch, s32 *found);
```

Pointer hazard: When the channel is not mounted the name pointer is left unset and decoded anyway.

Looks for an existing snapshot note that a new save could overwrite.

Behavior:

- Sets g_controllerPakOverwriteNoteIndex to -1 before searching; *found is written only on a match.

Parameters:

- `ch`: Controller port, 0 to 3; SHOULD have a mounted pak.
- `found`: Receives the slot number of the first match; may be null.

Returns: 1 when a slot has the snapshot game name, otherwise 0.

### Snapshot_UpdateNoteLabel

```c
s32 Snapshot_UpdateNoteLabel(PakNoteTextEntry *entry, PakNotesMenu *menu);
```

Original bug: The statement meant to skip two columns before the size adds 2 to the character instead, so the number starts right after the extension.

Pointer hazard: The invalid character check reads 17 bytes of the 16-byte name buffer.

Per-frame text callback for a note row, showing the slot's name, extension and size in pages.

Behavior:

- Does nothing once g_pakMenuPromptAccepted is set. Otherwise it writes into the entry text from offset 3: 16 name characters and, after one skipped column, 4 extension characters, then the size. Empty or unreadable slots show the placeholder and size 0.

Parameters:

- `entry`: Row text entry; id minus 3 is the note slot and its text MUST have room for the columns written.
- `menu`: Pak notes menu; owner MUST be valid outside scan mode.

Returns: Always 0.

### Snapshot_UpdateSpaceLabel

```c
s32 Snapshot_UpdateSpaceLabel(PakNoteTextEntry *entry, PakStatusPakSaveMenu *menu);
```

Text callback that shows the chosen pak's free pages and the pages the pending operation needs.

Behavior:

- Selects the label text for save, scan, load or idle. In save, scan and load flows, when the free-page query succeeds, writes three digits of free pages at offset 14 and of required pages at offset 31 into the shared label text. A profile save requires the pages of 24 bytes, all other cases the pages of a snapshot.

Parameters:

- `entry`: Label entry; its text pointer is replaced for the current flow.
- `menu`: Pak save menu; slot MUST be valid outside scan mode.

Returns: Always 0.

### Snapshot_HandleMenuAction

```c
s32 Snapshot_HandleMenuAction(s32 entry, Shared_PakMenu *menu, s32 unusedEvent);
```

Confirm handler of the pak menu's action row: saves the profile or snapshot in save flows, or moves to the next pak in scan mode.

Behavior:

- Checks the pak first. A snapshot save opens the overwrite dialog if a snapshot note exists. In scan mode it advances g_introSelectedItem to the next mounted pak, requests a recheck if none, else checks it and re-marks the notes.

Parameters:

- `entry`: Menu entry, forwarded to the save routines, which ignore it.
- `menu`: Pak menu; player and owner MUST be valid for the flows that use them.
- `unusedEvent`: Forwarded to the save routines, which ignore it.

Returns: 1 when a save, dialog or status problem handled the press, otherwise 0.

Note: Outside save and scan flows the initial status check uses port 0, not the menu owner's port.

### getChannel_snapshotClosenotebrowser

```c
static inline void getChannel_snapshotClosenotebrowser(PakNoteBrowserContext *menu, s32 *channel);
```

Selects the port of the note browser: the scanned port in scan mode, otherwise its controller's port.

Behavior:

- Writes only *channel.

Parameters:

- `menu`: Note browser context; slot MUST be valid outside scan mode.
- `channel`: Receives the port number.

### Snapshot_CloseNoteBrowser

```c
s32 Snapshot_CloseNoteBrowser(void *entry, PakNoteBrowserContext *menu);
```

Pointer hazard: The player found for the controller is dereferenced without a null check.

Cancel handler of the note browser: discards the temporary pak buffers and reopens the dialog the flow came from.

Behavior:

- Releases the snapshot and loaded-note buffers and clears their globals and g_pakCancelStateWord. In scan mode it resets the scan flags, marks the pak usable and opens the scan prompt. Otherwise it opens the dialog for the active profile or snapshot flow and sets g_pakMenuPromptAccepted; a snapshot save only sets the flag.

Parameters:

- `entry`: Menu entry; not used.
- `menu`: Note browser context; slot MUST be valid.

Returns: 1 when the flow was handled, 0 when no save or load flow is active outside scan mode.

### Snapshot_RestoreSaveBlock

```c
s32 Snapshot_RestoreSaveBlock(void *menuOwner, PakPromptContext *menu);
```

Pointer hazard: Restoring requires a payload already loaded and verified in g_controllerPakSnapshotPayload; it is not checked here.

Confirm handler for a selected note: restores the game from the loaded snapshot, or deletes the note chosen for overwrite.

Behavior:

- Checks the pak first. With g_pakAlternateOptionEnabled set it overwrites the player state, g_gameSettings, the clock, persisted unlock flags and world note data from the payload, keeps the saved video mode index, clears two words of g_gameStateBlock and opens the restore dialog. Otherwise it deletes g_controllerPakOverwriteNoteIndex and reports the result.

Parameters:

- `menuOwner`: Menu entry; not used.
- `menu`: Prompt context; slot MUST be valid and prompt follows the delete result dialogs.

Returns: Always 1.

### Snapshot_UpdateScoreTitle

```c
s32 Snapshot_UpdateScoreTitle(PakNoteTextEntry *item);
```

Text callback that writes the rank title matching g_pakProfileRankScore into the end of a text line.

Behavior:

- Picks one of 12 titles for scores below 50, 150, 300, 500, 800, 1300, 2000, 3000, 4500, 6500, 9999, or from 9999 up, and overwrites the last 11 characters of the line with it.

Parameters:

- `item`: Text entry whose first line MUST hold at least 11 characters.

Returns: Always 0.

### Snapshot_UpdateThresholdLabel

```c
s32 Snapshot_UpdateThresholdLabel(struct MenuBuildEntry *label);
```

Text callback that writes the rank text matching the loaded profile's score into a label.

Behavior:

- Picks one of 12 texts by the score bands 50, 150, 300, 500, 800, 1300, 2000, 3000, 4500, 6500 and 9999 applied to g_pakLoadedProfile.values[2], and copies 12 bytes of it after the first 8 characters.

Parameters:

- `label`: Label whose table points at a text with at least 20 writable characters.

Returns: Always 0.

---

## Related

- Uses: [game_session](../../../Include/Common/game_session.md), [pak_save_text](../../../Include/Common/pak_save_text.md), [snapshot_payload](../../../Include/Menu/Pak/snapshot_payload.md), [built_menu](../../../Include/Menu/built_menu.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [pak_load](../../../Include/Menu/pak_load.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
