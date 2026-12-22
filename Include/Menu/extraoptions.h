#ifndef MENU_EXTRAOPTIONS_H
#define MENU_EXTRAOPTIONS_H
#include "types.h"
extern void Menu_ApplyExtraOptionFlags(void);
extern void Menu_RefreshExtraOptionLocks(void);
extern void Menu_OpenOptionsKeypad(void);
extern void Menu_AdvanceTextRows(void);
extern s32 Menu_OpenRuleToggleScreen(void *window);
extern void Menu_ShowExtraOptionsPanel(void);
extern void Menu_ScrollOptionsKeypad(void);
extern s32 Menu_DestroyExtraOptionsMenu(void);
extern s32 Menu_UpdateExtraOptionsMenu(void);
extern s32 Menu_HandleEuxExtraOptionsChoice(void);
extern s32 Menu_HandleGermanExtraOptionsChoice(void);
extern s32 Menu_HandleExtraOptionsChoice(void);
extern s32 Menu_ConfirmExtraOptions(void);
extern s32 Menu_DispatchExtraOptionsEvent(void *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
#endif
