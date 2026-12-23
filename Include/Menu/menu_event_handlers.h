#ifndef MENU_MENU_EVENT_HANDLERS_H
#define MENU_MENU_EVENT_HANDLERS_H
#include "types.h"
#include "Menu/built_menu.h"

struct PakOperationLabelItem;
struct FrameSequence;

/* Menu callbacks that resident menu tables refer to by code address. */
s32 CMenuProfile_ProfileModeReturnZero(void);
s32 Character_CreateSelectionMenuGerman(void *screen);
s32 Menu_SelectPakOperationActionLabel(struct PakOperationLabelItem *labelItem);
s32 Pak_OpenMusicPreviewMenu(void *first, void *second, void *third);
s32 Pak_SelectPromptTextGroupThree(struct MenuBuildEntry *field);
s32 Timer_UpdateAlternateActionLabel(struct MenuBuildEntry *field);
s32 Timer_UpdatePreviewKindLabel(struct MenuBuildEntry *field);

#endif
