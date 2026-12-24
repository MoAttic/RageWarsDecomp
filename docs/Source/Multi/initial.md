<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Menu/Pak/timer.md) | [Up](../../Home.md) | [Next](item.md)

# initial

Source: `Include/Multi/initial.h`, `Source/Multi/initial.c`

## Data

### struct HolderMultiIsPlayerItemAvailable

```c
struct HolderMultiIsPlayerItemAvailable
```

Menu whose player and fade values drive the item availability icons.

Behavior:

- The menu player word MUST hold a player pointer.

### struct MultiplayerAvailabilityItem

```c
struct MultiplayerAvailabilityItem
```

Menu whose third entry offers multiplayer.

Behavior:

- The cursor MUST leave the multiplayer entry when it becomes unavailable.

### struct ControllerPakDialogContext

```c
struct ControllerPakDialogContext
```

Menu that opens a Controller Pak dialog.

Behavior:

- The input profile MUST name the port whose pak is used.

### struct Part

```c
struct Part
```

Player option record written by match setup.

Behavior:

- Setup MUST mark the record of the controlling player.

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

Enables the Controller Pak of the dialog port.

Behavior:

- MUST enable the pak of the port named by the menu input profile and MUST clear the pending pak message.

Parameters:

- `menu`: controller pak dialog menu; its input MUST NOT be null

### Initial_OpenDialogWithControllerPak

```c
s32 Initial_OpenDialogWithControllerPak(void *owner, ControllerPakDialogContext *dialog);
```

Enables the pak and opens the pak enabled dialog for the player.

Behavior:

- MUST enable the pak of the input port and MUST open the dialog for the menu player with that input.

Parameters:

- `owner`: unused
- `dialog`: menu holding the player index and input profile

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

Starts a match with the first controller that presses A.

Behavior:

- MUST set a non local game with all eight players disabled and MUST start the match transition. When a controller presses A it MUST record its slot and input and mark the fallback player record. Restores the music gain.

Parameters:

- `owner`: unused
- `menu`: menu that receives the chosen input profile

### Initial_UpdateMultiplayerAvailability

```c
s32 Initial_UpdateMultiplayerAvailability(void *owner, MultiplayerAvailabilityItem *item);
```

Offers or greys out multiplayer by the number of connected controllers.

Behavior:

- With fewer than two controllers it MUST clear bit 24 of the third entry flags and MUST move a cursor on entry 2 to entry 1. Otherwise it MUST set the bit.

Parameters:

- `owner`: unused
- `item`: menu with at least three entries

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

- MUST set the game over timer to 120 and MUST clear bit 26 of the second entry flags.

Parameters:

- `holder`: game over menu with at least two entries

---

## Related

- Uses: [aiprofile](../../Include/Common/aiprofile.md), [game_session](../../Include/Common/game_session.md), [osviscale](../../Include/Common/osviscale.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [player_item_inventory](../../Include/Common/player_item_inventory.md), [Include/Menu/Misc/cmenuprofile_opentimedplayerdialog](../../Include/Menu/Misc/cmenuprofile_opentimedplayerdialog.md), [built_menu](../../Include/Menu/built_menu.md), [player_settings_text](../../Include/Menu/player_settings_text.md), [initial_layouts](../../Include/Multi/initial_layouts.md)
- Used By: [item](item.md), [variable](variable.md), [Source/Ovlgame/player](../Ovlgame/player.md)
- Related Blobs: none
