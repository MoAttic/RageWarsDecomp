#ifndef FRONTEND_MATCH_H
#define FRONTEND_MATCH_H
#include "Frontend/frontend.h"
#include "Pr/ultratypes.h"
#include "types.h"

s32 Frontend_CloseMatchMenu(void);
s32 Frontend_HandleMatchMenuMessage(void);
s32 Match_ClearGermanLoadingHints(void);
s32 Match_HandleMatchMessage(void);
#if defined(VERSION_EU_X)
s32 Match_DispatchEuxMatchMenuEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
#endif
#if defined(VERSION_US) || defined(VERSION_US_REV1)
s32 Frontend_DispatchMatchMenuEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
#endif
#if defined(VERSION_DE)
s32 Menu_DispatchGermanMatchMenuEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
#endif
#if defined(VERSION_EU)
s32 Match_DispatchEuMatchMenuEvent(MenuWidget *pThis, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra);
#endif

#endif
