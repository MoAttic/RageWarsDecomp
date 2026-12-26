#ifndef MENU_PAK_STATUS_H
#define MENU_PAK_STATUS_H
#include "types.h"
struct Field;
extern s32 Status_FormatRightAlignedPreviewName(struct Field *item);
extern s32 Status_UpdateStatusText(struct Field *item);
extern unsigned char g_controllerPakPreviewNameLastCharacter;
#endif
