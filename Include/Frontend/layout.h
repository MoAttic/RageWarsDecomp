#ifndef FRONTEND_LAYOUT_H
#define FRONTEND_LAYOUT_H
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/format.h"
struct Format;
struct MenuWidget;

extern s32 Node_DispatchTypedWidgetEvent(void *element, s32 event, s32 source, s32 parameter, s32 value);




struct TextWidget;
struct Layout;
typedef struct Layout Layout;




struct IntPair;

struct OwnedImage;




struct Layout;
/**
 * The 0x2C byte header that widgets start with: tree links, identity, flags, rectangle, draw offset and scale.
 * @behavior Gives the position and size of a widget on screen, which drawing and hit testing read.
 */
struct Layout {
    /** Parent widget. @behavior It MAY be null at the root. */
    struct TextWidget *parent;
    /** Next sibling. @behavior It MAY be null. */
    struct TextWidget *next;
    /** First child. @behavior It MAY be null. */
    struct TextWidget *child;
    /** Resource id of the widget. @behavior Lookups MUST match it. */
    s16 id;
    /** Widget type. @behavior Drawing MUST select its handler by it. */
    u16 type;
    /** Opacity of the widget. @behavior Drawing MUST apply it. */
    u8 alpha;
    /** Widget flags. @behavior Hidden and selection state MUST be read from them. */
    u16 flags;
    /** Horizontal position. @behavior Layout MUST add the parent position. */
    u16 x;
    /** Vertical position. @behavior Layout MUST add the parent position. */
    u16 y;
    /** Width of the bounds. @behavior Alignment MUST use it. */
    u16 width;
    /** Height of the bounds. @behavior Alignment MUST use it. */
    u16 height;
    /** Horizontal draw offset. @behavior Drawing MUST add it. */
    s16 offsetX;
    /** Vertical draw offset. @behavior Drawing MUST add it. */
    s16 offsetY;
    /** Horizontal draw scale. @behavior MUST apply only when scaled is set. */
    f32 scaleX;
    /** Vertical draw scale. @behavior MUST apply only when scaled is set. */
    f32 scaleY;
    /** Nonzero applies the scale. @behavior Zero MUST draw at natural size. */
    s32 scaled;
};


struct MenuWidget;

struct OwnedImage;
/**
 * An image the menu owns, with its stream, flags, size, stride, palette and pixel data.
 * @behavior Describes a decoded menu image so the drawing code can read its pixels and palette, and so its owner can release them.
 */
struct OwnedImage {
    /** Pixel format index. @behavior Conversion MUST select the descriptor by it. */
    u8 stream;
    /** Which buffers the record owns: 1 pixels, 2 palette. @behavior Release MUST free only those. */
    u8 flags;
    /** Halfword at 0x2, stored as the palette entry count. @behavior Configuration MUST write it. */
    s16 width;
    /** Halfword at 0x4, stored as the image width. @behavior Configuration MUST write it. */
    s16 height;
    /** Halfword at 0x6, stored as the image height. @behavior Configuration MUST write it. */
    s16 stride;
    /** Halfword at 0x8, stored as the row stride. @behavior Row addressing MUST use it. */
    s16 rowCount;
    /** Halfword at 0xA, stored as the row count. @behavior Loading MUST cover it. */
    s16 paletteEntries;
    /** Image byte size. @behavior Copies MUST cover it. */
    s32 dataSize;
    /** Palette byte count. @behavior Release MUST free the palette only when positive. */
    s32 paletteCount;
    /** Palette address. @behavior It MAY be null for direct formats. */
    void *palette;
    /** Pixel data address. @behavior It MUST stay valid while the image is used. */
    void *pixels;
    /** Resource the image was loaded from. @behavior Cache lookups MUST match it. */
    s32 resourceId;
};

struct OwnedImage;

struct t_dltext;
typedef struct t_dltext sm_dltext;

struct t_dltext;
/**
 * A text widget: the layout header, its font and style choices and its string.
 * @behavior Shows one string in a chosen font, switching to the highlighted font and palette when the widget is selected.
 */
struct t_dltext {
    /** Widget header. @behavior MUST stay the first member. */
    Layout Hdr;
    /** Font of normal text. @behavior MUST name a loaded font. */
    u8 Font;
    /** Style of normal text. @behavior MUST select the colour style. */
    u8 FontClut;
    /** Font of selected text. @behavior The selected entry MUST use it. */
    u8 FontHighlighted;
    /** Style of selected text. @behavior The selected entry MUST use it. */
    u8 FontHighlightedClut;
    /** Font of disabled text. @behavior A value of -1 MUST keep the normal font. */
    u8 fontDisabled;
    /** Style of disabled text. @behavior A value of -1 MUST keep the normal style. */
    u8 styleDisabled;
    /** Alignment bits. @behavior Layout MUST honour them. */
    u16 align;
    /** Archive string used without text. @behavior A value of -1 MUST mean none. */
    s32 stringId;
    /** Address of the literal string. @behavior Zero MUST fall back to stringId. */
    s32 pString;
};








struct sm_dllistbox;
/**
 * A list box widget with its cell contents, selection, scroll offsets, header sizes, colours and per column widths and heights.
 * @behavior Presents a grid of cells with a selection and scrolling, which menu input moves and the drawing code renders.
 */
struct sm_dllistbox {
    /** Widget header. @behavior MUST stay the first member. */
    Layout layout;
    /** Text font and style choices of the widget header. @behavior Cell drawing MUST use its own fonts below. */
    u8 font, style, fontAlt, styleAlt, fontDisabled, styleDisabled;
    /** Alignment bits. @behavior Layout MUST honour them. */
    u16 align;
    /** Archive string of the widget. @behavior A value of -1 MUST mean none. */
    s32 stringId;
    /** Literal string of the widget. @behavior It MAY be null. */
    u8 *text;
    /** Screen the default select action opens. @behavior A value of 0 MUST mean none. */
    s32 linkedScreen;
    /** The widget's own event handler. @behavior It MAY be null. */
    s32 (*handler)(void *element, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra);
    /** Two words per content cell. @behavior Its first word MUST be the string address. */
    s32 *contents;
    /** Visible rows, headers included. @behavior Drawing MUST stop at it. */
    u8 visibleRows;
    /** Visible columns, headers included. @behavior Drawing MUST stop at it. */
    u8 visibleColumns;
    /** Number of content rows. @behavior Scrolling MUST stay within it. */
    u8 contentRows;
    /** Number of content columns. @behavior Cell indexing MUST multiply rows by it. */
    u8 columns;
    /** Selected row. @behavior Highlighting MUST match it. */
    u8 selectedRow;
    /** Selected column. @behavior Highlighting MUST match it. */
    u8 selectedCol;
    /** First scrolled row. @behavior Body rows MUST be offset by it. */
    u8 rowScroll;
    /** First scrolled column. @behavior Body columns MUST be offset by it. */
    u8 colScroll;
    /** Number of header rows. @behavior They MUST NOT scroll. */
    u8 headerRows;
    /** Number of header columns. @behavior They MUST NOT scroll. */
    u8 headerCols;
    /** Font of header cells. @behavior Header cells MUST use it. */
    u8 headerFg;
    /** Style of header cells. @behavior Header cells MUST use it. */
    u8 headerBg;
    /** Font of body cells. @behavior Body cells MUST use it. */
    u8 fg;
    /** Style of body cells. @behavior Body cells MUST use it. */
    u8 bg;
    /** Font of the selected cell. @behavior The selected cell MUST use it. */
    u8 selectedFg;
    /** Style of the selected cell. @behavior The selected cell MUST use it. */
    u8 selectedBg;
    /** Column widths. @behavior MUST cover the header columns. */
    s32 *widths;
    /** Row heights. @behavior MUST cover the header rows. */
    s32 *heights;
};


struct OwnedImage;
typedef struct OwnedImage OwnedImage;



struct sm_dllistbox;
typedef struct sm_dllistbox sm_dllistbox;


/**
 * Descriptor of an image with its pixel format, size, stride and buffers, in the layout of OwnedImage.
 * @behavior Tells the image copy routines how to read or write the pixels of one image.
 */
typedef struct ImageDescriptor {
    /** Pixel format index. @behavior Conversion MUST select the descriptor by it. */
    u8 format;
    /** Which buffers the record owns. @behavior Conversion MUST NOT change it. */
    u8 ownedBuffers;
    /** Number of palette entries. @behavior Conversion MUST NOT change it. */
    s16 paletteEntries;
    /** Width in pixels. @behavior Conversion MUST NOT change it. */
    s16 imageWidth;
    /** Height in pixels. @behavior Conversion MUST NOT change it. */
    s16 imageHeight;
    /** Row stride in pixels. @behavior Pixel offsets MUST multiply rows by it. */
    s16 width;
    /** Number of stored rows. @behavior Conversion MUST NOT change it. */
    s16 rows;
    /** Image byte size. @behavior Conversion MUST NOT change it. */
    s32 dataSize;
    /** Palette byte count. @behavior Conversion MUST NOT change it. */
    s32 paletteBytes;
    /** Buffer at 0x14, the colour source of an indexed image. @behavior Indexed formats MUST read colours from it. */
    void *pixels;
    /** Buffer at 0x18, the indices of an indexed image. @behavior Direct formats MUST read colours from it. */
    void *palette;
} ImageDescriptor;
extern struct Format g_destinationPixelFormat;
extern struct Format g_sourcePixelFormat;
extern void (*g_writeDestinationColor)(void);
extern void (*g_readSourceColor)(void);
extern void (*g_writeDestinationIndex)(void);
extern void (*g_readSourceIndex)(void);
extern void g_Frontend_WriteDestinationHalfwordPixelAddress(void);
extern void addrLow_Frontend_WriteDestinationThreeBytePixel(void);
extern void g_Frontend_WriteDestinationWordPixelAddress(void);
extern void g_Frontend_WriteDestinationNibbleIndexAddress(void);
extern void g_Frontend_WriteDestinationByteIndexAddress(void);
extern void g_Frontend_ReadSourceHalfwordPixelAddress(void);
extern void addrLow_Frontend_ReadSourceThreeBytePixel(void);
extern void g_Frontend_ReadSourceWordPixelAddress(void);
extern void g_Frontend_ReadSourceNibbleIndexAddress(void);
extern void g_Frontend_ReadSourceByteIndexAddress(void);
extern void g_Frontend_UseHalfwordPixelOffsetAddress(void);
extern void addrLow_Frontend_UseThreeBytePixelOffset(void);
extern void g_Frontend_UseWordPixelOffsetAddress(void);
#endif
