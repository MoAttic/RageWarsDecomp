#ifndef ACHIEVE_WEAPON_UNLOCK_RECORDS_H
#define ACHIEVE_WEAPON_UNLOCK_RECORDS_H
#include "types.h"

/**
 * Availability of one inventory slot.
 * @behavior Each slot records whether its weapon is available and which model slot supplies it.
 */
struct InventorySlot {
    u8 available;
    u8 slot;
};

typedef struct InventorySlot InventorySlot;

/**
 * Model field used by weapon unlocks.
 * @behavior Weapon unlock code reads a reserved word of the model through this layout.
 */
struct WeaponUnlockModelView {
    char pad0[0x4C];
    int reservedWord;
};

typedef struct WeaponUnlockModelView WeaponUnlockModelView;

#endif
