#ifndef GAME_WEAPONSELECT_H
#define GAME_WEAPONSELECT_H
#include "types.h"
#include "Common/weapon_select_brain.h"
struct SharedPlayer;
/**
 * Brain fields used to select a weapon.
 * @behavior Weapon selection reads the player and the switch timer through this layout.
 */
struct WeaponSelectBrain {
    struct SharedPlayer *player;
    char pad4[0x2E0];
    s32 switchTimer;
};
struct AiController;
#endif
