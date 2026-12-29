#ifndef FRONTEND_TIMED_H
#define FRONTEND_TIMED_H
#include "Pr/ultratypes.h"
#include "types.h"

struct MenuWidget;

extern s32 Frontend_ActivatePauseMenuAction(void);
extern s32 Frontend_CreatePauseConfirmation(struct MenuWidget *window);
extern s32 Frontend_CreateTimedMenu(struct MenuWidget *window);
extern s32 Timed_UpdateTimedScreen(void);
extern s32 Timed_DestroyPauseConfirmation(void);
extern s32 Timed_FinishPauseConfirmationTransition(s32 element, s32 eventId, s32 event);
extern s32 Timed_SetConfirmationInputMode(void);
extern s32 Frontend_ConsumeConfirmationEvent(void);
extern s32 Frontend_ReturnConfirmationEventZero(void);
extern s32 Frontend_ConsumePauseMenuEvent(void);
extern s32 Frontend_ResumeMatchOnInput(void *first, void *second, u32 event, s32 value);
s32 Frontend_DispatchPauseMenuEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
s32 Frontend_DispatchConfirmationEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);

#endif
