#ifndef FRONTEND_PAK_H
#define FRONTEND_PAK_H
#include "Menu/built_menu.h"
#include "Pr/ultratypes.h"
#include "types.h"

struct MenuBuildEntry;
struct MenuBuildState;

s32 Pak_OpenPakChannel(s32 entry, MenuBuildState *menu);
s32 Pak_OpenPakStatusPrompt(void *menuContext, MenuBuildState *menu);
s32 Pak_CancelPakAction(s32 entry, MenuBuildState *action);
s32 Pak_SelectPakLoadHeading(struct MenuBuildEntry *field);
s32 Pak_CheckPakActionChange(struct MenuBuildState *record);
void Pak_SelectPakOperationZero(void);
void Pak_SelectPakOperationOne(void);
void Pak_SelectPakOperationTwo(void);
void Pak_SelectPakOperationThree(void);
void Pak_SelectPakOperationFour(void);
s32 Pak_SelectPakOperationTextOne(struct MenuBuildEntry *field);
s32 Frontend_SelectPakOperationTextTwo(struct MenuBuildEntry *field);
s32 Frontend_SelectPakOperationTextThree(struct MenuBuildEntry *field);
s32 Frontend_SelectPakOperationTextFour(struct MenuBuildEntry *field);
s32 Frontend_SelectPakOperationTextFive(struct MenuBuildEntry *field);
s32 Frontend_SelectPakConfirmationLabel(struct MenuBuildEntry *field);

#endif
