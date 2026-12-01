#if defined(VERSION_US)





































































#include "Frontend/layout.h"





























#if defined(VERSION_EU_X)
#endif

#if defined(VERSION_EU_X)
#endif

#if defined(VERSION_EU_X)
#endif




typedef struct {
    char pad0[0x20];
} Texture;


typedef struct {
    char pad0[4];
    s32 stamp;
    u16 flags;
    char pad0A[2];
    Texture texture;
} TextureSlot;


typedef struct {
    s32 offset;
    s8 fmt;
    s8 siz;
    s8 wid;
    char pad7[1];
} Tile;


typedef struct {
    s32 f0;
    s32 f4;
    s16 depth;
    s16 f0A;
    s32 f0C;
    s32 f10;
    s32 f14;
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
} Bank;


typedef struct List List;

char s_FrontendOpenresourcearchiveELINTRO4equText[13] =
    "EL_INTRO_4equ";
#endif
