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
 * Emits a pipeline sync unless one was already sent for this batch.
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
 * Appends a raw command to the display list.
 * @param w0 First command word.
 * @param w1 Second command word.
 */
static inline void emit_rect(unsigned int w0, unsigned int w1) {
    Gfx *cmd;

    cmd = g_displayListCursor++;
    cmd->words.w0 = w0;
    cmd->words.w1 = w1;
}

/**
 * Appends a texture command that turns sampling on or off with both scale factors at 0x8000, which is 1.0.
 * @param on Nonzero to turn sampling on.
 */
static inline void emitTextureState_rect(s32 on) {
    Gfx *cmd = g_displayListCursor++;
    gSPTexture(cmd, 0x8000, 0x8000, 0, G_TX_RENDERTILE, on);
}

/**
 * Emits the first pipeline sync of a batch and marks it as sent.
 */
static inline void beginFrame_rect(void) {
    Gfx *g;

    g_combinePipelineSyncPending = 1;
    g = g_displayListCursor++;
    gDPPipeSync(g);
}

/**
 * Draws a filled rectangle.
 * @param x left edge.
 * @param y top edge.
 * @param z depth.
 * @param width rectangle width.
 * @param height rectangle height.
 * @param color fill color.
 * @behavior Draws the rectangle through the clipped image path with the full texture area, so the clip bounds apply.
 */
void Rect_DrawRect(f32 x, f32 y, f32 z, f32 width, f32 height, u32 color) {
    Combine_DrawClippedImageRectangle(x, y, z, width, height, 0.0f, 0.0f, g_fullImageTextureCoordinate, g_fullImageTextureCoordinate, color);
}

/**
 * Draws a rectangle with a four color gradient.
 * @param x left edge.
 * @param y top edge.
 * @param depth depth value.
 * @param z rectangle width.
 * @param a4 rectangle height.
 * @param a5 first corner color.
 * @param a6 second corner color.
 * @param a7 third corner color.
 * @param a8 fourth corner color.
 * @behavior Sets the shaded render and combine modes first and then draws the rectangle with the corner colors.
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
 * Clears the cached render state.
 * @behavior Forgets every cached combine, tile and render mode, so the next draw reloads them. It does nothing when the state is already clear.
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
 * Selects the texture filtering and perspective mode.
 * @param mode texture tile mode.
 * @behavior Does nothing when the mode is already active, and otherwise emits the other mode command for it after a pipe sync.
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

/* Sets the environment and primitive colours from a packed 0xAARRGGBB colour when it differs from
   the last one set, g_combineRectangleColor: appends 0xFB (environment, alpha zero) and 0xFA (primitive, with
   alpha) commands to the display list g_displayListCursor_SimpleDrawcachedmodel points into. */
/**
 * Selects the texture render mode.
 * @param mode texture render mode.
 * @behavior Falls back to mode 14 when translucency is off, ignores a mode that is already active and otherwise emits the render mode command after a pipe sync.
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
 * Emits a pipe sync once.
 * @behavior Adds a pipe sync to the display list unless one is already pending.
 */
void Rect_SyncPipeline(void) {
    Gfx *gfx;

    if (g_combinePipelineSyncPending == 0) {
        g_combinePipelineSyncPending = 1;
        gDPPipeSync(g_displayListCursor++);
    }
}

/**
 * Clears the pending pipe sync flag.
 * @behavior Lets the next state change emit a new pipe sync.
 */
void Rect_ResetPipelineSync(void) {
    g_combinePipelineSyncPending = 0;
}

/**
 * Sets the color used for rectangles.
 * @param color packed color.
 * @behavior Does nothing when the color is already set, and otherwise emits the fill color command.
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
 * Emits a texture rectangle command.
 * @param left left edge in screen pixels.
 * @param top top edge in screen pixels.
 * @param right right edge in screen pixels.
 * @param bottom bottom edge in screen pixels.
 * @param startU left texture coordinate.
 * @param startV top texture coordinate.
 * @param endU right texture coordinate.
 * @param endV bottom texture coordinate.
 * @behavior Converts the edges and texture coordinates to the fixed point values of the command and appends it to the display list.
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
/* Ratio of the cycle counter osGetTime returns to the counter rate g_systemClockFrequency, each converted to a double. */
/**
 * Reads the system timer in seconds.
 * @return the elapsed time as a double.
 * @behavior Divides the hardware counter by the counter frequency.
 */
f64 Gfx_GetNormalizedCounter(void) {
    return Libc_SignedLongLongToDouble(osGetTime()) / Libc_SignedLongLongToDouble(g_systemClockFrequency);
}
#endif

#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/**
 * Reads the system timer in seconds.
 * @return the elapsed time as a double.
 * @behavior Divides the hardware counter by the counter frequency.
 */
f64 Gfx_GetConvertedCounterRatio(void) {
    return Libc_SignedLongLongToDoubleUsRev1(osGetTime()) / Libc_SignedLongLongToDoubleUsRev1(g_systemClockFrequency);
}
#endif
