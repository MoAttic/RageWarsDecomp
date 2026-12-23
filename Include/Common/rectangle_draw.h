#ifndef COMMON_RECTANGLE_DRAW_H
#define COMMON_RECTANGLE_DRAW_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Ui/Quag/N64_Eng.h"

struct PrimitiveRenderSwitches;
/**
 * @behavior Caches the five primitive render switches for texturing, combine, translucency, coverage blend and depth buffer, written together by Combine_ConfigurePrimitiveRenderFlags.
 */
struct PrimitiveRenderSwitches {
    s32 texturingEnabled;
    s32 combineEnabled;
    s32 translucencyEnabled;
    s32 coverageBlend;
    s32 depthBufferEnabled;
};
typedef struct PrimitiveRenderSwitches PrimitiveRenderSwitches;
extern struct PrimitiveRenderSwitches g_combineRenderSwitches;
extern s32 g_combineTextureTileMode;
extern s32 g_combineTextureRenderMode;
extern s32 g_combineRectangleColor;
extern s32 g_combineTexturedRectangleState;


#include "Menu/Gfx/combine.h"
#include "Menu/gfx.h"
#endif
