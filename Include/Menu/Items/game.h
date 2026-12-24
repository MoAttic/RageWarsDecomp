#ifndef MENU_ITEMS_GAME_H
#define MENU_ITEMS_GAME_H

#include "Menu/player_settings_text.h"
#include "Common/gameplay_settings.h"
#include "Game/game.h"
#include "types.h"
#include "Menu/menu_item_views.h"
#include "Menu/Items/return.h"

struct CPlayerOptions;

extern void Items_ResetPlayerSettings(struct CPlayerOptions *player, s8 controller);
extern void Items_ResetGameOverTimer(MenuBuildState *menuContext);

#endif
