<!-- cakeunbake:generated, do not edit by hand -->

[Prev](match_reason.md) | [Up](../../../../Home.md) | [Next](scenariosetupscreen.md)

# pakinterfacescreen

Source: `Include/Ui/Tsmos/Screens/pakinterfacescreen.h`, `Source/Ui/Tsmos/Screens/pakinterfacescreen.c`

## Data

### struct PAKNameChar

```c
struct PAKNameChar
```

One character slot of a player name.

Behavior:

- Holds a typed letter and its display attribute, which the name entry controls step through.

### struct PAKGlobalPlayer

```c
struct PAKGlobalPlayer
```

A global player record of 400 bytes.

Behavior:

- Stands for one joined player and is copied between the pak middle list and the live player slots by the pak screen.

### struct PAKUserWidget

```c
struct PAKUserWidget
```

A widget of one user's list.

Behavior:

- Links a display node to the list item it draws, so panels can change its alpha and neighbours.

### struct PAKNoteRow

```c
struct PAKNoteRow
```

One row of the Controller Pak note list.

Behavior:

- Holds the text of a pak note line with its name and page count, which the management list shows.

### struct PAKNameWidget

```c
struct PAKNameWidget
```

A name entry character widget.

Behavior:

- Chains the labels that show a typed name, so name entry can change one letter at a time.

### struct PAKLabel

```c
struct PAKLabel
```

A list row label.

Behavior:

- Exposes the alpha and text of a row so the pak screen can pulse it and set its words.

### struct PAKInterfacePlayer

```c
struct PAKInterfacePlayer
```

The pak screen state of one user.

Behavior:

- Tracks which panel state a user is in, along with that user's widgets, selection and pak marker, and drives what the panel shows.

### struct PAKSlotState

```c
struct PAKSlotState
```

One player slot of the pak screen.

Behavior:

- Records which user list and middle record supply the slot's player, or none.

### struct PAKSaveBlock

```c
struct PAKSaveBlock
```

The save block written to a Controller Pak.

Behavior:

- Packs the four player records of a user with a marker and checksum, which a load accepts only when the checksum holds.

### struct PAKStepWord

```c
struct PAKStepWord
```

A word that is also readable as a halfword.

Behavior:

- Lets a packed event value be read whole or by its low half, as the name entry handlers do.

### struct PAKInterfaceScreen

```c
struct PAKInterfaceScreen
```

The whole pak interface screen.

Behavior:

- Owns the per user states, slots, lists and exit target of the screen from its creation until it is destroyed.

### struct PAKUpdateInfo

```c
struct PAKUpdateInfo
```

The update flags of a list entry.

Behavior:

- Exposes the active, pending and start pressed flags that the pak update code tests for each entry.

### struct PAKListItem

```c
struct PAKListItem
```

A list widget row that stands for a player.

Behavior:

- Joins the row widget to the global player it shows, so selecting the row selects that player.

### struct PAKPlayerSetup

```c
struct PAKPlayerSetup
```

The setup bytes of a player being created.

Behavior:

- Holds the settings a new player starts with, and a quick play name entry copies part of them into its record.

### struct EngineApp

```c
struct EngineApp
```

Engine application globals the pak screen reads.

Behavior:

- Gives access to the frontend mode, player setup and language fields that decide how the pak screen behaves.

### struct PAKListTextItem

```c
struct PAKListTextItem
```

A list widget row that carries text.

Behavior:

- Joins the row widget to a text string, which the management list shows in place of a player.

### struct PAKDialogMessage

```c
struct PAKDialogMessage
```

A dialog message of the pak screen.

Behavior:

- Carries the control that triggered a dialog event, which the handler table matches against.

### struct PAKDialogHandler

```c
struct PAKDialogHandler
```

One row of the pak dialog handler table.

Behavior:

- Pairs a message control with the function that handles it, so the dispatcher can find the right handler.

### struct PakPanelPulseConstants

```c
struct PakPanelPulseConstants
```

No docblock yet.

### struct BoundStorage

```c
struct BoundStorage
```

No docblock yet.

### struct EquipmentChoiceRecord

```c
struct EquipmentChoiceRecord
```

No docblock yet.

### struct EquipmentAndResultsMenuRecords

```c
struct EquipmentAndResultsMenuRecords
```

No docblock yet.

### struct SnFileName47Record

```c
struct SnFileName47Record
```

No docblock yet.

### struct SnFileName42Record

```c
struct SnFileName42Record
```

No docblock yet.

### struct SnFileName22Record

```c
struct SnFileName22Record
```

No docblock yet.

### struct SnFileName46Record

```c
struct SnFileName46Record
```

No docblock yet.

### struct SnFileName45Record

```c
struct SnFileName45Record
```

No docblock yet.

### struct SnFileName43Record

```c
struct SnFileName43Record
```

No docblock yet.

### struct SnFileName52Record

```c
struct SnFileName52Record
```

No docblock yet.

### struct SnFileName39Record

```c
struct SnFileName39Record
```

No docblock yet.

### struct SnFileName41Record

```c
struct SnFileName41Record
```

No docblock yet.

### struct SnFileName51Record

```c
struct SnFileName51Record
```

No docblock yet.

### struct SnFileName44Record

```c
struct SnFileName44Record
```

No docblock yet.

### struct SnFileName50Record

```c
struct SnFileName50Record
```

No docblock yet.

### struct SnFileName40Record

```c
struct SnFileName40Record
```

No docblock yet.

### struct SnFileName34Record

```c
struct SnFileName34Record
```

No docblock yet.

### struct SnFileName48Record

```c
struct SnFileName48Record
```

No docblock yet.

### struct SnFileName29Record

```c
struct SnFileName29Record
```

No docblock yet.

### struct SnFileName24Record

```c
struct SnFileName24Record
```

No docblock yet.

### struct SnFileName38Record

```c
struct SnFileName38Record
```

No docblock yet.

### struct SnFileName54Record

```c
struct SnFileName54Record
```

No docblock yet.

### struct SnFileName36Record

```c
struct SnFileName36Record
```

No docblock yet.

### struct SnFileName23Record

```c
struct SnFileName23Record
```

No docblock yet.

### struct SnFileName65Record

```c
struct SnFileName65Record
```

No docblock yet.

### struct SnFileName21Record

```c
struct SnFileName21Record
```

No docblock yet.

### struct SnFileName28Record

```c
struct SnFileName28Record
```

No docblock yet.

### struct SnFileName30Record

```c
struct SnFileName30Record
```

No docblock yet.

### struct SnFileName25Record

```c
struct SnFileName25Record
```

No docblock yet.

### struct SnFileName26Record

```c
struct SnFileName26Record
```

No docblock yet.

### struct SnSectionSwitchRecord

```c
struct SnSectionSwitchRecord
```

No docblock yet.

### struct SnCodeBlock4Record

```c
struct SnCodeBlock4Record
```

No docblock yet.

### struct SnCodeBlock130Record

```c
struct SnCodeBlock130Record
```

No docblock yet.

### struct SnCodeSizeRecord

```c
struct SnCodeSizeRecord
```

No docblock yet.

### struct SnObjectRecords

```c
struct SnObjectRecords
```

No docblock yet.

## Functions

### PAKInterface_MoveNameCursorBackward

```c
s32 PAKInterface_MoveNameCursorBackward(s32 element, s32 eventId, s32 playerEntryId, s32 selectionPressed);
```

Cursor-back handler for name entry: moves one player's name cursor back one character.

Behavior:

- Acts only when the panel is in state 12 (name entry) and selectionPressed is 1. Sets namePhase to 2 (no auto-repeat) and nameTimer to 0, decrements nameCursor if it is above 0, writes 'A' into the character under the cursor when it is 0, sets the alpha of the player's focused widget to 0xFF and plays sound 3700. It does not mark the event handled.

Parameters:

- `element`: Not read.
- `eventId`: Not read.
- `playerEntryId`: Player index (0 to 3) in the low 16 bits; the high bits are ignored.
- `selectionPressed`: The cursor moves only when this is 1.

Returns: Always 0.

### PAKInterface_HandleNextPanelSelection

```c
s32 PAKInterface_HandleNextPanelSelection(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed, s32 fifth);
```

Forward-step handler of the panels: moves the focus to the next entry, steps the name character down or moves down the note list, depending on the panel state.

Behavior:

- State 12: a fifth value below the control repeat limit stops auto-repeat (nameTimer 0, namePhase 2); on a press it steps the character back, starts downward repeat (namePhase 0) and plays sound 3713. State 4: on a press it moves the note cursor forward, resets the animation clock and plays sound 3700. State 13 with sub 6: on a press it focuses the next widget without flag 0x100 and plays sound 3700. States 22 and 27: on a press it focuses the next such widget and relabels the rows; the event is marked handled even without a press. Every press that acts marks the event handled.

Parameters:

- `unusedWidget`: Not read.
- `unusedEventId`: Not read.
- `playerEntryId`: Player index (0 to 3) in the low 16 bits.
- `selectionPressed`: 1 when the control was pressed.
- `fifth`: Signed control value; only its magnitude is compared with Smos_GetControlRepeatLimit, and only in state 12.

Returns: Always 0.

### PAKInterface_HandlePakMenuConfirm

```c
s32 PAKInterface_HandlePakMenuConfirm(s32 element, s32 eventId, s32 packedPlayerEvent, s32 pressState, s32 fifth);
```

Backward-step handler of the panels: moves the focus to the previous entry, steps the name character up or moves up the note list, depending on the panel state.

Behavior:

- State 12: a fifth value below the control repeat limit stops auto-repeat; on a press it sets namePhase to 1 (upward repeat), steps the character forward and plays sound 3713. State 4: on a press it moves the note cursor back, resets the animation clock and plays sound 3700. State 13 with sub 6: on a press it focuses the previous widget without flag 0x100 and plays sound 3700. States 22 and 27: on a press it focuses the previous such widget and relabels the rows; the event is marked handled even without a press.

Parameters:

- `element`: Not read.
- `eventId`: Not read.
- `packedPlayerEvent`: Player index (0 to 3) in the low 16 bits.
- `pressState`: 1 when the control was pressed.
- `fifth`: Signed control value; only its magnitude is compared with Smos_GetControlRepeatLimit, and only in state 12.

Returns: Always 0.

### PAKInterface_HandlePlayerPanelBack

```c
s32 PAKInterface_HandlePlayerPanelBack(void *element, void *eventId, u16 player);
```

Cancel handler of the screen: leaves the screen or backs one player's panel out of its current step.

Behavior:

- Marks the event handled. In screen phase 7 it starts the exit to screen 3. Otherwise by panel state: 0 starts the exit to screen 27 only when no panel has a nonzero state; 12 writes a space into the character under the name cursor; 22 and 27 clear the row highlight labels, return the panel to state 13 and redraw it. Other states do nothing more.

Parameters:

- `element`: Not read.
- `eventId`: Not read.
- `player`: Player index, 0 to 3; it is not range checked.

Returns: Always 0.

### PAKInterface_ActivatePlayerPanelAction

```c
s32 PAKInterface_ActivatePlayerPanelAction(s32 element, s32 eventId, s32 playerEntryId);
```

Pointer hazard: In state 12 the typed name is read by following the name widgets while they carry flag 0x10; the copy into the 8 byte profile name is bounded only by that list.

Confirm handler of the screen: acts on the widget focused in one player's panel and moves that panel to its next state.

Behavior:

- Marks the event handled, reads the focused widget id (ids differ per version) and switches on the panel state: name entry and confirmation, note deletion, profile creation, deletion, copy and selection, controller assignment and Controller Pak repair. Depending on the choice it saves or deletes Controller Pak notes, repairs a pak, resets or loads local profiles, copies profile records between panels, changes profile links, redraws panels, or starts the exit to screen 3 or 9.

Parameters:

- `element`: Not read.
- `eventId`: Not read.
- `playerEntryId`: Player index (0 to 3) in the low 16 bits.

Returns: Always 0.

Note: In state 26 the retry choice reconfigures panel 0 but redraws the panel of the confirming player.

### PAKInterface_RefreshPlayerPanel

```c
void PAKInterface_RefreshPlayerPanel(s32 playerIndex);
```

Pointer hazard: State 22 scans the four links for a nonzero state without a bound; at least one link MUST have one.
Pointer hazard: State 0 copies the expanded prompt into the 20 byte nameText buffer with no length check.

Shows the panel widget that matches a player's panel state and fills in its labels.

Behavior:

- Hides the previous panel and focused widget and shows the setup label. State 0 builds the idle prompt with the phase's text in place of the mode token. State 4 loads the note list, 12 resets the typed name to "A", and 13, 22, 27 and 6 fill their rows. States 14 and 17 lock the player's focus and, once no panel is pending, start the leaving transition (phase 5) or screen exit 29 (phase 6, also adjusting the dialog controller port) or 27. Finally sets the panel widget's alpha to 150.

Parameters:

- `playerIndex`: Player index, 0 to 3.

Note: States without a case of their own keep the previous panel widget, which was just hidden, and only set its alpha.

### PAKInterface_UpdatePlayerPanelAnimations

```c
void PAKInterface_UpdatePlayerPanelAnimations(s32 phaseStep);
```

Advances the per-frame animation of all four player panels.

Behavior:

- State 0 pulses the idle labels. State 12 pulses the focused character and, while namePhase is 0 or 1, counts nameTimer up and steps the character down or up on every update once the count reaches 6. State 4 pulses the selected note label. Then adds phaseStep to every player's animation clock (selected[player]), whatever its state.

Parameters:

- `phaseStep`: Amount added to each clock; the caller passes the value of its update event.

### PAKInterface_ResolvePlayerPakState

```c
void PAKInterface_ResolvePlayerPakState(s32 player);
```

Chooses a player's next panel state from the Controller Pak status, the game's saved note and the screen phase, then redraws the panel.

Behavior:

- Pak status -4, -3 or -1 gives state 3; other nonzero statuses give state 1. With a good pak, phase 6 takes the queued next state. Otherwise the game's note is searched: if it loads, the next state is taken and may be overridden (24 when records are full, 15 or 25 when empty, 21 when owned ids differ). If there is no note, phases 0, 1 and 7 draw a new random profile id (1 to 9999999) and give state 15; 5 gives 21, 4 the next state, 2 and 3 give 25.

Parameters:

- `player`: Player index and controller port, 0 to 3.

Note: When the note exists but cannot be read, the panel is left in state 2 and the note is deleted by PAKInterface_ReadRecordsNote.

### PAKInterface_LoadNoteList

```c
void PAKInterface_LoadNoteList(s32 player);
```

Fills a player's list of the 16 Controller Pak notes and the page counts, then selects the first note.

Behavior:

- Writes name, size and numbered label of each note into the panel; a name containing '~' is replaced by the default note name and an empty slot gets the empty text and size 0. Formats the free pages and the pages the game's note needs into two menu items, stores the three row label widgets and scrolls to note 0. If any read fails, sets the panel to state 1 and redraws it instead.

Parameters:

- `player`: Player index and controller port, 0 to 3; its panel widget MUST be the note list panel.

### PAKInterface_BeginScreenExit

```c
void PAKInterface_BeginScreenExit(s32 focusEntry);
```

Starts closing the screen and records which screen to switch to afterwards.

Behavior:

- Deactivates the controller state and sets ready to 5, timer to 4 and focus to focusEntry. A focusEntry of -2 is replaced according to the game's controller mode: modes 0, 2 and 3 give 7, mode 1 gives 9, mode 4 gives 10; any other mode leaves -2.

Parameters:

- `focusEntry`: Screen index later passed to SmXlate_SwitchScreen, or -2 to choose by controller mode.

### PAKInterface_ReturnWithoutAction

```c
void PAKInterface_ReturnWithoutAction(void);
```

Empty function.

Behavior:

- Does nothing.

Note: No C code calls it or takes its address.

### Items_SelectOptionRowLabel

```c
s32 Items_SelectOptionRowLabel(TextBoundsText *row);
```

Points an option row at the enabled or disabled text that matches its option flag.

Behavior:

- Row values 2 to 8 use flags 0 to 6 and value 9 uses flag 8 of g_pakScreenOptionRowEnabledFlags, with text rows 0 to 7 of g_europeanMenuToggleRowTexts. Any other value is treated as 2. Writes row->text.

Parameters:

- `row`: Option row; value selects the option and text is overwritten.

Returns: Always 0.

### Bound_ReadBoundValue

```c
f32 Bound_ReadBoundValue(MenuBuildEntry *item);
```

Reads the number a menu item is bound to, as a float.

Behavior:

- Calls the binding's storage accessor and reads the result as the binding's type: 0 float, 3 s8, 4 s16, 1, 2 and 5 s32, 6 u8, 7 u16, 8 u32.

Parameters:

- `item`: Menu entry with a binding; the accessor MUST return storage of the declared type.

Returns: The stored value converted to float, or 0.0 for any other type.

### Bound_WriteBoundValue

```c
void Bound_WriteBoundValue(MenuBuildEntry *item,float value);
```

Stores a number into the storage a menu item is bound to.

Behavior:

- Calls the binding's storage accessor and writes value converted to the binding's type (same type codes as Bound_ReadBoundValue). Any other type writes nothing.

Parameters:

- `item`: Menu entry with a binding; the accessor MUST return storage of the declared type.
- `value`: Value to store; integer types receive the converted value without range clamping.

### Bound_DrawActorWithMenuLighting

```c
void Bound_DrawActorWithMenuLighting(void *first, void *second, void *third);
```

Draws a masked actor model lit by the default particle lighting.

Behavior:

- Calls Gobjinst_DrawMaskedModelWithLighting with the three arguments and g_defaultParticleLighting.

Parameters:

- `first`: Actor to draw; its lighting and mask are written by the callee.
- `second`: Shadow context passed on.
- `third`: Render settings passed on.

### Bound_DrawActorWithRedMenuEffect

```c
void Bound_DrawActorWithRedMenuEffect(ObjectItemsDrawActorWithRedMenuEffect *object, void *context, void *lookup);
```

Draws an actor model with a red fill for the menu.

Behavior:

- Copies the default lighting into the object's current lighting buffer, enables the model fill (mode 3) with red 255 and half of g_menuTintAlpha as alpha, draws the model and disables the fill again.

Parameters:

- `object`: Actor to draw; its current lighting entry is overwritten.
- `context`: Draw context passed on.
- `lookup`: Draw settings passed on.

### Items_SelectToggleRowTextGerman

```c
s32 Items_SelectToggleRowTextGerman(TextBoundsText *textRow);
```

Points a weapon toggle row at the enabled or disabled text that matches its setting.

Behavior:

- Row values 2 to 8 use menuToggles 0 to 6 (charge dart rifle, firestorm, assault rifle, plasma rifle, cerebral bore, grenade launcher, scorpion launcher) and 9 uses menuToggles 8 (torpedo launcher). Any other value is treated as 2. Writes textRow->text.

Parameters:

- `textRow`: Option row; value selects the toggle and text is overwritten.

Returns: Always 0.

Note: Compiled only for VERSION_US.

### PAKInterface_MoveNameCursorForward

```c
s32 PAKInterface_MoveNameCursorForward(s32 unusedA, s32 unusedB, s32 index, s32 mode);
```

Cursor-forward handler for name entry: moves one player's name cursor on one character.

Behavior:

- Acts only on a panel in state 12. Always sets nameTimer to 0 and namePhase to 2 (no auto-repeat). When mode is 1 it also advances nameCursor up to 6, writes 'A' into an empty character there, sets the focused widget's alpha to 0xFF and plays sound 3700. It does not mark the event handled.

Parameters:

- `unusedA`: Not read.
- `unusedB`: Not read.
- `index`: Player index (0 to 3) in the low 16 bits.
- `mode`: 1 when the control was pressed.

Returns: Always 0.

### PAKInterface_BuildProfileSlotList

```c
void PAKInterface_BuildProfileSlotList(s32 player);
```

Fills the four profile rows of a player's profile list panel and places the focus.

Behavior:

- Resets chosen to 0, stores the four row widgets and marks each row empty (used 2), full alpha and flag 0x100 clear. An occupied record shows its name (used 1), an empty one shows the empty text and hides the row mark. In screen phase 1 a record already held by a local profile is marked taken (used 0, flag 0x100, mark shown). Then moves the focus forward past widgets with flag 0x100.

Parameters:

- `player`: Player index, 0 to 3; menuWidget MUST be the profile list panel.

### PAKInterface_RelabelSlotRows

```c
void PAKInterface_RelabelSlotRows(s32 player);
```

Relabels the four controller rows of the screen with the profile name each would hold.

Behavior:

- For each row it clears flag 0x100 and sets the label text: the row focused by player shows that player's chosen profile record; otherwise the local profile of that index, or nothing when that profile has a negative player.

Parameters:

- `player`: Player whose focus and chosen record are previewed, or -1 for none.

### PAKInterface_UpdatePlayerControlRows

```c
void PAKInterface_UpdatePlayerControlRows(s32 player);
```

Enables the rows of connected controllers and labels the focused one.

Behavior:

- For each of the four rows sets flag 0x100 when its controller is not connected and clears it otherwise. The row focused by player shows that player's chosen profile name; all other labels are cleared.

Parameters:

- `player`: Player whose focus is previewed, or -1 for none.

### PAKInterface_ScrollNoteList

```c
void PAKInterface_ScrollNoteList(s32 player, s32 direction);
```

Moves a player's note cursor one step and scrolls the three visible rows to follow it.

Behavior:

- Direction 1 increments the cursor while below 15, keeping the scroll position at most 13; any other value decrements it while above 0. Then sets the three row labels to alpha 0xFF with the labels of the visible notes and shows the size text of the note under the cursor in the panel.

Invariants:

- 0 <= scroll <= 13.

Parameters:

- `player`: Player index, 0 to 3; its note list and row widgets MUST be loaded.
- `direction`: 1 for forward, any other value for back.

### pakRecordSave

```c
static __inline__ PakMenuController *pakRecordSave(void);
```

Returns the screen state block, as used by the record save code.

Behavior:

- Returns g_pakProfileScreenState; no side effects.

Returns: The current screen state pointer.

### PAKInterface_SavePlayerRecords

```c
s32 PAKInterface_SavePlayerRecords(s32 channel);
```

Original bug: The existing note is deleted before the new one is written, so a later failure leaves the pak without the records.

Writes a player's four profile records to their Controller Pak as one note, replacing any earlier one.

Behavior:

- Deletes the existing note, or else checks for a free note and enough pages. Then copies the records and profile id into the save packet, adds a CRC (seed 7) and saves 1608 bytes under a free extension. On any failure sets the panel to state 2 (back 2) and redraws it.

Parameters:

- `channel`: Player index and controller port, 0 to 3.

Returns: 1 when the note was saved, otherwise 0.

### PAKInterface_ReadRecordsNote

```c
s32 PAKInterface_ReadRecordsNote(s32 player, s32 channel);
```

Original bug: A failed read deletes the note in the same way as a CRC mismatch does, so a read error destroys the saved records.

Loads a player's records from a Controller Pak note after checking its CRC.

Behavior:

- Reads 1608 bytes into the save packet. If the CRC of the first 1600 bytes (seed 7) matches, copies the records and profile id into the panel. Otherwise deletes the note and sets the panel to state 2 (back 2).

Parameters:

- `player`: Player index and controller port, 0 to 3.
- `channel`: Index of the note on that pak.

Returns: 1 when the records were loaded, otherwise 0.

### PAKInterface_FindReadyTransferPlayer

```c
int PAKInterface_FindReadyTransferPlayer(void);
```

Finds a player waiting in state 14 once no player is busy in another state.

Behavior:

- Reads the four panel states; no side effects.

Returns: The first index in state 14 when every panel is in state 0, 14 or 17; otherwise, or when none is in state 14, -1.

### PAKInterface_ReassignLocalProfiles

```c
void PAKInterface_ReassignLocalProfiles(void);
```

Rearranges the four local profiles according to each panel's port choice.

Behavior:

- Backs up the local profiles into the save packet, reinitializes them, copies backup entry players[i].port into profile i for each panel with a nonnegative port, then puts each unused backup entry that has a nonnegative player into the first profile whose player is negative.

Note: Overwrites the records in the save packet. No C code calls it.

### PAKInterface_JoinChosenProfile

```c
s32 PAKInterface_JoinChosenProfile(s32 player);
```

Copies a player's chosen profile record into a local profile and records a link to it.

Behavior:

- When the chosen row is selectable (used 1) and a link is free, stores a link with player 0, copies the 400 byte record into the local profile of the link's index, sets that profile's player to the argument, clears sub and clears the row highlight labels.

Parameters:

- `player`: Player index, 0 to 3.

Returns: 1 when the record was joined, otherwise 0.

Note: The link always records panel 0, whatever player is passed. No C code calls it.

### PAKInterface_CopyActiveProfilesToPakSlots

```c
void PAKInterface_CopyActiveProfilesToPakSlots(s32 player);
```

Copies the local profiles a player owns in the current match back into the player's panel records.

Behavior:

- For each local profile that is not fresh, belongs to player and whose match status is active and not a bot, copies its 400 bytes into the panel record named by the profile's owner index. Nothing is written to the pak.

Parameters:

- `player`: Player index, 0 to 3.

### PAKInterface_LabelActiveProfileRows

```c
void PAKInterface_LabelActiveProfileRows(s32 player);
```

Lists on a player's panel the names of the local profiles the player owns in the current match.

Behavior:

- For each local profile that passes the test of PAKInterface_CopyActiveProfilesToPakSlots, points the next of four row widgets of the panel at that profile. Rows left over are not changed.

Parameters:

- `player`: Player index, 0 to 3; menuWidget MUST contain the four rows.

### PAKInterface_BeginLinkedProfileTransfer

```c
void PAKInterface_BeginLinkedProfileTransfer(s32 player);
```

Parks the hosting player and sends the player of link 0 back through a pak check to choose a profile.

Behavior:

- Unlocks the linked player's focus, sets player to state 17 and host 0, sets the linked panel to state 2 with back 2, next 13 and sub 3, redraws the linked panel and clears the controller row labels. The panel of player is not redrawn.

Parameters:

- `player`: Player index of the host, 0 to 3; link 0 MUST name a valid player.

### PAKInterface_IncrementNameCharacter

```c
void PAKInterface_IncrementNameCharacter(s32 player);
```

Steps the name character under the cursor forward, wrapping from 'Z' to a space.

Behavior:

- Resets the player's animation clock, treats an empty character as 'A', then stores the next code; values from 91 become 32.

Parameters:

- `player`: Player index, 0 to 3.

### PAKInterface_DecrementNameCharacter

```c
void PAKInterface_DecrementNameCharacter(s32 player);
```

Steps the name character under the cursor back, wrapping from a space to 'Z'.

Behavior:

- Resets the player's animation clock, treats an empty character as 'A', then stores the previous code; values below 32 become 90.

Parameters:

- `player`: Player index, 0 to 3.

### PAKInterface_SetScreenPhase

```c
void PAKInterface_SetScreenPhase(s32 value);
```

Selects the phase the screen uses the next time it is created.

Behavior:

- Writes g_pakProfileRequestedPhase.

Parameters:

- `value`: Screen phase, 0 to 7.

### PAKInterface_PulseIdlePanelLabels

```c
void PAKInterface_PulseIdlePanelLabels(s32 index);
```

Pointer hazard: Reads the amplitude and the conversion threshold by indexing one float past separate symbols.

Pulses the two prompt labels of an idle panel.

Behavior:

- Computes cos(index + clock * 0.00333) * 100 + 150, where clock is selected[index], and writes it as the alpha of the panel's two label widgets.

Parameters:

- `index`: Player index, 0 to 3; its panel tree MUST contain both labels.

### PAKInterface_EnablePlayerPanel

```c
void PAKInterface_EnablePlayerPanel(s32 index);
```

Enables a player's settings entry and sends the panel to the pak check state.

Behavior:

- Sets playerSettings[index].enabled to 1 and the panel's back and state to 2. The panel is not redrawn.

Parameters:

- `index`: Player index, 0 to 3.

Note: No C code calls it.

### PAKInterface_FindEmptyProfileSlot

```c
int PAKInterface_FindEmptyProfileSlot(int player);
```

Finds a free profile record in a player's panel.

Behavior:

- Reads the four records; a record is free when its player is -1.

Parameters:

- `player`: Player index, 0 to 3.

Returns: The first free record index, or -1 when all four are used.

### PAKInterface_AreProfileSlotsEmpty

```c
int PAKInterface_AreProfileSlotsEmpty(int player);
```

Tests whether a player's panel holds no profile record.

Behavior:

- Reads the four records; no side effects.

Parameters:

- `player`: Player index, 0 to 3.

Returns: 1 when all four records have player -1, otherwise 0.

### PAKInterface_FindEmptyPlayerLink

```c
s32 PAKInterface_FindEmptyPlayerLink(void);
```

Finds a free player link.

Behavior:

- Reads the four links; a link is free when its player is -1.

Returns: The first free link index, or -1.

### PAKInterface_FindPlayerProfileLink

```c
int PAKInterface_FindPlayerProfileLink(int id, int value);
```

Finds the link that names a given player and record.

Behavior:

- Reads the four links; no side effects.

Parameters:

- `id`: Player value to match.
- `value`: Record index to match.

Returns: The first matching link index, or -1.

Note: No C code calls it.

### PAKInterface_RemovePlayerProfileLink

```c
int PAKInterface_RemovePlayerProfileLink(int id, int value);
```

Frees the first link that names a given player and record.

Behavior:

- Sets the matching link's player to -1 and state to 2.

Parameters:

- `id`: Player value to match.
- `value`: Record index to match.

Returns: 1 when a link was freed, otherwise 0.

Note: No C code calls it.

### PAKInterface_AddPlayerProfileLink

```c
s32 PAKInterface_AddPlayerProfileLink(s32 first, s32 second);
```

Stores a player and record pair in a free link.

Behavior:

- Writes the pair and state 1 into the first free link, if there is one.

Parameters:

- `first`: Player value of the link.
- `second`: Record index of the link.

Returns: 1 when stored, 0 when all links are in use.

Note: No C code calls it.

### PAKInterface_ArePlayerLinksEmpty

```c
int PAKInterface_ArePlayerLinksEmpty(void);
```

Tests whether all four player links are free.

Behavior:

- Reads the four links; no side effects.

Returns: 1 when every link has player -1, otherwise 0.

Note: No C code calls it.

### PAKInterface_CheckRecordsNoteCapacity

```c
s32 PAKInterface_CheckRecordsNoteCapacity(void *slot, s32 *out);
```

Tests whether a Controller Pak has room for the records note.

Behavior:

- Clears *out, queries free pages and free notes, and sets *out to 1 when there is a free note and enough pages for 1608 bytes.

Parameters:

- `slot`: Controller port, passed as a pointer-sized value and not dereferenced here.
- `out`: Receives 1 for room, 0 otherwise; MUST be valid.

Returns: 0 when both queries succeed, otherwise the pak status of the failing query (-2 when the channel is not ready).

### PAKInterface_GetRecordsNoteSize

```c
s32 PAKInterface_GetRecordsNoteSize(void);
```

Gives the size of the records note.

Behavior:

- Returns a constant; no side effects.

Returns: 1608 bytes: four 400 byte records, the profile id and the CRC.

### PAKInterface_BuildSavePacket

```c
void PAKInterface_BuildSavePacket(s32 index);
```

Builds the save packet from a player's panel records.

Behavior:

- Copies the 1600 bytes of records and the profile id into the packet and stores their CRC (records only, seed 7).

Parameters:

- `index`: Player index, 0 to 3.

Note: No C code calls it.

### PAKInterface_RestoreSavePacket

```c
void PAKInterface_RestoreSavePacket(s32 index);
```

Copies the save packet back into a player's panel.

Behavior:

- Overwrites the panel's four records and profile id from the packet without checking the CRC.

Parameters:

- `index`: Player index, 0 to 3.

Note: No C code calls it.

### PAKInterface_CountPendingPlayerPanels

```c
s32 PAKInterface_CountPendingPlayerPanels(void);
```

Counts the panels that still block leaving the screen.

Behavior:

- Reads the four panel states; no side effects.

Returns: The number of panels, 0 to 4, whose state is not 0, 14 or 17.

### PAKInterface_CountUnfinishedPlayerPanels

```c
s32 PAKInterface_CountUnfinishedPlayerPanels(void);
```

Counts the panels that are neither idle nor waiting on another player.

Behavior:

- Reads the four panel states; no side effects.

Returns: The number of panels, 0 to 4, whose state is not 0 or 17.

Note: No C code calls it.

### PAKInterface_CountActivePlayerPanels

```c
s32 PAKInterface_CountActivePlayerPanels(void);
```

Counts the panels that have left the idle state.

Behavior:

- Reads the four panel states; no side effects.

Returns: The number of panels, 0 to 4, with a nonzero state.

### PAKInterface_LoadAllLinkedProfiles

```c
void PAKInterface_LoadAllLinkedProfiles(void);
```

Loads the local profiles from all four player links.

Behavior:

- For a used link i, copies the linked panel record into local profile i and sets its owner to the record index. For a free link, only sets that profile's player to -1.

Note: Unlike PAKInterface_LoadLinkedPlayerProfile, a used link does not write the profile's player. No C code calls it.

### PAKInterface_LoadLinkedPlayerProfile

```c
void PAKInterface_LoadLinkedPlayerProfile(s32 linkIndex);
```

Loads one local profile from its player link.

Behavior:

- For a used link, copies the linked panel record into the local profile and sets its owner to the record index. In all cases sets the profile's player to the link's player, which is -1 for a free link.

Parameters:

- `linkIndex`: Link and local profile index, 0 to 3.

### Pak_ToggleTextChoice

```c
s32 Pak_ToggleTextChoice(void);
```

Toggles bit 0 of the game settings option flags.

Behavior:

- Flips g_gameSettingsOptionFlags bit 0.

Returns: Always 0.

### Frontend_CreateProfileResetScreenEuropean

```c
s32 Frontend_CreateProfileResetScreenEuropean(MenuWidget *tree);
```

Creates the European profile reset screen and clears the match and profile state.

Behavior:

- Allocates g_profileResetScreen, resets the actor and player pools, loads the level resources, sets the cache activity state if clear, requests screen mode 0 and deactivates the controller state. Disables the 8 player settings entries, sets laps and players to 10, reinitializes the 4 local profiles and zeroes the idle timer.

Parameters:

- `tree`: Root widget of the screen; MUST contain widget 919.

Returns: Always 0.

---

## Related

- Uses: [pak_save_text](../../../../Include/Common/pak_save_text.md), [rg](../../../../Include/Common/rg.md), [archivedata](../../../../Include/Frontend/archivedata.md), [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [bound](../../../../Include/Menu/bound.md), [menu_item_views](../../../../Include/Menu/menu_item_views.md), [pak_load](../../../../Include/Menu/pak_load.md), [ovl1_j](../../../../Include/Pakinterfacescreen/ovl1_j.md), [material_color_and_fog_views](../../../../Include/Render/material_color_and_fog_views.md), [rangenode](../../../../Include/Render/rangenode.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md), [data_overlay_sn_records](../../../../Include/data_overlay_sn_records.md), [types](../../../../Include/types.md)
- Used By: [alsequenceplayer](../../../../Include/Common/alsequenceplayer.md), [match_settings](../../../../Include/Common/match_settings.md), [pak_save_text](../../../../Include/Common/pak_save_text.md), [weapon_switch_actions](../../../../Include/Weapons/weapon_switch_actions.md), [playerai](../../../Ai/playerai.md), [list](../../../Engine/Cache/list.md), [pakinterface_updatestartgroup](../pakinterface_updatestartgroup.md), [screens](../screens.md)
- Related Blobs: none
