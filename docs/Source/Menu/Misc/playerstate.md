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

Runs Menu_AdjustValue on a byte in menuContext->owner->controls[0x83] and writes the result back into that byte.

### CMenuProfile_FindConfirmingController

```c
ControllerProfile *CMenuProfile_FindConfirmingController(s32 *out);
```

No docblock yet.

### CMenuProfile_CountReadyConnectedPlayers

```c
s32 CMenuProfile_CountReadyConnectedPlayers(void);
```

No docblock yet.

### CMenuProfile_ResetRoundEndDelay

```c
void CMenuProfile_ResetRoundEndDelay(void);
```

Clears the global counter/flag g_profileConfirmationElapsedTime.

### CMenuProfile_UpdateRoundEndDelay

```c
s32 CMenuProfile_UpdateRoundEndDelay(void);
```

No docblock yet.

### CMenuProfile_SetFirstResultLabel

```c
s32 CMenuProfile_SetFirstResultLabel(MenuBuildEntry *labelItem);
```

No docblock yet.

### CMenuProfile_SetSecondResultLabel

```c
s32 CMenuProfile_SetSecondResultLabel(MenuBuildEntry *labelItem);
```

No docblock yet.

### CMenuProfile_ControllerSelectionReturnZero

```c
s32 CMenuProfile_ControllerSelectionReturnZero(void);
```

No docblock yet.

### CMenuProfile_HasRoundProgress

```c
s32 CMenuProfile_HasRoundProgress(void);
```

True if any of three flags inside the g_gameSettings.counters record are set.

### CMenuProfile_ResetPlayerControllerProfile

```c
s32 CMenuProfile_ResetPlayerControllerProfile(s32 entry, PlayerProfileMenuContext *menu);
```

No docblock yet.

### CMenuProfile_HasSavedRoundProgress

```c
s32 CMenuProfile_HasSavedRoundProgress(void);
```

No docblock yet.

### CMenuProfile_AdjustControllerSelection

```c
s32 CMenuProfile_AdjustControllerSelection(void *menuItem, void *menuContext);
```

No docblock yet.

### CMenuProfile_GameSpeedReturnZero

```c
s32 CMenuProfile_GameSpeedReturnZero(void);
```

Always returns 0.

### CMenuProfile_HasDialogRoundProgress

```c
s32 CMenuProfile_HasDialogRoundProgress(void);
```

No docblock yet.

### CMenuProfile_OpenPrimaryPlayerDialog

```c
s32 CMenuProfile_OpenPrimaryPlayerDialog(void *entry, PlayerDialogMenuContext *menuContext);
```

No docblock yet.

### CMenuProfile_OpenAlternatePlayerDialog

```c
s32 CMenuProfile_OpenAlternatePlayerDialog(void *entry, PlayerDialogMenuContext *menuContext);
```

No docblock yet.

### CMenuProfile_AdjustGameSpeedFactor

```c
s32 CMenuProfile_AdjustGameSpeedFactor(void *menuItem, struct GameSpeedMenuValue *obj);
```

No docblock yet.

### CMenuProfile_UpdateGameSpeedLabel

```c
s32 CMenuProfile_UpdateGameSpeedLabel(Shared_DebugWidget *widget);
```

No docblock yet.

---

## Related

- Uses: [Include/Ai/Nav/Patrol/patrol](../../../Include/Ai/Nav/Patrol/patrol.md), [pakqueuestate](../../../Include/Common/pakqueuestate.md), [Include/Menu/Misc/cmenuprofile_opentimedplayerdialog](../../../Include/Menu/Misc/cmenuprofile_opentimedplayerdialog.md), [Include/Menu/cmenuprofile_opentimedplayerdialog](../../../Include/Menu/cmenuprofile_opentimedplayerdialog.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [teammenu](../../../Include/Menu/teammenu.md), [scene_dispatchandrecyclequeuedtriggers](../../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [rangenode](../../../Include/Render/rangenode.md), [defs](../../Engine/defs.md), [events](../../Engine/events.md)
- Used By: none
- Related Blobs: none
