#ifndef MENU_OPTION_H
#define MENU_OPTION_H
#include "Menu/built_menu.h"
#include "Pr/ultratypes.h"
#include "types.h"

struct MenuBuildEntry;

s32 Menu_UpdateUnlockedOptionLabel(struct MenuBuildEntry *label, s32 optionMask, s32 *enabledText, s32 *disabledText);
s32 Menu_ToggleGameOptionBits(s32 entry, s32 optionMask);
s32 Menu_SetSelectedLevelLabel(MenuBuildEntry *label);
#if defined(VERSION_EU_X)
s32 Menu_UpdateOptionToggleLabel(struct MenuBuildEntry *row);
#endif

#endif
