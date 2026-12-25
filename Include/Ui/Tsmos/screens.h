#ifndef UI_TSMOS_SCREENS_H
#define UI_TSMOS_SCREENS_H
#include "types.h"
#include "Ui/Tsmos/Screens/pakinterfacescreen.h"
#include "Ui/Tsmos/Screens/scenariosetupscreen.h"
#include "Ui/ui_address_symbols.h"
#include "Ui/pakinterface_exitscreen.h"
#include "Ui/pakinterface_refreshmiddlenamesforplayername.h"

/* The PAK interface handlers and helpers of screens.c that no other header declares. */
struct Widget;

s32 PAKInterface_OnButtonDebounce(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
s32 PAKInterface_OnDown(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed, s32 fifthArgument);
s32 PAKInterface_OnUp(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed, s32 fifthArgument);
void PAKInterface_InitPlayerMode(s32 anUser);
void PAKInterface_UpdateGroups(s32 anTicks);
void PAKInterface_PressedStart(s32 anUser);
void PAKInterface_CheckPAK(s32 anUser);
s32 PAKInterface_IsPlayerDataListEmpty(s32 anUser);
s32 PAKInterface_FindEmptyPlayerDataSlot(s32 anUser);
s32 PAKInterface_AddPlayerToMiddle(s32 anUser, s32 anIndex);
void PAKInterface_AddPlayerToSpecificMiddleSlot(s32 anUser, s32 anIndex, s32 anSlot);
s32 PAKInterface_RemovePlayerFromMiddle(s32 anUser, s32 anIndex);
s32 PAKInterface_GetPlayerInMiddleSlot(s32 anUser, s32 anIndex);
s32 PAKInterface_FindEmptyMiddleSlot(void);
s32 PAKInterface_IsMiddleListEmpty(void);
void PAKInterface_RefreshMiddleNamesForCopy(s32 anUser);
void PAKInterface_ScrollManagementList(s32 anUser, s32 anDirection);
s32 PAKInterface_CheckForRoomOnPak(s32 anUser, s32 *apResult);
s32 PAKInterface_CalcSaveGameSize(void);
void PAKInterface_PrepareSaveBlockForSave(s32 anUser);
void PAKInterface_PrepareDataAfterLoad(s32 anUser);
void PAKInterface_CopyMiddlePlayersToGlobal(void);
void PAKInterface_CopySpecificMiddlePlayerToGlobal(s32 anSlot);
s32 PAKInterface_SaveGame(s32 anUser);
s32 PAKInterface_LoadGame(s32 anUser, s32 anNote);
s32 PAKInterface_GetNActive(void);
s32 PAKInterface_GetNPlayerInfoActive(void);
s32 PAKInterface_GetNPlayersJoined(void);
void PAKInterface_ReorderGlobalPlayersToSelected(void);
void PAKInterface_InitPlayerInfo(s32 anSlot);
s32 PAKInterface_AddQuickPlayerToGlobal(s32 anUser);
void PAKInterface_RemoveQuickPlayerFromGlobal(s32 anSlot);
s32 PAKInterface_GetGlobalPlayerByMarker(s32 anMarker, s32 anSlot);
s32 PAKInterface_ValidatePAKAgainstGlobal(s32 anUser);
void PAKInterface_UpdatePAK(s32 anUser);
void PAKInterface_ResetControlBackToCopyPlayer(s32 anUser);
s32 PAKInterface_OnCreate(s32 screenHandle, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
s32 PAKInterface_OnRender(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
s32 PAKInterface_OnAccept(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
s32 PAKInterface_OnInitialUpdate(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
s32 PAKInterface_OnDestroy(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
s32 PAKInterface_OnButtonUp(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
s32 PAKInterface_OnRight(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
s32 PAKInterface_OnLeft(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
s32 PAKInterface_OnCancel(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed);
s32 PAKInterfaceProc(struct Widget *a, s32 b, s32 c, s32 d, s32 e);
void PAKInterface_SetInitialScreenMode(s32 mode);
#endif
