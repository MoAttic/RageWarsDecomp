#ifndef MENU_GFX_RECT_H
#define MENU_GFX_RECT_H
#include "Common/texture.h"
#include "types.h"
#include "Common/resident_event_handler.h"

extern void Rect_ResetRenderState(void);

extern void Rect_EmitTextureRect(s32 left, s32 top, s32 right, s32 bottom, f32 startU, f32 startV, f32 endU, f32 endV);
extern void Rect_SyncPipeline(void);
extern void Rect_SetTextureMode(s32 mode);
extern void Rect_ResetPipelineSync(void);

extern void Combine_ConfigurePrimitiveRenderFlags(s32 flags);

extern s32 Gfx_FormatArgumentList(u8 *out, u8 *fmt0, u8 *ap);

extern s32 Gfx_FormatFloatingPoint(u8 *buf, f64 value, s32 ch, s32 width, s32 prec);

extern void Gfx_ShutdownFrontendServices(void);

#if (!(defined(VERSION_EU_X) || defined(VERSION_US_REV1)))
extern double Libc_SignedLongLongToDouble(s64 value);
#endif
#endif
