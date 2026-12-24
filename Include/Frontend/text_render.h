#ifndef FRONTEND_TEXT_RENDER_H
#define FRONTEND_TEXT_RENDER_H
#include "Common/widget_tree.h"

/**
 * A text widget: the common tree links, bounds and transform followed by the text styles and string.
 * @behavior Holds the string, fonts, styles and alignment of a text widget, which the text renderer reads to queue its glyphs.
 */
typedef struct TextWidget {
    /** Parent widget. @behavior MAY be null at the root. */
    struct TextWidget *parent; /* +0x00 */
    /** Next sibling. @behavior MAY be null. */
    struct TextWidget *next; /* +0x04 */
    /** First child. @behavior MAY be null. */
    struct TextWidget *child; /* +0x08 */
    /** Resource id of the widget. @behavior Lookups MUST match it. */
    s16 id; /* +0x0C */
    /** Widget type. @behavior Drawing MUST select its handler by it. */
    u16 type; /* +0x0E */
    /** Opacity of the widget. @behavior Text drawing MUST apply it. */
    u8 alpha; /* +0x10 */
    /** Widget flags. @behavior Hidden and selection state MUST be read from them. */
    u16 flags; /* +0x12 */
    /** Horizontal position inside the parent. @behavior Layout MUST add the parent position. */
    s16 x; /* +0x14 */
    /** Vertical position inside the parent. @behavior Layout MUST add the parent position. */
    s16 y;
    /** Width of the bounds. @behavior Alignment MUST use it. */
    s16 width; /* +0x18 */
    /** Height of the bounds. @behavior Alignment MUST use it. */
    s16 height;
    /** Horizontal draw offset. @behavior Drawing MUST add it. */
    s16 offsetX; /* +0x1C */
    /** Vertical draw offset. @behavior Drawing MUST add it. */
    s16 offsetY;
    /** Horizontal draw scale. @behavior MUST apply only when scaled is set. */
    f32 scaleX; /* +0x20 */
    /** Vertical draw scale. @behavior MUST apply only when scaled is set. */
    f32 scaleY;
    /** Nonzero applies the scale. @behavior Zero MUST draw at natural size. */
    s32 scaled; /* +0x28 */
    /** Font of normal text. @behavior MUST name a loaded font. */
    u8 font; /* +0x2C */
    /** Style of normal text. @behavior MUST select the colour style. */
    u8 style;
    /** Font of selected text. @behavior A value of -1 MUST keep the normal font. */
    u8 fontAlt; /* +0x2E */
    /** Style of selected text. @behavior A value of -1 MUST keep the normal style. */
    u8 styleAlt;
    /** Font of disabled text. @behavior A value of -1 MUST keep the normal font. */
    u8 fontSelected; /* +0x30 */
    /** Style of disabled text. @behavior A value of -1 MUST keep the normal style. */
    u8 styleSelected;
    /** Horizontal and vertical alignment bits. @behavior Layout MUST honour them. */
    u16 align; /* +0x32 */
    /** Archive string used without text. @behavior A value of -1 MUST mean none. */
    s32 stringId; /* +0x34 */
    /** Literal string. @behavior A null pointer MUST fall back to stringId. */
    u8 *text; /* +0x38 */
} TextWidget;

/**
 * One queued glyph, with its resolved position, dimensions and packed colour.
 * @behavior Records a glyph that is waiting to be drawn, so the text renderer can flush the whole queue at once.
 */
typedef struct TextSprite {
    /** Packed RGBA colour. @behavior The flush MUST draw with it. */
    s32 color; /* +0x00 */
    /** Horizontal screen position. @behavior MUST already be resolved. */
    f32 x; /* +0x04 */
    /** Vertical screen position. @behavior MUST already be resolved. */
    f32 y;
    /** Width on screen. @behavior MUST include any scale. */
    f32 width; /* +0x0C */
    /** Height on screen. @behavior MUST include any scale. */
    f32 height;
    /** Glyph index. @behavior MUST select the tile to draw. */
    u16 glyph; /* +0x14 */
} TextSprite;
/* Arena allocator, also used as a pointer-returning API by Image_EmitMatrix. */
extern s32 ESmem_AllocateFrameHeapHigh(s32 byteCount);
#endif
