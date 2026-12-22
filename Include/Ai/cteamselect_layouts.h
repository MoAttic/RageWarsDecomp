#ifndef AI_CTEAMSELECT_LAYOUTS_H
#define AI_CTEAMSELECT_LAYOUTS_H
#include "types.h"

struct TeamWeaponPlayer {
    u8 pad0[((char *)&((Player *)0)->weaponSlots - (char *)0)];
    CWeapon m_WeaponList[22];
    s16 m_CurrentWeapon;
};
#endif
