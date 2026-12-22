#ifndef AI_WEAPONSELECT_H
#define AI_WEAPONSELECT_H
#include "types.h"
#include "Ai/Player/player_getammocapacity.h"
struct Player;
extern s32 Player_GetAmmoCapacity(struct Player *actor, s32 index, s32 capacityMode);
#endif
