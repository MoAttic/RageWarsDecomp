#ifndef ACHIEVE_PRESET_AND_WEAPON_UNLOCK_VIEWS_H
#define ACHIEVE_PRESET_AND_WEAPON_UNLOCK_VIEWS_H
#include "types.h"
#include "Common/weapon_unlock_presets.h"
#include "Achieve/weapon_unlock_records.h"
typedef struct PresetTable PresetTable;
/**
 * Table of preset rows of a level.
 * @behavior The preset reader finds the rows of presets behind the table header through this layout.
 */
struct PresetTable {
    u16 reservedHalf;
    u16 challengeNumber;
    u8 characterKind;
    u16 weaponItemIds[8];
    PresetRow rows[1];
};
#endif
