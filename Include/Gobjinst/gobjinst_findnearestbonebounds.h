#ifndef GOBJINST_GOBJINST_FINDNEARESTBONEBOUNDS_H
#define GOBJINST_GOBJINST_FINDNEARESTBONEBOUNDS_H
#include "Engine/actor_state_bits.h"
struct LevelPlacedActorRecord;
struct Node75;
void Gobjinst_InitializePlacedActor(void *actorStorage, struct LevelPlacedActorRecord *placement, struct Node75 *mode,s32 index);
extern void *g_actorTypeOperations[];

#endif
