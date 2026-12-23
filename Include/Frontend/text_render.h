#ifndef FRONTEND_TEXT_RENDER_H
#define FRONTEND_TEXT_RENDER_H
#include "Common/widget_tree.h"

/**
 * Text widget payload following the common widget bounds and transform.
 * @behavior Holds the string, fonts, styles and alignment of a text widget, which the text renderer reads to queue its glyphs.
 */
typedef struct TextWidget {
    char pad0[0x12];
    u16 flags;
    char pad14[0x18];
    u8 font, style, fontAlt, styleAlt, fontSelected, styleSelected;
    u16 align;
    s32 stringId;
    u8 *text;
} TextWidget;

/**
 * One queued glyph, with resolved position, dimensions and packed colour.
 * @behavior Records a glyph that is waiting to be drawn, so the text renderer can flush the whole queue at once.
 */
typedef struct TextSprite {
    s32 color;
    f32 x, y, width, height;
    u16 glyph;
    u16 pad16;
} TextSprite;
/* Arena allocator, also used as a pointer-returning API by Image_EmitMatrix. */
extern s32 ESmem_AllocateFrameHeapHigh(s32 byteCount);
#endif
