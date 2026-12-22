#ifndef WEAPON_WEAPON_H
#define WEAPON_WEAPON_H
#include "types.h"
struct WeaponFireState;
int Weapon_GetIndexedTableValue(int tableIndex);
struct Player;
extern void Weapon_InitializeChargeAndLoopSound(struct Player *actorView, struct WeaponFireState *fireState);

extern s32 g_weaponLockedNoticeText[];
#endif
