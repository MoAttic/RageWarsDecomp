#ifndef COMMON_RESPAWN_MENU_ACTOR_H
#define COMMON_RESPAWN_MENU_ACTOR_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/textlayermetrics.h"
#include "Menu/player_settings_text.h"

struct MenuBuildEntry;

struct Player;

struct MenuBuildEntry;

struct MenuRules;
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
s32 Player_FormatPlayerResultScore(struct LayeredText *field, struct MenuRules *holder);
#endif

#endif
