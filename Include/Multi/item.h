#ifndef MULTI_ITEM_H
#define MULTI_ITEM_H
#include "Common/menu_ui_providers.h"
#include "Menu/built_menu.h"
#include "Pr/ultratypes.h"
#include "types.h"

struct MenuBuildEntry;

void Multi_DrawPlayerItemAvailability(struct MenuBuildEntry *item, MenuOptionBox *box, s32 direction, MenuBuildState *context);
void Multi_EmptyItemHook(void);
s32 Multi_IsPlayerItemAvailable(struct MenuBuildEntry *item, MenuBuildState *holder);
s32 Multi_CreateMenuWithDefaultMusicGain(void *first, void *second, void *third);

#endif
