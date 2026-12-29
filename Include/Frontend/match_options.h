#ifndef FRONTEND_MATCH_OPTIONS_H
#define FRONTEND_MATCH_OPTIONS_H
#include "Pr/ultratypes.h"
#include "types.h"

int Frontend_ClearEuxLoadingHints(void);
s32 Frontend_ClearLoadingHints(void);
extern void Frontend_SyncMatchJoinSlots(s32);
extern void Frontend_LoadMatchOptionWidgets(void);
extern void Frontend_StoreMatchOptionWidgets(void);
extern s32 Frontend_DispatchMatchOptionsEvent(void *element, s32 event, s32 source, s32 parameter, s32 value);
s32 Frontend_ActivateMatchOptionAction(void);
s32 Frontend_DestroyMatchOptions(void);
s32 Frontend_ExitMatchOptions(void);
s32 Frontend_RefreshMatchSlotsOnZeroEvent(void *first, void *second, void *third, s32 fourth);
s32 Frontend_RefreshMatchSlotsOnZeroEventAlt(void *first, void *second, void *third, s32 fourth);
s32 Frontend_ResetMatchOptionOnEvent(s32 element, s32 eventId, u32 eventData, s32 eventValue);
s32 Frontend_ReturnMatchOptionsEventZero(void);
extern s32 Frontend_CreateMatchOptions(void *root);
#if defined(VERSION_EU)
s32 Frontend_ClearEuLoadingHints(void);
#endif

#endif
