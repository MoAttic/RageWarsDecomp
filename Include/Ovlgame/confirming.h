#ifndef OVLGAME_CONFIRMING_H
#define OVLGAME_CONFIRMING_H
#include "Pr/ultratypes.h"
#include "types.h"

struct MenuBuildEntry;

extern void Confirming_SetMenuControllerPakEnabled(void *menu, s32 enabled);
#if defined(VERSION_US_REV1)
s32 Confirming_SelectToggleRowText(struct MenuBuildEntry *row);
#endif
void Confirming_InitMatchCounters(f32 duration, s32 mode, s32 option, s32 teams, s32 last);

#endif
