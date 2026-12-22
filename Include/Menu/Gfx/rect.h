#ifndef MENU_GFX_RECT_H
#define MENU_GFX_RECT_H
#include "Common/texture.h"

extern void Rect_ResetRenderState(void);

extern void Rect_EmitTextureRect(s32 left, s32 top, s32 right, s32 bottom, f32 startU, f32 startV, f32 endU, f32 endV);
extern void Rect_SyncPipeline(void);
extern void Rect_SetTextureMode(s32 mode);
extern void Rect_ResetPipelineSync(void);
#endif
