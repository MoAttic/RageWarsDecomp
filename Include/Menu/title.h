#ifndef MENU_TITLE_H
#define MENU_TITLE_H
#include "types.h"
#include "Common/actor_definition.h"
extern s32 Menu_UpdateTitleButtonScreen(void);
extern s32 Menu_CancelTitleButtonScreen(void);
extern s32 Menu_HandleTitleButtonChoice(void);
extern s32 Menu_DispatchTitleButtonTableEvent(ActorDefinitionHeader *actor, s32 event, s32 eventData0, s32 eventData1, s32 eventData2);
extern s32 Menu_DispatchTitleButtonOffsetEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
extern s32 Menu_DispatchTitleButtonColumnEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
extern s32 Menu_DispatchTitleButtonEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
#endif
