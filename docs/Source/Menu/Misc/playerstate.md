<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Level/event.md) | [Up](../../../Home.md) | [Next](../Pak/button.md)

# playerstate

Source: `Source/Menu/Misc/playerstate.c`

## Data

None.

## Functions

### CMenuProfile_ActivateFirstConfirmingPlayer

```c
void CMenuProfile_ActivateFirstConfirmingPlayer(void);
```

Resets the eight player slots' character and enables the slot of the first controller pressing A.

Behavior:

- Sets the character byte of all eight player settings records to 0. Then checks controllers 0 to 3 in order and, for the first with A newly pressed, sets that record's enabled byte to 1 and its slot number to the controller index. Records that were already enabled are not cleared.

### CMenuProfile_FindConfirmingController

```c
ControllerProfile *CMenuProfile_FindConfirmingController(s32 *out);
```

Finds the first controller, in port order, with A newly pressed.

Behavior:

- Reads the four controller profiles and writes only *out.

Parameters:

- `out`: Receives the controller index 0 to 3, or -1 when none has it pressed. MUST NOT be null.

Returns: The matching controller profile, or null when none has A pressed.

### CMenuProfile_CountReadyConnectedPlayers

```c
s32 CMenuProfile_CountReadyConnectedPlayers(void);
```

Counts connected controllers, giving 0 unless every one of them has its player slot enabled.

Behavior:

- Reads the four controller profiles and the matching player settings records. Writes nothing.

Returns: The number of connected controllers, or 0 as soon as a connected controller's settings record is not enabled.

Note: The settings pointer advances one player record per controller, so the first record it shows is that player's.

### CMenuProfile_ResetRoundEndDelay

```c
void CMenuProfile_ResetRoundEndDelay(void);
```

Restarts the round end delay timer.

Behavior:

- Sets g_profileConfirmationElapsedTime to 0.

### CMenuProfile_UpdateRoundEndDelay

```c
s32 CMenuProfile_UpdateRoundEndDelay(void);
```

Accumulates frame time and ends the round once the delay reaches 120.

Behavior:

- Adds g_frameElapsedTime to g_profileConfirmationElapsedTime. At 120.0 it clears the match teams counter and calls Playerai_EndRound, and it does so again on later calls until the timer is reset.

Returns: 1 when the delay has reached 120.0, otherwise 0.

### CMenuProfile_SetFirstResultLabel

```c
s32 CMenuProfile_SetFirstResultLabel(MenuBuildEntry *labelItem);
```

Row callback that shows the blue blood score label.

Behavior:

- Sets labelItem->resource to g_profileBlueBloodScoreLabel.

Parameters:

- `labelItem`: Row to label.

Returns: Always 0.

### CMenuProfile_SetSecondResultLabel

```c
s32 CMenuProfile_SetSecondResultLabel(MenuBuildEntry *labelItem);
```

Row callback that shows the red blood score label.

Behavior:

- Sets labelItem->resource to g_redBloodScoreText.

Parameters:

- `labelItem`: Row to label.

Returns: Always 0.

### CMenuProfile_ControllerSelectionReturnZero

```c
s32 CMenuProfile_ControllerSelectionReturnZero(void);
```

Constant-zero controller selection hook.

Behavior:

- Returns 0. Reads and writes no state.

Returns: Always 0.

### CMenuProfile_HasRoundProgress

```c
s32 CMenuProfile_HasRoundProgress(void);
```

Tells whether the match counters show a round under way or finished.

Behavior:

- Reads g_gameSettings.counters only.

Returns: 1 when the round, elapsed or state counter is nonzero, otherwise 0.

### CMenuProfile_ResetPlayerControllerProfile

```c
s32 CMenuProfile_ResetPlayerControllerProfile(s32 entry, PlayerProfileMenuContext *menu);
```

Menu handler that resets the controller pak state of the menu's controller.

Behavior:

- Clears m_FragTagMode, disables the pak on the controller's port, resets that controller's pak state, sets its profile mode to 1 and clears the owner's playerStateDirty.

Parameters:

- `entry`: Not used.
- `menu`: Menu context whose owner and widget (controller profile) MUST be valid.

Returns: Always 1.

### CMenuProfile_HasSavedRoundProgress

```c
s32 CMenuProfile_HasSavedRoundProgress(void);
```

Tells whether the match counters show round progress.

Behavior:

- Reads g_gameSettings.counters only.

Returns: 1 when the round, elapsed or state counter is nonzero, otherwise 0.

### CMenuProfile_AdjustControllerSelection

```c
s32 CMenuProfile_AdjustControllerSelection(void *menuItem, void *menuContext);
```

Row callback that steps the menu selection stored in the player's profile from controller input.

Behavior:

- Left lowers and right or A raises the profile's menuSelection byte by 1, clamped to 0 to 10, and stores it back.

Parameters:

- `menuItem`: Not used.
- `menuContext`: Menu (PlayerProfileMenuContext view) whose owner player and profile MUST be valid; also supplies the controller.

Returns: Always 0.

### CMenuProfile_GameSpeedReturnZero

```c
s32 CMenuProfile_GameSpeedReturnZero(void);
```

Constant-zero game speed hook.

Behavior:

- Returns 0. Reads and writes no state.

Returns: Always 0.

### CMenuProfile_HasDialogRoundProgress

```c
s32 CMenuProfile_HasDialogRoundProgress(void);
```

Tells whether the match counters show round progress, for the dialog rows.

Behavior:

- Reads g_gameSettings.counters only.

Returns: 1 when the round, elapsed or state counter is nonzero, otherwise 0.

### CMenuProfile_OpenPrimaryPlayerDialog

```c
s32 CMenuProfile_OpenPrimaryPlayerDialog(void *entry, PlayerDialogMenuContext *menuContext);
```

Menu handler that opens the player dialog in its primary form.

Behavior:

- Clears the player's alternate dialog flag, sets its character to 0 and opens g_playerMenuDialogTable on the parent's message list.

Parameters:

- `entry`: Not used.
- `menuContext`: Menu context whose selection player, character view and dialog parent MUST be valid.

Returns: Always 1.

### CMenuProfile_OpenAlternatePlayerDialog

```c
s32 CMenuProfile_OpenAlternatePlayerDialog(void *entry, PlayerDialogMenuContext *menuContext);
```

Menu handler that opens the player dialog in its alternate form.

Behavior:

- Sets the player's alternate dialog flag, sets its character to 0 and opens g_playerMenuDialogTable on the parent's message list.

Parameters:

- `entry`: Not used.
- `menuContext`: Menu context whose selection player, character view and dialog parent MUST be valid.

Returns: Always 1.

### CMenuProfile_AdjustGameSpeedFactor

```c
s32 CMenuProfile_AdjustGameSpeedFactor(void *menuItem, struct GameSpeedMenuValue *obj);
```

Original bug: When right or A is pressed a second Menu_AdjustValue call is made but its result is discarded, so the selection still moves by only one step.

Row callback that steps the game speed selection and derives the match speed factor from it.

Behavior:

- Steps g_profileGameSpeedSelection within 0 to 15, then writes the table offset for it plus g_profileGameSpeedPreview.scale into g_gameSettings.speedFactor, clamped to the range g_profileGameSpeedWrapLimit to 2.0.

Parameters:

- `menuItem`: Not used.
- `obj`: Menu passed to Menu_AdjustValue; its word at 0x20 is the controller profile that is read.

Returns: Always 0.

### CMenuProfile_UpdateGameSpeedLabel

```c
s32 CMenuProfile_UpdateGameSpeedLabel(Shared_DebugWidget *widget);
```

Row callback that shows the default speed label, or the scaled label with the current step number.

Behavior:

- When speedFactor equals g_profileGameSpeedDefault the default label is selected. Otherwise the scaled label is selected and the selection minus 5 is formatted into the last three characters of its shared text (per language on EU builds).

Parameters:

- `widget`: Label row whose text pointer is replaced.

Returns: Always 0.

### CMenuProfile_FormatProfileQuantityLabel

```c
s32 CMenuProfile_FormatProfileQuantityLabel(struct Field *field, Shared_MenuHandle *holder);
```

Row callback that selects the label for a profile quantity and writes the number into it.

Behavior:

- Quantity 0 selects g_profileQuantityZeroLabels and 10 selects g_profileHandicapMaxLabels. Otherwise selection index 1 to 3 picks a choice label and any other index the default, and the quantity is formatted into the last two characters of that shared text.

Parameters:

- `field`: Row whose text pointer is replaced.
- `holder`: Menu handle whose owner profile holds the quantity and whose selection index picks the label set.

Returns: Always 0.

### CMenuProfile_ToggleProfileMode

```c
s32 CMenuProfile_ToggleProfileMode(void *menuItem, ProfileModeMenuContext *menuContext);
```

Row callback that toggles the selecting player's profile mode between 0 and 1 from controller input.

Behavior:

- Steps controlMode with Menu_AdjustValue over 0 to 1 with wrapping and stores the result.

Parameters:

- `menuItem`: Not used.
- `menuContext`: Menu whose selection player and profile options MUST be valid; also supplies the controller.

Returns: Always 0.

### CMenuProfile_OpenPrimaryProfileMenu

```c
s32 CMenuProfile_OpenPrimaryProfileMenu(void *entry, void *menuOwner, void *menuContext);
```

Menu handler that opens the primary profile menu.

Behavior:

- Calls Menu_AllocateMenu with g_profilePrimaryMenuResource.

Parameters:

- `entry`: Not used.
- `menuOwner`: Creation parameters (struct ParamsPakAllocateMenu *) for the new menu.
- `menuContext`: Message list that will own the new menu.

Returns: Always 1, even when allocation fails.

### CMenuProfile_BindSelectedDebugField

```c
s32 CMenuProfile_BindSelectedDebugField(Shared_DebugWidget *widget, Shared_MenuHandle *handle);
```

Row callback that points a widget at the resource for the current selection.

Behavior:

- Sets widget->field from g_profileSelectionResources at that index.

Parameters:

- `widget`: Widget whose field is replaced.
- `handle`: Menu handle whose selection index MUST be within g_profileSelectionResources; it is not checked.

Returns: Always 0.

### CMenuProfile_OpenSecondaryProfileMenu

```c
s32 CMenuProfile_OpenSecondaryProfileMenu(void *entry, void *menuOwner, void *menuContext);
```

Menu handler that opens the secondary profile menu.

Behavior:

- Calls Menu_AllocateMenu with g_profileSecondaryMenuResource.

Parameters:

- `entry`: Not used.
- `menuOwner`: Creation parameters (struct ParamsPakAllocateMenu *) for the new menu.
- `menuContext`: Message list that will own the new menu.

Returns: Always 1, even when allocation fails.

### CMenuProfile_UpdateProfileModeLabel

```c
s32 CMenuProfile_UpdateProfileModeLabel(MenuBuildEntry *modeLabel, MenuPlayerContext *menu);
```

Row callback that labels a row from the owner's profile mode.

Behavior:

- Sets modeLabel->resource to the mode zero label for mode 0 or g_profileMenuLabelWords for mode 1; other modes leave it unchanged.

Parameters:

- `modeLabel`: Row to label.
- `menu`: Menu whose owner record holds the mode.

Returns: Always 0.

### CMenuProfile_EnableOwnerControllerPak

```c
void CMenuProfile_EnableOwnerControllerPak(MenuBuildState *menuOwner);
```

Enables the controller pak on the port of the menu's controller.

Behavior:

- Calls Control_EnableControllerPak with the controller's port.

Parameters:

- `menuOwner`: Menu whose input controller MUST be valid.

### CMenuProfile_EnableControllerPakAndClearState

```c
void CMenuProfile_EnableControllerPakAndClearState(struct Shared_PakMenu *pakMenu);
```

Enables the controller pak of the pak menu's owner and drops any pending player message.

Behavior:

- Enables the pak on the owner's controller port and clears g_pakPlayerMessagePending.

Parameters:

- `pakMenu`: Pak menu whose owner MUST be valid.

### CMenuProfile_HasProfileRoundProgress

```c
s32 CMenuProfile_HasProfileRoundProgress(void);
```

Tells whether the match counters show round progress, for the profile rows.

Behavior:

- Reads g_gameSettings.counters only.

Returns: 1 when the round, elapsed or state counter is nonzero, otherwise 0.

### CMenuProfile_OpenTimedPlayerDialog

```c
s32 CMenuProfile_OpenTimedPlayerDialog(void *entry, Arg1Struct *menuContext);
```

Menu handler that silences audio and opens the profile action dialog for the row's player.

Behavior:

- Clears the pending player message flag, calls SoundElement_StopAudioExceptKey with key -1 and opens g_pakProfileActionDialogResource on g_matchEndingTeamWheelClose.

Parameters:

- `entry`: Not used.
- `menuContext`: Menu context giving the player and controller passed to the dialog.

Returns: Always 1.

### CMenuProfile_ProfileModeReturnZero

```c
s32 CMenuProfile_ProfileModeReturnZero(void);
```

Constant-zero profile mode hook.

Behavior:

- Returns 0. Reads and writes no state.

Returns: Always 0.

### CMenuProfile_UpdatePlayerAnimationChoice

```c
s32 CMenuProfile_UpdatePlayerAnimationChoice(void *previewWidget, MenuCMenuProfileUpdatePlayerAnimationChoice *menu, void *menuContext);
```

Row callback that browses the player's character with a preview, and confirms it with A.

Behavior:

- On A it starts the character's animation, plays the sound for the player's state and opens the character preview menu. Otherwise it steps the player's character setting within 0 to 18 with wrapping, animates the player and selects preview model kind 11.

Parameters:

- `previewWidget`: Preview row that shows the model.
- `menu`: Menu giving the player and its controller.
- `menuContext`: Message list that will own the menu opened on confirm.

Returns: 1 when A was newly pressed, otherwise 0.

---

## Related

- Uses: [Include/Ai/Nav/Patrol/patrol](../../../Include/Ai/Nav/Patrol/patrol.md), [pakqueuestate](../../../Include/Common/pakqueuestate.md), [shared_gameslot](../../../Include/Common/shared_gameslot.md), [cmenuprofile_opentimedplayerdialog](../../../Include/Menu/Misc/cmenuprofile_opentimedplayerdialog.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [player_settings_text](../../../Include/Menu/player_settings_text.md), [teammenu](../../../Include/Menu/teammenu.md), [scene_dispatchandrecyclequeuedtriggers](../../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [rangenode](../../../Include/Render/rangenode.md), [events](../../Engine/events.md)
- Used By: none
- Related Blobs: none
