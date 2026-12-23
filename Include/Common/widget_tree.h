#ifndef COMMON_WIDGET_TREE_H
#define COMMON_WIDGET_TREE_H
typedef signed int ( *WidgetEventHandler)(void *, signed int, signed int, signed int, signed int);
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/packed_callback_symbols.h"
#include "Common/packed_callback_symbols.h"
#include "Common/menu_screen_elements.h"
#include "Common/sharedplayer.h"
#include "Common/resident_event_handler.h"

/**
 * @behavior Screen rectangle in pixels with left, right, top and bottom edges, used for clip, widget and text batch bounds.
 */
struct WidgetRect {
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
};
struct WidgetPointHitView;
/**
 * @behavior Partial view of a widget used for point hit tests with next and child links, id, selector and bounding rectangle.
 */
struct WidgetPointHitView {
    char pad0[4];
    struct WidgetPointHitView *next;
    struct WidgetPointHitView *child;
    s16 id;
    u16 selector;
    char pad10[4];
    s16 x;
    s16 y;
    s16 width;
    s16 height;
};


struct Widget;

struct WidgetTreePositionView;
typedef struct WidgetTreePositionView WidgetTreePositionView;

struct WidgetTreePositionView;
/**
 * @behavior Partial view of a widget tree node with parent, next and child links and a type code.
 */
struct WidgetTreePositionView {
    struct WidgetTreePositionView *parent;
    struct WidgetTreePositionView *next;
    struct WidgetTreePositionView *child;
    char padC[2];
    u16 type;
    char pad10[0x1C];
};


struct t_dldc;
typedef struct t_dldc sm_dldc;

extern int g_widgetTextBatchMode;

struct NodeFrontendReplaceWidgetLinks;
/**
 * @behavior Widget link triple holding the parent, next sibling and first child pointers.
 */
struct NodeFrontendReplaceWidgetLinks {
    struct NodeFrontendReplaceWidgetLinks *parent;
    struct NodeFrontendReplaceWidgetLinks *nextSibling;
    struct NodeFrontendReplaceWidgetLinks *firstChild;
};


/**
 * @behavior Widget node with a next link, a selected resource id, flags and an x and y position.
 */
typedef struct WidgetNode {
    struct WidgetNode *next;
    char pad4[0xC - 4];
    s16 resource; /* +0x0C: selected resource identifier */
    char padE[0x12 - 0xE];
    unsigned short flags;
    s16 x; /* +0x14: widget position */
    s16 y; /* +0x16 */
} WidgetNode;




struct WidgetReferenceNodeView;
typedef struct WidgetReferenceNodeView WidgetReferenceNodeView;

struct WidgetFrontendDrawImageWidget;
/**
 * @behavior Partial view of an image widget exposing its flags at offset 0x12 and its image handle at 0x2C.
 */
struct WidgetFrontendDrawImageWidget {
    char pad0[0x12];
    u16 flags;
    char pad14[0x18];
    s32 image;
};

struct WidgetFrontendDrawImageWidget;
typedef struct WidgetFrontendDrawImageWidget WidgetFrontendDrawImageWidget;

struct Widget;

struct Widget;

struct Tree;

struct BatchRec;
typedef struct BatchRec BatchRec;


struct NodeFrontendReplaceWidgetLinks;
typedef struct NodeFrontendReplaceWidgetLinks NodeFrontendReplaceWidgetLinks;

struct WidgetLayout;
/**
 * @behavior Widget layout with alpha, flags, position, size, offset, scale and four corner colors.
 */
struct WidgetLayout {
    char pad0[0x10];
    u8 alpha;
    char pad11;
    u16 flags;
    s16 x, y;
    s16 width, height;
    s16 offsetX, offsetY;
    f32 scaleX, scaleY;
    s32 reservedWord;
    u32 colors[4];
};

struct MenuWidget;

struct Tree;
/**
 * @behavior Tree node with parent, next and child links and an id.
 */
struct Tree {
    struct Tree *parent;
    struct Tree *next;
    struct Tree *child;
    short id;
    char pad0E[0x6];
    short reservedHalfwordFirst;
    short reservedHalfwordSecond;
};
typedef struct Tree Tree;


struct WidgetAncestorOffsetView;
/**
 * @behavior Partial view of a widget with a link to the next ancestor and its x and y offsets at offset 0x14.
 */
struct WidgetAncestorOffsetView {
    struct WidgetAncestorOffsetView *next;
    char pad4[0x14 - 4];
    s16 x;
    s16 y;
};

struct WidgetAncestorOffsetView;

struct t_dldc;
/**
 * @behavior Draw context with a position, flags, x and y scale, alpha and a clip region rectangle.
 */
struct t_dldc {
    s32 x;
    s32 y;
    s32 flags;
    f32 XScale;
    f32 YScale;
    u8 alpha;
    u8 pad15[3];
    struct WidgetRect Rgn;
};


struct Pair14;

struct WidgetFrontendUpdateSliderGeometry;
/**
 * @behavior Partial view of a slider part widget exposing its x, y, width and height at offset 0x14.
 */
struct WidgetFrontendUpdateSliderGeometry {
    char pad0[0x14];
    s16 x;
    s16 y;
    s16 width;
    s16 height;
};
struct Slider;
struct WidgetFrontendUpdateSliderGeometry;
/**
 * @behavior Slider widget with parent id, minimum, maximum, step and value, track bounds, and thumb and fill part widgets.
 */
struct Slider {
    char pad0[0xC];
    s16 parentId;
    char padE[0x36];
    s32 min;
    s32 max;
    s32 step;
    s32 value;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    struct WidgetFrontendUpdateSliderGeometry *thumb;
    struct WidgetFrontendUpdateSliderGeometry *fill;
    s32 flags;
};

struct Slider;
typedef struct Slider Slider;


struct WidgetLayout;
typedef struct WidgetLayout WidgetLayout;

struct WidgetReferenceNodeView;
/**
 * @behavior Partial view of a widget with left and right links, kind, flags and a set of reference pointers at offset 0x2C.
 */
struct WidgetReferenceNodeView {
    char pad0[4];
    struct WidgetReferenceNodeView *left;
    struct WidgetReferenceNodeView *right;
    char padC[2];
    u16 kind;
    char pad10[2];
    u16 flags;
    char pad14[0x18];
    void *ref2C;
    void *ref30;
    void *ref34;
    void *ref38;
    char pad3C[8];
    void *ref44;
};


struct WidgetPointHitView;
typedef struct WidgetPointHitView WidgetPointHitView;


extern int g_textBatchFontId;






struct MenuWidget;

struct BatchRec;
struct TextSprite;
/**
 * @behavior Text batch record with its bounding area, a cursor into the text sprite list and a sprite count.
 */
struct BatchRec {
    struct WidgetRect area;
    struct TextSprite *cursor;
    s32 count;
};

char *Node_GetStringByIndex(s32);
s32 Node_CompareRecordShortValuesRomEntry(char *, char *);
#endif
