#ifndef MENU_WIDGET_RECORDS_H
#define MENU_WIDGET_RECORDS_H
#include "types.h"
#include "Common/vector.h"

/**
 * A block of ten argument words.
 * @behavior Carries the ten words that a widget creation call passes along.
 */
struct Args {
    u32 words[10];
};

typedef struct Args Args;

/**
 * The 0x2C byte header block that opens a widget.
 * @behavior Holds the leading words of a widget that numeric widget creation copies from the widget it replaces.
 */
struct Header44 {
    s32 words[11];
};

typedef struct Header44 Header44;

/**
 * The five word instance header of a widget, readable as plain words or as two header words and a position.
 * @behavior Holds the placement of a widget instance, which creation copies between widgets.
 */
struct InstanceHdr {
    union {
        s32 w[5];
        struct { s32 header[2]; CVector3 position; } spatial;
    };
};

typedef struct InstanceHdr InstanceHdr;

/**
 * Four words that the numeric widget draw reads from its children.
 * @behavior Gives the numeric widget draw the x, y, z and w values of a child.
 */
struct QuadN64EngDrawNumericWidgetChildren {
    u32 x;
    u32 y;
    u32 z;
    u32 w;
};

typedef struct QuadN64EngDrawNumericWidgetChildren QuadN64EngDrawNumericWidgetChildren;




#endif
