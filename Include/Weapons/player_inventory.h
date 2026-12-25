#ifndef WEAPONS_PLAYER_INVENTORY_H
#define WEAPONS_PLAYER_INVENTORY_H
#include "types.h"
/**
 * A player record as the level weapon grant receives it.
 * @behavior The grant MUST read the player settings and fill the weapon slots of this record.
 */
typedef struct WeaponPlayer WeaponPlayer;
/**
 * Grants the weapons listed in the level data to a player.
 * @behavior Only an enabled, unlocked player receives the weapons.
 * @param player Player whose weapon slots are filled.
 */
extern void Achieve_EnableLevelWeapons(WeaponPlayer *player);
#endif
