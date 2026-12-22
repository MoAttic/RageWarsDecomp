<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Menu/Pak/timer.md) | [Up](../../Home.md) | [Next](item.md)

# initial

Source: `Include/Multi/initial.h`, `Source/Multi/initial.c`

## Data

### struct HolderMultiIsPlayerItemAvailable

```c
struct HolderMultiIsPlayerItemAvailable
```

No docblock yet.

### struct MultiplayerAvailabilityItem

```c
struct MultiplayerAvailabilityItem
```

No docblock yet.

### struct MultiplayerItemAvailabilityView

```c
struct MultiplayerItemAvailabilityView
```

No docblock yet.

### struct ControllerPakDialogContext

```c
struct ControllerPakDialogContext
```

No docblock yet.

### struct TypedMenuVariableView

```c
struct TypedMenuVariableView
```

No docblock yet.

### struct Part

```c
struct Part
```

No docblock yet.

### struct FlagOwnerMultiResetPlayerGameOverTimer

```c
struct FlagOwnerMultiResetPlayerGameOverTimer
```

No docblock yet.

### struct HolderMultiResetPlayerGameOverTimer

```c
struct HolderMultiResetPlayerGameOverTimer
```

No docblock yet.

## Functions

### Initial_ToggleMenuRowOption

```c
s32 Initial_ToggleMenuRowOption(s32 *optionValue);
```

No docblock yet.

### Initial_OpenMatchSetupMenu

```c
s32 Initial_OpenMatchSetupMenu(void *owner, void *menuOwner, void *menuContext);
```

Forwards menuOwner through and menuContext as the first parameter, adding the g_matchSetupMenuResource_Initial record.

### Initial_ProbeMenuControllerPak

```c
void Initial_ProbeMenuControllerPak(struct Shared_PakMenu *menu);
```

No docblock yet.

### Initial_EnableMenuControllerPak

```c
void Initial_EnableMenuControllerPak(void *menu);
```

No docblock yet.

### Initial_OpenDialogWithControllerPak

```c
s32 Initial_OpenDialogWithControllerPak(void *owner, ControllerPakDialogContext *dialog);
```

Marks dialog's inner record's byte tag via Control_EnableControllerPak_CmenuprofileOpentimedplayerdialog, then hands the record and dialog's fields to Menu_OpenDialog; ignores owner.

### Initial_OpenDialogAfterTimerReset

```c
s32 Initial_OpenDialogAfterTimerReset(void *owner, Arg1Struct *dialog);
```

No docblock yet.

### Initial_RequestTransitionWithPakDisabled

```c
s32 Initial_RequestTransitionWithPakDisabled(void *owner, ControllerPortOwnerView *dialog);
```

Clears the g_gameSession record and g_initialMatchStartPending, then re-registers the target through Control_DisableControllerPakDe.

### Initial_SelectInitialController

```c
void Initial_SelectInitialController(void *owner, struct MenuBuildState *menu);
```

No docblock yet.

### Initial_UpdateMultiplayerAvailability

```c
s32 Initial_UpdateMultiplayerAvailability(void *owner, MultiplayerAvailabilityItem *item);
```

Clears or sets bit 24 of item's record's flags depending on how many of Control_CountConnectedControllers_FrontendUpdateplayercountscreen's four slots are active, and demotes item->availability from state 2 to 1 in the low-count case.

### Initial_OpenLocalPlayerSetup

```c
s32 Initial_OpenLocalPlayerSetup(void *first, void *second, void *third);
```

No docblock yet.

### Initial_OpenDialogBottomRow

```c
s32 Initial_OpenDialogBottomRow(void *first, void *second, void *third);
```

No docblock yet.

### Initial_OpenDialogTopRow

```c
s32 Initial_OpenDialogTopRow(void *first, void *second, void *third);
```

No docblock yet.

### Initial_OpenDialogMiddleRow

```c
s32 Initial_OpenDialogMiddleRow(void *first, void *second, void *third);
```

No docblock yet.

### Initial_OpenTrackPreviewMenu

```c
s32 Initial_OpenTrackPreviewMenu(void *first, void *second, void *third);
```

No docblock yet.

### Initial_ReturnSuccess

```c
s32 Initial_ReturnSuccess(void);
```

No docblock yet.

### Initial_RequestSessionTransition

```c
s32 Initial_RequestSessionTransition(void);
```

No docblock yet.

### Initial_OpenInitialDialog

```c
s32 Initial_OpenInitialDialog(void *first, void *second, void *third);
```

No docblock yet.

### Initial_ResetPlayerGameOverTimer

```c
void Initial_ResetPlayerGameOverTimer(HolderMultiResetPlayerGameOverTimer *holder);
```

No docblock yet.

---

## Related

- Uses: [game_session](../../Include/Common/game_session.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [player_item_inventory](../../Include/Common/player_item_inventory.md), [Include/Menu/Misc/cmenuprofile_opentimedplayerdialog](../../Include/Menu/Misc/cmenuprofile_opentimedplayerdialog.md), [built_menu](../../Include/Menu/built_menu.md), [player_settings_text](../../Include/Menu/player_settings_text.md)
- Used By: [item](item.md), [variable](variable.md), [Source/Ovlgame/player](../Ovlgame/player.md)
- Related Blobs: none
