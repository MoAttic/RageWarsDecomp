#include "Common/argb_color.h"
#include "Menu/image_and_display_command_views.h"
#include "Common/texture.h"
#include "types.h"
#include "Common/resident_event_handler.h"
#include "Menu/Gfx/combine.h"
#include "Menu/gfx.h"
#include "Menu/Gfx/image.h"
#include "Common/rectangle_draw.h"
#include "Frontend/text_render.h"
#include "Ui/ui_address_symbols.h"
#include "Frontend/layout.h"
struct OwnedImage;
#include "Menu/Gfx/Combine/gfx_drawclippedgradientquad_symbols.h"
#include "Menu/Gfx/combine.h"
#include "Frontend/image.h"
#include "Ui/Quag/E_SMem.h"

/**
 * Rewrites a loaded vertex's screen position, color and texture coordinates through G_MODIFYVTX.
 * @param index Vertex buffer slot of an already loaded vertex.
 * @param x Screen x in pixels.
 * @param y Screen y in pixels.
 * @param color Color with alpha in the top byte.
 * @behavior Appends three commands at g_displayListCursor and sets the texture coordinates to 0.
 */
static inline void putVertex_gfxDrawclippedgradientquad(s32 index, s32 x, s32 y, u32 color) {
    Gfx *g;

    g = g_displayListCursor++;
    gSPModifyVertex(g, index, G_MWO_POINT_XYSCREEN, (x << 18) | ((y & 0xFFFF) << 2));
    g = g_displayListCursor++;
    gSPModifyVertex(g, index, G_MWO_POINT_RGBA, (color << 8) | (color >> 24));
    g = g_displayListCursor++;
    gSPModifyVertex(g, index, G_MWO_POINT_ST, 0);
}

/**
 * Draws a rectangle with a color per corner, cut to the current clip bounds with the corner colors interpolated to
 * match.
 * @param x Left edge in screen pixels.
 * @param y Top edge.
 * @param w Width.
 * @param h Height.
 * @param col0 Top left color, alpha in the top byte.
 * @param col1 Top right color.
 * @param col2 Bottom left color.
 * @param col3 Bottom right color.
 * @behavior Draws nothing when fully clipped. Rewrites vertices 0 to 3, then draws two triangles, or four edge
 * lines when the combine switch is off. The caller MUST have loaded those vertices (primitive vertex mode 9).
 */
void Combine_DrawClippedGradientQuad(f32 x, f32 y, f32 w, f32 h, u32 col0, u32 col1, u32 col2, u32 col3) {
    s32 left;
    s32 top;
    s32 rightEdge;
    s32 bottomEdge;
    f32 right;
    f32 bottom;
    f32 t;
    f32 edge;
    ArgbColor *c0 = (ArgbColor *)&col0;
    ArgbColor *c1 = (ArgbColor *)&col1;
    ArgbColor *c2 = (ArgbColor *)&col2;
    ArgbColor *c3 = (ArgbColor *)&col3;

    right = (x + w) - 1.0f;
    bottom = (y + h) - 1.0f;
    N64Eng_GetClipBounds(&left, &top, &rightEdge, &bottomEdge);
    if ((f32)rightEdge < x || (f32)bottomEdge < y || right < (f32)left || bottom < (edge = (f32)top)) {
        return;
    }
    if (y < edge) {
        t = (bottom - edge) / h;
        y = edge;
        c0->r = (u32)(c2->r - (c2->r - c0->r) * t);
        c0->g = (u32)(c2->g - (c2->g - c0->g) * t);
        c0->b = (u32)(c2->b - (c2->b - c0->b) * t);
        c0->a = (u32)(c2->a - (c2->a - c0->a) * t);
        c1->r = (u32)(c3->r - (c3->r - c1->r) * t);
        c1->g = (u32)(c3->g - (c3->g - c1->g) * t);
        c1->b = (u32)(c3->b - (c3->b - c1->b) * t);
        c1->a = (u32)(c3->a - (c3->a - c1->a) * t);
    }
    edge = (f32)bottomEdge;
    if (edge < bottom) {
        t = (edge - y) / h;
        bottom = edge;
        c2->r = (u32)(c0->r + (c2->r - c0->r) * t);
        c2->g = (u32)(c0->g + (c2->g - c0->g) * t);
        c2->b = (u32)(c0->b + (c2->b - c0->b) * t);
        c2->a = (u32)(c0->a + (c2->a - c0->a) * t);
        c3->r = (u32)(c1->r + (c3->r - c1->r) * t);
        c3->g = (u32)(c1->g + (c3->g - c1->g) * t);
        c3->b = (u32)(c1->b + (c3->b - c1->b) * t);
        c3->a = (u32)(c1->a + (c3->a - c1->a) * t);
    }
    edge = (f32)left;
    if (x < edge) {
        t = (right - edge) / w;
        x = edge;
        c0->r = (u32)(c1->r - (c1->r - c0->r) * t);
        c0->g = (u32)(c1->g - (c1->g - c0->g) * t);
        c0->b = (u32)(c1->b - (c1->b - c0->b) * t);
        c0->a = (u32)(c1->a - (c1->a - c0->a) * t);
        c2->r = (u32)(c3->r - (c3->r - c2->r) * t);
        c2->g = (u32)(c3->g - (c3->g - c2->g) * t);
        c2->b = (u32)(c3->b - (c3->b - c2->b) * t);
        c2->a = (u32)(c3->a - (c3->a - c2->a) * t);
    }
    edge = (f32)rightEdge;
    if (edge < right) {
        t = (edge - x) / w;
        right = edge;
        c1->r = (u32)(c0->r + (c1->r - c0->r) * t);
        c1->g = (u32)(c0->g + (c1->g - c0->g) * t);
        c1->b = (u32)(c0->b + (c1->b - c0->b) * t);
        c1->a = (u32)(c0->a + (c1->a - c0->a) * t);
        c3->r = (u32)(c2->r + (c3->r - c2->r) * t);
        c3->g = (u32)(c2->g + (c3->g - c2->g) * t);
        c3->b = (u32)(c2->b + (c3->b - c2->b) * t);
        c3->a = (u32)(c2->a + (c3->a - c2->a) * t);
    }
    right += 1.0f;
    bottom += 1.0f;
    putVertex_gfxDrawclippedgradientquad(0, x, y, col0);
    putVertex_gfxDrawclippedgradientquad(1, x, bottom, col2);
    putVertex_gfxDrawclippedgradientquad(2, right, bottom, col3);
    putVertex_gfxDrawclippedgradientquad(3, right, y, col1);
    if (g_combineRenderSwitches.combineEnabled == 0) {
        gSPLine3D(g_displayListCursor++, 0, 1, 0);
        gSPLine3D(g_displayListCursor++, 1, 2, 0);
        gSPLine3D(g_displayListCursor++, 2, 3, 0);
        gSPLine3D(g_displayListCursor++, 3, 0, 0);
    } else {
        gSP2Triangles(g_displayListCursor++, 0, 1, 2, 0, 2, 3, 0, 0);
    }
}

/**
 * Appends a pipeline sync and records that one has been sent.
 * @behavior Sets g_combinePipelineSyncPending to 1 and appends gDPPipeSync, without testing the flag first.
 */
static inline void Gradient_PipeSync_gfxDrawclippedgradientquad(void){g_combinePipelineSyncPending=1;gDPPipeSync(g_displayListCursor++);}

/**
 * Selects the color combiner for one of five modes, if it is not already selected.
 * @param mode Combiner mode 1 to 5; other values change only the cached mode and cycle type.
 * @behavior Caches the mode, emits a pipeline sync if none is flagged, sets one cycle mode and the combine command.
 * Modes 1 and 2 use the texture and environment color, 3 texture and environment with alpha 1, 4 texture times
 * shade, 5 shade only; g_primitiveRenderFlagSelectLowGroup changes modes 1, 2, 4 and 5.
 */
void Combine_SetCombineMode(s32 mode){
 if(mode!=g_combineCachedCombineMode){
 g_combineCachedCombineMode=mode;
 if(!g_combinePipelineSyncPending)Gradient_PipeSync_gfxDrawclippedgradientquad();
 gDPSetCycleType(g_displayListCursor++, G_CYC_1CYCLE);
 switch(mode){
 case 1: if(g_primitiveRenderFlagSelectLowGroup){gDPSetCombineLERP(g_displayListCursor++, TEXEL0, 0, ENVIRONMENT, 0, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, ENVIRONMENT, 0, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT);}else{gDPSetCombineLERP(g_displayListCursor++, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, 1, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, 1);}break;
 case 2: if(g_primitiveRenderFlagSelectLowGroup){gDPSetCombineLERP(g_displayListCursor++, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, PRIMITIVE);}else{gDPSetCombineLERP(g_displayListCursor++, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, 1, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, 1);}break;
 case 3: gDPSetCombineLERP(g_displayListCursor++, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, 1, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, 1);break;
 case 4: if(g_primitiveRenderFlagSelectLowGroup){gDPSetCombineLERP(g_displayListCursor++, TEXEL0, 0, SHADE, 0, TEXEL0, 0, SHADE, 0, TEXEL0, 0, SHADE, 0, TEXEL0, 0, SHADE, 0);}else{gDPSetCombineLERP(g_displayListCursor++, TEXEL0, 0, SHADE, 0, 0, 0, 0, 1, TEXEL0, 0, SHADE, 0, 0, 0, 0, 1);}break;
 case 5: if(g_primitiveRenderFlagSelectLowGroup){gDPSetCombineLERP(g_displayListCursor++, 0, 0, 0, SHADE, 0, 0, 0, SHADE, 0, 0, 0, SHADE, 0, 0, 0, SHADE);}else{gDPSetCombineLERP(g_displayListCursor++, 0, 0, 0, SHADE, 0, 0, 0, 1, 0, 0, 0, SHADE, 0, 0, 0, 1);}break;
 }
 }
}

/**
 * Caches the primitive vertex mode; mode 9 also loads the four vertices that gradient quads rewrite.
 * @param mode Vertex mode.
 * @behavior Does nothing when already cached. For mode 9 emits an identity matrix, loads four white vertices from
 * the frame heap at the transformed point (0, 0, g_gradientQuadProjectionDepth) and sets their screen depth to 0.
 */
void Combine_SetPrimitiveVertexMode(s32 mode) {
    CVector3 point;
    CVector3 projected;
    Matrix identity;
    Vtx10 *vertices;
    s32 count;
    s32 i;

    if (mode == g_combineCachedPrimitiveMode) {
        return;
    }
    if (mode == 9) {
        XMath_SetIdentityMatrix(&identity);
        Image_EmitMatrix(&identity);
        point.x = 0.0f;
        point.y = 0.0f;
        point.z = g_gradientQuadProjectionDepth;
        Graphu64_TransformPoint(&g_uiPointTransform, &point, &projected);
        count = 4;
        vertices = ESmem_AllocateFrameHeapHigh(64);
        for (i = 0; i < count; i++) {
            vertices[i].v.ob[0] = projected.x;
            vertices[i].v.ob[1] = projected.y;
            vertices[i].v.ob[2] = projected.z;
            vertices[i].v.tc[0] = 0;
            vertices[i].v.tc[1] = 0;
            vertices[i].v.cn[0] = 0xFF;
            vertices[i].v.cn[1] = 0xFF;
            vertices[i].v.cn[2] = 0xFF;
            vertices[i].v.cn[3] = 0xFF;
        }
        {
            Gfx *cmd = g_displayListCursor++;
            gSPVertex(cmd, (u32)vertices, count, 0);
        }
        for (i = 0; i < count; i++) {
            Gfx *cmd = g_displayListCursor++;
            gSPModifyVertex(cmd, i, G_MWO_POINT_ZSCREEN, 0);
        }
    }
    g_combineCachedPrimitiveMode = mode;
}

/**
 * Selects the primitive render mode, rebuilding the render flags from the current switches when it changes.
 * @param mode 11 (combine switch off, quads drawn as edge lines) or 12 (combine switch on, filled triangles).
 * @behavior Forced to 11 while the combine switch is off. An unchanged mode does nothing; values other than 11 and
 * 12 are only cached. Otherwise resets the render state and applies the texturing, translucency, coverage and depth
 * switches through Combine_ConfigurePrimitiveRenderFlags.
 */
void Combine_SetRenderMode(s32 mode) {
    s32 bits;

    if (g_combineRenderSwitches.combineEnabled == 0) {
        mode = 11;
    }
    if (mode == g_combineCachedRenderMode) {
        return;
    }
    g_combineCachedRenderMode = mode;
    if (mode == 11) {
        Rect_ResetRenderState();
        bits = g_combineRenderSwitches.texturingEnabled ? 0x55 : 0x53;
        bits |= g_combineRenderSwitches.translucencyEnabled ? 0x300 : 0x500;
        Combine_ConfigurePrimitiveRenderFlags(bits | (g_primitiveRenderFlagSelectLowGroup ? 0x3000 : 0x5000) | (g_primitiveRenderFlagSelectHighGroup ? 0x30000 : 0x50000));
    } else if (mode == 12) {
        Rect_ResetRenderState();
        bits = g_combineRenderSwitches.texturingEnabled ? 0x35 : 0x33;
        bits |= g_combineRenderSwitches.translucencyEnabled ? 0x300 : 0x500;
        Combine_ConfigurePrimitiveRenderFlags(bits | (g_primitiveRenderFlagSelectLowGroup ? 0x3000 : 0x5000) | (g_primitiveRenderFlagSelectHighGroup ? 0x30000 : 0x50000));
    }
}

/**
 * Appends a pipeline sync unless one is already flagged as sent.
 * @behavior When g_combinePipelineSyncPending is 0, sets it to 1 and appends gDPPipeSync.
 */
static inline void Combine_PipeSync_gfxDrawclippedgradientquad(void) {
    Gfx *cmd;

    if (g_combinePipelineSyncPending == 0) {
        cmd = g_displayListCursor++;
        g_combinePipelineSyncPending = 1;
        gDPPipeSync(cmd);
    }
}

/**
 * Stores a new set of render switches and emits the cycle, geometry and render mode commands for them.
 * @param flags Five flag pairs, on only when both bits are set: 0x5 texturing, 0x30 combine, 0x300 translucency,
 * 0x3000 coverage blend, 0x30000 depth buffer.
 * @behavior Resets the cached render state, emits a pipe sync, caches render mode 11 or 12 from the combine bit,
 * sets one cycle mode, shade, back face culling and smooth shading (plus Z buffer with depth), picks the render
 * mode from coverage and depth, sets g_combineRenderStateEnabled and stores the switches.
 */
void Combine_ConfigurePrimitiveRenderFlags(s32 flags) {
    s32 plain;
    PrimitiveRenderSwitches groups;
    s32 mode;
    u32 cycle1;
    u32 cycle2;

    groups.texturingEnabled = (flags & 0x5) == 0x5;
    groups.combineEnabled = (flags & 0x30) == 0x30;
    groups.translucencyEnabled = (flags & 0x300) == 0x300;
    groups.coverageBlend = (flags & 0x3000) == 0x3000;
    groups.depthBufferEnabled = (flags & 0x30000) == 0x30000;
    Rect_ResetRenderState();
    g_combinePipelineSyncPending = 0;
    Combine_PipeSync_gfxDrawclippedgradientquad();
    plain = groups.combineEnabled == 0;
    g_combineCachedRenderMode = plain ? 11 : 12;
    gDPSetCycleType(g_displayListCursor++, G_CYC_1CYCLE);
    gSPGeometryMode(g_displayListCursor++, G_ZBUFFER | G_SHADE | G_CULL_FRONT | G_CULL_BACK | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH, 0);
    gSPGeometryMode(g_displayListCursor++, 0, G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
    if (groups.depthBufferEnabled) gSPGeometryMode(g_displayListCursor++, 0, G_ZBUFFER);
    cycle1 = 0;
    cycle2 = 0;
    mode = groups.coverageBlend != 0;
    if (groups.depthBufferEnabled) {
        mode += 2;
    }
    switch (mode) {
        case 0:
            cycle1 = 0xC084000;
            cycle2 = 0x3024000;
            break;
        case 1:
            cycle1 = 0x404240;
            cycle2 = 0x104240;
            break;
        case 2:
            cycle1 = 4465200;
            cycle2 = 0x112230;
            break;
        case 3:
            cycle1 = 0x404A50;
            cycle2 = 1067600;
            break;
    }
    g_combineRenderStateEnabled = 1;
    gDPSetRenderMode(g_displayListCursor++, cycle1, cycle2);
    g_combineRenderSwitches = groups;
}

/**
 * Appends a pipeline sync unless one is already flagged as sent.
 * @behavior When g_combinePipelineSyncPending is 0, sets it to 1 and appends gDPPipeSync.
 */
static inline void Chunks_PipeSync_gfxDrawclippedgradientquad(void) {
    Gfx *cmd;

    if (g_combinePipelineSyncPending == 0) {
        g_combinePipelineSyncPending = 1;
        cmd = g_displayListCursor++;
        gDPPipeSync(cmd);
    }
}

/**
 * Builds the second G_LOADBLOCK word for the bound 4 bit image.
 * @return Load tile, 16 bit word count minus 1 (capped at 2047) and dxt, using stride / 16 words per row.
 * @behavior Reads g_combineBoundImage, which MUST NOT be null. Writes nothing.
 */
static inline u32 blockWord16_gfxDrawclippedgradientquad(void) {
   s32 num; s32 count;
   num=(g_combineBoundImage->stride/16>0 ? g_combineBoundImage->stride/16+2047:2048);
   count=((g_combineBoundImage->stride*g_combineBoundImage->rows+3)>>2)-1;
   if(count>=2048) count=2047;
 return _SHIFTL(G_TX_LOADTILE,24,3) | _SHIFTL(count,12,12) | _SHIFTL(g_combineBoundImage->stride/16>0 ? num/(g_combineBoundImage->stride/16):num,0,12);
}

/**
 * Builds the second G_LOADBLOCK word for the bound 8 bit image.
 * @return Load tile, 16 bit word count minus 1 (capped at 2047) and dxt, using stride / 8 words per row.
 * @behavior Reads g_combineBoundImage, which MUST NOT be null. Writes nothing.
 */
static inline u32 blockWord8_gfxDrawclippedgradientquad(void) {
   s32 num; s32 count;
   num=(g_combineBoundImage->stride/8>0 ? g_combineBoundImage->stride/8+2047:2048);
   count=((g_combineBoundImage->stride*g_combineBoundImage->rows+1)>>1)-1;
   if(count>=2048) count=2047;
 return _SHIFTL(G_TX_LOADTILE,24,3) | _SHIFTL(count,12,12) | _SHIFTL(g_combineBoundImage->stride/8>0 ? num/(g_combineBoundImage->stride/8):num,0,12);
}

/**
 * Builds the second G_LOADBLOCK word for the bound 16 bit image.
 * @return Load tile, texel count minus 1 (capped at 2047) and dxt, using stride / 4 words per row.
 * @behavior Reads g_combineBoundImage, which MUST NOT be null. Writes nothing.
 */
static inline u32 blockWord4_gfxDrawclippedgradientquad(void) {
   s32 num; s32 count;
   num=(g_combineBoundImage->stride/4>0 ? g_combineBoundImage->stride/4+2047:2048);
   count=g_combineBoundImage->stride*g_combineBoundImage->rows-1;
   if(count>=2048) count=2047;
 return _SHIFTL(G_TX_LOADTILE,24,3) | _SHIFTL(count,12,12) | _SHIFTL(g_combineBoundImage->stride/4>0 ? num/(g_combineBoundImage->stride/4):num,0,12);
}

/**
 * Appends a raw two word command to the display list.
 * @param w0 First command word.
 * @param w1 Second command word.
 * @behavior Writes the command at g_displayListCursor and advances it.
 */
static __inline__ void rectangleEmit_gfxDrawclippedgradientquad(u32 w0, u32 w1) { Gfx *cmd = g_displayListCursor++; cmd->words.w0 = w0; cmd->words.w1 = w1; }
/**
 * Appends a G_TEXTURE command with both scales 0x8000 on the render tile.
 * @param on G_ON or G_OFF.
 * @behavior Writes the command at g_displayListCursor and advances it.
 */
static __inline__ void rectangleEmitTextureState_gfxDrawclippedgradientquad(s32 on) { Gfx *cmd = g_displayListCursor++; gSPTexture(cmd, 0x8000, 0x8000, 0, G_TX_RENDERTILE, on); }

/**
 * Appends a pipeline sync unless one is already flagged as sent.
 * @behavior When g_combinePipelineSyncPending is 0, sets it to 1 and appends gDPPipeSync.
 */
static __inline__ void rectangleSync_gfxDrawclippedgradientquad(void) {
 Gfx *cmd;
 if (g_combinePipelineSyncPending == 0) { g_combinePipelineSyncPending = 1; cmd = g_displayListCursor++; gDPPipeSync(cmd); }
}

/**
 * Scales a texture coordinate span by the clipped fraction of a rectangle.
 * @param delta Texture coordinate span.
 * @param ratio Fraction of the rectangle that was clipped.
 * @return ratio times delta.
 * @behavior Reads and writes no state.
 */
static inline f32 scaleClip_gfxDrawclippedgradientquad(f32 delta, f32 ratio) { return ratio * delta; }

/**
 * Makes a palette the current texture lookup table, skipping the load when the same pointer is already current.
 * @param bits Pixel type of the image: 4, 8 or 16.
 * @param palette Palette data; cached by address only.
 * @return 1 when palette was already current and nothing was emitted, otherwise 0.
 * @behavior Records the pointer and emits a pipe sync if needed; for 4 and 8 bit enables the RGBA16 lookup table
 * and loads 16 or 256 entries, for 16 bit turns lookup off. Other types emit no more.
 */
s32 Combine_LoadPalette(s32 bits, void *palette) {
    s32 result;

    result = 1;
    if (g_combineLoadedPalette != palette) {
        g_combineLoadedPalette = palette;
        Chunks_PipeSync_gfxDrawclippedgradientquad();
        if (bits == 4) {
            gDPSetTextureLUT(g_displayListCursor++, G_TT_RGBA16);
            gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, (unsigned int)palette);
            gDPTileSync(g_displayListCursor++);
            gDPSetTile(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 256, G_TX_LOADTILE, 0, G_TX_WRAP, 0, 0, G_TX_WRAP, 0, 0);
            gDPLoadSync(g_displayListCursor++);
            gDPLoadTLUTCmd(g_displayListCursor++, G_TX_LOADTILE, 15);
            gDPPipeSync(g_displayListCursor++);
        } else if (bits == 8) {
            gDPSetTextureLUT(g_displayListCursor++, G_TT_RGBA16);
            gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, (unsigned int)palette);
            gDPTileSync(g_displayListCursor++);
            gDPSetTile(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 256, G_TX_LOADTILE, 0, G_TX_WRAP, 0, 0, G_TX_WRAP, 0, 0);
            gDPLoadSync(g_displayListCursor++);
            gDPLoadTLUTCmd(g_displayListCursor++, G_TX_LOADTILE, 255);
            gDPPipeSync(g_displayListCursor++);
        } else if (bits == 16) gDPSetTextureLUT(g_displayListCursor++, G_TT_NONE);
        result = 0;
    }
    return result;
}

/**
 * Makes an image the current combine texture, loading it now when it fits in texture memory.
 * @param image Image to bind, or null to clear the bound image state.
 * @behavior Updates the bound image globals and loads the palette. Unless the image needs strips, emits the load
 * and tile commands for pixel types 4, 8 or 16.
 * @note An image with nonzero flags above 2048 bytes, or zero flags above 4096 bytes, is left for
 * Combine_DrawTextureRectangleChunks to load in strips.
 * @note The G_LOADBLOCK words are built by hand with the block word helpers, and the 8 bit path orders its commands
 * differently.
 */
void Combine_BindImageTexture(struct Texture *image) {
 s32 paletteSame,flags,size;
 struct Texture *tex=image;
 if (image == 0) {
 g_combineBoundImageWidth=0; g_combineBoundImageHeight=0; g_combineBoundImage=0;
 g_combineImageRequiresChunks=0; g_combineImageChunkState=0; g_combineBoundImageMaskComponent=0;
 } else {
 g_combineBoundImage=tex; g_combineImageChunkState=0;
 g_combineBoundImageWidth=tex->width; g_combineBoundImageHeight=tex->height;
 g_combineBoundImagePixelType=Frontend_GetImagePixelType(&tex->format);
 g_combineBoundImageMaskComponent=Frontend_HasImageFormatMaskComponent(&g_combineBoundImage->format);
 flags=tex->flags;size=tex->size;
 g_combineImageRequiresChunks=0;
 if(flags>0 && size>2048) g_combineImageRequiresChunks=1;
 if(flags==0 && size>4096) g_combineImageRequiresChunks=1;
 paletteSame=Combine_LoadPalette(g_combineBoundImagePixelType,g_combineBoundImage->palette);
 if(g_combineImageRequiresChunks==0) {
  if(g_combineBoundImagePixelType==4) {
   gDPSetTextureImage(g_displayListCursor++,G_IM_FMT_CI,G_IM_SIZ_16b,1,g_combineBoundImage->data);
   gDPSetTile(g_displayListCursor++,G_IM_FMT_CI,G_IM_SIZ_16b,0,0,7,0,2,0,0,2,0,0);
   gDPLoadSync(g_displayListCursor++);
   { Gfx *g = g_displayListCursor++; g->words.w0 = _SHIFTL(G_LOADBLOCK,24,8); g->words.w1 = blockWord16_gfxDrawclippedgradientquad(); }
   gDPPipeSync(g_displayListCursor++);
   gDPSetTile(g_displayListCursor++,G_IM_FMT_CI,G_IM_SIZ_4b,(((s16)(u16)g_combineBoundImage->stride >> 1)+7)>>3,0,0,0,2,0,0,2,0,0);
   gDPSetTileSize(g_displayListCursor++,0,0,0,(g_combineBoundImage->stride-1)*4,(g_combineBoundImage->rows-1)*4);
  }
  else if(g_combineBoundImagePixelType==8) {
   if(paletteSame==0) {
    gDPSetTile(g_displayListCursor++,G_IM_FMT_CI,G_IM_SIZ_16b,0,0,7,0,2,0,0,2,0,0);
    gDPPipeSync(g_displayListCursor++);
   }
   gDPLoadSync(g_displayListCursor++);
   gDPSetTile(g_displayListCursor++,G_IM_FMT_CI,G_IM_SIZ_8b,(g_combineBoundImage->stride+7)>>3,0,0,0,2,0,0,2,0,0);
   gDPSetTileSize(g_displayListCursor++,0,0,0,(g_combineBoundImage->stride-1)*4,(g_combineBoundImage->rows-1)*4);
   gDPSetTextureImage(g_displayListCursor++,G_IM_FMT_CI,G_IM_SIZ_16b,1,g_combineBoundImage->data);
   { Gfx *g = g_displayListCursor++; g->words.w0 = _SHIFTL(G_LOADBLOCK,24,8); g->words.w1 = blockWord8_gfxDrawclippedgradientquad(); }
  }
  else if(g_combineBoundImagePixelType==16) {
   gDPSetTextureImage(g_displayListCursor++,G_IM_FMT_RGBA,G_IM_SIZ_16b,1,g_combineBoundImage->data);
   gDPSetTile(g_displayListCursor++,G_IM_FMT_RGBA,G_IM_SIZ_16b,0,0,7,0,2,0,0,2,0,0);
   gDPLoadSync(g_displayListCursor++);
   { Gfx *g = g_displayListCursor++; g->words.w0 = _SHIFTL(G_LOADBLOCK,24,8); g->words.w1 = blockWord4_gfxDrawclippedgradientquad(); }
   gDPPipeSync(g_displayListCursor++);
   gDPSetTile(g_displayListCursor++,G_IM_FMT_RGBA,G_IM_SIZ_16b,(g_combineBoundImage->stride*2+7)>>3,0,0,0,2,0,0,2,0,0);
   gDPSetTileSize(g_displayListCursor++,0,0,0,(g_combineBoundImage->stride-1)*4,(g_combineBoundImage->rows-1)*4);
  }
 }
 }
}

/**
 * Draws the bound image, or a flat color rectangle, according to the render switches, clipped to the clip bounds.
 * @param x Left edge in screen pixels.
 * @param y Top edge.
 * @param unusedDepth Not used.
 * @param width Width; negative mirrors horizontally.
 * @param height Height; negative mirrors vertically.
 * @param startU Left texture coordinate, a fraction of the image width.
 * @param startV Top texture coordinate, a fraction of the height.
 * @param endU Right texture coordinate.
 * @param endV Bottom texture coordinate.
 * @param color Tint color, alpha in the top byte.
 * @behavior With translucency or combine off, draws a flat quad of color if the texturing switch is also clear,
 * else nothing. With both on, draws the image only while the texturing switch is clear, in strips if mirrored or
 * too large to load whole.
 * @hazard The textured path requires a bound image.
 */
void Combine_DrawClippedImageRectangle(f32 x, f32 y, f32 unusedDepth, f32 width, f32 height, f32 startU, f32 startV, f32 endU, f32 endV, u32 color) {
    s32 clipLeft;
    s32 clipTop;
    s32 clipRight;
    s32 clipBottom;
    Gfx *unusedDisplayListCursor1;
    Gfx *unusedDisplayListCursor2;
    Gfx *unusedDisplayListCursor3;
    Gfx *unusedDisplayListCursor4;
    Gfx *unusedDisplayListCursor5;
    Gfx *unusedDisplayListCursor6;
    Gfx *unusedDisplayListCursor7;
    Gfx *unusedDisplayListCursor8;
    Gfx *unusedDisplayListCursor9;
    Gfx *unusedDisplayListCursor10;
    f32 rectangleX;
    f32 rectangleY;
    f32 savedLeft;
    f32 savedTop;
    f32 delta;
    f32 horizontalClipDelta;
    f32 rightU;
    f32 bottomV;
    f32 rectangleHeight;
    f32 savedStartU;
    f32 savedStartV;
    s32 defaultMode;
    s32 textureRenderMode;
    s32 mode;
    f32 leftU;
    f32 topV;
    f32 rectangleWidth;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    u32 packedRgbColor;

    rectangleWidth = width;
    rectangleHeight = height;
    leftU = startU;
    topV = startV;
    rightU = endU;
    rectangleX = x;
    bottomV = endV;
    rectangleY = y;
    if ((g_combineRenderSwitches.translucencyEnabled == 0) || (g_combineRenderSwitches.combineEnabled == 0)) {
        g_combineTexturedRectangleState = 0;
        g_combinePipelineSyncPending = 0;
        Combine_SetRenderMode(12);
        Combine_SetCombineMode(5);
        if (g_combineTextureTileMode != 7) {
            g_combineTextureTileMode = 7;
            rectangleSync_gfxDrawclippedgradientquad();
            rectangleEmit_gfxDrawclippedgradientquad(0xE3000C00, 0);

        }
        if (g_combineTextureRenderMode != 14) {
            g_combineTextureRenderMode = 14;
            rectangleSync_gfxDrawclippedgradientquad();
            rectangleEmitTextureState_gfxDrawclippedgradientquad(G_OFF);

        }
        if (g_combineRenderSwitches.texturingEnabled == 0) {
            Combine_SetPrimitiveVertexMode(9);
            Combine_DrawClippedGradientQuad(rectangleX, rectangleY, rectangleWidth, rectangleHeight, (u32) color, (u32) color, (u32) color, (u32) color);
        }
    } else if (g_combineRenderSwitches.texturingEnabled == 0) {
        g_combinePipelineSyncPending = 0;
        Combine_SetRenderMode(12);
        defaultMode = 13;
        textureRenderMode = defaultMode;
        if (g_combineTexturingEnabled == 0) {
            textureRenderMode = 14;
        }
        if (textureRenderMode != g_combineTextureRenderMode) {
            g_combineTextureRenderMode = textureRenderMode;
            rectangleSync_gfxDrawclippedgradientquad();
            if (textureRenderMode == defaultMode) rectangleEmitTextureState_gfxDrawclippedgradientquad(G_ON);
            else if (textureRenderMode == 14) rectangleEmitTextureState_gfxDrawclippedgradientquad(G_OFF);
        }
        if (color != g_combineRectangleColor) {
            g_combineRectangleColor = color;
            packedRgbColor = (((u32) color >> 16) << 24) | ((color & 0xFF00) << 8) | ((color & 0xFF) << 8);
            rectangleEmit_gfxDrawclippedgradientquad(0xFB000000, packedRgbColor);
            rectangleEmit_gfxDrawclippedgradientquad(0xFA000000, packedRgbColor | ((u32)color >> 24));
        }
        if (g_combineTextureTileMode != 7) {
            g_combineTextureTileMode = 7;
            rectangleSync_gfxDrawclippedgradientquad();
            rectangleEmit_gfxDrawclippedgradientquad(0xE3000C00, 0);

        }
        mode = 2;
        if (g_combineBoundImageMaskComponent != 0) {
            mode = 1;
        }
        Combine_SetCombineMode(mode);
        left = (s32) rectangleX;
        top = (s32) rectangleY;
        g_combineTexturedRectangleState = 19;
        right = (s32) ((rectangleX + rectangleWidth) - g_textureRectangleInclusivePixelOffset);
        bottom = (s32) ((rectangleY + rectangleHeight) - g_textureRectangleInclusivePixelOffset);
        if (right < left) {
            savedLeft = (f32) left;
            left = right;
            right = (s32) savedLeft;
            savedStartU = leftU;
            leftU = rightU;
            rightU = savedStartU;
            rectangleWidth = -rectangleWidth;
        }
        if (bottom < top) {
            savedTop = (f32) top;
            top = bottom;
            bottom = (s32) savedTop;
            savedStartV = topV;
            topV = bottomV;
            bottomV = savedStartV;
            rectangleHeight = -rectangleHeight;
        }
        N64Eng_GetClipBounds(&clipLeft, &clipTop, &clipRight, &clipBottom);
        if ((clipRight < right) || (left < clipLeft) || (clipBottom < bottom) || (top < clipTop)) {
            if ((clipRight >= left) && (clipBottom >= top) && (right >= clipLeft) && (bottom >= clipTop)) {
                if (top < clipTop) {
                    delta = bottomV - topV;
                    delta=scaleClip_gfxDrawclippedgradientquad(delta, ((f32) (clipTop - top) / rectangleHeight));
                    top = clipTop;
                    rectangleHeight = (f32) ((bottom - top) + 1);
                    topV = (topV + delta);
                }
                if (clipBottom < bottom) {
                    delta = ((f32) (clipBottom - top) / rectangleHeight) * (bottomV - topV);
                    bottom = clipBottom;
                    bottomV = topV + delta;
                }
                if (left < clipLeft) {
                    horizontalClipDelta = rightU - leftU;
                    horizontalClipDelta=scaleClip_gfxDrawclippedgradientquad(horizontalClipDelta, ((f32) (clipLeft - left) / rectangleWidth));
                    left = clipLeft;
                    rectangleWidth = (f32) ((right - left) + 1);
                    leftU = (leftU + horizontalClipDelta);
                }
                if (clipRight < right) {
                    horizontalClipDelta = ((f32) (clipRight - left) / rectangleWidth) * (rightU - leftU);
                    right = clipRight;
                    rightU = leftU + horizontalClipDelta;
                }
            } else {
                return;
            }
        }
        {
            if ((rightU < leftU) || (bottomV < topV) || (g_combineImageRequiresChunks != 0)) {
                Combine_DrawTextureRectangleChunks(left, top, right, bottom, leftU, topV, rightU, bottomV);
            } else {
                Rect_EmitTextureRect(left, top, right, bottom, leftU, topV, rightU, bottomV);
            }
        }
    }
}

/**
 * Draws the bound image across a screen rectangle in horizontal strips, loading each strip before its texture
 * rectangle.
 * @param x0 Left edge in screen pixels.
 * @param y0 Top edge.
 * @param x1 Right edge, inclusive.
 * @param y1 Bottom edge, inclusive.
 * @param startU Left texture coordinate, a fraction of the image width.
 * @param startV Top texture coordinate, a fraction of the height.
 * @param endU Right texture coordinate.
 * @param endV Bottom texture coordinate.
 * @behavior Appends load, tile and texture rectangle commands per visible strip. A bound image MUST exist. When it
 * was marked for strips, G_LOADBLOCK uses dxt 0, so no odd row swap occurs; otherwise dxt comes from the stride.
 * @note Returns without drawing for a zero width or height image, or when x0 equals x1 or y0 equals y1, so a one
 * pixel wide or tall rectangle is skipped.
 * @hazard The strip height is 0 for pixel types other than 4, 8, 16 and 24, or rows too wide for texture memory,
 * and the loop then never ends.
 */
void Combine_DrawTextureRectangleChunks(s32 x0, s32 y0, s32 x1, s32 y1, f32 startU, f32 startV, f32 endU, f32 endV) {
    s32 scale;
    s32 dsdx;
    s32 dtdy;
    s32 rowBytes;
    s32 rows;
    s32 sStart;
    s32 vOff;
    s32 started;
    s32 bpp;
    s32 w;
    s32 st4;
    s32 h;
    s32 stride;
    s32 dx;
    s32 dy;
    s32 chunk;
    s32 y;
    s32 yNext;
    s32 yTop;
    s32 yBot;
    s32 tOff;
    u32 data;
    f32 fh;
    s32 intH;

    started = 0;
    if (g_combineBoundImage->width == 0) {
        return;
    }
    if (g_combineBoundImage->height == 0) {
        return;
    }
    if (x0 == x1) {
        return;
    }
    if (y0 == y1) {
        return;
    }
    w = g_combineBoundImage->width;
    dx = x1 - x0 + 1;
    dsdx = (s32)((endU - startU) * (f32)w * g_textureRectangleDerivativeScale) / dx;
    h = g_combineBoundImage->height;
    fh = (endV - startV) * (f32)h;
    dy = y1 - y0 + 1;
    intH = (s32)fh;
    dtdy = (s32)(fh * g_textureRectangleDerivativeScale) / dy;
    stride = g_combineBoundImage->stride;
    bpp = g_combineBoundImagePixelType;
    g_combineImageChunkState = 0;
    if (intH == 0) {
        scale = 1000;
    } else {
        scale = (s32)((f32)dy * g_textureRectangleDerivativeScale / fh);
    }
    x0 = x0 << 10;
    y0 = y0 << 10;
    y1 = y1 << 10;
    x1 = x1 << 10;
    vOff = (s32)(startV * (f32)h * g_textureRectangleCoordinateScales[0]);
    switch (bpp) {
    case 4:
        st4 = (s16)(u16)g_combineBoundImage->stride;
        chunk = (0x1000 / st4) & ~1;
        rowBytes = st4 / 2;
        break;
    case 8:
        chunk = (0x800 / g_combineBoundImage->stride) & ~1;
        rowBytes = g_combineBoundImage->stride;
        break;
    case 16:
        rowBytes = g_combineBoundImage->stride * 2;
        chunk = (0x800 / g_combineBoundImage->stride) & ~1;
        break;
    case 24:
        rowBytes = g_combineBoundImage->stride * 4;
        chunk = (0x400 / g_combineBoundImage->stride) & ~1;
        break;
    default:
        rowBytes = 0;
        chunk = 0;
        break;
    }
    if (g_combineBoundImage->height < chunk) {
        chunk = g_combineBoundImage->height;
    }
    rows = g_combineBoundImage->height;
    sStart = (s32)(startU * (f32)w * g_textureRectangleCoordinateScales[1]);
    y = 0;
    if (rows >= 0) {
        do {
            yNext = y + chunk;
            yTop = y0 + (scale * (y * 0x400 - vOff) >> 10);
            yBot = y0 + (scale * (yNext * 0x400 - vOff) >> 10) - 0x400;
            data = g_combineBoundImage->data + y * rowBytes;
            y = yNext;
            tOff = 0;
            if (yBot < yTop) {
                tOff = yTop;
                yTop = yBot;
                yBot = tOff;
                tOff = (chunk - 1) * 0x400;
            }
            if (yTop <= y1 && y0 <= yBot) {
                if (yTop < y0) {
                    tOff = tOff + ((s32)((y0 - yTop) * dtdy) >> 10);
                    yTop = y0;
                }
                if (y1 < yBot) {
                    yBot = y1;
                }
                if (g_combineImageRequiresChunks == 0) {
                    switch (bpp) {
                    case 4:
                        gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, data);
                        gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
                        gDPLoadSync(g_displayListCursor++);
                        gDPLoadBlock(g_displayListCursor++, G_TX_LOADTILE, 0, 0, ((((stride * chunk + 3) >> 2) - 1) < 2047 ? (((stride * chunk + 3) >> 2) - 1) : 2047), ((1 << 11) + (1 > stride / 16 ? 1 : stride / 16) - 1) / (1 > stride / 16 ? 1 : stride / 16));
                        gDPPipeSync(g_displayListCursor++);
                        gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_4b, ((stride >> 1) + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
                        gDPSetTileSize(g_displayListCursor++, G_TX_RENDERTILE, 0, 0, (stride - 1) * 4, (chunk - 1) * 4);
                        break;
                    case 8:
                        gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, data);
                        gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
                        gDPLoadSync(g_displayListCursor++);
                        gDPLoadBlock(g_displayListCursor++, G_TX_LOADTILE, 0, 0, ((((stride * chunk + 1) >> 1) - 1) < 2047 ? (((stride * chunk + 1) >> 1) - 1) : 2047), ((1 << 11) + (1 > stride / 8 ? 1 : stride / 8) - 1) / (1 > stride / 8 ? 1 : stride / 8));
                        gDPPipeSync(g_displayListCursor++);
                        gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_8b, (stride + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
                        gDPSetTileSize(g_displayListCursor++, G_TX_RENDERTILE, 0, 0, (stride - 1) * 4, (chunk - 1) * 4);
                        break;
                    case 16:
                        gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, data);
                        gDPSetTile(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
                        gDPLoadSync(g_displayListCursor++);
                        gDPLoadBlock(g_displayListCursor++, G_TX_LOADTILE, 0, 0, ((stride * chunk - 1) < 2047 ? (stride * chunk - 1) : 2047), ((1 << 11) + (1 > stride / 4 ? 1 : stride / 4) - 1) / (1 > stride / 4 ? 1 : stride / 4));
                        gDPPipeSync(g_displayListCursor++);
                        gDPSetTile(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, (stride * 2 + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
                        gDPSetTileSize(g_displayListCursor++, G_TX_RENDERTILE, 0, 0, (stride - 1) * 4, (chunk - 1) * 4);
                        break;
                    }
                } else {
                    switch (bpp) {
                    case 4:
                        gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, data);
                        gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
                        gDPLoadSync(g_displayListCursor++);
                        gDPLoadBlock(g_displayListCursor++, G_TX_LOADTILE, 0, 0, ((((stride * chunk + 3) >> 2) - 1) < 2047 ? (((stride * chunk + 3) >> 2) - 1) : 2047), 0);
                        gDPPipeSync(g_displayListCursor++);
                        gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_4b, ((stride >> 1) + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
                        gDPSetTileSize(g_displayListCursor++, G_TX_RENDERTILE, 0, 0, (stride - 1) * 4, (chunk - 1) * 4);
                        break;
                    case 8:
                        if (!started) {
                            started = 1;
                            gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
                            gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_8b, (stride + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
                            gDPSetTileSize(g_displayListCursor++, G_TX_RENDERTILE, 0, 0, (stride - 1) * 4, (chunk - 1) * 4);
                            gDPPipeSync(g_displayListCursor++);
                        }
                        gDPLoadSync(g_displayListCursor++);
                        gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, data);
                        gDPLoadBlock(g_displayListCursor++, G_TX_LOADTILE, 0, 0, ((((stride * chunk + 1) >> 1) - 1) < 2047 ? (((stride * chunk + 1) >> 1) - 1) : 2047), 0);
                        break;
                    case 16:
                        gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, data);
                        gDPSetTile(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
                        gDPLoadSync(g_displayListCursor++);
                        gDPLoadBlock(g_displayListCursor++, G_TX_LOADTILE, 0, 0, ((stride * chunk - 1) < 2047 ? (stride * chunk - 1) : 2047), 0);
                        gDPPipeSync(g_displayListCursor++);
                        gDPSetTile(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, (stride * 2 + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
                        gDPSetTileSize(g_displayListCursor++, G_TX_RENDERTILE, 0, 0, (stride - 1) * 4, (chunk - 1) * 4);
                        break;
                    }
                }
                gSPTextureRectangle(g_displayListCursor++, x0 >> 8, yTop >> 8, (x1 >> 8) + 4, (yBot >> 8) + 4, 0, sStart >> 5, tOff >> 5, dsdx, dtdy);
            }
        } while (y <= rows);
    }
}

const float g_combine_SetPrimitiveVertexModeConstantWords[1] = {
    -100.0f,
};

const float g_combine_DrawClippedImageRectangleConstants[4] = {
    1.0f, 1024.0f, 1024.0f, 1024.0f,
};

#if defined(VERSION_US_REV1)

Ovl3EncodedWordsLayout k_combineImageRegionWords = {
    { 0, 147536, 524288 },
};

struct {
    short type1;
    unsigned short unusedAfterType1;
    unsigned int flags1;
} g_menuItemFragmentTail = {
    0x0001,
    0x0000,
    0x90000000,
};
#endif

#if defined(VERSION_US_REV1)

struct {
    short x1;
    short y1;
    unsigned char red1;
    unsigned char green1;
    unsigned char blue1;
    unsigned char alpha1;
    int resource1;
} g_gradientQuadWidgetColorResource = {
    0x0000,
    0x0000,
    0x00,
    0x00,
    0xFF,
    0x01,
    0x00000385,
};

struct {
    unsigned int resourceCallback1;
} g_gradientQuadDrawSpriteCallback = {
    (unsigned int)g_menuPaged_Menu_DrawMenuOptionSprite,
};

struct {
    unsigned int callback1;
    unsigned int initializeCallback1;
    unsigned int parameter1;
    short type1;
    unsigned short unusedAfterType1;
    unsigned int flags1;
    short x1;
    short y1;
    unsigned char red1;
    unsigned char green1;
    unsigned char blue1;
    unsigned char alpha1;
} g_gradientQuadLabelWidgetHeader = {
    0x00000000,
    0x00000000,
    0x00000000,
    0x0000,
    0x0000,
    0x08000041,
    0x0000,
    0x000A,
    0x00,
    0x00,
    0xFF,
    0x01,
};
#endif

#if defined(VERSION_US_REV1)

struct {
    int resource1;
} g_gradientQuadOwnerChannelLabelResource = {
    (unsigned int)g_pakOwnerChannelLabelFixed,
};
#endif

/**
 * Blinks the picture forever by toggling video blanking, unless the bypass value is given.
 * @param bypass 5 returns at once.
 * @behavior For any other value never returns, calling osViBlack on every iteration with a state that flips every
 * 0x100000 iterations.
 */
void Gfx_BlinkVideoUnlessBypassed(s32 bypass) {
    s32 i = 0;

    while (bypass != 5) {
        s32 bit = i & 0x100000;

        i++;
        osViBlack(bit != 0);
    }
}
