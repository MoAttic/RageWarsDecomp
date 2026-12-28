#ifndef MENU_PAK_STATUS_H
#define MENU_PAK_STATUS_H
#include "types.h"
struct MenuBuildEntry;
extern s32 Status_FormatRightAlignedPreviewName(struct MenuBuildEntry *item);
extern s32 Status_UpdateStatusText(struct MenuBuildEntry *item);
extern unsigned char g_controllerPakPreviewNameLastCharacter;
#endif
