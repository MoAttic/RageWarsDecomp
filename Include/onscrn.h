#ifndef ONSCRN_H
#define ONSCRN_H
#include "Common/small_records.h"
#include "Common/hud_effects.h"
typedef struct LoadedImageTable LoadedImageTable;





/**
 * Loaded image resource: an eight-byte header followed by count eight-byte entries. Header bytes +2..+7 still require resource-format provenance.
 * @behavior The on screen code reads the entry count and the entries of a loaded image resource from this table.
 */
struct LoadedImageTable {
    s16 count;
    u8 pad2[6];
    ImageTableEntry entries[0];
};

/* Packed intensity font pixels installed by the resource loader. */
extern u8 *g_onScreenFontTexture;

/**
 * One tile block of a texture.
 * @behavior The tile loader reads the width and height of the block and then its pixels.
 */
typedef struct TextureTileBlock {
    u32 width;
    u32 height;
    u8 pixels[0]; /* Tile pixels follow the eight-byte width/height header. */
} TextureTileBlock;
/**
 * Grid of texture tile blocks.
 * @behavior The tile loader reads the columns, rows and blocks of the grid through this layout.
 */
typedef struct TextureTileGrid {
    u16 columns;
    u16 rows;
    u32 reserved;
    u8 blocks[1];
} TextureTileGrid;
struct Hud;
void OnScreen_DrawStatusBar(struct Hud *hud, s32 which);
struct COverlay;
void OnScreen_UpdateMoverScript(struct COverlay *m);
/**
 * Resolved image payload and its one-byte resource tag; trailing bytes are ABI padding.
 * @behavior The on screen code reads the resolved image data and its resource tag through this layout.
 */
typedef struct ResolvedImageResource {
    u8 *data;
    u8 type;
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
