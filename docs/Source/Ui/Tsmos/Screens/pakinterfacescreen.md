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

---

## Related

- Uses: [pak_save_text](../../../../Include/Common/pak_save_text.md), [rg](../../../../Include/Common/rg.md), [archivedata](../../../../Include/Frontend/archivedata.md), [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [bound](../../../../Include/Menu/bound.md), [menu_item_views](../../../../Include/Menu/menu_item_views.md), [pak_load](../../../../Include/Menu/pak_load.md), [ovl1_j](../../../../Include/Pakinterfacescreen/ovl1_j.md), [material_color_and_fog_views](../../../../Include/Render/material_color_and_fog_views.md), [rangenode](../../../../Include/Render/rangenode.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md), [data_overlay_sn_records](../../../../Include/data_overlay_sn_records.md), [types](../../../../Include/types.md)
- Used By: [alsequenceplayer](../../../../Include/Common/alsequenceplayer.md), [match_settings](../../../../Include/Common/match_settings.md), [pak_save_text](../../../../Include/Common/pak_save_text.md), [weapon_switch_actions](../../../../Include/Weapons/weapon_switch_actions.md), [playerai](../../../Ai/playerai.md), [list](../../../Engine/Cache/list.md), [pakinterface_updatestartgroup](../pakinterface_updatestartgroup.md), [screens](../screens.md)
- Related Blobs: none
