#ifndef FRONTEND_WIDGET_LAYOUTS_H
#define FRONTEND_WIDGET_LAYOUTS_H
#include "types.h"

/**
 * A widget with tree links, id, type, flags, bounds, transform and the normal, selected and disabled states.
 * @behavior Describes a widget in the tree that menu screens build, with the three state widgets it switches between.
 */
typedef struct DraftWidget {
    /** Parent widget. @behavior MAY be null at the root. */
    struct DraftWidget *parent; /* +0x00 */
    /** Next sibling. @behavior MAY be null. */
    struct DraftWidget *next; /* +0x04 */
    /** First child. @behavior MAY be null. */
    struct DraftWidget *child; /* +0x08 */
    /** Resource id of the widget. @behavior Lookups MUST match it. */
    s16 id; /* +0x0C */
    /** Widget type. @behavior Drawing MUST select its handler by it. */
    u16 type; /* +0x0E */
    /** Opacity of the widget. @behavior Drawing MUST apply it. */
    u8 alpha; /* +0x10 */
    /** Widget flags. @behavior Hidden and selection state MUST be read from them. */
    u16 flags; /* +0x12 */
    /** Horizontal position inside the parent. @behavior Layout MUST add the parent position. */
    s16 x; /* +0x14 */
    /** Vertical position inside the parent. @behavior Layout MUST add the parent position. */
    s16 y; /* +0x16 */
    /** Width of the bounds. @behavior Hit tests MUST use it. */
    s16 width; /* +0x18 */
    /** Height of the bounds. @behavior Hit tests MUST use it. */
    s16 height; /* +0x1A */
    /** Horizontal draw offset. @behavior Drawing MUST add it. */
    s16 offsetX; /* +0x1C */
    /** Vertical draw offset. @behavior Drawing MUST add it. */
    s16 offsetY; /* +0x1E */
    /** Horizontal draw scale. @behavior MUST apply only when scaled is set. */
    f32 scaleX; /* +0x20 */
    /** Vertical draw scale. @behavior MUST apply only when scaled is set. */
    f32 scaleY; /* +0x24 */
    /** Nonzero applies the scale. @behavior Zero MUST draw at natural size. */
    s32 scaled; /* +0x28 */
    /** Child drawn by default. @behavior MUST be drawn when neither other state applies. */
    struct DraftWidget *normal; /* +0x2C */
    /** Child drawn while selected. @behavior MUST only be drawn while selected. */
    struct DraftWidget *selected; /* +0x30 */
    /** Child drawn while disabled. @behavior MUST only be drawn while disabled. */
    struct DraftWidget *disabled; /* +0x34 */
} DraftWidget;
#endif
