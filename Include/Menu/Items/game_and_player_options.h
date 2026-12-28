#ifndef MENU_ITEMS_GAME_AND_PLAYER_OPTIONS_H
#define MENU_ITEMS_GAME_AND_PLAYER_OPTIONS_H
#include "Menu/player_settings_text.h"
#include "Common/player_settings.h"
#include "MenuChoice/frontend_initplaymodemenu.h"
#include "Game/game.h"
#include "types.h"
#include "Menu/menu_item_views.h"
#include "Menu/Items/return.h"
/* The default-name routine sits at different addresses in the PAL and non-PAL builds. */
#if defined(VERSION_EU) || defined(VERSION_EU_X)

#define PLAYER_SET_DEFAULT_NAME(p) Items_CopyDefaultLocalizedPlayerName((PlayerSettings *)(p))
#else

#define PLAYER_SET_DEFAULT_NAME(p) Items_SetDefaultPlayerName(p)
#endif
/**
 * Resets a player's options to defaults: controls back to their default values, the controller index kept, and the default name set.
 * @param player Player options record to reset.
 * @param controller Controller index to keep.
 */
static __inline__ void PlayerOptions_Reset(PlayerSettings *player, s8 controller) {
    player->enabled = 0;
    player->horizAnalog = 134;
    player->vertAnalog = 132;
    player->controlSide = 0;
    player->controlType = 0;
    player->lookSpring = 1;
    player->autoAim = 0;
    player->slot = controller;
    player->character = 0;
    player->weaponSelect = 0;
    player->handicap = 0;
    player->variant = 0;
    player->bossKind = 0;
    player->active = 0;
    PLAYER_SET_DEFAULT_NAME((u8 *)player);
}

#if (defined(VERSION_EU) || defined(VERSION_EU_X))
extern s16 g_playerResultScoreFields[];
#endif

#if (defined(VERSION_EU) || defined(VERSION_EU_X))
extern s16 g_playerRewardScoreFields[];
#endif

extern const char g_gamePersistentData[];


extern s32 Player_OpenPlayerDialog(void *entry, struct MenuBuildEntry *holder);


#endif
