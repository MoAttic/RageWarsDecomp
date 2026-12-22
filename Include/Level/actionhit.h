#ifndef LEVEL_ACTIONHIT_H
#define LEVEL_ACTIONHIT_H
#include "Common/breakable_hits.h"
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/vector.h"

extern void Action_EnableTriggerActor(struct Trigger *trigger);
extern void Action_DisableTriggerActor(struct Trigger *trigger);
extern void Action_SetEnterHandler(void *ownerActor, struct Dest *enterHandler);

extern void Events_DispatchCallback(void *sourceActor, void *targetActor, s32 eventKind, CVector3 eventPosition, ResourceManagerState eventParams);
#endif
