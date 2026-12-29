#ifndef UI_TSMOS_SMP_SMP_FADE_H
#define UI_TSMOS_SMP_SMP_FADE_H
#include "Pr/ultratypes.h"
#include "types.h"

struct MenuFadeWidget;

struct MenuFadeWidget *SmpFade_CreateFadeWidget(s32 frameId, s32 itemId);
extern s32 Smp_UpdateFadeProgress(struct MenuFadeWidget *object);
extern void SmpFade_RegisterFadeClass(void);

#endif
