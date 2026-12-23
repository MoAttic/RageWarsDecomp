#ifndef MENU_ITEMS_PLAYER_H
#define MENU_ITEMS_PLAYER_H
#include "types.h"

struct MenuBuildEntry;
extern f32 Bound_ReadBoundValue(struct MenuBuildEntry *item);
extern void Bound_WriteBoundValue(struct MenuBuildEntry *item, float value);
#endif
