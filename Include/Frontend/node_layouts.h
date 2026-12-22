#ifndef FRONTEND_NODE_LAYOUTS_H
#define FRONTEND_NODE_LAYOUTS_H
#include "types.h"

typedef struct {
    char pad0[0x20];
} NodeTexture;
typedef struct {
    char pad0[4];
    s32 stamp;
    u16 flags;
    char pad0A[2];
    NodeTexture texture;
} TextureSlot;
typedef struct {
    s32 offset;
    s8 fmt;
    s8 siz;
    s8 wid;
    char pad7[1];
} Tile;
typedef struct {
    s32 headerWords[2];
    s16 depth;
    s16 reservedHalfword;
    s32 metadata[3];
    s32 base;
    s32 size;
} BankImage;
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
