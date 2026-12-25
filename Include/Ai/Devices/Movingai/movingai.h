#ifndef AI_DEVICES_MOVINGAI_MOVINGAI_H
#define AI_DEVICES_MOVINGAI_MOVINGAI_H
#include "types.h"
#include "Common/small_records.h"


struct Params;
struct Node75;
/**
 * Effect parameters made of a vector and a ground polygon.
 * @behavior A spawned effect takes its offset and its owner from these parameters.
 */
struct Params {
    Triple v;
    struct Node75 *owner;
};
typedef struct Params Params;

struct ActorMotionState;
struct Dest;
struct LevelActor;
struct LevelActor;
struct Trigger;
extern void MovingAI_UpdateTriggerDelay(struct LevelActor *actor, struct ActorMotionState *motionState);
extern void MovingAI_RequestInactiveOnEvent(void *a, struct WeaponEventSource *b);
extern void MovingAI_SetActorStateActive(void *actor);
extern void MovingAI_ClearActorStateActive(void *actor);
extern void MovingAI_InitializeDeviceHealth(struct LevelActor *actor, struct Dest *deviceState);
extern void Triggered_StartTriggerAnimation(void *actor, void *motionState, struct Trigger *trigger);
extern void Triggered_ClearCollisionAndActivate(struct LevelActor *actor);
extern void Triggered_DeactivateForSequence(struct LevelActor *actor, s32 *sequenceFlags);
extern void Triggered_ResetMotionState(void *object, void *state);
#endif
