#ifndef MENU_OPTIONTRANSITION_H
#define MENU_OPTIONTRANSITION_H
#include "types.h"
extern s32 Menu_CreateOptionsImageTransition(void);
extern s32 Menu_DestroyOptionsImageTransition(void);
extern s32 Menu_DrawOptionsImageTransition(s32 element, s32 eventId, s32 event);
extern s32 Menu_StartOptionsImageTransition(void);
extern s32 Menu_HandleOptionsTransitionRequest(void *first, void *second, u32 event, s32 value);
extern s32 Menu_RequestOptionsImageTransition(void);
extern s32 Menu_ConsumeOptionsTransitionEvent(void);
extern s32 Menu_DispatchOptionsTransitionEvent(void *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
#endif
