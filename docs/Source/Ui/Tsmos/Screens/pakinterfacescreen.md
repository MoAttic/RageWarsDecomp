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

Cancels the pickup of the player in playerEntryId when that player's panel is in state 12 and selectionPressed is 1: sets the panel phase to 2, clears its timer, moves its name cursor back by one, writes 'A' into the name slot under the cursor when that slot is empty, makes the player's slot widget opaque and plays sound effect 3700. Panels in state 13 and above are left alone.

Behavior:

- Steps a player's name cursor back one letter on a cancel press and plays the cancel sound. Panels past the name entry state ignore it.

Parameters:

- `element`: widget that sent the event.
- `eventId`: event identifier.
- `playerEntryId`: player whose panel is changed.
- `selectionPressed`: 1 when the selection control was pressed.

Returns: always zero.

### PAKInterface_HandleNextPanelSelection

```c
s32 PAKInterface_HandleNextPanelSelection(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed, s32 fifth);
```

Handles Controller Pak menu confirmations for the active channel, clearing its status on a confirmed state-12 prompt and returning focus to an enabled widget in the list states.

Behavior:

- Accepts a confirm on the active player's pak panel and either clears the pending prompt or sends focus back to a usable widget.

Parameters:

- `unusedWidget`: widget that sent the event, not read.
- `unusedEventId`: event identifier, not read.
- `playerEntryId`: player whose panel is changed.
- `selectionPressed`: 1 when the selection control was pressed.
- `fifth`: fifth event argument, not read.

Returns: the handler result.

### PAKInterface_HandlePakMenuConfirm

```c
s32 PAKInterface_HandlePakMenuConfirm(s32 element, s32 eventId, s32 packedPlayerEvent, s32 pressState, s32 fifth);
```

Handles Controller Pak menu confirmations and returns focus to an enabled widget for the active channel.

Behavior:

- Applies a confirm to the pak menu of the channel in use and leaves focus on a widget the player can still select.

Parameters:

- `element`: widget that sent the event.
- `eventId`: event identifier.
- `packedPlayerEvent`: player and event packed together.
- `pressState`: press state of the control.
- `fifth`: fifth event argument.

Returns: the handler result.

### PAKInterface_HandlePlayerPanelBack

```c
s32 PAKInterface_HandlePlayerPanelBack(void *element, void *eventId, u16 player);
```

Handles a cancel event for the player the low half of the third argument names. In phase 7 it returns to screen 3. Otherwise it acts by the state of the player's panel: in state 0 it leaves for screen 0x1B unless a panel is pending, in state 0xC it blanks the character at the name cursor, and in states 0x16 and 0x1B it closes the keyboard, returns the player to state 0xD and redraws the panel.

Behavior:

- Backs the player out of the current pak panel step, leaving the screen from the first step and closing the keyboard from the later ones.

Parameters:

- `element`: widget that sent the event.
- `eventId`: event identifier.
- `player`: player whose panel is cancelled.

Returns: always zero.

### PAKInterface_ActivatePlayerPanelAction

```c
s32 PAKInterface_ActivatePlayerPanelAction(s32 element, s32 eventId, s32 playerEntryId);
```

Steps a player's menu state machine on the event reported for the focused slot. Each state accepts its events, moves to the next state, which depends on the game mode where it matters, updates the player's name records and redraws the player's panel.

Behavior:

- Applies a confirm press to one player's pak panel, advancing that player through name entry, profile choice and transfer steps.

Parameters:

- `element`: widget that sent the event.
- `eventId`: event identifier.
- `playerEntryId`: player whose panel is stepped.

Returns: always zero.

---

## Related

- Uses: [pak_preview_selection](../../../../Include/Common/pak_preview_selection.md), [pak_save_text](../../../../Include/Common/pak_save_text.md), [rg](../../../../Include/Common/rg.md), [archivedata](../../../../Include/Frontend/archivedata.md), [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [bound](../../../../Include/Menu/bound.md), [Include/Menu/menu](../../../../Include/Menu/menu.md), [menu_item_views](../../../../Include/Menu/menu_item_views.md), [pak_load](../../../../Include/Menu/pak_load.md), [ovl1_j](../../../../Include/Pakinterfacescreen/ovl1_j.md), [material_color_and_fog_views](../../../../Include/Render/material_color_and_fog_views.md), [rangenode](../../../../Include/Render/rangenode.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md), [data_overlay_sn_records](../../../../Include/data_overlay_sn_records.md), [types](../../../../Include/types.md)
- Used By: [alsequenceplayer](../../../../Include/Common/alsequenceplayer.md), [match_settings](../../../../Include/Common/match_settings.md), [pak_save_text](../../../../Include/Common/pak_save_text.md), [weapon_switch_actions](../../../../Include/Weapons/weapon_switch_actions.md), [playerai](../../../Ai/playerai.md), [list](../../../Engine/Cache/list.md), [pakinterface_updatestartgroup](../pakinterface_updatestartgroup.md), [screens](../screens.md)
- Related Blobs: none
