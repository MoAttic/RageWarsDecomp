#ifndef MENU_ITEMS_GAME_H
#define MENU_ITEMS_GAME_H

#include "Common/player_settings.h"
#include "Menu/player_settings_text.h"
#include "MenuChoice/frontend_initplaymodemenu.h"
#include "Game/game.h"
#include "types.h"
#include "Menu/menu_item_views.h"
#include "Menu/Items/return.h"


extern void Items_ResetPlayerSettings(PlayerSettings *player, s8 controller);
extern void Items_ResetGameOverTimer(MenuBuildState *menuContext);

#endif
