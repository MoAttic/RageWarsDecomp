#include "Common/texture.h"
#include "Common/rectangle_draw.h"
#include "Menu/Gfx/combine.h"
#include "Menu/Gfx/rect_symbols.h"
#include "Common/sitype.h"
#include "types.h"
#include "Common/resident_event_handler.h"
#include "Menu/gfx.h"
#include "Menu/gfx.h"

/**
 * Emits a pipe sync unless one is already recorded as sent.
 * @behavior When g_combinePipelineSyncPending is 0, sets it to 1 and appends gDPPipeSync to the display list.
 */
static inline void sync_rect(void) {
    Gfx *cmd;

    if (g_combinePipelineSyncPending == 0) {
        g_combinePipelineSyncPending = 1;
        cmd = g_displayListCursor++;
        gDPPipeSync(cmd);
    }
}

/**
 * Appends a raw two word command to the display list.
 * @param w0 first command word.
 * @param w1 second command word.
 * @behavior Writes the words at g_displayListCursor and advances the cursor.
 */
static inline void emit_rect(unsigned int w0, unsigned int w1) {
    Gfx *cmd;

    cmd = g_displayListCursor++;
    cmd->words.w0 = w0;
    cmd->words.w1 = w1;
}

/**
 * Appends a gSPTexture command for the render tile with both scale factors 0x8000.
 * @param on G_ON or G_OFF to enable or disable texturing.
 * @behavior Writes one command and advances g_displayListCursor.
 */
static inline void emitTextureState_rect(s32 on) {
    Gfx *cmd = g_displayListCursor++;
    gSPTexture(cmd, 0x8000, 0x8000, 0, G_TX_RENDERTILE, on);
}

/**
 * Appends a pipe sync and records it as sent.
 * @behavior Sets g_combinePipelineSyncPending to 1 and writes gDPPipeSync at the display list cursor, without
 * testing the flag.
 */
static inline void beginFrame_rect(void) {
    Gfx *g;

    g_combinePipelineSyncPending = 1;
    g = g_displayListCursor++;
    gDPPipeSync(g);
}

/**
 * Draws a colored rectangle that samples the whole bound image, honoring the clip bounds.
 * @param x left edge in screen pixels.
 * @param y top edge in screen pixels.
 * @param z depth, passed on to a parameter the callee does not use.
 * @param width rectangle width in pixels.
 * @param height rectangle height in pixels.
 * @param color packed color.
 * @behavior Calls Combine_DrawClippedImageRectangle with texture coordinates from 0 to
 * g_fullImageTextureCoordinate, which updates the render state and appends display list commands.
 */
void Rect_DrawRect(f32 x, f32 y, f32 z, f32 width, f32 height, u32 color) {
    Combine_DrawClippedImageRectangle(x, y, z, width, height, 0.0f, 0.0f, g_fullImageTextureCoordinate, g_fullImageTextureCoordinate, color);
}

/**
 * Draws an untextured rectangle with a color per corner.
 * @param x left edge in screen pixels.
 * @param y top edge in screen pixels.
 * @param depth not used.
 * @param z rectangle width in pixels.
 * @param a4 rectangle height in pixels.
 * @param a5 top left color.
 * @param a6 top right color.
 * @param a7 bottom left color.
 * @param a8 bottom right color.
 * @behavior Clears the textured rectangle and pipe sync flags, selects render mode 12, combine mode 5, no texture
 * perspective and texturing off, then, only when the texturing render switch is 0, draws the clipped gradient quad.
 */
void Rect_DrawGradientRectangle(f32 x, f32 y, s32 depth, f32 z, f32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    g_combineTexturedRectangleState = 0;
    g_combinePipelineSyncPending = 0;
    Combine_SetRenderMode(12);
    Combine_SetCombineMode(5);
    if (g_combineTextureTileMode != 7) {
        g_combineTextureTileMode = 7;
        sync_rect();
        emit_rect(0xE3000C00, 0);
    }
    if (g_combineTextureRenderMode != 14) {
        g_combineTextureRenderMode = 14;
        sync_rect();
        emitTextureState_rect(G_OFF);
    }
    if (g_combineRenderSwitches.texturingEnabled == 0) {
        Combine_SetPrimitiveVertexMode(9);
        Combine_DrawClippedGradientQuad(x, y, z, a4, a5, a6, a7, a8);
    }
}

/**
 * Invalidates the cached render state so that later draws emit it again.
 * @behavior When g_combineRenderStateEnabled is nonzero, clears it and the cached combine, tile, primitive, render,
 * texture, state word, palette, color and textured rectangle values. Otherwise does nothing. Emits no commands.
 */
void Rect_ResetRenderState(void) {
    if (g_combineRenderStateEnabled != 0) {
        g_combineRenderStateEnabled = 0;
        g_combineCachedCombineMode = 0;
        g_combineTextureTileMode = 0;
        g_combineCachedPrimitiveMode = 0;
        g_combineCachedRenderMode = 0;
        g_combineTextureRenderMode = 0;
        g_combineCachedStateWord = 0;
        g_combineLoadedPalette = 0;
        g_combineRectangleColor = 0;
        g_combineTexturedRectangleState = 0;
    }
}

/**
 * Switches texture perspective correction on or off.
 * @param mode 6 for perspective correction, 7 for none; other values only update the cache.
 * @behavior Does nothing when mode matches g_combineTextureTileMode. Otherwise stores it, emits a pipe sync if none
 * is recorded, and appends gDPSetTexturePersp for mode 6 or 7.
 */
void Rect_SetTexturePerspectiveMode(s32 mode) {
    if (mode != g_combineTextureTileMode) {
        g_combineTextureTileMode = mode;
        if (g_combinePipelineSyncPending == 0) {
            beginFrame_rect();
        }
        switch (mode) {
        case 6: {
            Gfx *g = g_displayListCursor++;
            gDPSetTexturePersp(g, G_TP_PERSP);
            break;
        }
        case 7: {
            Gfx *g = g_displayListCursor++;
            gDPSetTexturePersp(g, G_TP_NONE);
            break;
        }
        }
    }
}

/**
 * Switches RSP texturing on or off.
 * @param mode 13 for texturing on, 14 for off; other values only update the cache.
 * @behavior Forces mode 14 when the translucency render switch is off. Does nothing when mode matches
 * g_combineTextureRenderMode; otherwise stores it, emits a pipe sync if none is recorded, and appends gSPTexture
 * for 13 or 14.
 */
void Rect_SetTextureMode(s32 mode) {
    if (g_combineRenderSwitches.translucencyEnabled == 0) {
        mode = 14;
    }
    if (mode != g_combineTextureRenderMode) {
        g_combineTextureRenderMode = mode;
        if (g_combinePipelineSyncPending == 0) {
            beginFrame_rect();
        }
        if (mode == 13) gSPTexture(g_displayListCursor++, 32768, 32768, 0, 0, G_ON) else if (mode == 14) gSPTexture(g_displayListCursor++, 32768, 32768, 0, 0, G_OFF);
    }
}

/**
 * Emits a pipe sync unless one is already recorded.
 * @behavior When g_combinePipelineSyncPending is 0, sets it to 1 and appends gDPPipeSync.
 */
void Rect_SyncPipeline(void) {
    Gfx *gfx;

    if (g_combinePipelineSyncPending == 0) {
        g_combinePipelineSyncPending = 1;
        gDPPipeSync(g_displayListCursor++);
    }
}

/**
 * Forgets that a pipe sync was sent.
 * @behavior Clears g_combinePipelineSyncPending, so the next state change emits a new sync.
 */
void Rect_ResetPipelineSync(void) {
    g_combinePipelineSyncPending = 0;
}

/**
 * Sets the environment and primitive colors for rectangle drawing from one packed color.
 * @param color color as 0xAARRGGBB.
 * @behavior Does nothing when color matches g_combineRectangleColor. Otherwise stores it and appends an environment
 * color command (RGB, alpha 0) and a primitive color command (RGB and alpha), without a pipe sync.
 */
void Rect_SetPackedColor(u32 color) {
    Gfx *gfx;

    if (color == g_combineRectangleColor) {
        return;
    }
    g_combineRectangleColor = color;
    gfx = g_displayListCursor++;
    gDPSetEnvColor(gfx, color >> 16, (color & 0xFF00) >> 8, color, 0);
    gfx = g_displayListCursor++;

    gDPSetPrimColor(gfx, 0, 0, color >> 16, (color & 0xFF00) >> 8, color, color >> 24);
}

/**
 * Appends a texture rectangle that maps part of the bound image onto inclusive screen edges.
 * @param left first column in screen pixels.
 * @param top first row in screen pixels.
 * @param right last column, inclusive.
 * @param bottom last row, inclusive.
 * @param startU left texture coordinate as a fraction of the image width.
 * @param startV top texture coordinate as a fraction of the image height.
 * @param endU right texture coordinate as a fraction of the image width.
 * @param endV bottom texture coordinate as a fraction of the image height.
 * @behavior Reads g_combineBoundImage, which MUST be set, and draws nothing when it has zero width or height or
 * when left equals right or top equals bottom. Otherwise appends gSPTextureRectangle on tile 0.
 * @note Because the edges are inclusive, the equality test also rejects rectangles exactly one pixel wide or tall.
 * @hazard right equal to left - 1 or bottom equal to top - 1 divides by zero.
 */
void Rect_EmitTextureRect(s32 left, s32 top, s32 right, s32 bottom, f32 startU, f32 startV, f32 endU, f32 endV) {
    f32 scaleU;
    f32 scaleV;
    s32 dsdx;
    s32 dtdy;
    s32 startS;
    s32 startT;

    if (g_combineBoundImage->width == 0 || g_combineBoundImage->height == 0 || left == right || top == bottom) {
        return;
    }
    scaleU = g_combineBoundImage->width << 10;
    dsdx = (s32)((endU - startU) * scaleU) / (right - left + 1);
    scaleV = g_combineBoundImage->height << 10;
    dtdy = (s32)((endV - startV) * scaleV) / (bottom - top + 1);
    startS = startU * scaleU;
    startT = startV * scaleV;
    gSPTextureRectangle(g_displayListCursor++, left * 4, top * 4, (right + 1) * 4, (bottom + 1) * 4, 0, startS >> 5, startT >> 5, dsdx, dtdy);
}

#if defined(VERSION_EU_X)
unsigned int g_rectRetainedWords[3] = {
    0x00440460, 0x004404A0, 0x4F000000,
};
#endif

#if defined(VERSION_EU)
unsigned int k_rectPackedHalfwords[3] = {
    0x0800FF88, 0x011A011F, 0x011B011C,
};
#endif

#if defined(VERSION_DE)
float k_RectEncodedWords[3] = {
    0.01f, 1.2f, 0.05f,
};
#endif

#if defined(VERSION_US_REV1)
unsigned int g_SyncEncodedWords[3] = {
    0x0043F600, 0x0043F640, 0x4F000000,
};
#endif

const float g_rect_DrawRectConstantWords[1] = {
    1.0f,
};

#if !(defined(VERSION_EU_X) || defined(VERSION_US_REV1))
/**
 * Gives the time of the OS counter in seconds.
 * @return osGetTime() divided by g_systemClockFrequency, both as doubles.
 * @behavior Reads the OS timer and the counter rate; changes nothing.
 */
f64 Gfx_GetNormalizedCounter(void) {
    return Libc_SignedLongLongToDouble(osGetTime()) / Libc_SignedLongLongToDouble(g_systemClockFrequency);
}
#endif

#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/**
 * Gives the time of the OS counter in seconds, using the US revision 1 conversion helper.
 * @return osGetTime() divided by g_systemClockFrequency, both as doubles.
 * @behavior Reads the OS timer and the counter rate; changes nothing.
 */
f64 Gfx_GetConvertedCounterRatio(void) {
    return Libc_SignedLongLongToDoubleUsRev1(osGetTime()) / Libc_SignedLongLongToDoubleUsRev1(g_systemClockFrequency);
}
#endif
