#ifndef MENU_MISC_PLAYERSTATE_H
#define MENU_MISC_PLAYERSTATE_H
#include "types.h"
#include "Common/shared_debugfield.h"
#include "Engine/control.h"
#include "Menu/built_menu.h"
#include "Menu/playersettings.h"
extern void CMenuProfile_ActivateFirstConfirmingPlayer(void);
extern ControllerProfile *CMenuProfile_FindConfirmingController(s32 *out);
extern s32 CMenuProfile_CountReadyConnectedPlayers(void);
extern void CMenuProfile_ResetRoundEndDelay(void);
extern s32 CMenuProfile_UpdateRoundEndDelay(void);
extern s32 CMenuProfile_SetFirstResultLabel(MenuBuildEntry *labelItem);
extern s32 CMenuProfile_SetSecondResultLabel(MenuBuildEntry *labelItem);
extern s32 CMenuProfile_ControllerSelectionReturnZero(void);
extern s32 CMenuProfile_HasRoundProgress(void);
extern s32 CMenuProfile_ResetPlayerControllerProfile(s32 entry, MenuBuildState *menu);
extern s32 CMenuProfile_HasSavedRoundProgress(void);
extern s32 CMenuProfile_AdjustControllerSelection(void *menuItem, void *menuContext);
extern s32 CMenuProfile_GameSpeedReturnZero(void);
extern s32 CMenuProfile_HasDialogRoundProgress(void);
extern s32 CMenuProfile_OpenPrimaryPlayerDialog(void *entry, MenuBuildState *menuContext);
extern s32 CMenuProfile_OpenAlternatePlayerDialog(void *entry, MenuBuildState *menuContext);
extern s32 CMenuProfile_AdjustGameSpeedFactor(void *menuItem, struct MenuBuildState *obj);
extern s32 CMenuProfile_UpdateGameSpeedLabel(Shared_DebugWidget *widget);
#endif
