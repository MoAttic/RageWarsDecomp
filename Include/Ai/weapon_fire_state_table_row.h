#ifndef AI_WEAPON_FIRE_STATE_TABLE_ROW_H
#define AI_WEAPON_FIRE_STATE_TABLE_ROW_H
#include "types.h"

/* One fire state of a weapon: the state id, its enter and update callbacks, the sound it plays
 * and its scale and mode. The first row of a table holds the callback table pointer in place
 * of a state id; the last row has state id -1. */
/**
 * One fire state row of a weapon.
 * @behavior A weapon moves through its fire states by these rows, each with its handlers, sound and mode.
 */
typedef struct WeaponFireStateTableRow {
    u32 state;
    void *enter;
    void *update;
    s32 unusedBeforeSoundId;
    s32 soundId;
    f32 scale;
    s32 mode;
    s32 unusedAfterMode;
} WeaponFireStateTableRow;

extern WeaponFireStateTableRow k_weaponFireStateTable[5];

#endif
