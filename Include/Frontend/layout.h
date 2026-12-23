#ifndef FRONTEND_LAYOUT_H
#define FRONTEND_LAYOUT_H
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/format.h"
struct Format;
struct MenuWidget;

extern s32 Node_DispatchTypedWidgetEvent(void *element, s32 event, s32 source, s32 parameter, s32 value);




struct Layout;
typedef struct Layout Layout;



struct GridList;
/**
 * Partial view of a grid list widget whose named fields are its column and row counts at offset 0x48.
 * @behavior Lets menu layout code read how many columns and rows a grid list has.
 */
struct GridList {
    char pad0[0x48];
    u8 columns;
    u8 rows;
};

struct EntryFrontendSetGridCellValues;
struct IntPair;
/**
 * Partial view of a grid widget with its cell array at offset 0x44 and its width at 0x4B.
 * @behavior Lets the grid setup write one value into each cell of the grid.
 */
struct EntryFrontendSetGridCellValues {
    char pad_00[0x44];
    struct IntPair *cells;
    u8 pad_48[3];
    u8 width;
};

struct OwnedImage;



struct ObjectFrontendDestroyGridList;
/**
 * Partial view of a grid list object whose child pointer sits at offset 0x44.
 * @behavior Lets the destroy path reach the child object that it must release along with the grid list.
 */
struct ObjectFrontendDestroyGridList {
    char pad[0x44];
    void *child;
};

struct Layout;
/**
 * The 0x2C byte layout header that every widget starts with, holding its screen rectangle.
 * @behavior Gives the position and size of a widget on screen, which drawing and hit testing read.
 */
struct Layout {
    s32 pad0[5];
    u16 x;
    u16 y;
    u16 width;
    u16 height;
    s32 pad1C[4];
};


struct MenuWidget;

struct OwnedImage;
/**
 * An image the menu owns, with its stream, flags, size, stride, palette and pixel data.
 * @behavior Describes a decoded menu image so the drawing code can read its pixels and palette, and so its owner can release them.
 */
struct OwnedImage {
    u8 stream;
    u8 flags;
    s16 width;
    s16 height;
    s16 stride;
    s16 rowCount;
    s16 paletteEntries;
    char padC[4];
    s32 paletteCount;
    void *palette;
    void *pixels;
    s32 resourceId;
};

struct OwnedImage;

struct t_dltext;
typedef struct t_dltext sm_dltext;

struct t_dltext;
/**
 * A text widget that holds a layout header, its font and palette choices for normal and highlighted text, and the string.
 * @behavior Shows one string in a chosen font, switching to the highlighted font and palette when the widget is selected.
 */
struct t_dltext {
    Layout Hdr;
    u8 Font;
    u8 FontClut;
    u8 FontHighlighted;
    u8 FontHighlightedClut;
    s32 pad30[2];
    s32 pString;
};


struct GridList;
typedef struct GridList GridList;

struct EntryFrontendSetGridDimensionArrays;
/**
 * Partial view of a grid widget whose two dimension array values sit at offsets 0x58 and 0x5C.
 * @behavior Lets the grid setup store the column and row dimension arrays of the grid.
 */
struct EntryFrontendSetGridDimensionArrays {
    char pad[0x58];
    s32 first;
    s32 second;
};


struct EntryFrontendSetGridCellValues;
typedef struct EntryFrontendSetGridCellValues EntryFrontendSetGridCellValues;



struct sm_dllistbox;
/**
 * A list box widget with its layout header, cell contents, selection, scroll offsets, header sizes, colours and per column widths and heights.
 * @behavior Presents a grid of cells with a selection and scrolling, which menu input moves and the drawing code renders.
 */
struct sm_dllistbox {
    Layout layout;
    s32 pad2C[6];
    s32 *contents;
    char pad48[3];
    u8 columns;
    u8 selectedRow;
    u8 selectedCol;
    u8 rowScroll;
    u8 colScroll;
    u8 headerRows;
    u8 headerCols;
    u8 headerFg;
    u8 headerBg;
    u8 fg;
    u8 bg;
    u8 selectedFg;
    u8 selectedBg;
    s32 *widths;
    s32 *heights;
};


struct OwnedImage;
typedef struct OwnedImage OwnedImage;



struct sm_dllistbox;
typedef struct sm_dllistbox sm_dllistbox;


/**
 * Descriptor of an image with its pixel format, width, pixel data and palette.
 * @behavior Tells the image copy routines how to read or write the pixels of one image.
 */
typedef struct ImageDescriptor { u8 format; char pad1[7]; s16 width; char padA[0xA]; void *pixels, *palette; } ImageDescriptor;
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
