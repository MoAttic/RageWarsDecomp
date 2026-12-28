#ifndef MENU_MENU_MEASUREMENUTEXT_H
#define MENU_MENU_MEASUREMENUTEXT_H
#include "types.h"
extern u8 *Menu_GetDynamicItemText(struct MenuBuildEntry *);
extern void Menu_MeasureMenuText(struct MenuBuildEntry *text, struct CItemInfo_t *metrics);
#endif
