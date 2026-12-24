#ifndef ACHIEVE_PRESET_AND_WEAPON_UNLOCK_VIEWS_H
#define ACHIEVE_PRESET_AND_WEAPON_UNLOCK_VIEWS_H
#include "types.h"
#include "Common/weapon_unlock_presets.h"
#include "Achieve/weapon_unlock_records.h"
typedef struct PresetTable PresetTable;

/**
 * Per level data record with its weapon preset rows.
 * @behavior Readers MUST treat the preset rows as starting right after the weapon ids.
 */
struct PresetTable {
    u16 reservedHalf; /* not read by the game code */
    u16 challengeNumber; /* number that selects the level's challenge text */
    u8 characterKind; /* character of the trial */
    u16 weaponItemIds[8]; /* item ids of the trial weapons, 1219 and above */
    PresetRow rows[1]; /* preset rows, 20 presets each */
};
#endif
