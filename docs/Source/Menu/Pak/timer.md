<!-- cakeunbake:generated, do not edit by hand -->

[Prev](status.md) | [Up](../../../Home.md) | [Next](../../Multi/initial.md)

# timer

Source: `Source/Menu/Pak/timer.c`

## Data

None.

## Functions

### pakShow_timerCancelpendingoperation

```c
static __inline__ void pakShow_timerCancelpendingoperation(MenuPakBeginProfileLoad *menu);
```

Opens the pak dialog of a menu and records that the prompt was accepted when the pak status asked for it.

Parameters:

- `menu`: Profile load menu with its prompt, player and slot.

### pakPrompt_timerCancelpendingoperation

```c
static __inline__ void *pakPrompt_timerCancelpendingoperation(s32 *channel);
```

Chooses the prompt that names a controller port.

Parameters:

- `channel`: Address of the channel. An unknown channel gives the first port.

Returns: The prompt text.

### menuPrompt_timerCancelpendingoperation

```c
static __inline__ void *menuPrompt_timerCancelpendingoperation(MenuPakBeginProfileLoad *menu);
```

Chooses the prompt to show after a pending pak operation is cancelled.

Parameters:

- `menu`: Profile load menu.

Returns: The prompt, or null when no operation was active.

### Timer_CancelPendingOperation

```c
s32 Timer_CancelPendingOperation(void *menuOwner, MenuPakBeginProfileLoad *menu);
```

Cancels the pak operation that waits for confirmation.

Behavior:

- Acts on the current load stage, backing out of the pending save or load and returning to the dialog that started it.

Parameters:

- `menuOwner`: menu owner.
- `menu`: pak menu.

Returns: one when handled.

### Timer_SelectAvailableChannel

```c
void Timer_SelectAvailableChannel(void);
```

Picks a controller port to work with when none is chosen.

Behavior:

- Leaves a choice that exists alone. Otherwise it scans the four ports for the first one with a usable pak.

### Timer_HasSelectedChannel

```c
s32 Timer_HasSelectedChannel(void);
```

Tells whether a controller port has been chosen.

Behavior:

- Reads the stored choice only.

Returns: nonzero when a port is chosen.

### Timer_ClearTimerFlag

```c
void Timer_ClearTimerFlag(void);
```

Clears the pending player message flag.

Behavior:

- Stops the menu from showing the player message that was waiting.

### Frontend_SelectPakActionLabel

```c
s32 Frontend_SelectPakActionLabel(struct MenuBuildEntry *field);
```

Chooses the action label for the current load stage.

Behavior:

- Sets the field to the label of the load stage, and to a fallback label for a stage outside the known ones.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Timer_MatchesGameIdentity

```c
s32 Timer_MatchesGameIdentity(char *code, char *name);
```

Tells whether a note belongs to this game.

Behavior:

- Matches only a four character name and a two character code that equal the game's own for the selected language.

Parameters:

- `code`: company code of the note.
- `name`: game name of the note.

Returns: one on a match, otherwise zero.

### Timer_GetSaveBlockByteCount

```c
char *Timer_GetSaveBlockByteCount(s32 block);
```

Gives the byte size of a save block.

Behavior:

- Returns the full snapshot size for block zero and the block count times 256 otherwise.

Parameters:

- `block`: block count, or zero for the world snapshot.

Returns: the size in bytes.

### Timer_SetSaveTrailerValue

```c
void Timer_SetSaveTrailerValue(s32 offset, s32 value);
```

Stores the trailer word of the save data.

Behavior:

- Writes one word at the trailer position of the snapshot.

Parameters:

- `offset`: offset of the trailer in the snapshot.
- `value`: value to store.

### Timer_GetSaveTrailerValue

```c
s32 Timer_GetSaveTrailerValue(s32 *block);
```

Reads the trailer word of a self sized save block.

Behavior:

- Reads the word just before the end of the block, using the length stored in the block itself.

Parameters:

- `block`: block whose first word is its byte length.

Returns: the last word of the block.

### Timer_AllocateSaveBlock

```c
void Timer_AllocateSaveBlock(void ***handle, void **data, s32 units);
```

Allocates a save block of whole 256 byte units.

Behavior:

- Replaces the block behind the handle with a freshly allocated and cleared one.

Parameters:

- `handle`: receives the resource handle, and any earlier block is freed first.
- `data`: receives the block data.
- `units`: block size in 256 byte units.

### Timer_ReleaseSaveBlocks

```c
void Timer_ReleaseSaveBlocks(void);
```

Frees the snapshot and loaded note save blocks.

Behavior:

- Releases each block that is allocated and clears its handle.

### Timer_CapturePlayerProfile

```c
void Timer_CapturePlayerProfile(struct PlayerSavedProfileOwner *owner);
```

Copies a player's settings into the staged controller record.

Behavior:

- Stores the flags and values of the player in the staging record that a pak save writes out.

Parameters:

- `owner`: player whose settings are captured.

### Pak_ApplyStagedPlayerProfile

```c
void Pak_ApplyStagedPlayerProfile(struct PlayerSavedProfileOwner *owner);
```

Applies the staged controller record to a player.

Behavior:

- Copies the flags and values of the staging record, loaded from a pak, into the player's settings.

Parameters:

- `owner`: player whose settings are replaced.

### Pak_RestoreSavedSession

```c
void Pak_RestoreSavedSession(Player *player);
```

Restores a saved game session from the loaded snapshot.

Behavior:

- Copies the saved player and world records into the live ones and keeps the current video mode.

Parameters:

- `player`: player to restore.

### Pak_GetMenuChannel

```c
s32 Pak_GetMenuChannel(struct Shared_PakMenu *record);
```

Gives the controller port that a pak menu works with.

Behavior:

- Prefers the scanned port over the owner's port.

Parameters:

- `record`: pak menu.

Returns: the scanned port when a scan picked one, otherwise the menu's own port.

### Pak_GetMenuChannel_timerCheckmenupakchange

```c
static inline s32 Pak_GetMenuChannel_timerCheckmenupakchange(struct Shared_PakMenu *record);
```

Chooses the channel a pak menu works on.

Parameters:

- `record`: Pak menu.

Returns: The scanned channel while one is in use, otherwise the port of the menu's owner.

### Timer_CheckMenuPakChange

```c
s32 Timer_CheckMenuPakChange(struct Shared_PakMenu *record);
```

Checks whether the pak of the menu changed.

Behavior:

- Does nothing once the prompt is accepted. Otherwise it raises the status prompt when the pak of the menu channel was swapped.

Parameters:

- `record`: pak menu.

Returns: zero.

### Pak_GetMenuChannel_timerGetprompttext

```c
static inline s32 Pak_GetMenuChannel_timerGetprompttext(struct Shared_PakMenu *record);
```

Chooses the channel a pak menu works on.

Parameters:

- `record`: Pak menu.

Returns: The scanned channel while one is in use, otherwise the port of the menu's owner.

### Timer_CheckChangedMenuChannel

```c
s32 Timer_CheckChangedMenuChannel(struct Shared_PakMenu *record);
```

Checks whether the pak of the menu channel changed.

Behavior:

- Does nothing once the prompt is accepted. Otherwise it raises the status prompt when the pak of the menu channel was swapped.

Parameters:

- `record`: pak menu.

Returns: zero.

### Timer_LatchControllerRequest

```c
s32 Timer_LatchControllerRequest(struct MenuBuildEntry *record);
```

Latches a controller request from the start button.

Behavior:

- Latches on the first press of the start button and stays latched until it is cleared.

Parameters:

- `record`: request view.

Returns: nonzero once a request is latched.

### Timer_UpdateManagerStatus

```c
s32 Timer_UpdateManagerStatus(void *menu);
```

Updates the pak manager status each frame.

Behavior:

- Commits the session inputs and tracks pak changes while no request is latched, and asks for a recheck when the pak is usable.

Parameters:

- `menu`: pak manager menu.

Returns: nonzero once a request is latched.

### Timer_GetChannelAndResult

```c
s32 Timer_GetChannelAndResult(struct MenuBuildEntry *record, s32 *out);
```

Gives the working channel and its status.

Behavior:

- Uses the scanned port when a scan picked one and the menu's port otherwise.

Parameters:

- `record`: channel view.
- `out`: receives the channel.

Returns: the status of the channel.

### Timer_ProbeMenuChannel

```c
void Timer_ProbeMenuChannel(struct Shared_PakMenu *record);
```

Probes the pak of the menu channel.

Behavior:

- Probes the scanned port when a scan picked one and the menu's own port otherwise.

Parameters:

- `record`: pak menu.

### Timer_ReturnToWorldMenu

```c
void Timer_ReturnToWorldMenu(void *owner, void *object);
```

Returns from the pak menu to the world menu.

Behavior:

- Turns off the controller pak and selects the world menu entry.

Parameters:

- `owner`: menu owner, not used.
- `object`: controller whose pak is switched off.

### Timer_FindNoteByGameName

```c
s32 Timer_FindNoteByGameName(void *callerContext, void *rightString, s32 index, s32 *noteIndexOut);
```

Looks for a note by its game name.

Behavior:

- Decodes the name of each of the 16 slots and stops at the first match.

Parameters:

- `callerContext`: caller context, not used.
- `rightString`: name to match.
- `index`: controller port.
- `noteIndexOut`: receives the slot of the match.

Returns: zero when found, otherwise nonzero.

### Timer_GetPromptByKind

```c
char *Timer_GetPromptByKind(int promptOwner, int kind);
```

Gives the prompt text of a prompt kind.

Behavior:

- Maps each kind to its own text.

Parameters:

- `promptOwner`: prompt owner, not used.
- `kind`: prompt kind.

Returns: the prompt text, or the first prompt for an unknown kind.

### Pak_GetPromptChannel_timerGetprompttext

```c
static inline void Pak_GetPromptChannel_timerGetprompttext(struct Shared_PakMenu *menu, s32 *channel);
```

Chooses the channel whose prompt is shown: the scanned channel while one is in use, otherwise the port of the menu's owner.

Parameters:

- `menu`: Pak menu.
- `channel`: Receives the channel.

### Pak_GetChannelPrompt_timerGetprompttext

```c
static inline char *Pak_GetChannelPrompt_timerGetprompttext(s32 channel);
```

Chooses the prompt that names a controller port.

Parameters:

- `channel`: Controller channel. An unknown channel gives the first port.

Returns: The prompt text.

### Timer_GetPromptText

```c
char *Timer_GetPromptText(struct Shared_PakMenu *menu);
```

Gives the prompt text for the current pak menu mode.

Behavior:

- Picks the text from the save or load mode and the state of the pak on the menu channel.

Parameters:

- `menu`: pak menu.

Returns: the prompt text.

### Timer_FindNextAvailableChannel

```c
s32 Timer_FindNextAvailableChannel(s32 currentChannel);
```

Finds the next controller port that has a usable pak.

Behavior:

- Wraps from port 3 to port 0 and tries each port at most once.

Parameters:

- `currentChannel`: port to start after, or -1 to start at the first.

Returns: the next usable port.

### Timer_UpdateManagerChannelLabel

```c
s32 Timer_UpdateManagerChannelLabel(struct Field *field);
```

Refreshes the channel label of the pak manager.

Behavior:

- Picks the profile or snapshot label of the current save or load mode and writes the channel number into it.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Timer_UpdateOwnerChannelLabel

```c
s32 Timer_UpdateOwnerChannelLabel(struct Field *field, Shared_PakMenu *pThis);
```

Refreshes the owner channel label.

Behavior:

- Shows the unlocked level label when a scan picked the channel and the label of the menu's own port otherwise.

Parameters:

- `field`: text field to fill.
- `pThis`: pak menu.

Returns: zero.

### Timer_UpdateOwnerChannelLabel

```c
s32 Timer_UpdateOwnerChannelLabel(LayeredText *field, struct Shared_PakMenu *holder);
```

Refreshes the owner channel label.

Behavior:

- Shows the unlocked level label when a scan picked the channel and the label of the menu's own port otherwise.

Parameters:

- `field`: text field to fill.
- `holder`: pak menu.

Returns: zero.

### Timer_UpdateOperationChoiceLabel

```c
s32 Timer_UpdateOperationChoiceLabel(struct Field *field, s16 *optionPtr);
```

Refreshes the label of the chosen operation.

Behavior:

- Picks the label of the load or save operation that matches the chosen option.

Parameters:

- `field`: text field to fill.
- `optionPtr`: chosen option.

Returns: zero.

### Timer_SetManagerHeading

```c
s32 Timer_SetManagerHeading(struct MenuBuildEntry *record);
```

Sets the heading of the pak manager.

Behavior:

- Uses the scanned channel heading when a scan picked the channel and leaves the entry unchanged otherwise.

Parameters:

- `record`: menu entry to update.

Returns: zero.

### Timer_EnableAlternatePrompt

```c
void Timer_EnableAlternatePrompt(void);
```

Turns on the alternate pak prompt.

Behavior:

- Makes the alternate prompt labels and dialog the ones in use.

### Timer_DisableAlternatePrompt

```c
void Timer_DisableAlternatePrompt(void);
```

Turns off the alternate pak prompt.

Behavior:

- Makes the normal prompt labels and dialog the ones in use.

### Timer_UpdateAlternatePromptLabel

```c
s32 Timer_UpdateAlternatePromptLabel(struct MenuBuildEntry *field);
```

Chooses the prompt label that matches the alternate prompt state.

Behavior:

- Shows the note label slots while the alternate prompt is on and the default label otherwise.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Timer_UpdatePreviewDepthLabel

```c
int Timer_UpdatePreviewDepthLabel(MenuBuildEntry *out);
```

Chooses the difficulty label of the previewed save.

Behavior:

- Maps the depth value of the preview to its difficulty label, and to the easy label for an unknown depth.

Parameters:

- `out`: menu entry to update.

Returns: zero.

### Timer_FormatPreviewPageCount

```c
s32 Timer_FormatPreviewPageCount(struct Field *field);
```

Writes the page count of the previewed save into a field.

Behavior:

- Formats the preview size in 256 byte pages into the field text.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Timer_FormatPreviewValue

```c
s32 Timer_FormatPreviewValue(struct Field *field);
```

Writes a preview value of the previewed save into a field.

Behavior:

- Formats the preview value into the field text in the selected language.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Timer_DispatchPreviewHandle

```c
s32 Timer_DispatchPreviewHandle(void);
```

Classifies the active actor kind for the preview.

Behavior:

- Reads the active actor kind and changes nothing.

Returns: the classification of the active actor kind.

### Timer_FormatPreviewDottedTriple

```c
s32 Timer_FormatPreviewDottedTriple(struct Field *field);
```

Writes a three part preview value into a field.

Behavior:

- Formats the x, y and z values of the preview as one dotted number into the field text.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Timer_UpdateAlternateActionLabel

```c
s32 Timer_UpdateAlternateActionLabel(struct MenuBuildEntry *field);
```

Chooses the action label that matches the alternate prompt state.

Behavior:

- Shows the alternate action label while the alternate prompt is on and the normal one otherwise.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Timer_OpenSelectedPrompt

```c
s32 Timer_OpenSelectedPrompt(void *owner, struct MenuBuildState *record);
```

Opens the prompt of the selected row.

Behavior:

- Opens the ready dialog while the alternate prompt is on and the row's own dialog otherwise.

Parameters:

- `owner`: menu owner, not used.
- `record`: selected row.

Returns: one.

### Timer_EnableProfilePreview

```c
void Timer_EnableProfilePreview(void);
```

Turns on the loaded profile preview.

Behavior:

- Marks a profile as loaded and shows its own labels instead of the defaults.

### Timer_ClearProfilePreview

```c
void Timer_ClearProfilePreview(void);
```

Turns off the loaded profile preview.

Behavior:

- Marks no profile as loaded and stops showing the default labels.

### Timer_DisablePreviewSelection

```c
void Timer_DisablePreviewSelection(struct MenuBuildState *record);
```

Disables the preview rows and shows the default labels.

Behavior:

- Makes both target rows not selectable and marks no profile as loaded.

Parameters:

- `record`: preview selection rows.

### Timer_UpdatePreviewKindLabel

```c
s32 Timer_UpdatePreviewKindLabel(struct MenuBuildEntry *field);
```

Chooses the kind label of the preview.

Behavior:

- Shows the profile label once a profile is loaded, the default label while defaults show, and the selected label otherwise.

Parameters:

- `field`: text field to fill.

Returns: zero.

---

## Related

- Uses: [game_session](../../../Include/Common/game_session.md), [pak_save_text](../../../Include/Common/pak_save_text.md), [pakqueuestate](../../../Include/Common/pakqueuestate.md), [snapshot_payload](../../../Include/Menu/Pak/snapshot_payload.md), [built_menu](../../../Include/Menu/built_menu.md), [pak_load](../../../Include/Menu/pak_load.md), [pak_profile_prompt_views](../../../Include/Menu/pak_profile_prompt_views.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [cteamselect](../../Ai/cteamselect.md)
- Used By: none
- Related Blobs: none
