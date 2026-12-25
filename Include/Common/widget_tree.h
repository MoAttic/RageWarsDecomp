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
typedef struct WidgetFrontendUpdateSliderGeometry WidgetFrontendUpdateSliderGeometry;

/**
 * @behavior Screen rectangle in pixels with left, right, top and bottom edges, used for clip, widget and text batch bounds.
 */
struct WidgetRect {
    /** Left edge in pixels. @behavior MUST NOT exceed right in a non empty rectangle. */
    s32 left;
    /** Right edge in pixels. @behavior Inclusive edge of the area. */
    s32 right;
    /** Top edge in pixels. @behavior MUST NOT exceed bottom in a non empty rectangle. */
    s32 top;
    /** Bottom edge in pixels. @behavior Inclusive edge of the area. */
    s32 bottom;
};
struct Widget;

struct WidgetTreeNode;
typedef struct WidgetTreeNode WidgetTreeNode;

struct WidgetTreeNode;
/**
 * A widget seen as a node of the screen tree: links, id, type, bounds and transform.
 * @behavior Tree edits MUST relink nodes through the parent, next and child pointers.
 */
struct WidgetTreeNode {
    /** Parent widget. @behavior MAY be null at the root. */
    struct WidgetTreeNode *parent;
    /** Next sibling. @behavior MAY be null. */
    struct WidgetTreeNode *next;
    /** First child. @behavior MAY be null. */
    struct WidgetTreeNode *child;
    /** Resource id of the widget. @behavior Lookups MUST match it. */
    s16 id;
    /** Widget type. @behavior Event and draw handlers MUST be selected by it. */
    u16 type;
    /** Opacity of the widget, 0 to 255. @behavior Drawing MUST apply it. */
    u8 alpha;
    /** Widget flags. @behavior Visibility and selection state MUST be read from them. */
    u16 flags;
    /** Horizontal position inside the parent, in pixels. @behavior Layout MUST add the parent position. */
    s16 x;
    /** Vertical position inside the parent, in pixels. @behavior Layout MUST add the parent position. */
    s16 y;
    /** Width of the bounds in pixels. @behavior Bounds MUST use it. */
    s16 width;
    /** Height of the bounds in pixels. @behavior Bounds MUST use it. */
    s16 height;
    /** Horizontal draw offset. @behavior Drawing MUST add it. */
    s16 offsetX;
    /** Vertical draw offset. @behavior Drawing MUST add it. */
    s16 offsetY;
    /** Horizontal draw scale. @behavior Children MUST inherit it. */
    f32 scaleX;
    /** Vertical draw scale. @behavior Children MUST inherit it. */
    f32 scaleY;
    /** Scale switch word of the widget record. @behavior It MUST keep the layout of struct Widget. */
    s32 scaled;
};


struct t_dldc;
typedef struct t_dldc sm_dldc;

extern int g_widgetTextBatchMode;

struct NodeFrontendReplaceWidgetLinks;
/**
 * @behavior Widget link triple holding the parent, next sibling and first child pointers.
 */
struct NodeFrontendReplaceWidgetLinks {
    /** Parent widget. @behavior MAY be null. */
    struct NodeFrontendReplaceWidgetLinks *parent;
    /** Next sibling. @behavior MAY be null. */
    struct NodeFrontendReplaceWidgetLinks *nextSibling;
    /** First child. @behavior MAY be null. */
    struct NodeFrontendReplaceWidgetLinks *firstChild;
};


/**
 * A widget seen as a link of its parent chain, with its resource id, flags and position.
 * @behavior Flag queries MUST walk from a widget to the root through the parent pointers.
 */
typedef struct WidgetNode {
    /** Parent widget. @behavior MAY be null at the root. */
    struct WidgetNode *parent;
    /** Next sibling. @behavior MAY be null. */
    struct WidgetNode *next;
    /** First child. @behavior MAY be null. */
    struct WidgetNode *child;
    /** Resource id of the widget. @behavior Lookups MUST match it. */
    s16 resource;
    /** Widget type. @behavior Event and draw handlers MUST be selected by it. */
    u16 kind;
    /** Opacity of the widget, 0 to 255. @behavior Drawing MUST apply it. */
    u8 alpha;
    /** Widget flags. @behavior Visibility, selection and disabled state MUST be read from them. */
    unsigned short flags;
    /** Horizontal position inside the parent, in pixels. @behavior Layout MUST add the parent position. */
    s16 x;
    /** Vertical position inside the parent, in pixels. @behavior Layout MUST add the parent position. */
    s16 y;
} WidgetNode;





struct WidgetFrontendDrawImageWidget;
/**
 * An image widget: the common widget header followed by its image number.
 * @behavior Drawing MUST show the image at the widget bounds.
 */
struct WidgetFrontendDrawImageWidget {
    /** Parent widget. @behavior MAY be null at the root. */
    struct WidgetFrontendDrawImageWidget *parent;
    /** Next sibling. @behavior MAY be null. */
    struct WidgetFrontendDrawImageWidget *next;
    /** First child. @behavior MAY be null. */
    struct WidgetFrontendDrawImageWidget *child;
    /** Resource id of the widget. @behavior Lookups MUST match it. */
    s16 id;
    /** Widget type. @behavior Event and draw handlers MUST be selected by it. */
    u16 type;
    /** Opacity of the widget, 0 to 255. @behavior Drawing MUST apply it. */
    u8 alpha;
    /** Widget flags. @behavior Visibility and selection state MUST be read from them. */
    u16 flags;
    /** Horizontal position inside the parent, in pixels. @behavior Layout MUST add the parent position. */
    s16 x;
    /** Vertical position inside the parent, in pixels. @behavior Layout MUST add the parent position. */
    s16 y;
    /** Width of the bounds in pixels. @behavior Bounds MUST use it. */
    s16 width;
    /** Height of the bounds in pixels. @behavior Bounds MUST use it. */
    s16 height;
    /** Horizontal draw offset. @behavior Drawing MUST add it. */
    s16 offsetX;
    /** Vertical draw offset. @behavior Drawing MUST add it. */
    s16 offsetY;
    /** Horizontal draw scale. @behavior Children MUST inherit it. */
    f32 scaleX;
    /** Vertical draw scale. @behavior Children MUST inherit it. */
    f32 scaleY;
    /** Scale switch word of the widget record. @behavior It MUST keep the layout of struct Widget. */
    s32 scaled;
    /** Texture number of the image. @behavior MUST index the loaded texture table. */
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
 * A widget header followed by four corner colours, as bounds layout and gradient drawing read it.
 * @behavior Layout MUST derive the draw and hit rectangles from the position, size, offset and scale.
 */
struct WidgetLayout {
    /** Parent widget. @behavior MAY be null at the root. */
    struct WidgetLayout *parent;
    /** Next sibling. @behavior MAY be null. */
    struct WidgetLayout *next;
    /** First child. @behavior MAY be null. */
    struct WidgetLayout *child;
    /** Resource id of the widget. @behavior Lookups MUST match it. */
    s16 id;
    /** Widget type. @behavior Event and draw handlers MUST be selected by it. */
    u16 type;
    /** Opacity of the widget, 0 to 255. @behavior Drawing MUST apply it. */
    u8 alpha;
    /** Widget flags. @behavior Visibility and selection state MUST be read from them. */
    u16 flags;
    /** Horizontal position inside the parent, in pixels. @behavior Layout MUST add the parent position. */
    s16 x;
    /** Vertical position inside the parent, in pixels. @behavior Layout MUST add the parent position. */
    s16 y;
    /** Width of the bounds in pixels. @behavior Bounds MUST use it. */
    s16 width;
    /** Height of the bounds in pixels. @behavior Bounds MUST use it. */
    s16 height;
    /** Horizontal draw offset. @behavior Drawing MUST add it. */
    s16 offsetX;
    /** Vertical draw offset. @behavior Drawing MUST add it. */
    s16 offsetY;
    /** Horizontal draw scale. @behavior Children MUST inherit it. */
    f32 scaleX;
    /** Vertical draw scale. @behavior Children MUST inherit it. */
    f32 scaleY;
    /** Scale switch word of the widget record. @behavior It MUST keep the layout of struct Widget. */
    s32 scaled;
    /** Corner colours packed as 0xAARRGGBB. @behavior Gradient drawing MUST use one per corner. */
    u32 colors[4];
};

struct MenuWidget;

struct Tree;
/**
 * A widget seen by the tree edit functions: links, id, type, flags and position.
 * @behavior Tree edits MUST keep the parent, next and child links consistent.
 */
struct Tree {
    /** Parent widget. @behavior MAY be null at the root. */
    struct Tree *parent;
    /** Next sibling. @behavior MAY be null. */
    struct Tree *next;
    /** First child. @behavior MAY be null. */
    struct Tree *child;
    /** Resource id of the widget. @behavior Predecessor searches MUST match it. */
    short id;
    /** Widget type. @behavior Event and draw handlers MUST be selected by it. */
    u16 kind;
    /** Opacity of the widget, 0 to 255. @behavior Drawing MUST apply it. */
    u8 alpha;
    /** Widget flags. @behavior Visibility and selection state MUST be read from them. */
    u16 flags;
    /** Horizontal position inside the parent. @behavior Wrapping a node MUST clear it. */
    short x;
    /** Vertical position inside the parent. @behavior Wrapping a node MUST clear it. */
    short y;
};
typedef struct Tree Tree;


struct t_dldc;
/**
 * A draw context: origin, flags, scale, alpha and clip region.
 * @behavior Drawing MUST pass it down the tree by value.
 */
struct t_dldc {
    /** Horizontal origin in pixels. @behavior Children MUST be placed relative to it. */
    s32 x;
    /** Vertical origin in pixels. @behavior Children MUST be placed relative to it. */
    s32 y;
    /** Inherited widget state bits. @behavior Children MUST inherit them. */
    s32 flags;
    /** Accumulated horizontal scale. @behavior Layout MUST multiply by it. */
    f32 XScale;
    /** Accumulated vertical scale. @behavior Layout MUST multiply by it. */
    f32 YScale;
    /** Accumulated opacity, 0 to 255. @behavior Drawing MUST apply it. */
    u8 alpha;
    /** Clip region. @behavior Drawing MUST stay inside it. */
    struct WidgetRect Rgn;
};


struct MenuWidget;

struct WidgetFrontendUpdateSliderGeometry;
/**
 * A slider part widget, read and resized through its position and size.
 * @behavior Slider updates MUST move and size the part with these fields.
 */
struct WidgetFrontendUpdateSliderGeometry {
    /** Parent widget. @behavior MAY be null at the root. */
    struct WidgetFrontendUpdateSliderGeometry *parent;
    /** Next sibling. @behavior MAY be null. */
    struct WidgetFrontendUpdateSliderGeometry *next;
    /** First child. @behavior MAY be null. */
    struct WidgetFrontendUpdateSliderGeometry *child;
    /** Resource id of the widget. @behavior Lookups MUST match it. */
    s16 id;
    /** Widget type. @behavior Event and draw handlers MUST be selected by it. */
    u16 type;
    /** Opacity of the widget, 0 to 255. @behavior Drawing MUST apply it. */
    u8 alpha;
    /** Widget flags. @behavior Visibility and selection state MUST be read from them. */
    u16 flags;
    /** Horizontal position inside the parent, in pixels. @behavior Layout MUST add the parent position. */
    s16 x;
    /** Vertical position inside the parent, in pixels. @behavior Layout MUST add the parent position. */
    s16 y;
    /** Width of the bounds in pixels. @behavior Bounds MUST use it. */
    s16 width;
    /** Height of the bounds in pixels. @behavior Bounds MUST use it. */
    s16 height;
};
struct Slider;
struct WidgetFrontendUpdateSliderGeometry;
/**
 * A slider widget: the widget header and data words followed by its range, value, track bounds and parts.
 * @behavior The value MUST stay between the minimum and maximum.
 */
struct Slider {
    /** Parent widget. @behavior MAY be null at the root. */
    struct Slider *parent;
    /** Next sibling. @behavior MAY be null. */
    struct Slider *next;
    /** First child. @behavior MAY be null. */
    struct Slider *child;
    /** Resource id of the widget. @behavior Value change events MUST carry it. */
    s16 parentId;
    /** Widget type. @behavior Event and draw handlers MUST be selected by it. */
    u16 kind;
    /** Opacity of the widget, 0 to 255. @behavior Drawing MUST apply it. */
    u8 alpha;
    /** Widget flags. @behavior Visibility and selection state MUST be read from them. */
    u16 widgetFlags;
    /** Horizontal position inside the parent, in pixels. @behavior Layout MUST add the parent position. */
    s16 x;
    /** Vertical position inside the parent, in pixels. @behavior Layout MUST add the parent position. */
    s16 y;
    /** Width of the bounds in pixels. @behavior Bounds MUST use it. */
    s16 width;
    /** Height of the bounds in pixels. @behavior Bounds MUST use it. */
    s16 height;
    /** Horizontal draw offset. @behavior Drawing MUST add it. */
    s16 offsetX;
    /** Vertical draw offset. @behavior Drawing MUST add it. */
    s16 offsetY;
    /** Horizontal draw scale. @behavior Children MUST inherit it. */
    f32 scaleX;
    /** Vertical draw scale. @behavior Children MUST inherit it. */
    f32 scaleY;
    /** Scale switch word of the widget record. @behavior It MUST keep the layout of struct Widget. */
    s32 scaled;
    /** Generic data words of the widget record. @behavior Loading MUST rebase them on widgets flagged 0x10. */
    s32 words[4];
    /** Screen the default select action opens. @behavior Zero MUST mean none. */
    s32 linkedScreen;
    /** Event handler of the widget itself. @behavior MAY be null. */
    WidgetEventHandler handler;
    /** Smallest value. @behavior The value MUST NOT go below it. */
    s32 min;
    /** Largest value. @behavior The value MUST NOT exceed it. */
    s32 max;
    /** Amount one input moves the value. @behavior Input handling MUST use it. */
    s32 step;
    /** Current value. @behavior Geometry MUST follow it. */
    s32 value;
    /** Left edge of the track. @behavior Fill width MUST be measured from it. */
    s32 left;
    /** Top edge of the track. @behavior Fill height MUST be measured from it. */
    s32 top;
    /** Right edge of the track. @behavior Fill width MUST be measured to it. */
    s32 right;
    /** Bottom edge of the track. @behavior Fill height MUST be measured to it. */
    s32 bottom;
    /** Thumb part widget. @behavior MAY be null. */
    struct WidgetFrontendUpdateSliderGeometry *thumb;
    /** Fill part widget. @behavior MUST NOT be null. */
    struct WidgetFrontendUpdateSliderGeometry *fill;
    /** Slider option bits. @behavior Bit 0 MUST select a vertical slider. */
    s32 flags;
};

struct Slider;
typedef struct Slider Slider;


struct WidgetLayout;
typedef struct WidgetLayout WidgetLayout;




extern int g_textBatchFontId;






struct MenuWidget;

struct BatchRec;
struct TextSprite;
/**
 * @behavior Text batch record with its bounding area, a cursor into the text sprite list and a sprite count.
 */
struct BatchRec {
    /** Screen area covered by the queued text. @behavior Later draws that overlap it MUST flush first. */
    struct WidgetRect area;
    /** Next free slot of the sprite list. @behavior Queued sprites MUST be written through it. */
    struct TextSprite *cursor;
    /** Sprites queued in this batch. @behavior Flushing MUST draw this many. */
    s32 count;
};

char *Node_GetStringByIndex(s32);
s32 Node_CompareRecordShortValuesRomEntry(char *, char *);
#endif
