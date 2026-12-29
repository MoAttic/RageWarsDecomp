#ifndef AI_DEVICES_DAMAGEAI_H
#define AI_DEVICES_DAMAGEAI_H
#include "Common/animationtriggerdefinition.h"
#include "Common/level_actor.h"
#include "Common/rec.h"
#include "Pr/ultratypes.h"
#include "types.h"

struct ActorMotionState;
struct BreakableHitContext;
struct LevelActor;

extern int DamageAI_GetActivationSound(void *owner);
extern void DamageAI_ClearCollisionFlagsOnHit(struct BreakableHitContext *breakableHitContext, struct ActorMotionState *hitState);
extern int DamageAI_GetDefinitionValue(void *object);
extern void DamageAI_InitializeDispatch(struct LevelActor *source, void *dest);
extern int DamageAI_GetActivationMode(void *actor);
#if !(defined(VERSION_DE) || defined(VERSION_EU))
void DamageAI_ApplyHitEuropeanExtended(Damageable *damageable, Health *health, Hit *hit);
#endif
#if defined(VERSION_EU)
void DamageAI_ApplyHitEuropean(Damageable *damageable, Health *health, Hit *hit);
#endif
#if defined(VERSION_DE)
void DamageAI_ApplyHitGerman(Damageable *damageable, Health *health, Hit *hit);
#endif
void DamageAI_RequestCurrentActorState(LevelActor *actor, void *requestContext);
void DamageAI_InvokeOwnerCallback(void *callbackContext, ActorMotionState *callbackOwner);
void DamageAI_ActivateActor(Obj5324 *actor, s32 *activationContext);

#endif
