#ifndef FRONTEND_RESIDENT_H
#define FRONTEND_RESIDENT_H
#include "Common/actor_definition.h"
#include "Pr/ultratypes.h"
#include "types.h"

extern s32 Frontend_AcknowledgePage67Event(void);
extern s32 Frontend_HandlePage67Choice(void);
extern s32 Frontend_IgnorePage67Event(void);
extern s32 Frontend_FreePage67Screen(void);
extern s32 Frontend_ClearPage67ModeFlag(void);
extern s32 Frontend_UpdatePage67Exit(s32 element, s32 eventId, s32 event);
#if !(defined(VERSION_US))
s32 Frontend_DispatchResidentActorEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree);
#endif
#if defined(VERSION_US)
s32 Frontend_DispatchResidentActorTableEvent(ActorDefinitionHeader *actor, s32 event, s32 eventArg2, s32 eventArg3, s32 eventArg4);
#endif

#endif
