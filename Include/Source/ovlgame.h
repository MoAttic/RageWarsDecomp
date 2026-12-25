#ifndef SOURCE_OVLGAME_H
#define SOURCE_OVLGAME_H
#include "types.h"
#include "Common/hud_effects.h"
struct CAnimPool;
void Ovlgame_InitializeSceneEffectPool(struct CAnimPool *animationPool);

void ItemMenu_ResetEntries(CItemMenu *rec);
#include "Common/rendersettings.h"
extern void Ovlgame_InitializeRenderDirection(RenderSettings *state);
struct ControllerProfile;
extern s32 Ovlgame_ResetControllerProfile(struct ControllerProfile *profile, s32 port);
#endif
