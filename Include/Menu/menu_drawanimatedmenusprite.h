#ifndef MENU_MENU_DRAWANIMATEDMENUSPRITE_H
#define MENU_MENU_DRAWANIMATEDMENUSPRITE_H
#include "types.h"
extern void *Menu_GetListContext(void *member);
struct MenuBuildEntry;
struct CMenuFontInfo_t;
extern struct CMenuFontInfo_t *Menu_GetWidgetStyle(struct MenuBuildEntry *widget, s32 unused);
#endif
