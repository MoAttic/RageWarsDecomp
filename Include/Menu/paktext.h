#ifndef MENU_PAKTEXT_H
#define MENU_PAKTEXT_H
#include "Pr/ultratypes.h"
#include "types.h"

struct MenuBuildEntry;

#if defined(VERSION_DE)
s32 Menu_FormatRightAlignedName(struct MenuBuildEntry *labelWidget);
#endif
#if defined(VERSION_DE)
s32 Menu_FormatNoteTypeLabel(struct MenuBuildEntry *labelWidget);
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
s32 Menu_FormatLocalizedPakStatus(struct MenuBuildEntry *entry);
#endif
#if defined(VERSION_EU)
s32 Menu_SelectEuropeanPakActionLabel(struct MenuBuildEntry *field);
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
s32 Menu_FormatLocalizedPakSizeRange(struct MenuBuildEntry *entry);
#endif

#endif
