<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pakinterface_updatestartgroup.md) | [Up](../../../Home.md) | [Next](tsmos_activatecontrollerstate.md)

# screens

Source: `Source/Ui/Tsmos/screens.c`

## Data

### struct PAKAcceptValue

```c
struct PAKAcceptValue
```

No docblock yet.

## Functions

### PAKInterface_OnButtonDebounce

```c
s32 PAKInterface_OnButtonDebounce(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

On a type 3 event, acknowledges the press and moves the user's panel to the next state for the screen mode, as the user's current state and key require.

Behavior:

- Accepts a press once per button event and moves that user's panel on to the next state for the current screen mode.

Parameters:

- `unusedWidget`: unused widget.
- `unusedEventId`: unused event identifier.
- `playerEntryId`: event word, low 16 bits the user and high 16 bits the event kind.
- `selectionPressed`: key code that was pressed.

Returns: always zero.

### PAKInterface_OnDown

```c
s32 PAKInterface_OnDown(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed, s32 fifthArgument);
```

Handles the down key for a user by panel state: steps a name character down, scrolls the management list or moves focus to the next enabled user control.

Behavior:

- Reacts to the down control for one user, lowering a name letter, scrolling the pak list or moving focus to the next control, depending on the panel state.

Parameters:

- `unusedWidget`: unused widget.
- `unusedEventId`: unused event identifier.
- `playerEntryId`: event word whose low 16 bits give the user.
- `selectionPressed`: event value, 1 for a press.
- `fifthArgument`: repeat amount compared with the joystick threshold.

Returns: always zero.

### PAKInterface_OnUp

```c
s32 PAKInterface_OnUp(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed, s32 fifthArgument);
```

Handles the up key for a user by panel state: steps a name character up, scrolls the management list or moves focus to the previous enabled user control.

Behavior:

- Reacts to the up control for one user, raising a name letter, scrolling the pak list or moving focus to the previous control, depending on the panel state.

Parameters:

- `unusedWidget`: unused widget.
- `unusedEventId`: unused event identifier.
- `playerEntryId`: event word whose low 16 bits give the user.
- `selectionPressed`: event value, 1 for a press.
- `fifthArgument`: repeat amount compared with the joystick threshold.

Returns: always zero.

### PAKInterface_InitPlayerMode

```c
void PAKInterface_InitPlayerMode(s32 anUser);
```

Shows the panel for the user's current state: finds its widget, fills its texts for the screen mode, makes it visible and focuses its control.

Behavior:

- Shows the panel that matches the user's current state, with its texts filled in for the screen mode and its control focused.

Parameters:

- `anUser`: user index from 0 to 3.

### PAKInterface_UpdateGroups

```c
void PAKInterface_UpdateGroups(s32 anTicks);
```

Runs the per-frame update of all four users' panels: the start group, and the pulsing name entry character with its auto repeat or the pulsing list row.

Behavior:

- Animates the panels of all four users each frame, pulsing start prompts, name letters and list rows.

Parameters:

- `anTicks`: ticks added to each user's busy counter.

### PAKInterface_PressedStart

```c
void PAKInterface_PressedStart(s32 anUser);
```

Marks the user as having pressed start and moves the user's panel on to state 2.

Behavior:

- Records that a user pressed start and moves that user's panel to its second state.

Parameters:

- `anUser`: user index from 0 to 3.

### PAKInterface_CheckPAK

```c
void PAKInterface_CheckPAK(s32 anUser);
```

Reads the Controller Pak status of one user and picks the panel state the screen mode continues with.

Behavior:

- Inspects the Controller Pak of a user and sends that user's panel to the state the screen mode needs next.

Parameters:

- `anUser`: user index from 0 to 3.

### PAKInterface_IsPlayerDataListEmpty

```c
s32 PAKInterface_IsPlayerDataListEmpty(s32 anUser);
```

Tells whether none of the user's four player data records holds a player.

Behavior:

- Answers whether a user has no saved player among the four records.

Parameters:

- `anUser`: user index from 0 to 3.

Returns: 1 when all are empty, otherwise 0.

### PAKInterface_FindEmptyPlayerDataSlot

```c
s32 PAKInterface_FindEmptyPlayerDataSlot(s32 anUser);
```

Finds the first of the user's four player data records that holds no player.

Behavior:

- Gives the first free record of the user's four, so a new player can be stored there.

Parameters:

- `anUser`: user index from 0 to 3.

Returns: the record index, or -1 when none is empty.

### PAKInterface_InitNameManagement

```c
void PAKInterface_InitNameManagement(s32 anUser);
```

Binds the four middle list slot widgets of the user's name screen and focuses its first enabled row.

Behavior:

- Sets up the name management list of a user and puts focus on its first usable row.

Parameters:

- `anUser`: user index from 0 to 3.

### PAKInterface_AddPlayerToMiddle

```c
s32 PAKInterface_AddPlayerToMiddle(s32 anUser, s32 anIndex);
```

Puts a player record of a user into the first empty middle list slot.

Behavior:

- Places a user's player record in the first free slot of the middle list.

Parameters:

- `anUser`: user index from 0 to 3.
- `anIndex`: record index from 0 to 3.

Returns: 1 when added, or 0 when no slot is empty.

### PAKInterface_AddPlayerToSpecificMiddleSlot

```c
void PAKInterface_AddPlayerToSpecificMiddleSlot(s32 anUser, s32 anIndex, s32 anSlot);
```

Puts a player record of a user into a given middle list slot.

Behavior:

- Places a user's player record in the middle list slot the caller chose.

Parameters:

- `anUser`: user index from 0 to 3.
- `anIndex`: record index from 0 to 3.
- `anSlot`: middle list slot from 0 to 3.

### PAKInterface_RemovePlayerFromMiddle

```c
s32 PAKInterface_RemovePlayerFromMiddle(s32 anUser, s32 anIndex);
```

Empties the middle list slot holding a given player record of a user.

Behavior:

- Takes a user's player record out of the middle list and leaves its slot free.

Parameters:

- `anUser`: user index from 0 to 3.
- `anIndex`: record index from 0 to 3.

Returns: 1 when a slot was emptied, otherwise 0.

### PAKInterface_GetPlayerInMiddleSlot

```c
s32 PAKInterface_GetPlayerInMiddleSlot(s32 anUser, s32 anIndex);
```

Finds the middle list slot holding a given player record of a user.

Behavior:

- Tells which middle list slot holds a given player record of a user.

Parameters:

- `anUser`: user index from 0 to 3.
- `anIndex`: record index from 0 to 3.

Returns: the slot index, or -1 when none holds it.

### PAKInterface_FindEmptyMiddleSlot

```c
s32 PAKInterface_FindEmptyMiddleSlot(void);
```

Finds the first middle list slot with no player.

Behavior:

- Gives the first middle list slot that holds no player.

Returns: the slot index, or -1 when none is empty.

### PAKInterface_IsMiddleListEmpty

```c
s32 PAKInterface_IsMiddleListEmpty(void);
```

Tells whether none of the four middle list slots holds a player.

Behavior:

- Answers whether no player sits in the middle list.

Returns: 1 when all are empty, otherwise 0.

### PAKInterface_RefreshMiddleNamesForPlayerName

```c
void PAKInterface_RefreshMiddleNamesForPlayerName(s32 anUser);
```

Points each of the four middle list name widgets at the player it shows: the user's selected record for the focused control, otherwise the global player.

Behavior:

- Updates the four middle list name widgets so each one shows the player it stands for during name entry.

Parameters:

- `anUser`: user whose control is focused, or -1 for none.

### PAKInterface_RefreshMiddleNamesForCopy

```c
void PAKInterface_RefreshMiddleNamesForCopy(s32 anUser);
```

Enables the name widget of each connected controller and points the active user's widget at the user's selected middle record.

Behavior:

- Updates the middle list name widgets for the copy screen, enabling each connected controller and pointing the active user at the chosen record.

Parameters:

- `anUser`: user whose control is focused, or -1 for none.

### PAKInterface_InitPakManagement

```c
void PAKInterface_InitPakManagement(s32 anUser);
```

Reads the Controller Pak notes into the management list rows, shows the free pages and the pages a save needs, and starts the list scrolled.

Behavior:

- Fills the pak management list with the notes on the pak and shows the free pages and the pages a save needs.

Parameters:

- `anUser`: user index from 0 to 3.

### PAKInterface_ScrollManagementList

```c
void PAKInterface_ScrollManagementList(s32 anUser, s32 anDirection);
```

Moves the management list cursor and window one row and points the three visible rows and the size label at their text.

Behavior:

- Scrolls the pak management list one row up or down and refreshes the three visible rows and the size label.

Parameters:

- `anUser`: user index from 0 to 3.
- `anDirection`: 1 moves down, any other value moves up.

### PAKInterface_CheckForRoomOnPak

```c
s32 PAKInterface_CheckForRoomOnPak(s32 anUser, s32 *apResult);
```

Checks whether the user's Controller Pak has a free note and enough free pages for a save block.

Behavior:

- Answers whether the user's pak has a free note and enough free pages to hold a save.

Parameters:

- `anUser`: user index from 0 to 3.
- `apResult`: receives 1 when there is room, otherwise 0.

Returns: the pak error code, 0 on success.

### PAKInterface_CalcSaveGameSize

```c
s32 PAKInterface_CalcSaveGameSize(void);
```

Gives the byte size of the pak save block.

Behavior:

- Reports how many bytes one pak save block takes.

Returns: the size, 1608 bytes.

### PAKInterface_PrepareSaveBlockForSave

```c
void PAKInterface_PrepareSaveBlockForSave(s32 anUser);
```

Copies the user's four middle records into the save block and stamps its marker and checksum.

Behavior:

- Packs the user's four middle records into the save block and seals it with a marker and checksum, ready to write.

Parameters:

- `anUser`: user index from 0 to 3.

### PAKInterface_PrepareDataAfterLoad

```c
void PAKInterface_PrepareDataAfterLoad(s32 anUser);
```

Copies the loaded save block back into the user's four middle records and takes its marker.

Behavior:

- Unpacks a loaded save block into the user's four middle records.

Parameters:

- `anUser`: user index from 0 to 3.

### PAKInterface_CopyMiddlePlayersToGlobal

```c
void PAKInterface_CopyMiddlePlayersToGlobal(void);
```

Copies each slot's middle record into its global player, or marks the global player unowned.

Behavior:

- Makes the global players match the middle list, freeing the global entries whose middle slot is empty.

### PAKInterface_CopySpecificMiddlePlayerToGlobal

```c
void PAKInterface_CopySpecificMiddlePlayerToGlobal(s32 anSlot);
```

Copies one slot's middle record into its global player and records its slot and user, or marks the global player unowned.

Behavior:

- Makes one global player match its middle list slot and records which slot and user own it.

Parameters:

- `anSlot`: middle list slot from 0 to 3.

### PAKInterface_SaveGame

```c
s32 PAKInterface_SaveGame(s32 anUser);
```

Writes the user's save block to a Controller Pak note, replacing the game's existing note when there is one, and resets the panel on failure.

Behavior:

- Writes the user's players to the Controller Pak, replacing the game's earlier note. A failed write sends the panel back to its start.

Parameters:

- `anUser`: user index from 0 to 3.

Returns: 1 when saved, otherwise 0.

### PAKInterface_LoadGame

```c
s32 PAKInterface_LoadGame(s32 anUser, s32 anNote);
```

Reads a save note into the screen's save block and keeps it when its checksum holds, otherwise deletes the note.

Behavior:

- Reads a saved note from the pak. A note that fails its checksum is deleted instead of being kept.

Parameters:

- `anUser`: user index from 0 to 3.
- `anNote`: note index to read.

Returns: 1 when loaded, otherwise 0.

### PAKInterface_GetNActive

```c
s32 PAKInterface_GetNActive(void);
```

Counts the player slots whose state is neither empty, staged nor released.

Behavior:

- Counts the player slots that are in play now, leaving out empty, staged and released ones.

Returns: the count.

### PAKInterface_GetNPlayerInfoActive

```c
s32 PAKInterface_GetNPlayerInfoActive(void);
```

Counts the player slots that are neither empty nor released.

Behavior:

- Counts the player slots that hold player information, leaving out empty and released ones.

Returns: the count.

### PAKInterface_GetNPlayersJoined

```c
s32 PAKInterface_GetNPlayersJoined(void);
```

Counts the player slots whose state is not empty.

Behavior:

- Counts the player slots that anyone has joined.

Returns: the count.

### PAKInterface_GetNextPlayerToChooseName

```c
s32 PAKInterface_GetNextPlayerToChooseName(void);
```

Gives the first staged slot, or -1 when any slot is live or none is staged.

Behavior:

- Gives the first slot waiting to pick a name, or minus one when a slot is already live or none is waiting.

Returns: the slot index, or -1.

### PAKInterface_ReorderGlobalPlayersToSelected

```c
void PAKInterface_ReorderGlobalPlayersToSelected(void);
```

Rebuilds the global player list in the order the users chose their records.

Behavior:

- Puts the global players in the order the users picked their records.

### PAKInterface_InitPlayerInfo

```c
void PAKInterface_InitPlayerInfo(s32 anSlot);
```

Checks that a slot number is within 0 to 3 and reports a failed assert otherwise.

Behavior:

- Validates a slot number from zero to three and reports an assertion for any other value.

Parameters:

- `anSlot`: slot number to check.

### PAKInterface_ExitScreen

```c
void PAKInterface_ExitScreen(s32 anTarget);
```

Starts leaving the screen: disables input and picks the exit target, using the frontend mode's target when -2 is passed.

Behavior:

- Begins leaving the pak screen toward the chosen target, or the target of the current frontend mode, and stops further input.

Parameters:

- `anTarget`: target screen, or -2 to pick by the frontend mode.

### PAKInterface_AddQuickPlayerToGlobal

```c
s32 PAKInterface_AddQuickPlayerToGlobal(s32 anUser);
```

Copies a user's quick play record from the middle list into a free global slot.

Behavior:

- Moves a user's quick play record into a free global player slot.

Parameters:

- `anUser`: user index from 0 to 3.

Returns: 1 when added, otherwise 0.

### PAKInterface_RemoveQuickPlayerFromGlobal

```c
void PAKInterface_RemoveQuickPlayerFromGlobal(s32 anSlot);
```

Clears the global player of a slot and refreshes the middle list when the slot is filled.

Behavior:

- Empties a global player slot and refreshes the middle list if the slot had a player.

Parameters:

- `anSlot`: slot index from 0 to 3.

### PAKInterface_GetGlobalPlayerByMarker

```c
s32 PAKInterface_GetGlobalPlayerByMarker(s32 anMarker, s32 anSlot);
```

Finds the global player in a slot with a given marker.

Behavior:

- Looks up the global player of a slot that carries a given marker.

Parameters:

- `anMarker`: marker to match.
- `anSlot`: slot value to match.

Returns: the global player index, or -1 when none matches.

### PAKInterface_ValidatePAKAgainstGlobal

```c
s32 PAKInterface_ValidatePAKAgainstGlobal(s32 anUser);
```

Checks that the global players owned by a user carry the user's pak marker.

Behavior:

- Answers whether every global player owned by a user carries that user's pak marker.

Parameters:

- `anUser`: user index from 0 to 3.

Returns: 1 when all match, otherwise 0.

### PAKInterface_UpdatePAK

```c
void PAKInterface_UpdatePAK(s32 anUser);
```

Copies the global players of a user that are active and not pending back into the user's middle records.

Behavior:

- Writes the live global players of a user back into that user's middle records so they can be saved.

Parameters:

- `anUser`: user index from 0 to 3.

### PAKInterface_InitUpdateInfo

```c
void PAKInterface_InitUpdateInfo(s32 anUser);
```

Adds a list item for each active global player of a user to the user's panel widget.

Behavior:

- Lists every live global player of a user on that user's panel.

Parameters:

- `anUser`: user index from 0 to 3.

### PAKInterface_ResetControlBackToCopyPlayer

```c
void PAKInterface_ResetControlBackToCopyPlayer(s32 anUser);
```

Returns control to the user that started the copy and reopens its panel.

Behavior:

- Hands control back to the user who started the copy and reopens that user's panel.

Parameters:

- `anUser`: user index from 0 to 3.

### PAKInterface_IncPlayerNameCharacter

```c
void PAKInterface_IncPlayerNameCharacter(s32 anUser);
```

Steps the character under the name cursor up, wrapping from Z to space, and resets the user's busy counter.

Behavior:

- Changes the letter under the name cursor to the next one, wrapping from Z to a space.

Parameters:

- `anUser`: user index from 0 to 3.

### PAKInterface_DecPlayerNameCharacter

```c
void PAKInterface_DecPlayerNameCharacter(s32 anUser);
```

Steps the character under the name cursor down, wrapping from space to Z, and resets the user's busy counter.

Behavior:

- Changes the letter under the name cursor to the previous one, wrapping from a space to Z.

Parameters:

- `anUser`: user index from 0 to 3.

### PAKInterface_OnCreate

```c
s32 PAKInterface_OnCreate(s32 screenHandle, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

Builds the pak interface screen: allocates its state, sets up the multi user lists, slides in the bars, binds each user's widgets and resets the slots for the screen mode.

Behavior:

- Builds the pak interface screen and readies each user's widgets for the screen mode.

Parameters:

- `screenHandle`: root widget of the screen.
- `unusedEventId`: unused event identifier.
- `playerEntryId`: unused event data.
- `selectionPressed`: unused event value.

Returns: always zero.

### PAKInterface_OnRender

```c
s32 PAKInterface_OnRender(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

On the draw event, counts down each user's panel delay and checks its pak, then runs the wipe and continues to the next game screen when it ends.

Behavior:

- Advances the screen each drawn frame, checking pak status as panel delays end, and moves to the next game screen after the wipe.

Parameters:

- `unusedWidget`: unused widget.
- `unusedEventId`: unused event identifier.
- `playerEntryId`: draw event, only 1 acts.
- `selectionPressed`: unused event value.

Returns: always zero.

### PAKInterface_OnAccept

```c
s32 PAKInterface_OnAccept(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

Handles the accept key for the active user by panel state, control and screen mode: moves to the next panel, saves, loads, copies or confirms names and records.

Behavior:

- Applies the accept control for the active user, advancing the panel or saving, loading, copying and confirming names as the state requires.

Parameters:

- `unusedWidget`: unused widget.
- `unusedEventId`: unused event identifier.
- `playerEntryId`: event word whose low 16 bits give the user.
- `selectionPressed`: event value.

Returns: always zero.

### PAKInterface_OnInitialUpdate

```c
s32 PAKInterface_OnInitialUpdate(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

Handler for the first update of the screen, which has nothing to do.

Behavior:

- Accepts the screen's first update and does nothing with it.

Parameters:

- `unusedWidget`: unused widget.
- `unusedEventId`: unused event identifier.
- `playerEntryId`: unused event data.
- `selectionPressed`: unused event value.

Returns: always zero.

### PAKInterface_OnDestroy

```c
s32 PAKInterface_OnDestroy(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

Frees the pak interface screen, clears its pointer, reactivates the controller state and sets the menu model flag to 1.

Behavior:

- Closes the pak interface screen and returns the frontend to normal controller handling with menu models on.

Parameters:

- `unusedWidget`: unused widget.
- `unusedEventId`: unused event identifier.
- `playerEntryId`: unused event data.
- `selectionPressed`: unused event value.

Returns: always zero.

### PAKInterface_OnButtonUp

```c
s32 PAKInterface_OnButtonUp(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

For a user in the name entry state on an event of type 3 with key 4 or 5, resets the repeat counters.

Behavior:

- Stops the name entry auto repeat when the up or down control is released.

Parameters:

- `unusedWidget`: unused widget.
- `unusedEventId`: unused event identifier.
- `playerEntryId`: event word, low 16 bits the user and high 16 bits the event kind.
- `selectionPressed`: key code, 4 or 5 acts.

Returns: always zero.

### PAKInterface_OnRight

```c
s32 PAKInterface_OnRight(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

In the name entry state, moves the name cursor right, fills an empty character with A, makes the widget opaque and plays a sound.

Behavior:

- Moves the name cursor one letter right during name entry, with a sound, filling an empty letter with A.

Parameters:

- `unusedWidget`: unused widget.
- `unusedEventId`: unused event identifier.
- `playerEntryId`: event word whose low 16 bits give the user.
- `selectionPressed`: event value, 1 for a press.

Returns: always zero.

### PAKInterface_OnLeft

```c
s32 PAKInterface_OnLeft(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

In the name entry state, moves the name cursor left, fills an empty character with A, makes the widget opaque and plays a sound.

Behavior:

- Moves the name cursor one letter left during name entry, with a sound, filling an empty letter with A.

Parameters:

- `unusedWidget`: unused widget.
- `unusedEventId`: unused event identifier.
- `playerEntryId`: event word whose low 16 bits give the user.
- `selectionPressed`: event value, 1 for a press.

Returns: always zero.

### PAKInterface_OnCancel

```c
s32 PAKInterface_OnCancel(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

Cancels the current dialog, name entry or profile transfer for the user, returning to the previous panel or leaving the screen.

Behavior:

- Backs the user out of the current dialog, name entry or transfer to the earlier panel, or leaves the screen.

Parameters:

- `unusedWidget`: unused widget.
- `unusedEventId`: unused event identifier.
- `playerEntryId`: event word whose low 16 bits give the user.
- `selectionPressed`: unused event value.

Returns: always zero.

### PAKInterfaceProc

```c
s32 PAKInterfaceProc(PAKDialogMessage *a, s32 b, s32 c, s32 d, s32 e);
```

Calls the pak interface handler whose message matches and whose control equals the dialog's control or the 30000 wildcard, until the table's end.

Behavior:

- Runs the pak interface handler that accepts the dialog message and returns its result.

Parameters:

- `a`: dialog message holding the control.
- `b`: message identifier to match.
- `c`: first argument passed to the handler.
- `d`: second argument passed to the handler.
- `e`: third argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### PAKInterface_SetInitialScreenMode

```c
void PAKInterface_SetInitialScreenMode(s32 mode);
```

Stores the initial screen mode after checking that it is from 0 to 7.

Behavior:

- Chooses which of the eight screen modes the pak interface opens in. A value outside zero to seven is reported as a failed assertion.

Parameters:

- `mode`: screen mode.

---

## Related

- Uses: [pakinterfacescreen](Screens/pakinterfacescreen.md), [scenariosetupscreen](Screens/scenariosetupscreen.md)
- Used By: none
- Related Blobs: none
