#ifndef ONSCRN_H
#define ONSCRN_H
#include "Common/small_records.h"
#include "Common/hud_effects.h"
typedef struct LoadedImageTable LoadedImageTable;

/**
 * Loaded image resource: an eight byte header followed by eight byte entries.
 * @behavior Readers MUST NOT index past the entry count. Header bytes 2 to 7 have no known reader.
 */
struct LoadedImageTable {
    s16 count; /* number of entries */
    u8 pad2[6];
    ImageTableEntry entries[0]; /* one record per image */
};

/* Packed intensity font pixels installed by the resource loader. */
extern u8 *g_onScreenFontTexture;

/**
 * One tile block of a texture.
 * @behavior The tile loader MUST read width times height pixels from the block.
 */
typedef struct TextureTileBlock {
    u32 width; /* texels */
    u32 height; /* texels */
    u8 pixels[0]; /* tile pixels follow the header */
} TextureTileBlock;

/**
 * Grid of texture tile blocks.
 * @behavior Blocks MUST be read row by row, columns times rows in total.
 */
typedef struct TextureTileGrid {
    u16 columns; /* blocks across */
    u16 rows; /* blocks down */
    u32 reserved; /* not read by the tile loader */
    u8 blocks[1]; /* consecutive tile blocks */
} TextureTileGrid;
struct Hud;
void OnScreen_DrawStatusBar(struct Hud *hud, s32 which);
struct COverlay;
void OnScreen_UpdateMoverScript(struct COverlay *m);

/**
 * Image payload resolved from an image table entry.
 * @behavior The tag MUST select how the data is decoded.
 */
typedef struct ResolvedImageResource {
    u8 *data; /* image bytes */
    u8 type; /* resource tag */
} ResolvedImageResource;
/* Byte sizes of one tile image of the given number of texels, and the step from one tile image to the next. */

/* A 4-bit-per-texel image (intensity or mask). */
#define TILE_BYTES_4BPP(texels) ((texels) >> 1)

/* A 16-bit colour image followed by a 4-bit-per-texel image of the same size. */
#define TILE_BYTES_16BPP_PLUS_4BPP(texels) ((texels) * 2 + ((texels) >> 1))

/* Moves the tile pointer past an image of the given byte size, keeping the pointer type. */
#define TILE_GRID_ADVANCE(type, tile, bytes) ((tile) = (type)((char *)(tile) + (bytes)))
extern const float g_maskedImageTextureCoordinateScale;
#endif
