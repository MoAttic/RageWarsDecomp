#ifndef SOURCE_OVLGAME_H
#define SOURCE_OVLGAME_H
#include "types.h"
#include "Common/hud_effects.h"
struct CAnimPool;
void Ovlgame_InitializeSceneEffectPool(struct CAnimPool *animationPool);

void ItemMenu_ResetEntries(CItemMenu *rec);
#endif
