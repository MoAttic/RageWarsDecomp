<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Menu/Pak/timer.md) | [Up](../../Home.md) | [Next](item.md)

# initial

Source: `Include/Multi/initial.h`, `Source/Multi/initial.c`

## Data

### struct HolderMultiIsPlayerItemAvailable

```c
struct HolderMultiIsPlayerItemAvailable
```

Holder of the player item availability.

Behavior:

- The item availability code reads the player, fade and alpha through this layout.

### struct MultiplayerAvailabilityItem

```c
struct MultiplayerAvailabilityItem
```

Menu item of multiplayer availability.

Behavior:

- The availability code reads the availability state and the item widget through this layout.

### struct ControllerPakDialogContext

```c
struct ControllerPakDialogContext
```

Context of the controller pak dialogs.

Behavior:

- The pak dialogs read the player and the controller port through this layout.

### struct Part

```c
struct Part
```

Part with an active flag.

Behavior:

- Setup code reads whether the part is active through this layout.

## Functions

### Initial_ToggleMenuRowOption

```c
s32 Initial_ToggleMenuRowOption(s32 *optionValue);
```

Flips the multiplayer rule that belongs to a menu row.

Behavior:

- Choosing a rule row switches its on or off rule byte in the game settings.

Parameters:

- `optionValue`: Row record whose first word names the rule row.

Returns: Always 0.

### Initial_OpenMatchSetupMenu

```c
s32 Initial_OpenMatchSetupMenu(void *owner, void *menuOwner, void *menuContext);
```

Forwards menuOwner through and menuContext as the first parameter, adding the g_matchSetupMenuResource_Initial record.

Behavior:

- The match setup menu opens.

Parameters:

- `owner`: Unused owner.
- `menuOwner`: Message list that owns the menu.
- `menuContext`: Menu to allocate.

Returns: Always 1.

### Initial_ProbeMenuControllerPak

```c
void Initial_ProbeMenuControllerPak(struct Shared_PakMenu *menu);
```

Enables the controller pak of the menu owner's port and probes it.

Behavior:

- The pak of the owner's port is switched on and its status is read.

Parameters:

- `menu`: Pak menu whose owner names the port.

### Initial_EnableMenuControllerPak

```c
void Initial_EnableMenuControllerPak(void *menu);
```

Enables the controller pak of the dialog's port.

Behavior:

- The pak of that port is switched on and no pak message is pending.

Parameters:

- `menu`: Dialog context that names the controller.

### Initial_OpenDialogWithControllerPak

```c
s32 Initial_OpenDialogWithControllerPak(void *owner, ControllerPakDialogContext *dialog);
```

Marks dialog's inner record's byte tag via Control_EnableControllerPak_CmenuprofileOpentimedplayerdialog, then hands the record and dialog's fields to Menu_OpenDialog; ignores owner.

Behavior:

- The pak of the dialog's port is switched on, and the pak enabled dialog opens for that player.

Parameters:

- `owner`: Unused owner.
- `dialog`: Dialog context with the player and the controller slot.

Returns: Always 1.

### Initial_OpenDialogAfterTimerReset

```c
s32 Initial_OpenDialogAfterTimerReset(void *owner, Arg1Struct *dialog);
```

Clears the pak message timer flag and opens the pak ready dialog.

Behavior:

- The pending pak message is cleared and the pak ready dialog opens for the player.

Parameters:

- `owner`: Menu owner, unused.
- `dialog`: Dialog context with the player and controller.

Returns: Always 1.

### Initial_RequestTransitionWithPakDisabled

```c
s32 Initial_RequestTransitionWithPakDisabled(void *owner, MenuBuildState *dialog);
```

Clears the g_gameSession record and g_initialMatchStartPending, then re-registers the target through Control_DisableControllerPakDe.

Behavior:

- The session is asked to change state, the pending match start is cleared and the pak of the dialog's port is switched off.

Parameters:

- `owner`: Menu owner, not used.
- `dialog`: Menu whose input controller names the port to switch off.

Returns: Always 1.

### Initial_SelectInitialController

```c
void Initial_SelectInitialController(void *owner, struct MenuBuildState *menu);
```

Starts a match with the controller that pressed A.

Behavior:

- The match becomes a non local game with all players disabled, the first pad that presses A is remembered, and the match transition begins.

Parameters:

- `owner`: Menu owner, unused.
- `menu`: Menu build state that receives the selected controller.

### Initial_UpdateMultiplayerAvailability

```c
s32 Initial_UpdateMultiplayerAvailability(void *owner, MultiplayerAvailabilityItem *item);
```

Clears or sets bit 24 of item's record's flags depending on how many of Control_CountConnectedControllers_FrontendUpdateplayercountscreen's four slots are active, and demotes item->availability from state 2 to 1 in the low-count case.

Behavior:

- Multiplayer is greyed out when fewer than two controllers are connected, and offered when two or more are.

Parameters:

- `owner`: Unused owner.
- `item`: Menu item that offers multiplayer.

Returns: Always 0.

### Initial_OpenLocalPlayerSetup

```c
s32 Initial_OpenLocalPlayerSetup(void *first, void *second, void *third);
```

Opens the local player setup menu.

Behavior:

- The game becomes a local game with all players disabled, and the local player setup menu opens.

Parameters:

- `first`: Unused menu argument.
- `second`: Menu owner passed to the menu.
- `third`: Menu context passed to the menu.

Returns: Always 1.

### Initial_OpenDialogBottomRow

```c
s32 Initial_OpenDialogBottomRow(void *first, void *second, void *third);
```

Opens the bottom row dialog menu.

Behavior:

- The bottom row dialog menu opens.

Parameters:

- `first`: Unused menu argument.
- `second`: Menu owner passed to the menu.
- `third`: Menu context passed to the menu.

Returns: Always 1.

### Initial_OpenDialogTopRow

```c
s32 Initial_OpenDialogTopRow(void *first, void *second, void *third);
```

Opens the top row dialog menu.

Behavior:

- The top row dialog menu opens.

Parameters:

- `first`: Unused menu argument.
- `second`: Menu owner passed to the menu.
- `third`: Menu context passed to the menu.

Returns: Always 1.

### Initial_OpenDialogMiddleRow

```c
s32 Initial_OpenDialogMiddleRow(void *first, void *second, void *third);
```

Opens the middle row dialog menu.

Behavior:

- The middle row dialog menu opens.

Parameters:

- `first`: Unused menu argument.
- `second`: Menu owner passed to the menu.
- `third`: Menu context passed to the menu.

Returns: Always 1.

### Initial_OpenTrackPreviewMenu

```c
s32 Initial_OpenTrackPreviewMenu(void *first, void *second, void *third);
```

Opens the music preview menu.

Behavior:

- The current audio stops, the music setting is saved and switched to the preview choice, and the preview menu opens.

Parameters:

- `first`: Unused menu argument.
- `second`: Menu owner passed to the menu.
- `third`: Menu context passed to the menu.

Returns: Always 1.

### Initial_ReturnSuccess

```c
s32 Initial_ReturnSuccess(void);
```

Placeholder that reports success by returning one.

Behavior:

- The caller is told the step succeeded.

Returns: Always 1.

### Initial_RequestSessionTransition

```c
s32 Initial_RequestSessionTransition(void);
```

Asks the session to change state.

Behavior:

- The session is asked to move to its transition target.

Returns: Always 1.

### Initial_OpenInitialDialog

```c
s32 Initial_OpenInitialDialog(void *first, void *second, void *third);
```

Opens the first dialog menu.

Behavior:

- The first dialog menu opens.

Parameters:

- `first`: Unused menu argument.
- `second`: Menu owner passed to the menu.
- `third`: Menu context passed to the menu.

Returns: Always 1.

### Initial_ResetPlayerGameOverTimer

```c
void Initial_ResetPlayerGameOverTimer(HolderMultiResetPlayerGameOverTimer *holder);
```

Restarts the game over timer.

Behavior:

- The game over timer goes back to 120 and the owner widget loses its flag bit.

Parameters:

- `holder`: Holder whose owner widget loses its flag.

---

## Related

- Uses: [aiprofile](../../Include/Common/aiprofile.md), [game_session](../../Include/Common/game_session.md), [osviscale](../../Include/Common/osviscale.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [player_item_inventory](../../Include/Common/player_item_inventory.md), [Include/Menu/Misc/cmenuprofile_opentimedplayerdialog](../../Include/Menu/Misc/cmenuprofile_opentimedplayerdialog.md), [built_menu](../../Include/Menu/built_menu.md), [player_settings_text](../../Include/Menu/player_settings_text.md), [initial_layouts](../../Include/Multi/initial_layouts.md)
- Used By: [item](item.md), [variable](variable.md), [Source/Ovlgame/player](../Ovlgame/player.md)
- Related Blobs: none
