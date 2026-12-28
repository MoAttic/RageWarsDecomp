#ifndef MENU_PAK_PAK_MENU_ENTRIES_H
#define MENU_PAK_PAK_MENU_ENTRIES_H
#include "Common/pak_enter_player_options.h"
struct MenuBuildState;
struct MenuBuildEntry;
extern void Menu_DrawMenuEntries(struct MenuBuildState *menu, s8 *member);
extern void Menu_DrawMenuPanel(struct MenuBuildState *menu, struct MenuBuildEntry *text, s32 relative);

#endif
