#ifndef COMMON_WEAPON_SCREEN_MESSAGE_OPERATIONS_H
#define COMMON_WEAPON_SCREEN_MESSAGE_OPERATIONS_H
#include "types.h"
#include "Common/sharedplayer.h"


extern f32 g_frameElapsedTime;

#include "Common/menu_ui_providers.h"

extern s32 g_resultExitPending;
extern s32 Tsmos_IsFrontendActive(void);
extern void Onscrn_SetupSpriteMode(s32);
extern void Playerai_DrawProjectedAimIcon(struct GameplayCamera *view, struct CVector3_t *point, s32 icon, f32 frame, f32 scale, f32 size);
#endif
