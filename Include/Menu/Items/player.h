#ifndef MENU_ITEMS_PLAYER_H
#define MENU_ITEMS_PLAYER_H
#include "types.h"

struct MenuBindingItemView;
extern f32 Bound_ReadBoundValue(struct MenuBindingItemView *item);
extern void Bound_WriteBoundValue(struct MenuBindingItemView *item, float value);
#endif
