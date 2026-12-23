#ifndef COMMON_WEAPON_UNLOCK_PRESETS_H
#define COMMON_WEAPON_UNLOCK_PRESETS_H
#include "types.h"
struct PresetRow;
typedef struct PresetRow PresetRow;

struct Preset;
/**
 * @behavior Single weapon preset stored as a 42 byte record.
 */
struct Preset {
    u8 bytes[42];
};

struct Preset;
typedef struct Preset Preset;

struct PresetRow;
/**
 * @behavior Row of twenty weapon presets.
 */
struct PresetRow {
    Preset presets[20];
};

struct PresetTable;



struct PresetTable;
typedef struct PresetTable PresetTable;


#include "Weapons/player_inventory.h"
#endif
