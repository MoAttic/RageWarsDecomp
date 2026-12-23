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

#endif
