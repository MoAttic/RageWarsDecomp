#ifndef FRONTEND_NODE_LAYOUTS_H
#define FRONTEND_NODE_LAYOUTS_H
#include "types.h"

/**
 * The 0x20 byte texture block embedded in a texture slot.
 * @behavior Reserves the texture data that a texture slot hands to the renderer.
 */
typedef struct {
    char pad0[0x20];
} NodeTexture;
/**
 * One loaded texture slot with its use stamp, flags and texture block.
 * @behavior Records a texture a screen has loaded and when it was last used, so the bank can reuse the oldest slot.
 */
typedef struct {
    char pad0[4];
    s32 stamp;
    u16 flags;
    char pad0A[2];
    NodeTexture texture;
} TextureSlot;
/**
 * One tile of a bank image with its data offset, format, size and width.
 * @behavior Locates the pixels of one tile inside the bank image data.
 */
typedef struct {
    s32 offset;
    s8 fmt;
    s8 siz;
    s8 wid;
    char pad7[1];
} Tile;
/**
 * The header of one bank image with its depth, metadata, base and size.
 * @behavior Describes where one image of a node bank sits and how large it is, which the loader reads before it loads tiles.
 */
typedef struct {
    s32 headerWords[2];
    s16 depth;
    s16 reservedHalfword;
    s32 metadata[3];
    s32 base;
    s32 size;
} BankImage;
/**
 * A node bank holding 96 tiles and their data offsets, the texture slots and lists of each pass, and the current image.
 * @behavior Tracks the tiles and textures a node screen has loaded, so the node code can load, hold and release them as passes draw.
 */
typedef struct {
    s32 loaded;
    Tile tiles[96];
    u8 *offsets[96];
    TextureSlot **slotsByPass;
    s32 **listsByPass;
    BankImage *image;
    u8 loads;
    char pad491[3];
    s32 stamp;
    s16 held;
    char pad49A[2];
} NodeBank;
#endif
