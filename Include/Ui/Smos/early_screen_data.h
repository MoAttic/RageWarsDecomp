#ifndef UI_SMOS_EARLY_SCREEN_DATA_H
#define UI_SMOS_EARLY_SCREEN_DATA_H

#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Default element actions and controller button actions of the earlier screen manager. */
extern const u32 g_earlyScreenAccept[];
extern const u32 g_earlyScreenCancel[];
extern const u32 g_earlyScreenDefault[];
extern const u32 g_earlyMoveFocus[];
extern const u32 g_earlyGainFocus[];
extern const u32 g_earlyLoseFocus[];
extern const u32 g_earlyButtonUp[];
extern const u32 g_earlyButtonDown[];
extern const u32 g_earlyButtonLeft[];
extern const u32 g_earlyButtonRight[];
extern const u32 g_earlyButtonDefault[];
extern const u32 g_earlyButtonAccept[];
extern const u32 g_earlyButtonCancel[];
#endif

#endif
