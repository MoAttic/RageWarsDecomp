#ifndef COMMON_TEXTURE_H
#define COMMON_TEXTURE_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
struct Texture;

extern void XMath_ShutdownMath(void);

struct Command;

extern int g_primitiveRenderFlagSelectHighGroup;

/**
 * Header of an image: pixel format, owned buffer flags, palette, size, stride and data.
 * @behavior Tells the image routines how to read the pixels of one texture and which buffers it owns.
 */
struct Texture {
    /** Pixel format index. @behavior Conversion MUST select the descriptor by it. */
    u8 format;
    /** Which buffers the record owns: 1 pixels, 2 palette. @behavior Release MUST free only those. */
    u8 ownedBuffers;
    /** Number of palette entries. @behavior Palette readers MUST stay within it. */
    s16 paletteEntries;
    /** Width in pixels. @behavior Drawing MUST use it. */
    s16 width;
    /** Height in pixels. @behavior Drawing MUST use it. */
    s16 height;
    /** Row stride in pixels. @behavior Row addressing MUST use it. */
    s16 stride;
    /** Number of stored rows. @behavior Loading MUST cover them. */
    s16 rows;
    /** Image byte size. @behavior Copies MUST cover it. */
    s32 size;
    /** Palette byte count. @behavior Release MUST free the palette only when positive. */
    s32 flags;
    /** Palette address. @behavior It MAY be null for direct formats. */
    void *palette;
    /** Pixel data address. @behavior It MUST stay valid while the texture is used. */
    u32 data;
};


extern int g_combineTexturingEnabled;

extern float g_fullImageTextureCoordinate;










extern s32 g_combineBoundImageWidth;
extern s32 g_combineBoundImageHeight;
extern s32 g_combineImageRequiresChunks;
extern s32 g_combineImageChunkState;
extern s32 g_combineBoundImageMaskComponent;
extern s32 Frontend_HasImageFormatMaskComponent(u8 *);

extern const char g_printfLowercaseHexDigits[];
extern const u8 g_formatUppercaseHexDigits[];
extern const u8 g_formatPercentText[];
extern const u8 g_formatSpacePadding[];
extern const u8 g_formatZeroPadding[];

extern f64 g_formatNegativeThreshold;
extern f64 g_formatZeroPrecisionScale;
extern f64 g_formatRoundingNumerator;
extern f64 g_formatScientificFractionDecimalBase;
#endif
