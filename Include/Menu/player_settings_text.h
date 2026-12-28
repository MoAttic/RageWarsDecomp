#ifndef MENU_PLAYER_SETTINGS_TEXT_H
#define MENU_PLAYER_SETTINGS_TEXT_H
#include "types.h"
#include "Common/player_settings.h"
#include "Common/textlayermetrics.h"
#include "Menu/built_menu.h"
struct Player;
struct OwnerCMenuProfileUpdateProfileModeLabel;
/* The record the settings screens edit when the menu has no player. */
extern PlayerSettings g_playerPartnerNameFallback;
struct Player;



#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
s32 Items_FormatPackedGameOption(struct MenuBuildEntry *field);
#endif

extern u8 *g_packedGameOptionZeroText[];
extern u8 *g_opacityOpaqueText[];
extern const char g_fmtDecPadShort[];
#endif
