<!-- cakeunbake:generated, do not edit by hand -->

[Prev](status.md) | [Up](../../../Home.md) | [Next](../../Multi/initial.md)

# timer

Source: `Source/Menu/Pak/timer.c`

## Data

None.

## Functions

### pakShow_timerCancelpendingoperation

```c
static __inline__ void pakShow_timerCancelpendingoperation(MenuBuildState *menu);
```

Reopens the menu's own prompt dialog for stages that need no special cancel path, after checking the pak on the menu's channel.

Behavior:

- Calls Snapshot_CheckStatusPrompt in quiet mode on the scanned channel (when g_pakUseScannedChannel is set) or the slot's port, which probes the pak and may open a pak dialog. A nonzero result sets g_pakMenuPromptAccepted. In both cases menu->extraArgument is then opened on the shared dialog owner of g_playerViewRenderContext.

Parameters:

- `menu`: Pak menu whose prompt, player and slot are used. MUST be non-null with a valid slot unless a scanned channel is in use.

### pakPrompt_timerCancelpendingoperation

```c
static __inline__ struct MenuBuildDefinition *pakPrompt_timerCancelpendingoperation(s32 *channel);
```

Selects the prompt text that names a controller port.

Behavior:

- Reads the port and the prompt table only.

Parameters:

- `channel`: Address of the port number, read only. MUST be non-null.

Returns: g_pakControllerPortPrompts entry 1, 2 or 3 for that port, otherwise entry 0.

### menuPrompt_timerCancelpendingoperation

```c
static __inline__ void *menuPrompt_timerCancelpendingoperation(MenuBuildState *menu);
```

Selects the replacement prompt that matches the active save or load mode when an operation is cancelled.

Behavior:

- Reads the mode flags only.

Parameters:

- `menu`: Pak menu. Its slot MUST be valid in profile save mode.

Returns: In save mode, the port prompt for the slot's port when g_pakProfileLoadMode_de is set, else null. In load mode, g_pakStatusPromptAlternate when g_pakProfileLoadMode_de is set, else g_controllerPakNotReadyDialogResource. Null when neither mode is active.

### Timer_CancelPendingOperation

```c
s32 Timer_CancelPendingOperation(void *menuOwner, MenuBuildState *menu);
```

Backs out of a pending pak action and returns the player to the dialog that fits the current load stage.

Behavior:

- Stages 0, 3 and 4 of g_frontendResourceLoadStage check the pak and reopen menu->extraArgument on the shared owner. Stages 1 and 2 set g_pakMenuPromptAccepted and clear g_pakCancelStateWord; with a scanned channel they only set g_pakRecheckRequested, otherwise they open the mode prompt (or menu->extraArgument) in the player's camera message list, or the shared owner when there is no player. Any other stage does nothing.

Parameters:

- `menuOwner`: Not used.
- `menu`: Pak menu holding the prompt, player and slot. MUST be non-null.

Returns: Always 1.

Note: The dialog call after the switch is unreachable: every case returns. Its locals are never assigned.

### Timer_SelectAvailableChannel

```c
void Timer_SelectAvailableChannel(void);
```

Chooses the controller port with a usable Controller Pak when none has been chosen yet.

Behavior:

- Does nothing unless g_introSelectedItem is -1. Otherwise probes ports 0 to 3 in order with Note_ProbeStatus (which updates each probed port's cached pak state) and stores in g_introSelectedItem the first port whose Note_GetStatus is not -2, or -1 when all four report -2.

### Timer_HasSelectedChannel

```c
s32 Timer_HasSelectedChannel(void);
```

Tells whether a controller port has been chosen for the pak menus.

Behavior:

- Reads g_introSelectedItem only.

Returns: 1 when g_introSelectedItem is not -1, otherwise 0.

### Timer_ClearTimerFlag

```c
void Timer_ClearTimerFlag(void);
```

Withdraws the pending player message so the pak menus no longer show it.

Behavior:

- Sets g_pakPlayerMessagePending to 0.

### Frontend_SelectPakActionLabel

```c
s32 Frontend_SelectPakActionLabel(struct MenuBuildEntry *field);
```

Sets the cancel entry's label to match the current load stage.

Behavior:

- Sets field->text to s_nodeAlternateFieldText for stages 1 and 2 of g_frontendResourceLoadStage and to s_nodeDefaultFieldText for every other value.

Parameters:

- `field`: Menu entry whose text is set. MUST be non-null.

Returns: Always 0.

### Timer_MatchesGameIdentity

```c
s32 Timer_MatchesGameIdentity(char *code, char *name);
```

Tells whether a company code and game code pair identifies this game's notes in the selected language.

Behavior:

- Compares against g_pakLegacySnapshotGameNames and g_pakCompanyCodes indexed by the language in g_gameSettings. Reads only.

Parameters:

- `code`: Company code string.
- `name`: Game code string.

Returns: 1 when name is 4 characters, code is 2 and both equal the language's entries, otherwise 0.

### Timer_GetSaveBlockByteCount

```c
char *Timer_GetSaveBlockByteCount(s32 block);
```

Converts a save block size in 256 byte pages to bytes, with zero standing for the full game snapshot.

Behavior:

- Reads g_worldSnapshotNoteBytes when block is 0. No writes.

Parameters:

- `block`: Page count, or 0 for the snapshot.

Returns: The byte count carried in a pointer-typed value: g_worldSnapshotNoteBytes + sizeof(SaveSnapshot) for 0, otherwise block * 256. It is not an address.

### Timer_SetSaveTrailerValue

```c
void Timer_SetSaveTrailerValue(s32 offset, s32 value);
```

Pointer hazard: No range or null check. The address MUST be word aligned and lie inside a buffer of at least the full snapshot size.

Stores the checksum word that closes a saved snapshot, after its note data.

Behavior:

- Writes value at offset + g_worldSnapshotNoteBytes + offsetof(SaveSnapshot, name).

Parameters:

- `offset`: Address of the snapshot, passed as an integer.
- `value`: Checksum word to store.

### Timer_GetSaveTrailerValue

```c
s32 Timer_GetSaveTrailerValue(s32 *block);
```

Pointer hazard: The stored length is trusted. A corrupt or unaligned value reads outside the block.

Reads the checksum word at the end of a block that records its own byte length.

Behavior:

- Reads the length word and the trailer word only.

Parameters:

- `block`: Block whose first word is its total length in bytes.

Returns: The last word of the block, at byte offset length - 4.

### Timer_AllocateSaveBlock

```c
void Timer_AllocateSaveBlock(void ***handle, void **data, s32 units);
```

Pointer hazard: The allocation result is not checked for null before use.

Replaces a save buffer with a freshly zeroed one of the requested size.

Behavior:

- When *handle is set, compacts the resource cache and releases it. Allocates a new cache resource, writes *handle and *data, and fills the data with zeros.

Parameters:

- `handle`: Holds the resource handle. Any block already held is released first, and the new one is stored here.
- `data`: Receives the address of the block's data.
- `units`: Size in 256 byte pages, or 0 for the full snapshot size (g_worldSnapshotNoteBytes + sizeof(SaveSnapshot)).

### Timer_ReleaseSaveBlocks

```c
void Timer_ReleaseSaveBlocks(void);
```

Frees the save snapshot and loaded note buffers used by the pak menus.

Behavior:

- Releases g_pakSnapshotResourceHandle and g_pakLoadedNoteResourceHandle when set, compacting the cache first if either is. Clears both handles, g_pakSaveSnapshot and g_controllerPakSnapshotPayload.

### Timer_CapturePlayerProfile

```c
void Timer_CapturePlayerProfile(struct Player *owner);
```

Stages a player's saved profile settings in the controller record that a pak save writes.

Behavior:

- Copies the flag byte, the four halfwords and the eight name bytes into g_pakControllerRecord and zeroes its bytes 9 to 11. The record's checksum is not updated.

Parameters:

- `owner`: Player whose settings are captured. owner and owner->profile MUST be valid.

### Pak_ApplyStagedPlayerProfile

```c
void Pak_ApplyStagedPlayerProfile(struct Player *owner);
```

Applies the profile settings held in the staged controller record to a player.

Behavior:

- Copies the flag byte, four halfwords and eight name bytes from g_pakControllerRecord into owner->settings. No checksum is verified here.

Parameters:

- `owner`: Player whose settings are overwritten. owner and owner->profile MUST be valid.

### Pak_RestoreSavedSession

```c
void Pak_RestoreSavedSession(Player *player);
```

Pointer hazard: g_controllerPakSnapshotPayload MUST be loaded and verified. The note byte count is taken from g_world.noteCount, not from the snapshot.

Restores the game session from the loaded snapshot while keeping the current video resolution.

Behavior:

- Copies the snapshot's player block into the player's state and its world block over g_gameSettings, sets the four game time counters from the snapshot view words, mirrors world word 1 into g_persistedOptionUnlockFlags, restores resolution from g_frontendSavedVideoModeIndex, and copies the saved note bytes into g_worldSnapshotNoteData.

Parameters:

- `player`: Player whose state block is overwritten. MUST be non-null.

### Pak_GetMenuChannel

```c
s32 Pak_GetMenuChannel(struct MenuBuildState *record);
```

Gives the controller port that a pak menu works with.

Behavior:

- Reads only.

Parameters:

- `record`: Pak menu. record->input MUST be valid unless a scanned channel is in use.

Returns: g_introSelectedItem (possibly -1) while g_pakUseScannedChannel is set, otherwise the controller port of the menu's owner.

### Pak_GetMenuChannel_timerCheckmenupakchange

```c
static inline s32 Pak_GetMenuChannel_timerCheckmenupakchange(struct MenuBuildState *record);
```

Gives the controller port used by the menu pak change check.

Behavior:

- Reads only.

Parameters:

- `record`: Pak menu. record->input MUST be valid unless a scanned channel is in use.

Returns: g_introSelectedItem (possibly -1) while g_pakUseScannedChannel is set, otherwise the owner's controller port.

### Timer_CheckMenuPakChange

```c
s32 Timer_CheckMenuPakChange(struct MenuBuildState *record);
```

Watches the menu's controller port for a swapped pak and raises the matching status dialog.

Behavior:

- Does nothing further once the flag is set or when the channel is -1. When Control_PeekPakChange reports a change, runs Snapshot_CheckStatusPrompt (which probes the pak, consumes the change and may open a dialog) and sets g_pakMenuPromptAccepted on a nonzero result.

Parameters:

- `record`: Pak menu.

Returns: g_pakMenuPromptAccepted: 0 while nothing has been raised, nonzero once a prompt is accepted.

### Pak_GetMenuChannel_timerGetprompttext

```c
static inline s32 Pak_GetMenuChannel_timerGetprompttext(struct MenuBuildState *record);
```

Gives the controller port used by the changed channel check.

Behavior:

- Reads only.

Parameters:

- `record`: Pak menu. record->input MUST be valid unless a scanned channel is in use.

Returns: g_introSelectedItem (possibly -1) while g_pakUseScannedChannel is set, otherwise the owner's controller port.

### Timer_CheckChangedMenuChannel

```c
s32 Timer_CheckChangedMenuChannel(struct MenuBuildState *record);
```

Watches the menu's controller port for a swapped pak; same logic as Timer_CheckMenuPakChange, used by a different menu entry.

Behavior:

- Does nothing further once the flag is set or when the channel is -1. When Control_PeekPakChange reports a change, runs Snapshot_CheckStatusPrompt (which probes the pak, consumes the change and may open a dialog) and sets g_pakMenuPromptAccepted on a nonzero result.

Parameters:

- `record`: Pak menu.

Returns: g_pakMenuPromptAccepted: 0 while nothing has been raised, nonzero once a prompt is accepted.

### Timer_LatchControllerRequest

```c
s32 Timer_LatchControllerRequest(struct MenuBuildEntry *record);
```

Latches a one time request the first time Start is seen on the entry's controller.

Behavior:

- When the Start button bit (0x1000) is set and g_pakStartButtonLatched is clear, sets both g_pakRequestLatched and g_pakStartButtonLatched to 1.

Parameters:

- `record`: Menu entry whose extra pointer is the controller profile. MUST be valid.

Returns: g_pakRequestLatched.

### Timer_UpdateManagerStatus

```c
s32 Timer_UpdateManagerStatus(void *menu);
```

Per frame update of the pak manager: polls input and pak insertion, then decides whether the menu may proceed.

Behavior:

- While g_pakRequestLatched is clear, commits controller inputs and tracks pak changes; if still clear, sets g_pakRecheckRequested when g_pakUsable is set, clears g_pakScanActive and sets g_pakMenuPromptAccepted. If the accepted flag is still clear and a chosen port reports a pak change whose status check is nonzero, clears g_pakScanActive and sets the flag.

Parameters:

- `menu`: Pak manager menu, passed on to Snapshot_CheckStatusPrompt.

Returns: g_pakMenuPromptAccepted.

### Timer_GetChannelAndResult

```c
s32 Timer_GetChannelAndResult(struct MenuBuildEntry *record, s32 *out);
```

Reports which controller port a menu entry works on, along with its selection value.

Behavior:

- Writes *out with g_introSelectedItem (possibly -1) or the slot's controller port.

Parameters:

- `record`: Menu entry whose extra pointer is the pak menu slot; used only without a scanned channel.
- `out`: Receives the port. MUST be non-null.

Returns: 0 while g_pakUseScannedChannel is set, otherwise record->selection.

### Timer_ProbeMenuChannel

```c
void Timer_ProbeMenuChannel(struct MenuBuildState *record);
```

Pointer hazard: A scanned channel of -1 is passed through unchecked and indexes before the per port tables.

Refreshes the cached pak state of the port a pak menu works with.

Behavior:

- Calls Note_ProbeStatus on g_introSelectedItem while g_pakUseScannedChannel is set, otherwise on the owner's port.

Parameters:

- `record`: Pak menu. record->input MUST be valid unless a scanned channel is in use.

### Timer_ReturnToWorldMenu

```c
void Timer_ReturnToWorldMenu(void *owner, void *object);
```

Leaves the pak menu: disables the pak of a port and makes the world's stored menu selection current.

Behavior:

- Clears the port's pak enabled flag, then calls Scene_SetSelection on g_world with selectionValues[3] and mode 2, which freezes the scene and plays the selection sound unless the value is 999.

Parameters:

- `owner`: Not used.
- `object`: Controller port number (0 to 3) passed in a pointer argument.

### Timer_FindNoteByGameName

```c
s32 Timer_FindNoteByGameName(void *callerContext, void *rightString, s32 index, s32 *noteIndexOut);
```

Pointer hazard: The result of Note_GetNoteGameName is ignored. The port MUST be ready, otherwise an uninitialized pointer is decoded.

Searches the cached note table of a port for a note with the given decoded name.

Behavior:

- Decodes the first 15 characters of each of the 16 slot names and compares them exactly. Reads cached data only.

Parameters:

- `callerContext`: Not used.
- `rightString`: Terminated text to match.
- `index`: Controller port, 0 to 3.
- `noteIndexOut`: Receives the first matching slot; MAY be null. Unchanged when nothing matches.

Returns: 1 when a note matches, otherwise 0.

### Timer_GetPromptByKind

```c
struct MenuBuildDefinition *Timer_GetPromptByKind(int promptOwner, int kind);
```

Gives the prompt text that names a controller port.

Behavior:

- Reads the prompt table only.

Parameters:

- `promptOwner`: Not used.
- `kind`: Controller port, 0 to 3.

Returns: g_pakControllerPortPrompts[kind], or entry 0 for any other value.

### Pak_GetPromptChannel_timerGetprompttext

```c
static inline void Pak_GetPromptChannel_timerGetprompttext(struct MenuBuildState *menu, s32 *channel);
```

Gets the controller port whose prompt is shown.

Behavior:

- Writes *channel only.

Parameters:

- `menu`: Pak menu. menu->input MUST be valid unless a scanned channel is in use.
- `channel`: Receives g_introSelectedItem while g_pakUseScannedChannel is set, otherwise the owner's port.

### Pak_GetChannelPrompt_timerGetprompttext

```c
static inline struct MenuBuildDefinition *Pak_GetChannelPrompt_timerGetprompttext(s32 channel);
```

Selects the prompt text that names a controller port.

Behavior:

- Reads the prompt table only.

Parameters:

- `channel`: Controller port.

Returns: g_pakControllerPortPrompts entry 1, 2 or 3 for that port, otherwise entry 0.

### Timer_GetPromptText

```c
struct MenuBuildDefinition *Timer_GetPromptText(struct MenuBuildState *menu);
```

Picks the prompt text that belongs to the active pak menu mode.

Behavior:

- Reads the mode flags only; the pak itself is not accessed.

Parameters:

- `menu`: Pak menu, used only to find the port in profile save mode.

Returns: In save mode, the port prompt when g_pakProfileLoadMode_de is set, else null. In load mode, g_pakStatusPromptAlternate when that flag is set, else g_controllerPakNotReadyDialogResource. Otherwise g_pakDialogPromptScannedChannel with a scanned channel, else null.

### Timer_FindNextAvailableChannel

```c
s32 Timer_FindNextAvailableChannel(s32 currentChannel);
```

Finds the next controller port with a usable Controller Pak, for cycling through ports.

Behavior:

- Probes up to four ports with Note_ProbeStatus, wrapping from 3 to 0, which updates their cached pak state. g_introSelectedItem is not changed.

Parameters:

- `currentChannel`: Port to start after, or -1 to start at port 0.

Returns: The first port whose status is not -2, or -1 when all four report -2. The current port is tried last.

### Timer_UpdateManagerChannelLabel

```c
s32 Timer_UpdateManagerChannelLabel(struct MenuBuildEntry *field);
```

Sets the pak manager's channel label for the current mode, writing the scanned port number into it.

Behavior:

- In save mode picks the profile or snapshot channel label. Otherwise, with a scanned channel, selects the numbered label and overwrites the last character of its line, editing the string in place, with the port number plus one. Without either, leaves the entry unchanged.

Parameters:

- `field`: Label entry to update.

Returns: Always 0.

### Timer_UpdateOwnerChannelLabel

```c
s32 Timer_UpdateOwnerChannelLabel(struct MenuBuildEntry *field, MenuBuildState *pThis);
```

Sets a pak menu's channel label, showing the owner's port number when no scanned channel is in use.

Behavior:

- With a scanned channel, sets the text to g_unlockedLevelResultLabel. Otherwise selects g_pakOwnerChannelLabels, takes the entry for the game's language and overwrites the last character of the line with the port number plus one, editing the string in place.

Parameters:

- `field`: Label entry to update.
- `pThis`: Pak menu; its owner MUST be valid when no scanned channel is in use.

Returns: Always 0.

### Timer_UpdateOwnerChannelLabel

```c
s32 Timer_UpdateOwnerChannelLabel(MenuBuildEntry *field, struct MenuBuildState *holder);
```

Sets a pak menu's channel label, showing the owner's port number when no scanned channel is in use.

Behavior:

- With a scanned channel, sets the text to g_unlockedLevelResultLabel. Otherwise selects g_pakOwnerChannelLabelFixed and overwrites the last character of the line with the port number plus one, editing the string in place.

Parameters:

- `field`: Label entry to update.
- `holder`: Pak menu; its owner MUST be valid when no scanned channel is in use.

Returns: Always 0.

### Timer_UpdateOperationChoiceLabel

```c
s32 Timer_UpdateOperationChoiceLabel(struct MenuBuildEntry *field, s16 *optionPtr);
```

Sets the choice label that fits the pak operation mode and the selected option.

Behavior:

- In load mode picks the profile or snapshot load label. In save mode, options 3 to 18 give the note slot label, 21 gives g_unlockedLevelResultLabel, others the profile or snapshot save label. Otherwise a scanned channel gives the scanned label, and without one the text is left unchanged.

Parameters:

- `field`: Menu entry whose text is set.
- `optionPtr`: Selected option number. MUST be non-null.

Returns: Always 0.

### Timer_SetManagerHeading

```c
s32 Timer_SetManagerHeading(struct MenuBuildEntry *record);
```

Gives the pak manager its scanned channel heading.

Behavior:

- Sets record->resource to g_pakScannedChannelManagerHeading while g_pakUseScannedChannel is set, otherwise changes nothing.

Parameters:

- `record`: Menu entry to update.

Returns: Always 0.

### Timer_EnableAlternatePrompt

```c
void Timer_EnableAlternatePrompt(void);
```

Switches the pak screen to its alternate prompt variant.

Behavior:

- Sets g_pakAlternateOptionEnabled to 1, which selects the alternate labels and the ready dialog.

### Timer_DisableAlternatePrompt

```c
void Timer_DisableAlternatePrompt(void);
```

Switches the pak screen back to its normal prompt variant.

Behavior:

- Sets g_pakAlternateOptionEnabled to 0.

### Timer_UpdateAlternatePromptLabel

```c
s32 Timer_UpdateAlternatePromptLabel(struct MenuBuildEntry *field);
```

Sets the prompt label that matches the alternate prompt state.

Behavior:

- Sets field->text to g_pakNoteLabelSlots while g_pakAlternateOptionEnabled is set, otherwise to g_pakAlternatePromptDefaultLabel.

Parameters:

- `field`: Menu entry whose text is set.

Returns: Always 0.

### Timer_UpdatePreviewDepthLabel

```c
int Timer_UpdatePreviewDepthLabel(MenuBuildEntry *out);
```

Pointer hazard: The snapshot payload MUST be loaded.

Shows the difficulty of the save being previewed.

Behavior:

- Reads the preview depth of g_controllerPakSnapshotPayload and sets out->resource to the normal label for 16, the hard text for 32, and the easy label for 8 or any other value.

Parameters:

- `out`: Menu entry whose resource is set.

Returns: Always 0.

### Timer_FormatPreviewPageCount

```c
s32 Timer_FormatPreviewPageCount(struct MenuBuildEntry *field);
```

Pointer hazard: g_controllerPakSnapshotPayload MUST be loaded.

Writes the size of the previewed save, in 256 byte pages, into the end of a label.

Behavior:

- Formats the preview value shifted right by 8 with g_pakPaddedCountFormat over the last 3 characters of the line, modifying the string in place.

Parameters:

- `field`: Label whose current language text is edited. The first line MUST be at least 3 characters.

Returns: Always 0.

### Timer_FormatPreviewValue

```c
s32 Timer_FormatPreviewValue(struct MenuBuildEntry *field);
```

Pointer hazard: g_controllerPakSnapshotPayload MUST be loaded.

Writes a numeric value of the previewed save into the end of a label.

Behavior:

- Formats the payload's previewText value over the last 2 characters of the line, modifying the string in place.

Parameters:

- `field`: Label whose current language text is edited. The first line MUST be at least 2 characters.

Returns: Always 0.

### Timer_DispatchPreviewHandle

```c
s32 Timer_DispatchPreviewHandle(void);
```

Label callback that classifies the previewed save's handle and discards the answer.

Behavior:

- Passes the preview handle to the resource range classifier (the menu code classifier in the German build). The result is ignored and nothing is written.

Returns: Always 0.

Note: The classifier has no side effects, so the call has no observable effect. g_controllerPakSnapshotPayload MUST be loaded.

### Timer_FormatPreviewDottedTriple

```c
s32 Timer_FormatPreviewDottedTriple(struct MenuBuildEntry *field);
```

Pointer hazard: g_controllerPakSnapshotPayload MUST be loaded.

Writes the three position values of the previewed save as one dotted number at the end of a label.

Behavior:

- Truncates the preview x, y and z to integers and formats them in the order z, y, x over the last 9 characters of the line, modifying the string in place.

Parameters:

- `field`: Label whose current language text is edited. The first line MUST be at least 9 characters.

Returns: Always 0.

### Timer_UpdateAlternateActionLabel

```c
s32 Timer_UpdateAlternateActionLabel(struct MenuBuildEntry *field);
```

Sets the action label that matches the alternate prompt state.

Behavior:

- Sets field->text to g_pakAlternateActionLabel while g_pakAlternateOptionEnabled is set, otherwise to g_pakActionLabel.

Parameters:

- `field`: Menu entry whose text is set.

Returns: Always 0.

### Timer_OpenSelectedPrompt

```c
s32 Timer_OpenSelectedPrompt(void *owner, struct MenuBuildState *record);
```

Opens the dialog for the selected row, replaced by the pak ready dialog in the alternate prompt state.

Behavior:

- Calls Menu_OpenDialog on g_matchEndingTeamWheelClose with g_controllerPakReadyDialogResource while g_pakAlternateOptionEnabled is set, otherwise with record->extraArgument.

Parameters:

- `owner`: Not used.
- `record`: Selected menu, whose player, input and extraArgument (the row's dialog definition) are used.

Returns: Always 1.

### Timer_EnableProfilePreview

```c
void Timer_EnableProfilePreview(void);
```

Marks that a profile has been loaded so the preview shows the profile label.

Behavior:

- Sets g_pakProfileLoaded to 1 and clears g_pakUseDefaultPreviewLabels.

### Timer_ClearProfilePreview

```c
void Timer_ClearProfilePreview(void);
```

Returns the preview to its selected-entry labelling.

Behavior:

- Clears both g_pakProfileLoaded and g_pakUseDefaultPreviewLabels.

### Timer_DisablePreviewSelection

```c
void Timer_DisablePreviewSelection(struct MenuBuildState *record);
```

Disables two preview rows and switches the preview to its default label.

Behavior:

- Clears flag bits 0x01800000 of entries 4 and 5, clears g_pakProfileLoaded and sets g_pakUseDefaultPreviewLabels.

Parameters:

- `record`: Menu holding the rows. Entries 4 and 5 MUST exist.

### Timer_UpdatePreviewKindLabel

```c
s32 Timer_UpdatePreviewKindLabel(struct MenuBuildEntry *field);
```

Sets the preview's kind label from the profile preview state.

Behavior:

- Uses the profile label while g_pakProfileLoaded is set, else the default label while g_pakUseDefaultPreviewLabels is set, else the selected label.

Parameters:

- `field`: Menu entry whose text is set.

Returns: Always 0.

---

## Related

- Uses: [game_session](../../../Include/Common/game_session.md), [pak_save_text](../../../Include/Common/pak_save_text.md), [pakqueuestate](../../../Include/Common/pakqueuestate.md), [snapshot_payload](../../../Include/Menu/Pak/snapshot_payload.md), [built_menu](../../../Include/Menu/built_menu.md), [pak_load](../../../Include/Menu/pak_load.md), [pak_profile_prompt_views](../../../Include/Menu/pak_profile_prompt_views.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [cteamselect](../../Ai/cteamselect.md)
- Used By: none
- Related Blobs: none
