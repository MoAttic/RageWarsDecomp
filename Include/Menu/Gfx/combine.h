#ifndef MENU_GFX_COMBINE_H
#define MENU_GFX_COMBINE_H
#include "types.h"
struct Texture;
extern void Combine_DrawClippedGradientQuad(f32 x, f32 y, f32 w, f32 h, u32 col0, u32 col1, u32 col2, u32 col3);
extern void Combine_SetCombineMode(s32 mode);
extern void Combine_SetPrimitiveVertexMode(s32 mode);
extern void Combine_SetRenderMode(s32 mode);
extern void Combine_ConfigurePrimitiveRenderFlags(s32 flags);
extern s32 Combine_LoadPalette(s32 bits, void *palette);
extern void Combine_BindImageTexture(struct Texture *image);
extern void Combine_DrawClippedImageRectangle(f32 x, f32 y, f32 unusedDepth, f32 width, f32 height, f32 startU, f32 startV, f32 endU, f32 endV, u32 color);
extern void Combine_DrawTextureRectangleChunks(s32 x0, s32 y0, s32 x1, s32 y1, f32 startU, f32 startV, f32 endU, f32 endV);

extern void Gfx_BlinkVideoUnlessBypassed(s32 bypass);

#endif
