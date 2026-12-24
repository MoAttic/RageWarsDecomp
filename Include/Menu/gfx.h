#ifndef MENU_GFX_H
#define MENU_GFX_H
#include "types.h"
extern void Rect_DrawRect(f32 x, f32 y, f32 z, f32 width, f32 height, u32 color);
extern void Rect_DrawGradientRectangle(f32 x, f32 y, s32 depth, f32 z, f32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern void Rect_ResetRenderState(void);
extern void Rect_SetTexturePerspectiveMode(s32 mode);
extern void Rect_SetTextureMode(s32 mode);
extern void Rect_SyncPipeline(void);
extern void Rect_ResetPipelineSync(void);
extern void Rect_SetPackedColor(u32 color);
extern void Rect_EmitTextureRect(s32 left, s32 top, s32 right, s32 bottom, f32 startU, f32 startV, f32 endU, f32 endV);
extern f64 Gfx_GetNormalizedCounter(void);
extern f64 Gfx_GetConvertedCounterRatio(void);
#if (!(defined(VERSION_EU_X) || defined(VERSION_US_REV1)))
extern double Libc_SignedLongLongToDouble(s64 value);
#endif
#endif
