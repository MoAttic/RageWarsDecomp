#ifndef ENGINE_TRIGGER_LINKS_H
#define ENGINE_TRIGGER_LINKS_H
#include "types.h"
#include "Common/level_actor.h"
#include "Common/listheader.h"
#include "Common/vector4f.h"
#include "Common/world.h"
#include "Engine/link.h"
struct LevelActor;
struct LinkTriggerRecord;
struct Player;
struct Shared_Actor;
extern void Link_DispatchTrigger(Trigger *trigger);
extern void Link_DispatchActorLinks(struct Shared_Actor *actor, s32 event, void *context);
extern void Link_DispatchObjectLinks(s32 actorAddress, s32 event, void *actor);
extern void Link_ActivateTrigger(TriggerActivationView *trigger);
extern void Link_DispatchTriggerExit(WorldTrigger *trigger);
extern void Link_ClearActorFlagMask(struct LevelActor *object);
extern void Link_SetActorFlagMask(LevelActor *actor);
extern void Link_RequestOwnerTrack(s32 owner, s32 triggerEvent, s32 trackId);
extern void Link_RequestGlobalTrack(s32 trackId);
extern void Link_CaptureActorTransform(TriggerActorTransformView *actor, TriggerTargetTransformView *transform);
extern void Link_DispatchTriggerAudio(s32 actorAddress, s32 event, Trigger *trigger);
extern void Link_DeactivateActorState(struct Shared_Actor *actor, s32 *stateFlags);
extern void Link_PlayTriggerSoundCallback(int platform, int triggerEvent, struct LinkTriggerRecord *trigger);
extern void Link_SelectTriggerMusic(struct LinkTriggerRecord *trigger);
extern void Link_PlayTriggerSound(struct LinkTriggerRecord *trigger);
extern void Link_SetTriggerTrackCallback(int platform, int triggerEvent, struct LinkTriggerRecord *trigger);
extern void Link_SetTriggerTrack(struct LinkTriggerRecord *trigger);
extern void Link_ClearActorStateBit(struct Shared_Actor *actor);
extern void Link_SetActorStateBit(Shared_Actor *object);
extern void Link_DispatchMatchingTriggers(Trigger *triggers, s32 count, s32 require, s32 enter, s32 exclude, s32 group, struct Player *arg);
extern s32 Link_CheckTriggerMessage(LinkTriggerMessageView *trigger, struct Player *player);
#endif
