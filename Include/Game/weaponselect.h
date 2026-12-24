#ifndef GAME_WEAPONSELECT_H
#define GAME_WEAPONSELECT_H
#include "types.h"
#include "Common/weapon_select_brain.h"
#include "Common/brain.h"
typedef struct WeaponSelectBrain WeaponSelectBrain;
/**
 * The brain as weapon selection sees it.
 * @behavior Selection MUST reset the action delay when it picks another weapon.
 */
struct WeaponSelectBrain {
    /** The brain. @behavior Its player MUST be non null. */
    Brain brain;
};
struct AiController;
#endif
