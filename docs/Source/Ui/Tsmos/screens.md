<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pakinterface_updatestartgroup.md) | [Up](../../../Home.md) | [Next](tsmos_activatecontrollerstate.md)

# screens

Source: `Source/Ui/Tsmos/screens.c`

## Data

### struct PAKAcceptValue

```c
struct PAKAcceptValue
```

No docblock yet.

## Functions

### PAKInterface_OnButtonDebounce

```c
s32 PAKInterface_OnButtonDebounce(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

No docblock yet.

### PAKInterface_OnDown

```c
s32 PAKInterface_OnDown(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed, s32 fifthArgument);
```

No docblock yet.

### PAKInterface_OnUp

```c
s32 PAKInterface_OnUp(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed, s32 fifthArgument);
```

No docblock yet.

### PAKInterface_InitPlayerMode

```c
void PAKInterface_InitPlayerMode(s32 anUser);
```

No docblock yet.

### PAKInterface_UpdateGroups

```c
void PAKInterface_UpdateGroups(s32 anTicks);
```

No docblock yet.

### PAKInterface_PressedStart

```c
void PAKInterface_PressedStart(s32 anUser);
```

No docblock yet.

### PAKInterface_CheckPAK

```c
void PAKInterface_CheckPAK(s32 anUser);
```

No docblock yet.

### PAKInterface_IsPlayerDataListEmpty

```c
s32 PAKInterface_IsPlayerDataListEmpty(s32 anUser);
```

No docblock yet.

### PAKInterface_FindEmptyPlayerDataSlot

```c
s32 PAKInterface_FindEmptyPlayerDataSlot(s32 anUser);
```

No docblock yet.

### PAKInterface_InitNameManagement

```c
void PAKInterface_InitNameManagement(s32 anUser);
```

No docblock yet.

### PAKInterface_AddPlayerToMiddle

```c
s32 PAKInterface_AddPlayerToMiddle(s32 anUser, s32 anIndex);
```

No docblock yet.

### PAKInterface_AddPlayerToSpecificMiddleSlot

```c
void PAKInterface_AddPlayerToSpecificMiddleSlot(s32 anUser, s32 anIndex, s32 anSlot);
```

No docblock yet.

### PAKInterface_RemovePlayerFromMiddle

```c
s32 PAKInterface_RemovePlayerFromMiddle(s32 anUser, s32 anIndex);
```

No docblock yet.

### PAKInterface_GetPlayerInMiddleSlot

```c
s32 PAKInterface_GetPlayerInMiddleSlot(s32 anUser, s32 anIndex);
```

No docblock yet.

### PAKInterface_FindEmptyMiddleSlot

```c
s32 PAKInterface_FindEmptyMiddleSlot(void);
```

No docblock yet.

### PAKInterface_IsMiddleListEmpty

```c
s32 PAKInterface_IsMiddleListEmpty(void);
```

No docblock yet.

### PAKInterface_RefreshMiddleNamesForPlayerName

```c
void PAKInterface_RefreshMiddleNamesForPlayerName(s32 anUser);
```

No docblock yet.

### PAKInterface_RefreshMiddleNamesForCopy

```c
void PAKInterface_RefreshMiddleNamesForCopy(s32 anUser);
```

No docblock yet.

### PAKInterface_InitPakManagement

```c
void PAKInterface_InitPakManagement(s32 anUser);
```

No docblock yet.

### PAKInterface_ScrollManagementList

```c
void PAKInterface_ScrollManagementList(s32 anUser, s32 anDirection);
```

No docblock yet.

### PAKInterface_CheckForRoomOnPak

```c
s32 PAKInterface_CheckForRoomOnPak(s32 anUser, s32 *apResult);
```

No docblock yet.

### PAKInterface_CalcSaveGameSize

```c
s32 PAKInterface_CalcSaveGameSize(void);
```

No docblock yet.

### PAKInterface_PrepareSaveBlockForSave

```c
void PAKInterface_PrepareSaveBlockForSave(s32 anUser);
```

No docblock yet.

### PAKInterface_PrepareDataAfterLoad

```c
void PAKInterface_PrepareDataAfterLoad(s32 anUser);
```

No docblock yet.

### PAKInterface_CopyMiddlePlayersToGlobal

```c
void PAKInterface_CopyMiddlePlayersToGlobal(void);
```

No docblock yet.

### PAKInterface_CopySpecificMiddlePlayerToGlobal

```c
void PAKInterface_CopySpecificMiddlePlayerToGlobal(s32 anSlot);
```

No docblock yet.

### PAKInterface_SaveGame

```c
s32 PAKInterface_SaveGame(s32 anUser);
```

No docblock yet.

### PAKInterface_LoadGame

```c
s32 PAKInterface_LoadGame(s32 anUser, s32 anNote);
```

No docblock yet.

### PAKInterface_GetNActive

```c
s32 PAKInterface_GetNActive(void);
```

No docblock yet.

### PAKInterface_GetNPlayerInfoActive

```c
s32 PAKInterface_GetNPlayerInfoActive(void);
```

No docblock yet.

### PAKInterface_GetNPlayersJoined

```c
s32 PAKInterface_GetNPlayersJoined(void);
```

No docblock yet.

### PAKInterface_GetNextPlayerToChooseName

```c
s32 PAKInterface_GetNextPlayerToChooseName(void);
```

No docblock yet.

### PAKInterface_ReorderGlobalPlayersToSelected

```c
void PAKInterface_ReorderGlobalPlayersToSelected(void);
```

No docblock yet.

### PAKInterface_InitPlayerInfo

```c
void PAKInterface_InitPlayerInfo(s32 anSlot);
```

No docblock yet.

### PAKInterface_ExitScreen

```c
void PAKInterface_ExitScreen(s32 anTarget);
```

No docblock yet.

### PAKInterface_AddQuickPlayerToGlobal

```c
s32 PAKInterface_AddQuickPlayerToGlobal(s32 anUser);
```

No docblock yet.

### PAKInterface_RemoveQuickPlayerFromGlobal

```c
void PAKInterface_RemoveQuickPlayerFromGlobal(s32 anSlot);
```

No docblock yet.

### PAKInterface_GetGlobalPlayerByMarker

```c
s32 PAKInterface_GetGlobalPlayerByMarker(s32 anMarker, s32 anSlot);
```

No docblock yet.

### PAKInterface_ValidatePAKAgainstGlobal

```c
s32 PAKInterface_ValidatePAKAgainstGlobal(s32 anUser);
```

No docblock yet.

### PAKInterface_UpdatePAK

```c
void PAKInterface_UpdatePAK(s32 anUser);
```

No docblock yet.

### PAKInterface_InitUpdateInfo

```c
void PAKInterface_InitUpdateInfo(s32 anUser);
```

No docblock yet.

### PAKInterface_ResetControlBackToCopyPlayer

```c
void PAKInterface_ResetControlBackToCopyPlayer(s32 anUser);
```

No docblock yet.

### PAKInterface_IncPlayerNameCharacter

```c
void PAKInterface_IncPlayerNameCharacter(s32 anUser);
```

No docblock yet.

### PAKInterface_DecPlayerNameCharacter

```c
void PAKInterface_DecPlayerNameCharacter(s32 anUser);
```

No docblock yet.

### PAKInterface_OnCreate

```c
s32 PAKInterface_OnCreate(s32 screenHandle, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

No docblock yet.

### PAKInterface_OnRender

```c
s32 PAKInterface_OnRender(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

No docblock yet.

### PAKInterface_OnAccept

```c
s32 PAKInterface_OnAccept(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

No docblock yet.

### PAKInterface_OnInitialUpdate

```c
s32 PAKInterface_OnInitialUpdate(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

No docblock yet.

### PAKInterface_OnDestroy

```c
s32 PAKInterface_OnDestroy(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

No docblock yet.

### PAKInterface_OnButtonUp

```c
s32 PAKInterface_OnButtonUp(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

No docblock yet.

### PAKInterface_OnRight

```c
s32 PAKInterface_OnRight(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

No docblock yet.

### PAKInterface_OnLeft

```c
s32 PAKInterface_OnLeft(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

No docblock yet.

### PAKInterface_OnCancel

```c
s32 PAKInterface_OnCancel(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
```

No docblock yet.

### PAKInterfaceProc

```c
s32 PAKInterfaceProc(PAKDialogMessage *a, s32 b, s32 c, s32 d, s32 e);
```

No docblock yet.

### PAKInterface_SetInitialScreenMode

```c
void PAKInterface_SetInitialScreenMode(s32 mode);
```

No docblock yet.

---

## Related

- Uses: [pakinterfacescreen](Screens/pakinterfacescreen.md), [scenariosetupscreen](Screens/scenariosetupscreen.md)
- Used By: none
- Related Blobs: none
