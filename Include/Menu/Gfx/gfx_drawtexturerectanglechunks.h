#ifndef MENU_GFX_GFX_DRAWTEXTURERECTANGLECHUNKS_H
#define MENU_GFX_GFX_DRAWTEXTURERECTANGLECHUNKS_H
#include "Common/rectangle_draw.h"
#include "Common/texture.h"
void Combine_DrawTextureRectangleChunks(s32 x0, s32 y0, s32 x1, s32 y1, f32 startU, f32 startV, f32 endU, f32 endV);
extern s32 Combine_LoadPalette(s32, void *);
#endif
