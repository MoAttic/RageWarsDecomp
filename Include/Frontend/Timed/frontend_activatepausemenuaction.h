#ifndef FRONTEND_TIMED_FRONTEND_ACTIVATEPAUSEMENUACTION_H
#define FRONTEND_TIMED_FRONTEND_ACTIVATEPAUSEMENUACTION_H
#include "Frontend/frontend.h"
extern s32 Frontend_ActivatePauseMenuAction(void);
extern s32 Frontend_CreatePauseConfirmation(struct MenuWidget *window);

extern s32 Frontend_CreateTimedMenu(struct MenuWidget *window);

extern s32 Timed_UpdateTimedScreen(void);

extern s32 Timed_DestroyPauseConfirmation(void);

extern s32 Timed_FinishPauseConfirmationTransition(s32 element, s32 eventId, s32 event);

extern s32 Timed_SetConfirmationInputMode(void);
#endif
