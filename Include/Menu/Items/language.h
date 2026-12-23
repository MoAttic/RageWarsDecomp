#ifndef MENU_ITEMS_LANGUAGE_H
#define MENU_ITEMS_LANGUAGE_H
#include "types.h"
struct MenuBuildEntry;
extern s32 Items_AdjustLanguage(void *first, void *second);
extern s32 CItemValue_BindItemValueField(struct MenuBuildEntry *field);
extern s32 Items_SetLanguageTextTable(struct MenuBuildEntry *field);
#endif
