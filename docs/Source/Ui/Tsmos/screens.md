<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pakinterface_updatestartgroup.md) | [Up](../../../Home.md) | [Next](tsmos_activatecontrollerstate.md)

# screens

Source: `Source/Ui/Tsmos/screens.c`

## Data

### struct PAKAcceptValue

```c
struct PAKAcceptValue
```

Scratch value of the accept handler.

Behavior:

- Holds whichever one of an index, a pointer or the player setup the current case needs.

## Functions

### PAKInterface_OnButtonDebounce

```c
s32 PAKInterface_OnButtonDebounce(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

Pointer hazard: The range assert accepts user 4, one past the four user records.

Handles a button event for one user and, when the user's panel state matches the screen mode and control code, moves the panel to the pak check or the next naming step.

Behavior:

- Acts only when the high half of playerEntryId is 3; asserts on any screen mode above 7 there. A match calls SM_AcknowledgeMsg, changes the user's m_State (and m_Panel, m_Step, m_Mode) and calls PAKInterface_InitPlayerMode. Modes 4 (controls 11 and 13 in state 0, control 10 in state 4), 6 (control 10 in state 4), 0 and 3 (controls 11 and 13 in state 0) set m_State 2 with m_Panel 2 and m_Step 4, 4, 12 or 13; mode 3 also sets m_Mode 5. Modes 1 and 2 (controls 11 and 13 in state 0) set state 14, then, if PAKInterface_GetNextPlayerToChooseName is not negative, state 2 with step 13 and m_Mode 6 or 3. Modes 5 and 7 do nothing.

Parameters:

- `unusedWidget`: Not read.
- `unusedEventId`: Not read.
- `playerEntryId`: Low 16 bits: user index, MUST be 0 to 3. High 16 bits: input source, only 3 acts.
- `selectionPressed`: Control code of the button; 10, 11 and 13 are tested.

Returns: Always 0.

Note: In modes 1 and 2 the returned slot index only gates the step; the panel moved is the one of the user who pressed.

### PAKInterface_OnDown

```c
s32 PAKInterface_OnDown(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed, s32 fifthArgument);
```

Pointer hazard: The range assert accepts user 4, one past the four user records.
Pointer hazard: The search for an enabled control follows m_pNext with no end or null check.

Handles the down direction for one user according to the panel state: lowers the current name character, scrolls the pak note list, or moves focus to the next enabled control.

Behavior:

- State 12: when the absolute value of fifthArgument is below SM_GetJoystickThreshold, stops auto repeat; on a new press lowers the name character, arms downward repeat and plays sound 3713. State 4: on a new press scrolls the note list down, resets m_UserBusy and plays sound 3700. State 13 with m_Mode 6: on a new press focuses the next enabled control and plays sound 3700. States 22 and 27: on a new press focus the next enabled control and refresh the middle names; acknowledge the message in all cases. The other acting paths call SM_AcknowledgeMsg only on a new press.

Parameters:

- `unusedWidget`: Not read.
- `unusedEventId`: Not read.
- `playerEntryId`: Low 16 bits: user index, MUST be 0 to 3.
- `selectionPressed`: 1 for a new press; other values do not move anything.
- `fifthArgument`: Signed axis amount of the direction event.

Returns: Always 0.

### PAKInterface_OnUp

```c
s32 PAKInterface_OnUp(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed, s32 fifthArgument);
```

Pointer hazard: The range assert accepts user 4, one past the four user records.
Pointer hazard: The search for an enabled control follows m_pPrev with no end or null check.

Handles the up direction for one user according to the panel state: raises the current name character, scrolls the pak note list, or moves focus to the previous enabled control.

Behavior:

- State 12: when the absolute value of fifthArgument is below SM_GetJoystickThreshold, stops auto repeat; on a new press raises the name character, arms upward repeat and plays sound 3713. State 4: on a new press scrolls the note list up, resets m_UserBusy and plays sound 3700. State 13 with m_Mode 6: on a new press focuses the previous enabled control and plays sound 3700. States 22 and 27: on a new press focus the previous enabled control and refresh the middle names; acknowledge the message in all cases. The other acting paths call SM_AcknowledgeMsg only on a new press.

Parameters:

- `unusedWidget`: Not read.
- `unusedEventId`: Not read.
- `playerEntryId`: Low 16 bits: user index, MUST be 0 to 3.
- `selectionPressed`: 1 for a new press; other values do not move anything.
- `fifthArgument`: Signed axis amount of the direction event.

Returns: Always 0.

### PAKInterface_InitPlayerMode

```c
void PAKInterface_InitPlayerMode(s32 anUser);
```

Pointer hazard: State 0 copies a localised string into the 20 byte m_ModeText without a length check; m_Marker follows it.
Pointer hazard: State 22 scans m_Slot for a nonzero m_State with no bound.
Pointer hazard: States 5, 18, 19 and 20 show no widget, so the final alpha write goes to the previous m_pWidget, which MUST NOT be null.

Shows the panel widget that matches the user's current state, fills its texts, sets the user's focus and runs the setup that the state needs.

Behavior:

- Asserts the user range. Hides the previous panel, removes the highlight from the active control, sets the active control to 643, then by m_State shows a widget and focuses a control. State 0 builds the mode prompt in m_ModeText (mode 6 hides widget 706); 4 reads the pak notes; 6 lists the players to update; 7, 8, 9 and 16 point a label at a record or note name; 12 resets name entry to "A"; 13 builds the record list; 14 and 17 block the user and, when GetNActive is 0, exit the screen (modes 6 also changes gnAccessingPak_CurrentPAK) or, in mode 5, disable input and start the wipe; 22 and 27 re-show the current widget and pick a player or controller control. Finally sets the panel widget alpha to 150.

Parameters:

- `anUser`: User index, MUST be 0 to 3.

### PAKInterface_UpdateGroups

```c
void PAKInterface_UpdateGroups(s32 anTicks);
```

Animates the four user panels once per frame and runs the name entry auto repeat.

Behavior:

- For each user: state 0 pulses the start prompt; state 12 pulses the focused name character and, when downward or upward repeat is armed, counts m_FieldB4C up and from 6 on steps the character on every call; state 4 pulses the selected note row. Asserts on a bad name widget or repeat direction. Then adds anTicks to the user's m_UserBusy, the phase of the pulse.

Parameters:

- `anTicks`: Ticks added to each user's pulse phase.

Note: Stepping a character resets m_UserBusy, so the pulse restarts on each step.

### PAKInterface_PressedStart

```c
void PAKInterface_PressedStart(s32 anUser);
```

Records that a user pressed start and queues the Controller Pak check for that user's panel.

Behavior:

- Asserts the user range, sets the start pressed byte in g_pakUpdateInfo, and sets m_Panel to 2 and m_State to 2. Does not redraw the panel.

Parameters:

- `anUser`: User index, MUST be 0 to 3.

### PAKInterface_CheckPAK

```c
void PAKInterface_CheckPAK(s32 anUser);
```

Reads the Controller Pak status of one user, loads the save when there is one, and moves the panel to the state the screen mode needs next.

Behavior:

- Status -5 or -2 gives state 1; -4, -3 or -1 gives state 3. With status 0, mode 6 takes m_Step. Otherwise a found save is loaded and takes m_Step, overridden by 24 (no free record; modes 0, and 2 while m_NameTarget is 1), 15 (mode 7, no records), 25 (mode 2, no records) or 21 (mode 5, marker mismatch). With no save: modes 0, 1 and 7 draw a new marker from 1 to 9999999 and take state 15; 5 takes 21; 4 takes m_Step; 2 and 3 take 25. Asserts on an unknown mode or status (the latter gives state 1). Ends with PAKInterface_InitPlayerMode.

Invariants:

- m_Step MUST NOT be -1 when a save loads.

Parameters:

- `anUser`: User index, MUST be 0 to 3.

Note: A failed load leaves state 2 with m_Panel 2, set by PAKInterface_LoadGame.

### PAKInterface_IsPlayerDataListEmpty

```c
s32 PAKInterface_IsPlayerDataListEmpty(s32 anUser);
```

Tells whether all four of the user's player records are unused.

Behavior:

- Asserts the user range and reads the m_User byte of each record.

Parameters:

- `anUser`: User index, MUST be 0 to 3.

Returns: 1 when every record has m_User -1, otherwise 0.

### PAKInterface_FindEmptyPlayerDataSlot

```c
s32 PAKInterface_FindEmptyPlayerDataSlot(s32 anUser);
```

Finds the first of the user's four player records that is unused.

Behavior:

- Asserts the user range and reads the m_User byte of the records in order.

Parameters:

- `anUser`: User index, MUST be 0 to 3.

Returns: Record index 0 to 3, or -1 when all are used.

### PAKInterface_InitNameManagement

```c
void PAKInterface_InitNameManagement(s32 anUser);
```

Pointer hazard: The search for an enabled row follows m_pNext with no end or null check.

Builds the four row list of the user's player records and focuses the first enabled row.

Behavior:

- Asserts the user range, clears m_QuickRecord and binds row widgets 692, 689, 686 and 690 into m_pSlotObject. A used record is attached to its row and marked 1 (selectable); in mode 1 its marker widget 687 is hidden, unless a global player already holds it, which marks it 0, disables the row and shows the marker. An unused record shows the empty text, hides the marker and is marked 2. Asserts on a missing widget.

Parameters:

- `anUser`: User index, MUST be 0 to 3. The user's m_pWidget MUST be the name list panel.

### PAKInterface_AddPlayerToMiddle

```c
s32 PAKInterface_AddPlayerToMiddle(s32 anUser, s32 anIndex);
```

Assigns one of a user's player records to the first free middle list slot.

Behavior:

- Asserts both ranges. Writes the slot's m_User and m_Record and sets its m_State to 1. Asserts when no slot is free.

Parameters:

- `anUser`: User index, MUST be 0 to 3.
- `anIndex`: Record index, MUST be 0 to 3.

Returns: 1 when assigned, 0 when no slot was free and the assert did not halt.

### PAKInterface_AddPlayerToSpecificMiddleSlot

```c
void PAKInterface_AddPlayerToSpecificMiddleSlot(s32 anUser, s32 anIndex, s32 anSlot);
```

Assigns one of a user's player records to the middle list slot the caller names.

Behavior:

- Asserts the three ranges, then overwrites the slot's m_User and m_Record and sets its m_State to 1.

Parameters:

- `anUser`: User index, MUST be 0 to 3.
- `anIndex`: Record index, MUST be 0 to 3.
- `anSlot`: Middle list slot, MUST be 0 to 3.

### PAKInterface_RemovePlayerFromMiddle

```c
s32 PAKInterface_RemovePlayerFromMiddle(s32 anUser, s32 anIndex);
```

Frees the middle list slot that holds a given player record of a user.

Behavior:

- Asserts both ranges. The first matching slot gets m_User -1 and m_State 2; m_Record keeps its value.

Parameters:

- `anUser`: User index, MUST be 0 to 3.
- `anIndex`: Record index, MUST be 0 to 3.

Returns: 1 when a slot was freed, otherwise 0.

### PAKInterface_GetPlayerInMiddleSlot

```c
s32 PAKInterface_GetPlayerInMiddleSlot(s32 anUser, s32 anIndex);
```

Finds the middle list slot that holds a given player record of a user.

Behavior:

- Asserts both ranges and searches the four slots. Writes nothing.

Parameters:

- `anUser`: User index, MUST be 0 to 3.
- `anIndex`: Record index, MUST be 0 to 3.

Returns: Slot index 0 to 3, or -1 when none holds it.

### PAKInterface_FindEmptyMiddleSlot

```c
s32 PAKInterface_FindEmptyMiddleSlot(void);
```

Finds the first middle list slot that has no owner.

Behavior:

- Reads the m_User of the four slots in order.

Returns: Slot index 0 to 3, or -1 when all are owned.

### PAKInterface_IsMiddleListEmpty

```c
s32 PAKInterface_IsMiddleListEmpty(void);
```

Tells whether no middle list slot has an owner.

Behavior:

- Reads the m_User of the four slots.

Returns: 1 when every slot has m_User -1, otherwise 0.

### PAKInterface_RefreshMiddleNamesForPlayerName

```c
void PAKInterface_RefreshMiddleNamesForPlayerName(s32 anUser);
```

Points the four player choice widgets at the player each one shows.

Behavior:

- Enables widgets 649, 651, 653 and 655. The one that anUser has focused shows the user's record at m_QuickRecord; each other one shows the global player of the same index, or nothing when that player has no owner. Asserts on a missing widget or item or a wrong widget type.

Parameters:

- `anUser`: User whose focused widget previews the chosen record, or -1 for none.

### PAKInterface_RefreshMiddleNamesForCopy

```c
void PAKInterface_RefreshMiddleNamesForCopy(s32 anUser);
```

Enables the controller choice widgets of connected controllers and disables the rest for the copy screen.

Behavior:

- For widgets 663, 665, 667 and 669: a connected controller only enables its widget. A disconnected one disables it and sets its player to the record at m_QuickRecord of anUser when anUser has it focused, otherwise to none. Asserts on a missing widget, and for disconnected ones on a bad type or item.

Parameters:

- `anUser`: User whose focus is tested, or -1 for none.

### PAKInterface_InitPakManagement

```c
void PAKInterface_InitPakManagement(s32 anUser);
```

Pointer hazard: Note names go through a 16 byte buffer; the unnamed text is copied into it without a length check.

Reads the Controller Pak notes into the management list, shows the free pages and the pages a save needs, and selects the first row.

Behavior:

- Asserts the user range. Fills m_Notes from notes 0 to 15 (unused notes get the empty text, Japanese names the unnamed text), writes labels 726 and 725, binds rows 729 to 731 and scrolls to row 0. When a note or free page query fails it instead sets state 1 and calls PAKInterface_InitPlayerMode.

Parameters:

- `anUser`: User index, MUST be 0 to 3. The user's m_pWidget MUST be the management panel.

Note: A failed note query also fills that row with the empty text and ends the loop.

### PAKInterface_ScrollManagementList

```c
void PAKInterface_ScrollManagementList(s32 anUser, s32 anDirection);
```

Pointer hazard: Label 724 is not checked for null. A cursor of -1 MUST be scrolled down first, or the size is read before the note array.

Moves the note list cursor one row and redraws the three visible rows and the size label.

Behavior:

- Asserts the user range. Changes m_ListCursor within 0 to 15 and m_ListTop within 0 to 13, sets the three row alphas to 255, points them at the note lines from m_ListTop, and points label 724 at the size of the selected note.

Parameters:

- `anUser`: User index, MUST be 0 to 3.
- `anDirection`: 1 moves down; any other value moves up.

### PAKInterface_CheckForRoomOnPak

```c
s32 PAKInterface_CheckForRoomOnPak(s32 anUser, s32 *apResult);
```

Tells whether the user's Controller Pak has a free note and enough free pages for a save.

Behavior:

- Asserts the user range, clears the result, queries free pages and free notes and compares the pages with those one save block takes.

Parameters:

- `anUser`: User index, MUST be 0 to 3.
- `apResult`: Receives 1 when there is room, otherwise 0.

Returns: 0 on success, otherwise the error code of the failed pak query.

### PAKInterface_CalcSaveGameSize

```c
s32 PAKInterface_CalcSaveGameSize(void);
```

Gives the byte size of the Controller Pak save block.

Behavior:

- Returns a constant and has no side effects.

Returns: 1608: four 400 byte records, the marker and the checksum.

### PAKInterface_PrepareSaveBlockForSave

```c
void PAKInterface_PrepareSaveBlockForSave(s32 anUser);
```

Builds the save block for one user's four player records.

Behavior:

- Asserts the user range, copies the 1600 bytes of records into m_SaveBlock and writes the user's marker and the checksum (seed 7).

Parameters:

- `anUser`: User index, MUST be 0 to 3.

Note: The checksum covers the records only, not the marker.

### PAKInterface_PrepareDataAfterLoad

```c
void PAKInterface_PrepareDataAfterLoad(s32 anUser);
```

Unpacks the loaded save block into one user's player records.

Behavior:

- Asserts the user range, copies 1600 bytes from m_SaveBlock into the user's records and takes the block's marker.

Parameters:

- `anUser`: User index, MUST be 0 to 3. m_SaveBlock MUST hold a validated block.

### PAKInterface_CopyMiddlePlayersToGlobal

```c
void PAKInterface_CopyMiddlePlayersToGlobal(void);
```

Pointer hazard: m_Record of an owned slot is used as an index without a range check.

Copies the record of every owned middle list slot into the global player of the same index.

Behavior:

- For each owned slot copies 400 bytes into g_pakGlobalPlayers and sets m_Slot to the record index. For each slot with no owner only sets the global m_User to -1.

Note: The global m_User of an owned slot is whatever the record holds.

### PAKInterface_CopySpecificMiddlePlayerToGlobal

```c
void PAKInterface_CopySpecificMiddlePlayerToGlobal(s32 anSlot);
```

Copies the record of one middle list slot into the global player of the same index.

Behavior:

- For an owned slot copies 400 bytes into g_pakGlobalPlayers and sets m_Slot to the record index and m_User to the owner. Otherwise only sets the global m_User to -1.

Parameters:

- `anSlot`: Middle list slot, MUST be 0 to 3; not checked.

### PAKInterface_SaveGame

```c
s32 PAKInterface_SaveGame(s32 anUser);
```

Writes the user's player records to a Controller Pak note, replacing an existing note of the game.

Behavior:

- Asserts the user range. Deletes the existing note, or checks for room when there is none; then finds a free extension, builds the save block and writes the note. On any failure sets m_Panel and m_State to 2 and calls PAKInterface_InitPlayerMode.

Parameters:

- `anUser`: User index, MUST be 0 to 3.

Returns: 1 when the note was written, otherwise 0.

Note: The old note is deleted before the new one is written, so a failed write leaves no save.

### PAKInterface_LoadGame

```c
s32 PAKInterface_LoadGame(s32 anUser, s32 anNote);
```

Reads a save note into the save block and unpacks it into the user's records when its checksum holds.

Behavior:

- Asserts the user range and reads 1608 bytes. A read error or checksum mismatch deletes the note and sets m_Panel and m_State to 2.

Parameters:

- `anUser`: User index, MUST be 0 to 3.
- `anNote`: Controller Pak note number to read.

Returns: 1 when loaded, otherwise 0.

Note: Any read error deletes the note, not only a bad checksum.

### PAKInterface_GetNActive

```c
s32 PAKInterface_GetNActive(void);
```

Counts the player slots in play.

Behavior:

- Reads g_playerSlotTable.

Returns: Number of slots, 0 to 4, not in the empty, staged or released state.

### PAKInterface_GetNPlayerInfoActive

```c
s32 PAKInterface_GetNPlayerInfoActive(void);
```

Counts the player slots that hold player information.

Behavior:

- Reads g_playerSlotTable.

Returns: Number of slots, 0 to 4, neither empty nor released.

### PAKInterface_GetNPlayersJoined

```c
s32 PAKInterface_GetNPlayersJoined(void);
```

Counts the player slots that are not empty.

Behavior:

- Reads g_playerSlotTable.

Returns: Number of slots, 0 to 4, in any state except empty.

### PAKInterface_GetNextPlayerToChooseName

```c
s32 PAKInterface_GetNextPlayerToChooseName(void);
```

Picks the next staged player slot, only while no other slot is in play.

Behavior:

- Reads g_playerSlotTable.

Returns: -1 when any slot is in a state other than empty, released or staged, or none is staged; otherwise the first staged slot index.

### PAKInterface_ReorderGlobalPlayersToSelected

```c
void PAKInterface_ReorderGlobalPlayersToSelected(void);
```

Pointer hazard: m_SelectedRecord is used as an index and checked only for being negative.

Reorders the global players so that each user's chosen player sits at the user's own index.

Behavior:

- Copies the globals into m_SaveBlock (overwriting it), reinitialises the four globals, copies the player at each user's m_SelectedRecord to that user's index, then puts the remaining owned players into globals with no owner.

### PAKInterface_InitPlayerInfo

```c
void PAKInterface_InitPlayerInfo(s32 anSlot);
```

Asserts that a player slot number is in range; initialises nothing.

Behavior:

- Calls AssertFailed, and halts if it returns nonzero, for a number outside 0 to 3.

Parameters:

- `anSlot`: Slot number, MUST be 0 to 3.

### PAKInterface_ExitScreen

```c
void PAKInterface_ExitScreen(s32 anTarget);
```

Starts leaving the pak screen toward a target screen.

Behavior:

- Calls TSMOS_InputDisable and sets m_ExitPhase 5, m_ExitStep 4 and m_ExitTarget. A target of -2 is replaced by the frontend mode: modes 0, 1 and 3 give 7, mode 2 gives 9, mode 4 gives 10; other modes assert.

Parameters:

- `anTarget`: Target screen, or -2 to choose by frontend mode.

### PAKInterface_AddQuickPlayerToGlobal

```c
s32 PAKInterface_AddQuickPlayerToGlobal(s32 anUser);
```

Copies the record the user has selected into a free global player slot.

Behavior:

- Asserts the user range. When the record at m_QuickRecord is selectable and a global slot is free: initialises the slot, copies 400 bytes, sets its m_User, clears the user's m_Mode and refreshes the middle list.

Parameters:

- `anUser`: User index, MUST be 0 to 3.

Returns: 1 when added, otherwise 0.

### PAKInterface_RemoveQuickPlayerFromGlobal

```c
void PAKInterface_RemoveQuickPlayerFromGlobal(s32 anSlot);
```

Removes the player of a filled middle list slot from the global players.

Behavior:

- Asserts the range. When the slot's m_State is 1, reinitialises the global player, sets the slot's m_State to 2 and refreshes the middle list. The slot's m_User keeps its value.

Parameters:

- `anSlot`: Slot index, MUST be 0 to 3.

### PAKInterface_GetGlobalPlayerByMarker

```c
s32 PAKInterface_GetGlobalPlayerByMarker(s32 anMarker, s32 anSlot);
```

Finds the global player loaded from a given record of a given pak.

Behavior:

- Asserts the record range and searches the four global players for equal m_Slot and m_Marker. The owner is not tested.

Parameters:

- `anMarker`: Pak marker to match.
- `anSlot`: Record index within the pak, MUST be 0 to 3.

Returns: Global player index 0 to 3, or -1 when none matches.

### PAKInterface_ValidatePAKAgainstGlobal

```c
s32 PAKInterface_ValidatePAKAgainstGlobal(s32 anUser);
```

Checks that the user's global players came from the pak with the user's marker.

Behavior:

- Asserts the user range and tests every global player with m_Quick 0 that the user owns.

Parameters:

- `anUser`: User index, MUST be 0 to 3.

Returns: 0 when one of them has a different marker, otherwise 1.

### PAKInterface_UpdatePAK

```c
void PAKInterface_UpdatePAK(s32 anUser);
```

Pointer hazard: m_Slot is used as a record index without a range check.

Copies the user's live global players back into the user's records before a save.

Behavior:

- Asserts the user range. For each global player with m_Quick 0, owned by the user, active and not pending in g_pakUpdateInfo, copies 400 bytes to the record given by its m_Slot.

Parameters:

- `anUser`: User index, MUST be 0 to 3.

### PAKInterface_InitUpdateInfo

```c
void PAKInterface_InitUpdateInfo(s32 anUser);
```

Lists on the user's panel the global players that the update can save.

Behavior:

- Asserts the user range. For each global player with m_Quick 0, owned by the user, active and not pending, adds a list item (ids 696, 739, 740, 741 in turn) to m_pWidget and points it at the player.

Parameters:

- `anUser`: User index, MUST be 0 to 3.

### PAKInterface_ResetControlBackToCopyPlayer

```c
void PAKInterface_ResetControlBackToCopyPlayer(s32 anUser);
```

Pointer hazard: The m_User of slot 0 is used as a user index without testing for -1.

Hands control back to the user who owns middle list slot 0 after a profile copy.

Behavior:

- Releases that user's control ownership, sets anUser to state 17 with m_NameTarget 0, queues a pak check for the slot owner (state 2, step 13, m_Mode 3), initialises the owner's panel and refreshes the controller widgets. Does not redraw anUser's panel.

Parameters:

- `anUser`: User who was the copy destination.

### PAKInterface_IncPlayerNameCharacter

```c
void PAKInterface_IncPlayerNameCharacter(s32 anUser);
```

Steps the character under the name cursor up by one.

Behavior:

- Resets the user's m_UserBusy and asserts that the user has a focused widget. An empty character is first treated as "A", so it becomes "B". Characters run from space (32) to "Z" (90) and wrap.

Parameters:

- `anUser`: User index, MUST be 0 to 3; not checked.

### PAKInterface_DecPlayerNameCharacter

```c
void PAKInterface_DecPlayerNameCharacter(s32 anUser);
```

Steps the character under the name cursor down by one.

Behavior:

- Resets the user's m_UserBusy and asserts that the user has a focused widget. An empty character is first treated as "A", so it becomes "@". Below space (32) it wraps to "Z" (90).

Parameters:

- `anUser`: User index, MUST be 0 to 3; not checked.

### PAKInterface_OnCreate

```c
s32 PAKInterface_OnCreate(s32 screenHandle, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

Pointer hazard: Widgets found by id are not checked for null.

Creates the pak interface screen: allocates its state, binds the widgets, resets all user and slot data and starts each panel for the current screen mode.

Behavior:

- Asserts that no screen exists, allocates 13428 bytes into g_pakInterfaceScreen, makes four user lists, parks both bars off screen, makes the flicker, shows the title widget of the mode (mode 1 also drops quick global players and fills the slots from the rest) and calls SetMemoryCardActive for each user. Modes 5, 6 and 7 then queue pak checks or wait states. Sets video mode 0, calls TSMOS_InputDisable, clears the menu model flag and plays sound 3704. Asserts on an unknown mode or a failed allocation.

Parameters:

- `screenHandle`: Root widget of the screen's display list.
- `unusedEventId`: Not read.
- `playerEntryId`: Not read.
- `selectionPressed`: Not read.

Returns: Always 0.

### PAKInterface_OnRender

```c
s32 PAKInterface_OnRender(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

Runs the per draw work of the screen: delayed pak checks and the closing wipe.

Behavior:

- Acts only when playerEntryId is 1. With m_ExitPhase 3, counts down each positive m_Panel; at 0 it sets -1, disables input, updates and checks that pak, and reactivates the controller state. While the wipe state is 1, draws and advances it; when it reaches 2 in mode 5, acknowledges the message and continues the tally screen of the frontend mode (asserts on an unknown one).

Parameters:

- `unusedWidget`: Not read.
- `unusedEventId`: Not read.
- `playerEntryId`: Third event argument; only 1 acts.
- `selectionPressed`: Not read.

Returns: Always 0.

### PAKInterface_OnAccept

```c
s32 PAKInterface_OnAccept(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

Pointer hazard: The range assert accepts user 4, one past the four user records.

Handles accept for the active user according to panel state, focused control and screen mode: changes panel, saves, deletes, repairs, copies or confirms names and players.

Behavior:

- Calls SM_AcknowledgeMsg and asserts the user range. Most controls set the next m_State and call PAKInterface_InitPlayerMode. Besides that: state 12 stores the typed name, trimmed of trailing spaces, in a free record; 16 and 9 finish a new or copied record and save; 8 deletes a pak note; 7 erases a record and saves; 6 updates and saves; 28 repairs the pak; 13 chooses a record and 22 a player slot (controls 648 to 651 give slots 0 to 3, 652 exits); 27 chooses a destination user (662 to 665 give 0 to 3, 666 exits); 26 control 678 makes a quick player. Some paths exit to screen 3 or 9. Asserts on an unexpected mode or control.

Parameters:

- `unusedWidget`: Not read.
- `unusedEventId`: Not read.
- `playerEntryId`: Low 16 bits: user index, MUST be 0 to 3.
- `selectionPressed`: Not read.

Returns: Always 0.

Note: State 22 focuses controls 649, 651, 653 and 655, but the switch maps 648 to 651; any other control, including 653 to 655, selects slot 0. State 27 likewise maps 662 to 665 while its focus is set to 663, 665, 667 or 669.
Note: State 26 control 677 changes user 0's fields but reinitialises the active user's panel.

### PAKInterface_OnInitialUpdate

```c
s32 PAKInterface_OnInitialUpdate(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

Handles the screen's first update, which needs no work.

Behavior:

- No side effects.

Parameters:

- `unusedWidget`: Not read.
- `unusedEventId`: Not read.
- `playerEntryId`: Not read.
- `selectionPressed`: Not read.

Returns: Always 0.

### PAKInterface_OnDestroy

```c
s32 PAKInterface_OnDestroy(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

Frees the pak interface screen and restores normal frontend control.

Behavior:

- Frees g_pakInterfaceScreen and clears it, activates the controller state and sets the menu model flag to 1.

Parameters:

- `unusedWidget`: Not read.
- `unusedEventId`: Not read.
- `playerEntryId`: Not read.
- `selectionPressed`: Not read.

Returns: Always 0.

### PAKInterface_OnButtonUp

```c
s32 PAKInterface_OnButtonUp(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

Original bug: The repeat path is a bare return in a function that returns a value, so the result is undefined there.

Pointer hazard: The range assert accepts user 4, one past the four user records.

Stops the name entry auto repeat when control 4 or 5 sends a button event.

Behavior:

- Asserts the user range. In state 12, with input source 3 and control 4 or 5, clears m_FieldB4C and sets the repeat direction to none.

Parameters:

- `unusedWidget`: Not read.
- `unusedEventId`: Not read.
- `playerEntryId`: Low 16 bits: user index, MUST be 0 to 3. High 16 bits: input source, only 3 acts.
- `selectionPressed`: Control code; 4 and 5 act.

Returns: 0, except on the path that stops the repeat, which returns no value.

### PAKInterface_OnRight

```c
s32 PAKInterface_OnRight(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

Pointer hazard: The range assert accepts user 4, one past the four user records.

Moves the name entry cursor one character right.

Behavior:

- Asserts the user range. In state 12 stops auto repeat on any event; on a new press advances m_NameCursor up to 6, fills an empty character with "A", sets the focused widget's alpha to 255 and plays sound 3700.

Parameters:

- `unusedWidget`: Not read.
- `unusedEventId`: Not read.
- `playerEntryId`: Low 16 bits: user index, MUST be 0 to 3.
- `selectionPressed`: 1 for a new press.

Returns: Always 0.

### PAKInterface_OnLeft

```c
s32 PAKInterface_OnLeft(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

Pointer hazard: The range assert accepts user 4, one past the four user records.

Moves the name entry cursor one character left.

Behavior:

- Asserts the user range. In state 12, on a new press only: stops auto repeat, moves m_NameCursor down to no less than 0, fills an empty character with "A", sets the focused widget's alpha to 255 and plays sound 3700.

Parameters:

- `unusedWidget`: Not read.
- `unusedEventId`: Not read.
- `playerEntryId`: Low 16 bits: user index, MUST be 0 to 3.
- `selectionPressed`: 1 for a new press.

Returns: Always 0.

### PAKInterface_OnCancel

```c
s32 PAKInterface_OnCancel(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

Pointer hazard: The range assert accepts user 4, one past the four user records.

Handles cancel for one user: leaves the screen, blanks a name character, or returns from a player or controller choice.

Behavior:

- Acknowledges the message. Mode 7 exits to screen 3. State 0 exits to screen 27 when no player has joined. State 12 sets the current name character to a space. States 22 and 27 refresh the choice widgets, set state 13 and initialise the panel. Other states do nothing. Asserts the user range.

Parameters:

- `unusedWidget`: Not read.
- `unusedEventId`: Not read.
- `playerEntryId`: Low 16 bits: user index, MUST be 0 to 3.
- `selectionPressed`: Not read.

Returns: Always 0.

### PAKInterfaceProc

```c
s32 PAKInterfaceProc(struct Widget *a, s32 b, s32 c, s32 d, s32 e);
```

Dispatches a widget event to the first pak interface handler that matches it.

Behavior:

- Scans g_pakInterfaceHandlers up to the entry with a null function, calls the first whose message equals b and whose control equals the widget's id or the wildcard 30000, and returns its result. Side effects are those of the handler.

Parameters:

- `a`: Widget that received the event; passed to the handler.
- `b`: Event id to match; passed to the handler.
- `c`: Third handler argument.
- `d`: Fourth handler argument.
- `e`: Fifth handler argument.

Returns: The handler's result, or 0 when none matches.

### PAKInterface_SetInitialScreenMode

```c
void PAKInterface_SetInitialScreenMode(s32 mode);
```

Sets the mode in which the pak interface screen opens next.

Behavior:

- Asserts a mode outside 0 to 7, then writes g_pakInterfaceScreenMode.

Parameters:

- `mode`: Screen mode, MUST be 0 to 7.

---

## Related

- Uses: [menu_screen_elements](../../../Include/Common/menu_screen_elements.md), [pakinterfacescreen](Screens/pakinterfacescreen.md), [scenariosetupscreen](Screens/scenariosetupscreen.md)
- Used By: none
- Related Blobs: none
