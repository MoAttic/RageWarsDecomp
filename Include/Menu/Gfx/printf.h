#ifndef MENU_GFX_PRINTF_H
#define MENU_GFX_PRINTF_H
#include "types.h"
extern s32 Gfx_FormatArgumentList(u8 *out, u8 *fmt0, u8 *ap);
extern s32 Gfx_FormatFloatingPoint(u8 *buf, f64 input, s32 ch, s32 width, s32 precision);
#if !(defined(VERSION_US_REV1))
extern const char g_printfLowercaseHexDigits[17];
#endif
#endif
