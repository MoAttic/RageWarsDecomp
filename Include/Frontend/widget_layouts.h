#ifndef FRONTEND_WIDGET_LAYOUTS_H
#define FRONTEND_WIDGET_LAYOUTS_H
#include "types.h"

/**
 * A draft widget with parent, next and child links, an id, type, flags, bounds and the normal, selected and disabled states.
 * @behavior Describes a widget in the tree that menu screens build, with the three state widgets it switches between.
 */
typedef struct DraftWidget {
    struct DraftWidget *parent;
    struct DraftWidget *next;
    struct DraftWidget *child;
    s16 id;
    u16 type;
    u16 reservedHalfword;
    u16 flags;
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    char pad1C[0x10];
    struct DraftWidget *normal;
    struct DraftWidget *selected;
    struct DraftWidget *disabled;
} DraftWidget;
#endif
