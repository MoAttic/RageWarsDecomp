#ifndef AI_PLAYER_PLAYER_UPDATEFRAGTAGSELECTION_DATA_PLAYER_UPDATEFRAGTAGSELECTION_DATA_H
#define AI_PLAYER_PLAYER_UPDATEFRAGTAGSELECTION_DATA_PLAYER_UPDATEFRAGTAGSELECTION_DATA_H
#include "types.h"
#include "Common/small_records.h"

#include "types.h"

extern void Playerai_ApplyPeriodicHazardDamage(s32 player, s32 damageSource);
extern s32 Playerai_IsRoundEndState(void *actorObject);
extern s32 Playerai_CountActivePlayers(char *object);

#endif
