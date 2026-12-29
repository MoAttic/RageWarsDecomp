#include "Gfx/player_updatefragtagselection_data.h"
#include "Common/widget_texture_retention.h"
#include "Frontend/frontend_openresourcearchive.h"
#include "Common/texture.h"
#include "types.h"
#include "Common/resident_event_handler.h"
#include "Menu/Gfx/combine.h"
#include "Math/smos_invokewidgetcallback.h"
#include "Common/archive_chunk_images.h"
#include "Common/rectangle_draw.h"
#include "Node/node_configurescrolledtablecell.h"
#include "Ui/XFiles/x_plus.h"
#include "Widget/widget_drawtextwidget.h"
#include "Frontend/widget.h"
#include "Frontend/node.h"
#include "Ui/Quag/E_SMem.h"

void Widget_DrawVisibleSiblings(Widget *node, sm_dldc event);

/* unit WIDGET_DRAWTEXTWIDGET.CPP */
/**
 * Restores a previously saved engine clip rectangle.
 * @behavior Sets the engine clip bounds to the four edges of the rectangle.
 * @param clip rectangle to restore, as returned earlier by the engine.
 */
static inline void Widget_RestoreClipBounds(struct WidgetRect *clip) {
    N64Eng_SetClipBounds(clip->left, clip->top, clip->right, clip->bottom);
}

/**
 * Reports whether an image area would be drawn over by text that is still queued.
 * @behavior Compares the area with the area of each queued text batch, edges inclusive. Changes nothing.
 * @param area screen rectangle in pixels.
 * @return 1 when the area touches or overlaps a queued batch, otherwise 0.
 */
static inline s32 Widget_OverlapsTextBatchForClear(struct WidgetRect *area) {
    BatchRec *batch;
    s32 i;

    for (i = 0; i < g_textBatchCount; i++) {
        batch = &g_textBatches[i];
        if (area->right < batch->area.left || batch->area.right < area->left || area->bottom < batch->area.top ||
            batch->area.bottom < area->top) {
            continue;
        }
        return 1;
    }
    return 0;
}

/**
 * Reports whether a gradient area would be drawn over by text that is still queued.
 * @behavior Compares the area with the area of each queued text batch, edges inclusive. Changes nothing.
 * @param area screen rectangle in pixels.
 * @return 1 when the area touches or overlaps a queued batch, otherwise 0.
 */
static inline s32 Widget_OverlapsTextBatchForDraw(struct WidgetRect *area) {
    BatchRec *batch;
    s32 i;

    for (i = 0; i < g_textBatchCount; i++) {
        batch = &g_textBatches[i];
        if (area->right < batch->area.left || batch->area.right < area->left || area->bottom < batch->area.top ||
            batch->area.bottom < area->top) {
            continue;
        }
        return 1;
    }
    return 0;
}

GlyphBuffer *Node_GetGlyphBuffer(s32);

/**
 * Opens a text batch series for one font and style under the current clip rectangle.
 * @behavior Saves the engine clip bounds and the font and style in the text batch globals, and loads that font's glyph buffer, letter spacing, line height and vertical offset.
 * @param font font index, read as a signed byte.
 * @param style style index, read as a signed byte.
 */
static inline void textBegin(u8 font, u8 style) {
    N64Eng_GetClipBounds(&g_frontendClipBounds.left, &g_frontendClipBounds.top,
                   &g_frontendClipBounds.right, &g_frontendClipBounds.bottom);
    g_textBatchFontId = (s8)font;
    g_textBatchStyle = (s8)style;
    g_textGlyphBuffer = Node_GetGlyphBuffer((s8)font);
    g_textGlyphSpacing = Node_GetFontLetterSpacing((s8)font);
    g_textLineHeight = Node_GetFontLineHeight((s8)font);
    g_textVerticalOffset = Node_GetFontVerticalOffset((s8)font);
}

/**
 * Reports whether a batch being built collides with text already queued.
 * @behavior Compares the batch area with the area of each queued batch, edges inclusive. Changes nothing.
 * @param next batch whose area is already filled in and which is not yet counted in the queue.
 * @return 1 when it touches or overlaps a queued batch, otherwise 0.
 */
static inline s32 textOverlaps(BatchRec *next) {
    s32 i;
    BatchRec *batch;
    for (i = 0; i < g_textBatchCount; i++) {
        batch = &g_textBatches[i];
        if (next->area.right < batch->area.left || batch->area.right < next->area.left ||
            batch->area.top > next->area.bottom || batch->area.bottom < next->area.top) continue;
        return 1;
    }
    return 0;
}

/**
 * Reports whether queued text was laid out under a different clip rectangle.
 * @behavior Compares the four edges with the clip bounds saved for the queued batches. Changes nothing.
 * @param current clip rectangle now in effect.
 * @return 1 when any edge differs, otherwise 0.
 */
static inline s32 textClipChanged(struct WidgetRect *current) {
    if (current->left != g_frontendClipBounds.left) return 1;
    if (current->top != g_textClipTop) return 1;
    if (current->right != g_textClipRight) return 1;
    return current->bottom != g_textClipBottom;
}

/**
 * Draws all queued text in one pass per glyph texture and empties the queue.
 * @behavior Returns at once on an empty queue. Otherwise sets the text combine mode, applies the clip saved for the queue, loads each glyph texture once and draws its sprites from every batch, advancing the batch cursors. The previous clip is restored and the batch count becomes zero.
 * @note When a glyph texture cannot be obtained, the batches that reach that glyph draw none of their remaining glyphs, because their cursors never advance past it.
 * @invariant The sprites of each queued batch are sorted by glyph index.
 */
void Widget_FlushTextBatches(void) {
    u16 first;
    u16 last;
    u16 page;
    s32 i;
    s32 current;
    s32 loaded;
    s32 texture;
    struct WidgetRect clip;
    BatchRec *batch;
    TextSprite *sprite;

    if (g_textBatchCount == 0) {
        return;
    }
    first = 96;
    last = 0;
    if (g_widgetTextBatchMode != 0x53333 || g_frontendRenderStateInitialized == 0) {
        g_widgetTextBatchMode = 0x53333;
        Combine_ConfigurePrimitiveRenderFlags(0x53333);
        g_frontendRenderStateInitialized = 1;
    }
    N64Eng_GetClipBounds(&clip.left, &clip.top, &clip.right, &clip.bottom);
    N64Eng_SetClipBounds(g_frontendClipBounds.left, g_textClipTop, g_textClipRight, g_textClipBottom);
    for (current = 0; current < g_textBatchCount; current++) {
        sprite = g_textBatches[current].cursor;
        page = sprite->glyph;
        if (first < page) {
            page = first;
        }
        first = page;
        page = sprite[g_textBatches[current].count - 1].glyph;
        if (page < last) {
            page = last;
        }
        last = page;
    }
    for (current = first; current <= last; current++) {
        loaded = 0;
        for (i = 0; i < g_textBatchCount; i++) {
            batch = &g_textBatches[i];
            while (current == batch->cursor->glyph && batch->count > 0) {
                sprite = batch->cursor;
                if (!loaded) {
                    texture = Node_GetBankTileTexture(current & 0xFF, g_textBatchFontId, g_textBatchStyle);
                    if (texture == 0) {
                        i = g_textBatchCount;
                        break;
                    }
                    Combine_BindImageTexture(texture);
                    loaded = 1;
                }
                Rect_DrawRect(sprite->x, sprite->y, 10.0f, sprite->width, sprite->height, sprite->color);
                batch->cursor++;
                batch->count--;
            }
        }
    }
    Widget_RestoreClipBounds(&clip);
    g_textBatchCount = 0;
}

/**
 * Draws an image widget at the context alpha, keeping it in order with queued text.
 * @behavior Does nothing when the widget is not visible or its clip area is empty. Narrows the clip when the widget has flag 0x200, flushes queued text that overlaps the area, draws the image tinted white at the context alpha, and restores the clip.
 * @param widget image widget to draw.
 * @param args draw context by value: parent origin, scale, flags and alpha from 0 to 255.
 */
void Widget_DrawImageWidget(WidgetFrontendDrawImageWidget *widget, sm_dldc args) {
    struct WidgetRect box;
    struct WidgetRect area;
    struct WidgetRect saved;
    struct WidgetRect clip;
    s32 clipped;
    s32 texture;
    s32 color;

    clipped = 0;
    if (Widget_ComputeWidgetBounds(&area, &box, widget, &args) == 0) {
        return;
    }
    if (widget->flags & 0x200) {
        N64Eng_GetClipBounds(&saved.left, &saved.top, &saved.right, &saved.bottom);
        clip = saved;
        if (Node_ClampRectToClip(&clip, &box) == 0) {
            return;
        }
        clipped = 1;
        N64Eng_SetClipBounds(clip.left, clip.top, clip.right, clip.bottom);
    }
    if (Widget_OverlapsTextBatchForClear(&area)) {
        Widget_FlushTextBatches();
    }
    texture = Node_GetImageTexture(widget->image, 1);
    color = (args.alpha << 24) | 0xFFFFFF;
    if (g_widgetTextBatchMode != 0x53333 || g_frontendRenderStateInitialized == 0) {
        g_widgetTextBatchMode = 0x53333;
        Combine_ConfigurePrimitiveRenderFlags(0x53333);
        g_frontendRenderStateInitialized = 1;
    }
    Combine_BindImageTexture(texture);
    Rect_DrawRect(area.left, area.top, 0.0f, area.right - area.left + 1, area.bottom - area.top + 1, color);
    if (clipped) {
        N64Eng_SetClipBounds(saved.left, saved.top, saved.right, saved.bottom);
    }
}

/**
 * Draws a rectangle shaded between the widget's four corner colours.
 * @behavior Does nothing when the widget is not visible, all four corner alphas are zero or its clip area is empty. Narrows the clip when the widget has flag 0x200, flushes overlapping queued text, draws the gradient with each corner alpha scaled by the context alpha, and restores the clip.
 * @param widget gradient widget to draw, with corner colours packed as 0xAARRGGBB.
 * @param args draw context by value: parent origin, scale, flags and alpha from 0 to 255.
 */
void Widget_DrawGradientWidget(WidgetLayout *widget, sm_dldc args) {
    struct WidgetRect box;
    struct WidgetRect area;
    struct WidgetRect saved;
    struct WidgetRect clip;
    s32 clipped;

    clipped = 0;
    if (Widget_ComputeWidgetBounds(&area, &box, widget, &args) == 0) {
        return;
    }
    if (((u8)(widget->colors[0] >> 24) | (u8)(widget->colors[1] >> 24) | (u8)(widget->colors[2] >> 24) |
         (u8)(widget->colors[3] >> 24)) == 0) {
        return;
    }
    if (widget->flags & 0x200) {
        N64Eng_GetClipBounds(&saved.left, &saved.top, &saved.right, &saved.bottom);
        clip = saved;
        if (Node_ClampRectToClip(&clip, &box) == 0) {
            return;
        }
        clipped = 1;
        N64Eng_SetClipBounds(clip.left, clip.top, clip.right, clip.bottom);
    }
    if (Widget_OverlapsTextBatchForDraw(&area)) {
        Widget_FlushTextBatches();
    }
    if (g_widgetTextBatchMode != 0x53533 || g_frontendRenderStateInitialized == 0) {
        g_widgetTextBatchMode = 0x53533;
        Combine_ConfigurePrimitiveRenderFlags(0x53533);
        g_frontendRenderStateInitialized = 1;
    }
    Combine_BindImageTexture(0);
    Rect_DrawGradientRectangle(area.left, area.top, 0.0f, area.right - area.left + 1, area.bottom - area.top + 1,
                  (widget->colors[0] & 0xFFFFFF) | ((args.alpha * (u8)(widget->colors[0] >> 24) / 255) << 24),
                  (widget->colors[1] & 0xFFFFFF) | ((args.alpha * (u8)(widget->colors[1] >> 24) / 255) << 24),
                  (widget->colors[2] & 0xFFFFFF) | ((args.alpha * (u8)(widget->colors[2] >> 24) / 255) << 24),
                  (widget->colors[3] & 0xFFFFFF) | ((args.alpha * (u8)(widget->colors[3] >> 24) / 255) << 24));
    if (clipped) {
        N64Eng_SetClipBounds(saved.left, saved.top, saved.right, saved.bottom);
    }
}

/**
 * Lays out a widget's string and queues its glyphs for the next text flush.
 * @behavior Takes the widget text, or else the string of its string id, and draws nothing when it has neither. Chooses the disabled (flag 0x100), selected (flag 0x40) or normal font and style, aligns the string, and queues one sprite per glyph that is horizontally on screen. It flushes first when font, style or clip change or the new text overlaps queued text, and after the sixteenth batch.
 * @param widget text widget. Align bits 0 to 1 select left (0), centre (1) or right (2). Bits 2 to 3 select top (0), middle (4) or bottom (8).
 * @param args draw context by value: parent origin, scale, flags and alpha from 0 to 255.
 * @note A font or style of -1 for the selected or disabled state falls back to the normal one.
 * @hazard Glyphs are indexed by character code minus 32 with no range check, so the string MUST hold only characters present in the font.
 * @hazard The sprites live in the high frame heap, so the queue MUST be flushed within the same frame.
 */
void Widget_DrawTextWidget(TextWidget *widget, sm_dldc args) {
    struct WidgetRect box, saved, clip, area, current;
    s32 clipped, length, width, mismatch, count, i, tempX, tempY;
    u8 font, style;
    u8 *text;
    f32 x, y, sub; u8 *resolved;
    BatchRec *batch;
    TextSprite *sprites, *sprite;
    sm_font_char *glyph;
    u32 color; s16 glyphId;
    resolved = widget->text;
    clipped = 0;
    if (!resolved) {
        if (widget->stringId == -1) return;
        resolved = (u8 *)Node_GetStringByIndex(widget->stringId);
    }
    text=resolved;
    if (!Widget_ComputeWidgetBounds(&area, &box, widget, &args)) return;
    if (widget->flags & 0x200) {
        N64Eng_GetClipBounds(&saved.left, &saved.top, &saved.right, &saved.bottom);
        clip = saved;
        if (!Node_ClampRectToClip(&clip, &box)) return;
        clipped = 1;
        N64Eng_SetClipBounds(clip.left, clip.top, clip.right, clip.bottom);
    }
    length = XPlus_StringLength(text);
    if (args.flags & 0x100) { font=widget->fontSelected; style=widget->styleSelected; }
    else if (args.flags & 0x40) { font=widget->fontAlt; style=widget->styleAlt; }
    else { font=widget->font; style=widget->style; }
    if ((s8)font == -1) font=widget->font;
    if ((s8)style == -1) style=widget->style;
    if (g_textBatchCount) {
        N64Eng_GetClipBounds(&current.left, &current.top, &current.right, &current.bottom);
        mismatch = textClipChanged(&current);
        if (mismatch || g_textBatchFontId != (s8)font || g_textBatchStyle != (s8)style) {
            if (g_textBatchCount) Widget_FlushTextBatches();
            textBegin(font, style);
        }
    } else textBegin(font, style);
    width = Node_MeasureTextPrefix((s8)font, text, length) * args.XScale;
    x = 0.0f;
    switch (widget->align & 3) {
        case 0: x=area.left; break;
        case 1: x=(area.left+area.right)/2-width/2; break;
        case 2: {s32 edge=area.right; ++edge; x=edge-width;} break;
    }
    y = 0.0f;
    switch (widget->align & 12) {
        case 0: y=area.top; y-=g_textVerticalOffset*args.YScale; break;
        case 4:
            y=(area.top+area.bottom)/2; y-=g_textVerticalOffset*args.YScale; y-=(g_textLineHeight/2)*args.YScale; break;
        case 8:
            sub=(g_textLineHeight+g_textVerticalOffset)*args.YScale;
            y=area.bottom; y-=sub; break;
    }
    batch=&g_textBatches[g_textBatchCount];
    tempX=x; batch->area.left=tempX; batch->area.right=tempX+width;
    tempY=(s32)y+(s32)(g_textVerticalOffset*args.YScale);
    batch->area.top=tempY; batch->area.bottom=tempY+(s32)(g_textLineHeight*args.YScale);
    if (batch->area.left >= batch->area.right) batch->area.right=batch->area.left+1;
    if (batch->area.bottom <= batch->area.top) batch->area.bottom=batch->area.top+1;
    if (textOverlaps(batch)) { Widget_FlushTextBatches(); textBegin(font, style); }
    sprite=ESmem_AllocateFrameHeapHigh(length*sizeof(TextSprite));
    sprites=sprite;
    g_textBatches[g_textBatchCount].cursor=sprites;
    color=((u32)args.alpha<<24)|0xFFFFFF;
    count=0;

    for (i=0; i<length; i++) {
        glyphId=*text-32;
        sprite->glyph=glyphId;
        glyph=&g_textGlyphBuffer->glyphs[glyphId];
        sprite->color=color;
        sprite->x=x;
        sprite->y=y+glyph->BaselineOffset*args.YScale;
        sprite->width=glyph->width*args.XScale;
        sprite->height=glyph->height*args.YScale;
        text++;
        if (sprite->x<g_frontendViewportWidth && sprite->x+sprite->width>0.0f) { sprite++; count++; }
        x+=glyph->width*args.XScale; x+=g_textGlyphSpacing*args.XScale;
    }
    if (clipped) N64Eng_SetClipBounds(saved.left, saved.top, saved.right, saved.bottom);
    if (count>0) {
        g_textBatches[g_textBatchCount].count=count;
        XPlus_SortArray((char *)g_textBatches[g_textBatchCount].cursor, count, sizeof(TextSprite), Node_CompareRecordShortValuesRomEntry);
        g_textBatchCount++;
        if (g_textBatchCount>=16) Widget_FlushTextBatches();
    }
}


#include "Frontend/widget_layouts.h"

void Widget_DrawWidget(DraftWidget *, sm_dldc);
/**
 * Draws the one child of a choice widget that matches its current state.
 * @behavior Picks the disabled child when context flag 0x100 is set, else the selected child for flag 0x40, else the normal child. It draws that child with the child's own x and y cancelled out, so it sits at the choice widget's origin. Draws nothing when the widget is not visible or the child is missing.
 * @param widget choice widget.
 * @param args draw context by value: parent origin, scale, flags and alpha.
 */
static inline void drawWidgetChoice(DraftWidget *widget, sm_dldc args) {
        struct WidgetRect area;
        struct WidgetRect box;
        DraftWidget *child;
        if (Widget_ComputeWidgetBounds(&area, &box, widget, &args)) {
            if (args.flags & 0x100) child = widget->disabled;
            else if (args.flags & 0x40) child = widget->selected;
            else child = widget->normal;
            if (child) {
                args.x -= (s32)(child->x * args.XScale);
                args.y -= (s32)(child->y * args.YScale);
                Widget_DrawWidget(child, args);
            }
        }
}

/**
 * Draws a group of type 2 after forcing the frontend render state to be set up again.
 * @behavior Marks the render state uninitialised, then draws the visible children, clipped to the group when it has flag 0x200, and restores the clip. Draws nothing when the group is not visible or its clip area is empty.
 * @param widget group widget.
 * @param args draw context by value: parent origin, scale, flags and alpha.
 */
static inline void drawWidgetResetGroup(DraftWidget *widget, sm_dldc args) {
        struct WidgetRect box;
        struct WidgetRect saved;
        struct WidgetRect clip;
        struct WidgetRect area;
        s32 clipped;
        clipped = 0;
        g_frontendRenderStateInitialized = 0;
        if (Widget_ComputeWidgetBounds(&area, &box, widget, &args)) {
            if (widget->flags & 0x200) {
                N64Eng_GetClipBounds(&saved.left, &saved.top, &saved.right, &saved.bottom);
                clip = saved;
                if (!Node_ClampRectToClip(&clip, &box)) return;
                clipped = 1;
                N64Eng_SetClipBounds(clip.left, clip.top, clip.right, clip.bottom);
            }

            Widget_DrawVisibleSiblings((Widget *)widget->child, args);
            if (clipped) N64Eng_SetClipBounds(saved.left, saved.top, saved.right, saved.bottom);
        }
}

/**
 * Draws the contents of a plain group widget.
 * @behavior Draws the visible children, clipped to the group when it has flag 0x200, and restores the clip. Draws nothing when the group is not visible or its clip area is empty.
 * @param widget group widget.
 * @param args draw context by value: parent origin, scale, flags and alpha.
 */
static inline void drawWidgetGroup(DraftWidget *widget, sm_dldc args) {
        struct WidgetRect box;
        struct WidgetRect area;
        struct WidgetRect saved;
        struct WidgetRect clip;
        s32 clipped;
        clipped = 0;
        if (Widget_ComputeWidgetBounds(&area, &box, widget, &args)) {
            if (widget->flags & 0x200) {
                N64Eng_GetClipBounds(&saved.left, &saved.top, &saved.right, &saved.bottom);
                clip = saved;
                if (!Node_ClampRectToClip(&clip, &box)) return;
                clipped = 1;
                N64Eng_SetClipBounds(clip.left, clip.top, clip.right, clip.bottom);
            }

            Widget_DrawVisibleSiblings((Widget *)widget->child, args);
            if (clipped) N64Eng_SetClipBounds(saved.left, saved.top, saved.right, saved.bottom);
        }
}

#if defined(VERSION_US)
const unsigned int k_widgetConstantWords[1] = {
    0x10000B00,
};
#endif
/**
 * Sends a widget to the drawing routine of its type.
 * @behavior Type 3 is an image, 4 text, 6 a gradient, 8 a choice, 2 and 1 groups. Any other type goes to its registered widget callback. Unless the type's handler flags have bit 0, the render state is reset before that call and a no-op command follows a nonzero result, and the frontend render state is marked uninitialised.
 * @param widget widget to draw.
 * @param args draw context by value: parent origin, scale, flags and alpha.
 */
void Widget_DrawWidget(DraftWidget *widget, sm_dldc args) {
    switch (widget->type) {
    case 3:
        Widget_DrawImageWidget((void *)widget, args);
        break;
    case 4:
        Widget_DrawTextWidget((void *)widget, args);
        break;
    case 6:
        Widget_DrawGradientWidget((void *)widget, args);
        break;
    case 8:
        drawWidgetChoice(widget, args);
        break;
    case 2:
        drawWidgetResetGroup(widget, args);
        break;
    case 1:
        drawWidgetGroup(widget, args);
        break;
    default: {
        s32 flags;
        flags = Menu_GetElementHandlerFlags(widget->type);
        if (!(flags & 1)) {
            N64Eng_ResetRenderState();
            g_frontendRenderStateInitialized = 0;
        }
        if (Smos_InvokeWidgetCallback((void *)widget, args) && !(flags & 1)) {
            N64Eng_RenderNoop();
            g_frontendRenderStateInitialized = 0;
        }
        break;
    }
    }
}

/**
 * Folds a widget into the draw context and computes where it draws and where it can be hit.
 * @behavior Merges the widget's flag bits and alpha into the context, halving the alpha for flag 1. For a visible result it writes both rectangles, applies context and widget scale, clamps the hit box to the viewport with a minimum size of one pixel, and moves the context origin and region to the draw rectangle.
 * @param draw receives the draw rectangle in screen pixels, not clamped to the viewport.
 * @param hit receives the clamped hit and clip box. Flags 0x800 and 0x400 choose whether it follows the widget scale and offset.
 * @param widget widget to measure.
 * @param ctx draw context, updated in place. Pass a copy to keep the parent values.
 * @return 1 when the widget has alpha, has the visible flag 8 and its hit box reaches the viewport, otherwise 0.
 * @note The context flags and alpha are already changed when 0 is returned. Context flag 0x4000 stops the widget from adding its selected and disabled bits.
 */
s32 Widget_ComputeWidgetBounds(struct WidgetRect *draw, struct WidgetRect *hit, WidgetLayout *widget, sm_dldc *ctx) {
    u16 flags = widget->flags;
    s32 parentFlags = ctx->flags;
    f32 parentScaleX = ctx->XScale;
    f32 parentScaleY = ctx->YScale;
    s32 centred = flags & 0x800;
    s32 useDraw = flags & 0x400;
    s32 halfW = widget->width >> 1;
    s32 halfH = widget->height >> 1;
    s32 drawHalfW;
    s32 drawHalfH;
    s32 centreX;
    s32 centreY;

    if (!(parentFlags & 0x4000)) {
        ctx->flags = parentFlags | (flags & 0x140);
    }
    ctx->flags |= widget->flags & 0x609;
    if (widget->alpha < 0xFF) {
        ctx->alpha = ctx->alpha * widget->alpha / 255;
    }
    if (ctx->flags & 1) {
        ctx->alpha >>= 1;
    }
    if (ctx->alpha == 0) {
        return 0;
    }
    if (!(widget->flags & 8)) {
        return 0;
    }
    if (ctx->XScale != 1.0f || ctx->YScale != 1.0f || widget->scaleX != 1.0f || widget->scaleY != 1.0f) {
        centreX = (widget->x + widget->offsetX + widget->width * 0.5f) * ctx->XScale;
        centreY = (widget->y + widget->offsetY + widget->height * 0.5f) * ctx->YScale;
        ctx->XScale *= widget->scaleX;
        ctx->YScale *= widget->scaleY;
        drawHalfW = widget->width * ctx->XScale * 0.5f;
        drawHalfH = widget->height * ctx->YScale * 0.5f;
        draw->left = centreX - drawHalfW + ctx->x;
        draw->right = centreX + drawHalfW + ctx->x;
        draw->top = centreY - drawHalfH + ctx->y;
        draw->bottom = centreY + drawHalfH + ctx->y;
    } else {
        draw->left = ctx->x + widget->x + widget->offsetX;
        draw->top = ctx->y + widget->y + widget->offsetY;
        draw->right = draw->left + widget->width - 1;
        draw->bottom = draw->top + widget->height - 1;
        drawHalfW = widget->width >> 1;
        drawHalfH = widget->height >> 1;
    }
    centreX = (f32)(widget->x + widget->width / 2) * parentScaleX;
    centreY = (f32)(widget->y + widget->height / 2) * parentScaleY;
    if (centred && useDraw) {
        *hit = *draw;
    } else if (!centred && !useDraw) {
        if (parentScaleX != 1.0f) {
            hit->left = (s32)(widget->x * parentScaleX) + ctx->x;
        } else {
            hit->left = widget->x + ctx->x;
        }
        hit->right = hit->left + widget->width;
        if (parentScaleY != 1.0f) {
            hit->top = (s32)(widget->y * parentScaleY) + ctx->y;
        } else {
            hit->top = widget->y + ctx->y;
        }
        hit->bottom = hit->top + widget->height;
    } else if (centred) {
        hit->left = centreX - drawHalfW + ctx->x;
        hit->top = centreY - drawHalfH + ctx->y;
        hit->right = centreX + drawHalfW + ctx->x;
        hit->bottom = centreY + drawHalfH + ctx->y;
    } else {
        hit->left = centreX - halfW + widget->offsetX + ctx->x;
        hit->top = centreY - halfH + widget->offsetY + ctx->y;
        hit->right = centreX + halfW + widget->offsetX + ctx->x;
        hit->bottom = centreY + halfH + widget->offsetY + ctx->y;
    }
    if (hit->left < 0) {
        hit->left = 0;
    } else if (hit->left > g_frontendViewportWidth) {
        return 0;
    }
    if (hit->right < 0) {
        return 0;
    }
    if (hit->right > g_frontendViewportWidth) {
        hit->right = g_frontendViewportWidth;
    }
    if (hit->top < 0) {
        hit->top = 0;
    } else if (hit->top > g_frontendViewportHeight) {
        return 0;
    }
    if (hit->bottom < 0) {
        return 0;
    }
    if (hit->bottom > g_frontendViewportHeight) {
        hit->bottom = g_frontendViewportHeight;
    }
    if (hit->right <= hit->left) {
        hit->right = hit->left + 1;
    }
    if (hit->bottom <= hit->top) {
        hit->bottom = hit->top + 1;
    }
    ctx->x = draw->left;
    ctx->y = draw->top;
    ctx->Rgn = *draw;
    return 1;
}

/* unit K_WIDGETCONSTANTWORDS.CPP */

/* unit WIDGET_FINDWIDGETATPOINT.CPP */
/* Draws a visible widget (flag 8): when Widget_ComputeWidgetBounds places it, and its draw flags ask for
   clipping (0x200), it narrows the current scissor from N64Eng_GetClipBounds to the widget's box through
   Node_ClampRectToClip_FrontendOpenresourcearchive (skipping the draw when nothing is left) and applies it with N64Eng_SetClipBounds; it then
   draws the widget through Widget_DrawWidget and restores the saved scissor if it was narrowed. */

/**
 * Draws a top-level widget, holding the engine clip to its box when it asks for clipping.
 * @behavior Does nothing for a hidden widget. Measures it on a copy of the context, narrows the clip when the resulting flags have 0x200, draws it with the unchanged context and restores the clip.
 * @param widget widget to draw.
 * @param args draw context by value: parent origin, scale, flags and alpha.
 */
void Widget_DrawVisibleWidgetClipped(Widget *widget, sm_dldc args) {
    struct WidgetRect box;
    struct WidgetRect area;
    struct WidgetRect saved;
    struct WidgetRect clip;
    sm_dldc local;
    s32 clipped;

    clipped = 0;
    if (widget->flags & 8) {
        local = args;
        if (Widget_ComputeWidgetBounds(&area, &box, widget, &local) != 0) {
            if (local.flags & 0x200) {
                N64Eng_GetClipBounds(&saved.left, &saved.top, &saved.right, &saved.bottom);
                clip = saved;
                if (Node_ClampRectToClip(&clip, &box) == 0) {
                    return;
                }
                clipped = 1;
                N64Eng_SetClipBounds(clip.left, clip.top, clip.right, clip.bottom);
            }

            Widget_DrawWidget((DraftWidget *)widget, args);
            if (clipped) {
                N64Eng_SetClipBounds(saved.left, saved.top, saved.right, saved.bottom);
            }
        }
    }
}

/**
 * Draws a widget list, leaving out the hidden entries.
 * @behavior Draws in list order every node that has the visible flag 8.
 * @param node first node of the list, or 0 for none.
 * @param event draw context handed unchanged to each draw.
 */
void Widget_DrawVisibleSiblings(Widget *node, sm_dldc event) {
    for (; node != 0; node = node->next) {
        if (node->flags & 8) {
            Widget_DrawWidget((DraftWidget *)node, event);
        }
    }
}

/**
 * Ends a screen's text drawing and opens the text clip to the full viewport again.
 * @behavior Flushes the queued text, then sets the saved text clip bounds to the viewport.
 */
void Widget_ResetTextClipBounds(void) {

    struct WidgetRect *state;

    Widget_FlushTextBatches();
    state = &g_frontendClipBounds;
    state->top = 0;
    state->left = 0;
    state->right = g_frontendViewportWidth;
    state->bottom = g_frontendViewportHeight;
}

/**
 * Shows or hides a widget.
 * @behavior Sets or clears flag bit 3, the visible flag, and keeps the other bits.
 * @param object widget to change.
 * @param enabled nonzero shows the widget, zero hides it.
 */
void Widget_SetWidgetFlag08(void *object, int enabled) {
    u16 *flags = &((Widget *)(object))->flags;
    if (enabled) {
        *flags |= 8;
    } else {
        *flags &= 0xFFF7;
    }
}

/**
 * Dims or restores a widget.
 * @behavior Sets or clears flag bit 0, which halves the widget's alpha when drawn, and keeps the other bits.
 * @param record widget to change.
 * @param enable nonzero sets the flag, zero clears it.
 */
void Widget_SetWidgetFlag01(struct Widget *record, int enable) {
    if (enable) {
        record->flags |= 1;
    } else {
        record->flags &= ~1;
    }
}

/**
 * Marks or unmarks a widget as selected.
 * @behavior Sets or clears flag bit 6, which picks the selected font, style and choice child, and keeps the other bits.
 * @param object widget to change.
 * @param enabled nonzero sets the flag, zero clears it.
 */
void Widget_SetWidgetFlag40(void *object, int enabled) {
    u16 *flags = &((Widget *)(object))->flags;
    if (enabled) {
        *flags |= 0x40;
    } else {
        *flags &= 0xFFBF;
    }
}

/**
 * Marks or unmarks a widget as disabled.
 * @behavior Sets or clears flag bit 8, which picks the disabled font, style and choice child, and keeps the other bits.
 * @param object widget to change.
 * @param enable nonzero sets the flag, zero clears it.
 */
void Widget_SetWidgetFlag100(void *object, int enable) {
    struct Widget *record = object;
    if (enable) {
        record->flags |= 0x100;
    } else {
        record->flags &= ~0x100;
    }
}

/**
 * Writes the two adjacent 16-bit fields at byte offset 0x14 of a record.
 * @behavior Stores the two values and changes nothing else.
 * @param record record to change.
 * @param first value for the field at offset 0x14.
 * @param second value for the field at offset 0x16.
 */
void Widget_SetPairValues(struct MenuWidget *record, s16 first, s16 second) {
    record->x = first;
    record->y = second;
}

/**
 * Finds the widget under a screen point, preferring whatever is drawn last.
 * @behavior Searches later siblings first, then children, then the node itself, adding each node's x and y to the origin on the way down. A node is accepted when its id is not -1, the point is inside its rectangle, edges inclusive, and its kind has a registered handler.
 * @param hit receives the accepted node. It MUST be 0 on entry, since a nonzero value ends the search at once.
 * @param node first node to search, which MUST NOT be 0.
 * @param args draw context by value whose x and y are the parent origin in pixels.
 * @param px screen x of the point.
 * @param py screen y of the point.
 * @note Neither the visible flag nor the widget scale is taken into account.
 */
void Widget_FindWidgetAtPoint(Widget **hit, Widget *node, sm_dldc args, s32 px, s32 py) {
    if (*hit != 0) {
        return;
    }
    if (node->next != 0) {
        Widget_FindWidgetAtPoint(hit, node->next, args, px, py);
    }
    if (*hit != 0) {
        return;
    }
    args.x += node->x;
    args.y += node->y;
    if (node->child != 0) {
        Widget_FindWidgetAtPoint(hit, node->child, args, px, py);
    }
    if (*hit != 0) {
        return;
    }
    if (node->id == -1) {
        return;
    }
    if (px < args.x || args.x + node->width < px || py < args.y ||
        args.y + node->height < py) {
        return;
    }
    if (FindKindHandler(node->kind) != 0) {
        *hit = node;
    }
}

/**
 * Gathers the flag bits present anywhere on a parent chain.
 * @behavior ORs the flags of every node along the parent links. Changes nothing.
 * @param node widget the walk starts at, or 0 for none.
 * @return the union of the flag halfwords, zero for an empty chain.
 */
s32 Widget_CollectSiblingFlags(struct WidgetNode *node) {
    s32 flags = 0;

    while (node != 0) {
        flags |= node->flags;
        node = node->parent;
    }
    return flags;
}

/**
 * Reports whether anything on a parent chain would be drawn.
 * @behavior Checks flag bit 3 up the chain. Changes nothing.
 * @param node widget the walk starts at, or 0 for none.
 * @return 1 when at least one node is visible, otherwise 0.
 */
s32 Widget_AnyVisibleSibling(struct WidgetNode *node) {
    u32 flags = 0;

    while (node != 0) {
        flags |= node->flags;
        node = node->parent;
    }
    return (flags >> 3) & 1;
}

/**
 * Reports whether a parent chain holds a dimmed widget.
 * @behavior Checks flag bit 0 up the chain. Changes nothing.
 * @param node widget the walk starts at, or 0 for none.
 * @return 1 when at least one node has the flag, otherwise 0.
 */
s32 Widget_AnySiblingFlag01(struct WidgetNode *node) {
    s32 flags = 0;

    while (node != 0) {
        flags |= node->flags;
        node = node->parent;
    }
    return flags & 1;
}

/**
 * Reports whether a parent chain holds a selected widget.
 * @behavior Checks flag bit 6 up the chain. Changes nothing.
 * @param node widget the walk starts at, or 0 for none.
 * @return 1 when at least one node has the flag, otherwise 0.
 */
s32 Widget_AnySiblingFlag40(struct WidgetNode *node) {
    u32 flags = 0;

    while (node != 0) {
        flags |= node->flags;
        node = node->parent;
    }
    return (flags >> 6) & 1;
}

/**
 * Reports whether a parent chain holds a disabled widget.
 * @behavior Checks flag bit 8 up the chain. Changes nothing. Menus use it to skip entries that cannot be chosen.
 * @param node widget the walk starts at, or 0 for none.
 * @return 1 when at least one node has the flag, otherwise 0.
 */
s32 Widget_ListHasFlag100(struct WidgetNode *node) {
    u32 flags = 0;

    while (node != 0) {
        flags |= node->flags;
        node = node->parent;
    }
    return (flags >> 8) & 1;
}

/**
 * Gets a widget's position relative to the root by walking up its parents.
 * @behavior Adds the x and y of the node and of every ancestor on its parent chain and writes both totals.
 * @param node widget to locate, which MUST NOT be 0.
 * @param x receives the summed horizontal offset in pixels.
 * @param y receives the summed vertical offset in pixels.
 */
void Widget_SumNodeOffsets(struct Widget *node, s32 *x, s32 *y) {
    s32 sumX = node->x;
    s32 sumY = node->y;

    while (node->parent != 0) {
        node = node->parent;
        sumX += node->x;
        sumY += node->y;
    }
    *x = sumX;
    *y = sumY;
}

/* unit FRONTEND_DRAWEUROPEANCLIPPEDCHILDREN.CPP */
#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/**
 * Placeholder callback that reports nothing happened.
 * @behavior Has no effects.
 * @return always zero.
 */
s32 Frontend_ReturnZeroCallback(void) {
    return 0;
}

#if defined(VERSION_EU_X)
/**
 * Widget draw routine that clips the children to the widget's box, built for eu-x.
 * @behavior Draws nothing when the widget is not visible. Narrows the clip when the widget has flag 0x200, draws the visible children and restores the clip.
 * @param widget parent widget.
 * @param args draw context by value: parent origin, scale, flags and alpha.
 * @note The result of the clip intersection is ignored, so the children are drawn even when nothing of the box lies inside the old clip.
 */
void Frontend_DrawEuropeanClippedChildren(MenuWidget *widget, sm_dldc args) {
    Shared_Quad area;
    Shared_Quad basis;
    Shared_Quad saved;
    Shared_Quad clip;
    s32 changed;

    changed = 0;
    if (Widget_ComputeWidgetBounds(&area, &basis, widget, &args) != 0) {
        if (widget->flags & 0x200) {
            N64Eng_GetClipBounds(&saved.w[0], &saved.w[2], &saved.w[1], &saved.w[3]);
            clip = saved;
            Node_ClampRectToClip(&clip, &basis);
            N64Eng_SetClipBounds(clip.w[0], clip.w[2], clip.w[1], clip.w[3]);
            changed = 1;
        }
        Widget_DrawVisibleSiblings(widget->child, args);
        if (changed != 0) {
            N64Eng_SetClipBounds(saved.w[0], saved.w[2], saved.w[1], saved.w[3]);
        }
    }
}
#endif
#if defined(VERSION_US_REV1)
/**
 * Widget draw routine that clips the children to the widget's box, built for us-rev1.
 * @behavior Draws nothing when the widget is not visible. Narrows the clip when the widget has flag 0x200, draws the visible children and restores the clip.
 * @param widget parent widget.
 * @param args draw context by value: parent origin, scale, flags and alpha.
 * @note The result of the clip intersection is ignored, so the children are drawn even when nothing of the box lies inside the old clip.
 */
void Frontend_DrawChildListWithClip(MenuWidget *widget, sm_dldc args) {
    Shared_Quad area;
    Shared_Quad basis;
    Shared_Quad saved;
    Shared_Quad clip;
    s32 changed;

    changed = 0;
    if (Widget_ComputeWidgetBounds(&area, &basis, widget, &args) != 0) {
        if (widget->flags & 0x200) {
            N64Eng_GetClipBounds(&saved.w[0], &saved.w[2], &saved.w[1], &saved.w[3]);
            clip = saved;
            Node_ClampRectToClip(&clip, &basis);
            N64Eng_SetClipBounds(clip.w[0], clip.w[2], clip.w[1], clip.w[3]);
            changed = 1;
        }
        Widget_DrawVisibleSiblings(widget->child, args);
        if (changed != 0) {
            N64Eng_SetClipBounds(saved.w[0], saved.w[2], saved.w[1], saved.w[3]);
        }
    }
}
#endif
#endif
