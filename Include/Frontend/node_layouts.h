#ifndef FRONTEND_NODE_LAYOUTS_H
#define FRONTEND_NODE_LAYOUTS_H
#include "types.h"

/**
 * The 0x20 byte image record of a glyph texture, as the image functions build and release it.
 * @behavior Holds the format, size, palette and pixel data of one tile image, and callers MUST clear it before building into it.
 */
typedef struct {
    /** Stream byte of the image. @behavior MUST match the image record layout. */
    u8 stream; /* +0x00 */
    /** Which buffers the record owns. @behavior Release MUST free only owned buffers. */
    u8 flags; /* +0x01 */
    /** Width in pixels. @behavior MUST match the tile. */
    s16 width; /* +0x02 */
    /** Height in pixels. @behavior MUST match the tile. */
    s16 height; /* +0x04 */
    /** Pixels per row in memory. @behavior Pixel addressing MUST use it. */
    s16 stride; /* +0x06 */
    /** Rows held in memory. @behavior MUST match the pixel buffer. */
    s16 rowCount; /* +0x08 */
    /** Palette entries of the image. @behavior MUST be 0 for direct colour. */
    s16 paletteEntries; /* +0x0A */
    /** Image byte size. @behavior Copies MUST cover it. */
    s32 dataSize; /* +0x0C */
    /** Palette count. @behavior MUST be kept with the palette. */
    s32 paletteCount; /* +0x10 */
    /** Palette data. @behavior MAY be null for direct colour. */
    void *palette; /* +0x14 */
    /** Pixel data. @behavior MUST be released through the image functions. */
    void *pixels; /* +0x18 */
    /** Resource id of the image. @behavior MUST be kept with the image. */
    s32 resourceId; /* +0x1C */
} NodeTexture;
/**
 * One loaded glyph texture with its use stamp, flags and image record.
 * @behavior Records a texture a screen has loaded and when it expires, so the bank can release it.
 */
typedef struct {
    char pad0[4];           /* +0x00 */
    /** Frame after which the texture may be released. @behavior Each use MUST refresh it. */
    s32 stamp; /* +0x04 */
    /** Slot flags. @behavior Bit 0 MUST be set while loaded. */
    u16 flags; /* +0x08 */
    /** Image built for the tile. @behavior MUST only be drawn while loaded. */
    NodeTexture texture; /* +0x0C */
} TextureSlot;
/**
 * One glyph tile of a bank with its data offset and size.
 * @behavior Locates the pixels of one tile inside the bank data. A tile with no format or size draws nothing.
 */
typedef struct {
    /** Offset of the pixels, on the same base as BankImage.base. @behavior MUST be rebased onto the loaded data. */
    s32 offset; /* +0x0 */
    /** Tile width in pixels. @behavior Zero MUST draw nothing. */
    s8 width; /* +0x4 */
    /** Tile height in pixels. @behavior Zero MUST draw nothing. */
    s8 height; /* +0x5 */
    /** Stored row width in pixels. @behavior Pixel size MUST be computed from it. */
    s8 stride; /* +0x6 */
    /** Offset of the glyph from the text baseline. @behavior Text layout MUST apply it. */
    s8 baselineOffset; /* +0x7 */
} Tile;
/**
 * The archive record of one bank with its palette size and data span.
 * @behavior Tells the loader the pixel depth of a bank and where its pixel data sits in the archive.
 */
typedef struct {
    /** Leading words of the font record. @behavior Readers of the bank MUST NOT depend on them. */
    s32 headerWords[2]; /* +0x00 */
    /** Palette entry count of the glyphs. @behavior Zero MUST mean direct colour. */
    s16 depth; /* +0x08 */
    /** Baseline shift of the font's text. @behavior Text layout MUST apply it. */
    s16 verticalOffset; /* +0x0A */
    /** Further font metrics of the record. @behavior Font metric reads MUST use the archive font record. */
    s32 metadata[3]; /* +0x0C */
    /** Archive offset of the pixel data. @behavior Loading MUST seek from the character data. */
    s32 base; /* +0x18 */
    /** Byte count of the pixel data. @behavior Loading MUST allocate and read this much. */
    s32 size; /* +0x1C */
} BankImage;
/**
 * A 0x49C byte bank of 96 glyph tiles with their data pointers, texture slots and colour lists per pass.
 * @behavior Tracks the tiles and textures a font has loaded, so the node code can load, hold and release them as passes draw.
 */
typedef struct {
    /** Nonzero once the pixel data was read. @behavior The data MUST be read only once. */
    s32 loaded; /* +0x000 */
    /** Glyph tiles of the bank. @behavior MUST be indexed by glyph. */
    Tile tiles[96]; /* +0x004 */
    /** Pixel data of each tile. @behavior The first MUST own the allocation. */
    u8 *offsets[96]; /* +0x304 */
    /** Texture slots of each pass. @behavior MUST be indexed by pass, then glyph. */
    TextureSlot **slotsByPass; /* +0x484 */
    /** Colour list of each pass. @behavior MUST be indexed by pass. */
    s32 **listsByPass; /* +0x488 */
    /** Archive record of the bank. @behavior MUST be set before tiles are loaded. */
    BankImage *image; /* +0x48C */
    /** Textures currently loaded. @behavior The bank MUST NOT be released while it is nonzero. */
    u8 loads; /* +0x490 */
    /** Frame after which the bank may be released. @behavior A value of -1 MUST keep it. */
    s32 stamp; /* +0x494 */
    /** Nonzero keeps the bank. @behavior Release MUST skip held banks. */
    s16 held; /* +0x498 */
} NodeBank;
#endif
