#ifndef AI_CTEAMSELECT_LAYOUTS_H
#define AI_CTEAMSELECT_LAYOUTS_H
#include "types.h"

/**
 * The weapon list of a player as the weapon wheel sees it.
 * @behavior The weapon wheel reads a player's twenty two weapons and its current weapon through this layout.
 */
struct TeamWeaponPlayer {
    u8 pad0[((char *)&((Player *)0)->weaponSlots - (char *)0)];
    CWeapon m_WeaponList[22];
    s16 m_CurrentWeapon;
};
#endif
