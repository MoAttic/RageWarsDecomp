#ifndef MENU_ITEMS_LANGUAGE_H
#define MENU_ITEMS_LANGUAGE_H
#include "types.h"
struct ItemValueBindingView;
extern s32 Items_AdjustLanguage(void *first, void *second);
extern s32 CItemValue_BindItemValueField(struct ItemValueBindingView *field);
extern s32 Items_SetLanguageTextTable(struct ItemValueBindingView *field);
#endif
