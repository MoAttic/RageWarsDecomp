#ifndef FRONTEND_PLAYERCOUNT_H
#define FRONTEND_PLAYERCOUNT_H
#include "Pr/ultratypes.h"
#include "types.h"

extern s32 Frontend_DispatchPlayerCountEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
s32 Frontend_CancelPlayerCount(void);
int Frontend_ConfirmPlayerCount(void);
s32 Frontend_DecreasePlayerCount(void *first, void *second, void *third, s32 fourth);
s32 Frontend_DestroyPlayerCountScreen(void);
s32 Frontend_IncreasePlayerCount(void *menuObject, void *unusedEvent, void *unusedContext, s32 press);
s32 Frontend_UpdatePlayerCountScreen(void);
s32 Frontend_CreatePlayerCountScreenEux(void *window);
s32 Frontend_CreatePlayerCountScreenDe(s32 root);
#if defined(VERSION_EU)
s32 Frontend_CreatePlayerCountScreenEu(void *window);
#endif
#if defined(VERSION_US) || defined(VERSION_US_REV1)
s32 Frontend_CreatePlayerCountScreen(s32 screenData);
#endif

#endif
