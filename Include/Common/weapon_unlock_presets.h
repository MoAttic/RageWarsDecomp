#ifndef COMMON_WEAPON_UNLOCK_PRESETS_H
#define COMMON_WEAPON_UNLOCK_PRESETS_H
#include "types.h"
struct WeaponUnlockProfileView;
/**
 * @behavior Partial view of a player profile exposing the present flag at 0x78, the profile index and the locked flag.
 */
struct WeaponUnlockProfileView {
    char p[120];
    u8 present;
    char p2[6];
    s8 profileIndex;
    char p3[17];
    u8 locked;
};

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

struct WeaponUnlockPlayerView;
struct WeaponUnlockProfileView;



struct PresetTable;
typedef struct PresetTable PresetTable;

struct WeaponUnlockProfileView;
typedef struct WeaponUnlockProfileView WeaponUnlockProfileView;

struct WeaponUnlockPlayerView;
typedef struct WeaponUnlockPlayerView WeaponUnlockPlayerView;


#include "Weapons/player_inventory.h"
#endif
