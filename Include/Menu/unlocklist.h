#ifndef MENU_UNLOCKLIST_H
#define MENU_UNLOCKLIST_H
#include "types.h"
#include "Frontend/frontend.h"
extern s32 Menu_CreateUnlockGatedListScreen(void *window);
extern s32 Menu_FreeScrollingChoiceScreen(void);
extern s32 Menu_WrapScrollingChoiceNodes(void);
extern s32 Menu_UpdateScrollingChoiceScreen(void);
extern s32 Menu_CancelScrollingChoiceScreen(void);
extern s32 Menu_HandleScrollingChoice(void);
extern s32 Menu_DispatchSettingsColumnEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
extern s32 Menu_DispatchScrollingChoiceEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
extern s32 Menu_DispatchSettingsTableEvent(MenuWidget *pThis, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra);
extern s32 Menu_CreateTitleButtonScreen(void *list);
extern s32 Menu_FreeTitleButtonScreen(void);
extern s32 Menu_WrapTitleButtonScreenNodes(void);
extern s32 Menu_WrapSettingsNodePair(void);
#endif
