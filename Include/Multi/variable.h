#ifndef MULTI_VARIABLE_H
#define MULTI_VARIABLE_H
#include "Common/shared_debugfield.h"
#include "Menu/built_menu.h"
#include "Pr/ultratypes.h"
#include "types.h"

struct MenuBuildEntry;

char *Multi_FormatTypedMenuVariable(Shared_DebugWidget *widget);
s32 Multi_AdjustTypedMenuVariable(struct MenuBuildEntry *widget, MenuBuildState *menuInput);

#endif
