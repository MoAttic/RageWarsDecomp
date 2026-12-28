#ifndef COMMON_GAMEPLAY_SETTINGS_H
#define COMMON_GAMEPLAY_SETTINGS_H
#include "types.h"
#include "MenuChoice/frontend_initplaymodemenu.h"
struct Shared_PlayerSettingsRecord;
typedef struct Shared_PlayerSettingsRecord Shared_PlayerSettingsRecord;
/**
 * @behavior Settings record of one player in the match, 0x96 bytes holding results scores, owned weapons, loadout levels, character, costume, name, team and control mode.
 */
struct Shared_PlayerSettingsRecord {
    s16 totalSuicide;
    s16 totalDeaths; /* +0x02: results halfword, Player_FormatPlayerResultHalfword */
    s16 score; /* +0x04: end-of-match reward statistic */
    s16 resultScore; /* +0x06: results ordering score */
    s16 resultAlternate; /* +0x08: alternate results ordering score */
    s16 totalSnipes;
    s16 whoTaggedMe[8]; /* +0x0C */
    s16 whoITagged[8];
    s16 whoKilledMe[8];
    s16 whoIKilled[8];
    u8 weapons[22]; /* +0x4C: owned flag per weapon id (results weapon menu) */
    u8 loadoutLevels[22]; /* +0x62: level at which each owned item is equipped */
    u8 enabled; /* +0x78: Frontend_ApplyModeChoice ROM joining-player stores */
    u8 horizAnalog; /* +0x79 */
    u8 vertAnalog;
    s8 controlType;
    u8 controlSide;
    u8 lookSpring;
    u8 autoAim;
    u8 slot; /* +0x7F: Frontend_ApplyModeChoice ROM slot-number stores */
    s8 character; /* +0x80: src/Playerai_HandlePlayerDeath_GameplaySettings.c */
    u8 variant; /* +0x81: selected costume, Menu_ApplySlotValueGfx_FrontendDrawmodelpreview */
    u8 weaponSelect; /* +0x82 */
    u8 handicap;
    u8 name[13]; /* +0x84: localized player label, through +0x90. */
    u8 locked; /* +0x91: results-screen human/bot selector */
    u8 rank; /* +0x92: joining request byte 2 (request kind+1, team, rank) */
    u8 team; /* +0x93: team index 0..2, joinTeamName(team * 17 + ...) */
    u8 controlMode; /* +0x94: set by opponent kind when stage opponents are placed */
    u8 active; /* +0x95: src/Playerai_HandlePlayerDeath_GameplaySettings.c */

};

/* The four per-player records of the match being set up. */
extern struct Shared_PlayerSettingsRecord g_playerSettings[];
#endif
