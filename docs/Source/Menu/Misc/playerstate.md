<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Level/select.md) | [Up](../../../Home.md) | [Next](../Pak/button.md)

# playerstate

Source: `Source/Menu/Misc/playerstate.c`

## Data

None.

## Functions

### CMenuProfile_ActivateFirstConfirmingPlayer

```c
void CMenuProfile_ActivateFirstConfirmingPlayer(void);
```

Marks the player slots that the pressed controllers claim.

Behavior:

- Clears the active flag of all eight player slots, then gives each slot to the controllers that press the confirm button, in controller order.

### CMenuProfile_FindConfirmingController

```c
ControllerProfile *CMenuProfile_FindConfirmingController(s32 *out);
```

Finds the first controller that presses the confirm button.

Behavior:

- Checks the four controllers in order and stops at the first one that confirms.

Parameters:

- `out`: receives the controller index, or -1 when none presses it.

Returns: the controller profile, or null when none presses it.

### CMenuProfile_CountReadyConnectedPlayers

```c
s32 CMenuProfile_CountReadyConnectedPlayers(void);
```

Counts the connected controllers when every one of them has a player enabled.

Behavior:

- Reports zero when any connected controller is not ready, so a nonzero answer means all of them are.

Returns: the connected count, or zero as soon as one connected controller has no enabled player.

### CMenuProfile_ResetRoundEndDelay

```c
void CMenuProfile_ResetRoundEndDelay(void);
```

Restarts the round end delay.

Behavior:

- Sets the elapsed delay time back to zero.

### CMenuProfile_UpdateRoundEndDelay

```c
s32 CMenuProfile_UpdateRoundEndDelay(void);
```

Advances the round end delay by one frame.

Behavior:

- Ends the round and clears the teams when the delay runs out.

Returns: one once the delay reaches 120 and the round has been ended, otherwise zero.

### CMenuProfile_SetFirstResultLabel

```c
s32 CMenuProfile_SetFirstResultLabel(MenuBuildEntry *labelItem);
```

Sets the label of the first team result row.

Behavior:

- Points the row at the blue blood score label.

Parameters:

- `labelItem`: row to label.

Returns: zero.

### CMenuProfile_SetSecondResultLabel

```c
s32 CMenuProfile_SetSecondResultLabel(MenuBuildEntry *labelItem);
```

Sets the label of the second team result row.

Behavior:

- Points the row at the red blood score label.

Parameters:

- `labelItem`: row to label.

Returns: zero.

### CMenuProfile_ControllerSelectionReturnZero

```c
s32 CMenuProfile_ControllerSelectionReturnZero(void);
```

Placeholder controller selection hook.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### CMenuProfile_HasRoundProgress

```c
s32 CMenuProfile_HasRoundProgress(void);
```

Tells whether a round is under way.

Behavior:

- Reads the match counters only and changes nothing.

Returns: one when the round, elapsed or state counter is nonzero, otherwise zero.

### CMenuProfile_ResetPlayerControllerProfile

```c
s32 CMenuProfile_ResetPlayerControllerProfile(s32 entry, PlayerProfileMenuContext *menu);
```

Resets the controller pak profile of a player from the profile menu.

Behavior:

- Clears the frag tag mode, turns the controller pak off, resets it and puts the slot in profile mode.

Parameters:

- `entry`: menu entry, not used.
- `menu`: menu context that holds the player slot.

Returns: one.

### CMenuProfile_HasSavedRoundProgress

```c
s32 CMenuProfile_HasSavedRoundProgress(void);
```

Tells whether the match counters show a saved round.

Behavior:

- Reads the match counters only and changes nothing.

Returns: one when the round, elapsed or state counter is nonzero, otherwise zero.

### CMenuProfile_AdjustControllerSelection

```c
s32 CMenuProfile_AdjustControllerSelection(void *menuItem, void *menuContext);
```

Steps the menu selection stored on a player's profile.

Behavior:

- Moves the stored selection in single steps within 0 to 10 without wrapping.

Parameters:

- `menuItem`: menu entry, not used.
- `menuContext`: menu context that holds the player.

Returns: zero.

### CMenuProfile_GameSpeedReturnZero

```c
s32 CMenuProfile_GameSpeedReturnZero(void);
```

Placeholder game speed hook.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### CMenuProfile_HasDialogRoundProgress

```c
s32 CMenuProfile_HasDialogRoundProgress(void);
```

Tells whether a round is under way before a dialog opens.

Behavior:

- Reads the match counters only and changes nothing.

Returns: one when the round, elapsed or state counter is nonzero, otherwise zero.

### CMenuProfile_OpenPrimaryPlayerDialog

```c
s32 CMenuProfile_OpenPrimaryPlayerDialog(void *entry, PlayerDialogMenuContext *menuContext);
```

Opens the primary player dialog.

Behavior:

- Clears the alternate dialog flag and the character choice of the player, then opens the dialog.

Parameters:

- `entry`: menu entry, not used.
- `menuContext`: menu context that holds the selected player.

Returns: one.

### CMenuProfile_OpenAlternatePlayerDialog

```c
s32 CMenuProfile_OpenAlternatePlayerDialog(void *entry, PlayerDialogMenuContext *menuContext);
```

Opens the alternate player dialog.

Behavior:

- Sets the alternate dialog flag, clears the character choice of the player, then opens the dialog.

Parameters:

- `entry`: menu entry, not used.
- `menuContext`: menu context that holds the selected player.

Returns: one.

### CMenuProfile_AdjustGameSpeedFactor

```c
s32 CMenuProfile_AdjustGameSpeedFactor(void *menuItem, struct GameSpeedMenuValue *obj);
```

Steps the game speed selection and updates the speed factor.

Behavior:

- Moves the selection by one step, or two when right or confirm is held, then derives a speed factor that stays between the lower limit and 2.

Parameters:

- `menuItem`: menu entry, not used.
- `obj`: menu value that holds the controller.

Returns: zero.

### CMenuProfile_UpdateGameSpeedLabel

```c
s32 CMenuProfile_UpdateGameSpeedLabel(Shared_DebugWidget *widget);
```

Refreshes the game speed label.

Behavior:

- Shows the default label at the default speed, and otherwise the scaled label with the speed step number written into its end.

Parameters:

- `widget`: label widget.

Returns: zero.

---

## Related

- Uses: [Include/Ai/Nav/Patrol/patrol](../../../Include/Ai/Nav/Patrol/patrol.md), [pakqueuestate](../../../Include/Common/pakqueuestate.md), [shared_gameslot](../../../Include/Common/shared_gameslot.md), [Include/Menu/Misc/cmenuprofile_opentimedplayerdialog](../../../Include/Menu/Misc/cmenuprofile_opentimedplayerdialog.md), [Include/Menu/cmenuprofile_opentimedplayerdialog](../../../Include/Menu/cmenuprofile_opentimedplayerdialog.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [teammenu](../../../Include/Menu/teammenu.md), [scene_dispatchandrecyclequeuedtriggers](../../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [rangenode](../../../Include/Render/rangenode.md), [events](../../Engine/events.md)
- Used By: none
- Related Blobs: none
