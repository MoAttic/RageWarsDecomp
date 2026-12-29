#ifndef FRONTEND_JOIN_H
#define FRONTEND_JOIN_H
#include "Common/actor_definition.h"
#include "Frontend/frontend.h"
#include "Pr/ultratypes.h"
#include "types.h"

extern s32 Join_CountOpenPlayerSlots(void);
extern void Join_SeatJoinRequests(void);
extern s32 Join_ScoreJoinRequestEntries(void);
extern s32 Join_FindJoinModelIndex(s32, s32);
extern void Join_UpdateJoinRequestDisplay(s32);
extern s32 Join_GetJoinRequestRank(void);
extern void Join_RandomizeJoinRequestEntries(s32, s32);
s32 Join_CountUsedSlots(void);
extern void Join_ResetJoinRequestEntries(void);
#if !(defined(VERSION_US))
s32 Frontend_SelectPreviousJoinModel(void *element, void *eventId, void *eventPayload, s32 event);
#endif
#if !(defined(VERSION_US))
s32 Frontend_SelectNextJoinModel(void *element, void *eventId, void *eventPayload, s32 event);
#endif
s32 Join_GetJoinRankThreshold(s32 column, s32 row);
s32 Join_DestroyJoinOptionsMenu(void);
s32 Join_PulseJoinSelectionHighlight(void *element, void *eventId, s32 delta);
s32 Join_RequestJoinOptionsExit(void);
s32 Join_RequestJoinOptionsExitAlternate(void);
s32 Join_SelectPreviousJoinRow(s32 element, s32 eventId, s32 eventPayload, s32 eventValue);
s32 Join_SelectNextJoinRow(s32 unusedObject, s32 unusedEvent, s32 unusedEventData, s32 eventValue);
s32 Join_CycleJoinRequestRank(s32 element, s32 eventId, u32 eventData, s32 eventValue);
#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
s32 Join_DispatchJoinOptionsEvent(MenuWidget *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
#endif
#if defined(VERSION_US)
s32 Frontend_DispatchUsJoinOptionsEvent(ActorDefinitionHeader *actor, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
#endif
#if defined(VERSION_EU)
s32 Join_DispatchEuJoinOptionsEvent(ActorDefinitionHeader *actor, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
#endif
#if defined(VERSION_US)
s32 Join_CreateUsJoinOptionsMenu(void *root);
#endif
#if defined(VERSION_US)
s32 Join_SelectPreviousUsJoinModel(void *sender, void *context, void *argument, s32 event);
#endif
#if defined(VERSION_US)
s32 CJoinCharacter_CycleModelSelection(void *element, void *eventId, void *eventPayload, s32 event);
#endif
#if defined(VERSION_US_REV1)
s32 Frontend_CreateCourseOptionsMenu(void *root);
#endif

#endif
