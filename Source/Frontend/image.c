#include "Frontend/frontend_configureimageconversion.h"
#include "Scene/cache_allocateresourceat.h"
#include "Resmgr/resmgr_string_memory.h"
#include "Image/frontend_configureownedimage.h"
#include "Frontend/frontend_configureownedimage.h"

/* unit SMP_CONTROLLER_EVENTS.CPP */
#if defined(VERSION_DE)
#elif defined(VERSION_EU)
#elif defined(VERSION_EU_X)
#elif defined(VERSION_US)
RestsmpControllerStateAndEventWordsLayout875 g_smpControllerStateAndEventWords = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    "uR\000\000",
    0x98000000,
    { 1, 0 },
    0x1E475241,
    "PHIC"
};
#elif defined(VERSION_US_REV1)
RestsmpControllerStateAndEventWordsLayout876 g_smpControllerStateAndEventWords = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 177, 196, 1, 194, 134, 126 }
};
#endif

/* unit FRONTEND_CONFIGUREIMAGECONVERSION.CPP */
/**
 * Maps a format description back to its index in the pixel format table.
 * @behavior Searches the 36 table entries for equal indexed flag, type and four channel masks. Changes nothing.
 * @param format description to look up. Its bit count and shifts are not compared.
 * @return the first matching index, or 0 when nothing matches.
 * @note A miss cannot be told apart from a match on entry 0.
 */
s32 Frontend_FindPixelFormat(Format *format) {
    s32 i;
    for (i = 0; i < 36; i++) {
        if (g_pixelFormatDescriptors[i].flags == format->flags &&
            g_pixelFormatDescriptors[i].type == format->type &&
            g_pixelFormatDescriptors[i].mask[0] == format->mask[0] &&
            g_pixelFormatDescriptors[i].mask[1] == format->mask[1] &&
            g_pixelFormatDescriptors[i].mask[2] == format->mask[2] &&
            g_pixelFormatDescriptors[i].mask[3] == format->mask[3]) {
            return i;
        }
    }
    return 0;
}

/**
 * Expands a packed pixel into 0xAARRGGBB using a format's channel layout.
 * @behavior Masks each channel and shifts it into place, shifting left for a negative shift. Changes nothing.
 * @param value packed pixel.
 * @param format channel masks and shifts in red, green, blue, alpha order.
 * @return the colour, with alpha 0 when the format has no alpha mask.
 */
static inline u32 Frontend_DecodeFormatColor(u32 value, Format *format) {
    u32 r;
    u32 g;
    u32 b;
    u32 a;

    if (format->shift[0] < 0) {
        r = (value & format->mask[0]) << -format->shift[0];
    } else {
        r = (value & format->mask[0]) >> format->shift[0];
    }
    if (format->shift[1] < 0) {
        g = (value & format->mask[1]) << -format->shift[1];
    } else {
        g = (value & format->mask[1]) >> format->shift[1];
    }
    if (format->shift[2] < 0) {
        b = (value & format->mask[2]) << -format->shift[2];
    } else {
        b = (value & format->mask[2]) >> format->shift[2];
    }
    if (format->shift[3] < 0) {
        a = (value & format->mask[3]) << -format->shift[3];
    } else {
        a = (value & format->mask[3]) >> format->shift[3];
    }
    return (a << 24) | (r << 16) | (g << 8) | b;
}

/**
 * Packs a 0xAARRGGBB colour into a format's channel layout.
 * @behavior Shifts each channel, to the right for a negative shift, and masks it. Changes nothing.
 * @param color colour as 0xAARRGGBB.
 * @param format channel masks and shifts in red, green, blue, alpha order.
 * @return the packed pixel value.
 */
static inline u32 Frontend_EncodeFormatColor(u32 color, Format *format) {
    u32 r;
    u32 g;
    u32 b;
    u32 a;

    r = (color >> 16) & 0xFF;
    g = (color & 0xFF00) >> 8;
    b = color & 0xFF;
    a = color >> 24;
    if (format->shift[0] < 0) {
        r = (r >> -format->shift[0]) & format->mask[0];
    } else {
        r = (r << format->shift[0]) & format->mask[0];
    }
    if (format->shift[1] < 0) {
        g = (g >> -format->shift[1]) & format->mask[1];
    } else {
        g = (g << format->shift[1]) & format->mask[1];
    }
    if (format->shift[2] < 0) {
        b = (b >> -format->shift[2]) & format->mask[2];
    } else {
        b = (b << format->shift[2]) & format->mask[2];
    }
    if (format->shift[3] < 0) {
        a = (a >> -format->shift[3]) & format->mask[3];
    } else {
        a = (a << format->shift[3]) & format->mask[3];
    }
    return r | g | b | a;
}

/**
 * Re-packs one pixel from one table format into another.
 * @behavior Decodes to 0xAARRGGBB and encodes again. Changes nothing.
 * @param value packed pixel in the source format.
 * @param from source index in the pixel format table, which MUST be valid.
 * @param to destination index in the pixel format table, which MUST be valid.
 * @return the pixel in the destination format.
 * @note A source without an alpha mask yields alpha 0, unlike the source pixel readers, which treat it as opaque.
 */
u32 Frontend_ConvertPixelFormat(u32 value, s32 from, s32 to) {
    return Frontend_EncodeFormatColor(Frontend_DecodeFormatColor(value, &g_pixelFormatDescriptors[from]), &g_pixelFormatDescriptors[to]);
}

/**
 * Selects the images and pixel access routines that later pixel reads and writes use.
 * @behavior Clears all conversion globals, then for each image copies its format descriptor, picks its colour and index buffers, installs the colour and index hooks and stores its channel masks and shifts. An indexed format reads colours from the palette and indices from the pixels.
 * @param destination image to be written, or 0 to leave that side cleared.
 * @param source image to be read, or 0 to leave that side cleared.
 * @hazard A colour depth other than 16, 24 or 32 bits leaves the colour hook null, as does an unhandled type for the index hook. Destination index writes need an index type of 4 or 8.
 * @invariant Both images MUST stay alive while the pixel accessors are in use.
 */
void Frontend_ConfigureImageConversion(ImageDescriptor *destination, ImageDescriptor *source) {
    Format dst,src;
    g_writeDestinationIndex=0;
    g_readSourceIndex=0;
    g_writeDestinationColor=0;
    g_readSourceColor=0;
    g_destinationPixelIndexBuffer=0;
    g_sourcePixelIndexBuffer=0;
    g_destinationColorBuffer=0;
    g_sourceColorBuffer=0;
    g_destinationPixelOffset=0;
    g_sourcePixelOffset=0;
    g_destinationColorIndex=0;
    g_sourceColorIndex=0;
    g_conversionDestinationImage=0;
    g_conversionSourceImage=0;
    if(destination) {
        g_conversionDestinationImage=(void *)destination;
        dst=g_pixelFormatDescriptors[destination->format];
        g_destinationPixelFormat=dst;
        if(dst.flags) g_destinationColorBuffer=destination->pixels;
        else g_destinationColorBuffer=destination->palette;
        if(dst.flags) g_destinationPixelIndexBuffer=destination->palette;
        else g_destinationPixelIndexBuffer=0;
        if(dst.bits==16) g_writeDestinationColor=g_Frontend_WriteDestinationHalfwordPixelAddress;
        else if(dst.bits==24) g_writeDestinationColor=addrLow_Frontend_WriteDestinationThreeBytePixel;
        else if(dst.bits==32) g_writeDestinationColor=g_Frontend_WriteDestinationWordPixelAddress;
        if(dst.type==4) g_writeDestinationIndex=g_Frontend_WriteDestinationNibbleIndexAddress;
        else if(dst.type==8) g_writeDestinationIndex=g_Frontend_WriteDestinationByteIndexAddress;
        g_destinationRedMask=dst.mask[0];
        g_destinationGreenMask=dst.mask[1];
        g_destinationBlueMask=dst.mask[2];
        g_destinationAlphaMask=dst.mask[3];
        g_destinationRedShift=dst.shift[0];
        g_destinationGreenShift=dst.shift[1];
        g_destinationBlueShift=dst.shift[2];
        g_destinationAlphaShift=dst.shift[3];
    }
    if(source) {
        g_conversionSourceImage=(void *)source;
        src=g_pixelFormatDescriptors[source->format];
        g_sourcePixelFormat=src;
        if(src.flags) g_sourceColorBuffer=source->pixels;
        else g_sourceColorBuffer=source->palette;
        if(src.flags) g_sourcePixelIndexBuffer=source->palette;
        else g_sourcePixelIndexBuffer=0;
        if(src.bits==16) g_readSourceColor=g_Frontend_ReadSourceHalfwordPixelAddress;
        else if(src.bits==24) g_readSourceColor=addrLow_Frontend_ReadSourceThreeBytePixel;
        else if(src.bits==32) g_readSourceColor=g_Frontend_ReadSourceWordPixelAddress;
        if(src.type==4) g_readSourceIndex=g_Frontend_ReadSourceNibbleIndexAddress;
        else if(src.type==8) g_readSourceIndex=g_Frontend_ReadSourceByteIndexAddress;
        else if(src.type==16) g_readSourceIndex=g_Frontend_UseHalfwordPixelOffsetAddress;
        else if(src.type==24) g_readSourceIndex=addrLow_Frontend_UseThreeBytePixelOffset;
        else if(src.type==32) g_readSourceIndex=g_Frontend_UseWordPixelOffsetAddress;
        g_sourceRedMask=src.mask[0];
        g_sourceGreenMask=src.mask[1];
        g_sourceBlueMask=src.mask[2];
        g_sourceAlphaMask=src.mask[3];
        g_sourceRedShift=src.shift[0];
        g_sourceGreenShift=src.shift[1];
        g_sourceBlueShift=src.shift[2];
        g_sourceAlphaShift=src.shift[3];
    }
}

/**
 * Initialises an image record to own nothing.
 * @behavior Zeroes 32 bytes at the address without freeing anything.
 * @param value address of the image record.
 * @hazard Buffers the record owned before are leaked. Use Frontend_ReleaseOwnedImageBuffers for a live image.
 */
void Frontend_ClearOwnedImage(int value) {
    XPlus_FillBytes(value, 0, 32);
}

/**
 * Frees what an image owns and leaves it empty.
 * @behavior Frees the pixels when flag 1 is set, frees the palette when flag 2 is set and the palette byte count is positive, then zeroes the 32-byte record.
 * @param res image record that MUST be initialised.
 */
void Frontend_ReleaseOwnedImageBuffers(OwnedImage *res) {
    if (res->flags & 1) {
        Cache_FreeMemory(res->pixels);
    }
    if ((res->flags & 2) && res->paletteCount > 0) {
        Cache_FreeMemory(res->palette);
    }
    XPlus_FillBytes(res, 0, 32);
}

/**
 * Placeholder that reports false.
 * @behavior Has no effects.
 * @return always zero.
 */
int Frontend_ReturnImageZero(void) {
    return 0;
}

/**
 * Makes an image an independent, self-owning duplicate of another.
 * @behavior Frees what the destination owns, copies the source record, marks the destination as owner, and duplicates the pixels and, when present, the palette into new allocations.
 * @param dst initialised image that receives the copy.
 * @param src image to copy. It MUST NOT be dst, whose buffers are freed first.
 * @return 1 when an allocation fails, otherwise 0.
 * @bug When the pixel allocation fails the destination is not cleared. It keeps the source palette pointer with the ownership flag set, so releasing it frees the source's palette.
 * @note A palette allocation failure frees the new pixels and zeroes the destination.
 */
s32 Frontend_CopyOwnedImage(OwnedImage *dst, OwnedImage *src) {
    s32 size;

    if (dst->flags & 1) {
        Cache_FreeMemory(dst->pixels);
    }
    if ((dst->flags & 2) && dst->paletteCount > 0) {
        Cache_FreeMemory(dst->palette);
    }
    XPlus_FillBytes(dst, 0, 32);
    *dst = *src;
    if (dst->paletteCount == 0) {
        dst->palette = 0;
    }
    dst->flags = 1;
    if (dst->palette != 0) {
        dst->flags = 3;
    }
    size = Frontend_GetImagePixelByteCount(src);
    if ((dst->pixels = Cache_AllocateMemory(size)) == 0) {
        return 1;
    }
    XPlus_CopyBytes(dst->pixels, src->pixels, size);
    if (src->paletteCount != 0) {
        size = Frontend_GetImagePaletteByteCount(src);
        if ((dst->palette = Cache_AllocateMemory(size)) == 0) {
            Cache_FreeMemory(dst->pixels);
            XPlus_FillBytes(dst, 0, 32);
            return 1;
        }
        XPlus_CopyBytes(dst->palette, src->palette, size);
    }
    return 0;
}

/**
 * Gets the format code of an image.
 * @behavior Reads the first byte of the record.
 * @param record image record.
 * @return the index of its format in the pixel format table.
 */
u8 Frontend_GetOwnedImageFormat(u8 *record) {
    return record[0];
}

/**
 * Gets how the pixels of an image are typed.
 * @behavior Reads the type word of the image's format descriptor.
 * @param imageRecord image record whose first byte is a valid format index.
 * @return the type value, such as 4 or 8 for indexed pixels and 16, 24 or 32 for direct colour.
 */
s32 Frontend_GetImagePixelType(const void *imageRecord) {
    const u8 *record = imageRecord;
    return g_frontendImageFormatTable[*record][0];
}

/**
 * Gets the colour depth of an image's format.
 * @behavior Reads the bit count word of the format descriptor.
 * @param record image record whose first byte is a valid format index.
 * @return the bits of one colour entry of the format.
 */
s32 Frontend_GetImageBitsPerPixel(u8 *record) {
    return g_frontendImageRecordValues[record[0] * 13];
}

/**
 * Reads the image record halfword at byte offset 2.
 * @behavior Returns the field without changing the record.
 * @param record image record.
 * @return the field named width.
 * @note Frontend_ConfigureOwnedImage stores the palette entry count in this field.
 */
s16 Frontend_GetOwnedImageWidth(s16 *record) {
    return ((OwnedImage *)record)->width;
}

/**
 * Reads the image record halfword at byte offset 4.
 * @behavior Returns the field without changing the record.
 * @param record image record.
 * @return the field named height.
 * @note Frontend_ConfigureOwnedImage stores the pixel width in this field.
 */
s16 Frontend_GetOwnedImageHeight(s16 *record) {
    return ((OwnedImage *)record)->height;
}

/**
 * Reads the image record halfword at byte offset 6.
 * @behavior Returns the field without changing the record.
 * @param record image record.
 * @return the field named stride.
 * @note Frontend_ConfigureOwnedImage stores the pixel height in this field.
 */
s16 Frontend_GetOwnedImageStride(s16 *record) {
    return ((OwnedImage *)record)->stride;
}

/**
 * Reads the image record halfword at byte offset 8.
 * @behavior Returns the field without changing the record.
 * @param record image record.
 * @return the field named rowCount.
 * @note Frontend_ConfigureOwnedImage stores the row stride in pixels in this field.
 */
s16 Frontend_GetOwnedImageRowCount(s16 *record) {
    return ((OwnedImage *)record)->rowCount;
}

/**
 * Reads the image record halfword at byte offset 10.
 * @behavior Returns the field without changing the record.
 * @param record image record.
 * @return the field named paletteEntries.
 * @note Frontend_ConfigureOwnedImage stores the number of pixel rows in this field.
 */
s16 Frontend_GetOwnedImagePaletteCount(s16 *record) {
    return ((OwnedImage *)record)->paletteEntries;
}

/* unit FRONTEND_CONFIGUREOWNEDIMAGE.CPP */
/* The same table as Frontend_GetImagePixelType reads, at the field 24 bytes into the 52-byte record. The
   debugger returned 1 on every one of 400 calls, so the observed records all carry a non-zero
   value here and the zero arm is untested by execution. */

/**
 * Gets how large an image's palette is.
 * @behavior Reads the fifth word of the record.
 * @param value image record viewed as words.
 * @return the palette size in bytes, zero when there is no palette.
 */
int Frontend_GetImagePaletteByteCount(int *value) {
    return value[4];
}

/**
 * Gets how large an image's pixel data is.
 * @behavior Reads the fourth word of the record.
 * @param value image record viewed as words.
 * @return the pixel data size in bytes.
 */
int Frontend_GetImagePixelByteCount(int *value) {
    return value[3];
}

/**
 * Gets the pixel data of an image.
 * @behavior Returns the stored pointer. Ownership does not move.
 * @param record image record.
 * @return the pixel buffer address as an integer, zero when none.
 */
s32 Frontend_GetOwnedImagePixels(s32 *record) {
    return (s32)((OwnedImage *)record)->pixels;
}

/**
 * Gets the palette of an image.
 * @behavior Returns the stored pointer. Ownership does not move.
 * @param record image record.
 * @return the palette buffer address as an integer, zero when none.
 */
s32 Frontend_GetOwnedImagePalette(s32 *record) {
    return (s32)((OwnedImage *)record)->palette;
}

/**
 * Reports whether an image carries a palette.
 * @behavior Tests the palette byte count. Changes nothing.
 * @param object image record.
 * @return 1 when the palette byte count is above zero, otherwise 0.
 */
int Frontend_HasOwnedImagePalette(void *object) {
    OwnedImage *record = object;
    return record->paletteCount > 0;
}

/**
 * Reports whether an image's format has an alpha channel.
 * @behavior Tests the alpha mask of the format descriptor. Changes nothing.
 * @param record image record whose first byte is a valid format index.
 * @return 1 when the alpha mask is nonzero, otherwise 0.
 */
s32 Frontend_HasImageFormatMaskComponent(u8 *record) {
    return g_frontendImageRecordFlags[*record][0] != 0;
}

/**
 * Reports whether releasing an image would free its palette.
 * @behavior Tests bit 1 of the record's flag byte.
 * @param record image record.
 * @return 1 when the palette is owned, otherwise 0.
 */
u8 Frontend_OwnsImagePalette(u8 *record) {
    return (record[1] >> 1) & 1;
}

/**
 * Reports whether releasing an image would free its pixels.
 * @behavior Tests bit 0 of the record's flag byte.
 * @param record image record.
 * @return 1 when the pixel data is owned, otherwise 0.
 */
u8 Frontend_OwnsImagePixels(u8 *record) {
    return record[1] & 1;
}

/**
 * Describes existing pixel and palette buffers as an image record.
 * @behavior Writes every field of the record from the arguments and builds the ownership flags. Allocates and copies nothing.
 * @param out record to fill.
 * @param type index of the format in the pixel format table.
 * @param x width in pixels.
 * @param y height in pixels.
 * @param a row stride in pixels.
 * @param b number of pixel rows.
 * @param enable1 nonzero makes the record own the pixel buffer (flag 1).
 * @param d size of the pixel data in bytes.
 * @param e address of the pixel data, stored in the g field.
 * @param enable2 nonzero makes the record own the palette (flag 2).
 * @param f size of the palette in bytes, stored in the e field.
 * @param g address of the palette, stored in the f field.
 * @param last number of palette entries.
 */
void Frontend_ConfigureOwnedImage(struct Config *out, int type, short x, short y,
                  int a, int b, int enable1, int d, int e, int enable2,
                  int f, int g, int last) {
    out->type = type;
    out->x = x;
    out->y = y;
    out->flags = 0;
    out->last = last;
    out->a = a;
    out->b = b;
    out->g = e;
    out->d = d;
    out->f = g;
    out->e = f;
    if (enable1) {
        out->flags = 1;
    }
    if (enable2) {
        out->flags |= 2;
    }
}

/**
 * Fetches the description of one pixel format.
 * @behavior Copies the table entry into the output.
 * @param index entry in the pixel format table, which MUST be valid.
 * @param out receives the descriptor.
 */
void Frontend_GetPixelFormatDescriptor(s32 index, struct Format *out) {
    *out = g_pixelFormatDescriptors[index];
}

/* unit FRONTEND_READSOURCEPIXELCOLOR.CPP */
/* The pixel buffers the format hooks read from (g_sourceColorBuffer) and write to (g_destinationColorBuffer); each hook reads
   them as the 16-bit, 32-bit or packed 24-bit pixels of its format. */

/**
 * Reads a source pixel as a full 0xAARRGGBB colour, resolving palettes.
 * @behavior Sets the source offset, runs the index and colour hooks and decodes the result. Overwrites the source offset, index and encoded colour globals.
 * @param x column, 0 to the image stride less one.
 * @param y row, in pixels from the first row.
 * @return the colour, fully opaque when the format has no alpha mask.
 * @invariant Frontend_ConfigureImageConversion MUST have been given a source image.
 */
u32 Frontend_ReadSourcePixelColor(s32 x, s32 y) {

    u32 r;
    u32 g;
    u32 b;
    u32 a;

    g_sourcePixelOffset = x + y * g_conversionSourceImage->width;
    g_readSourceIndex();
    g_readSourceColor();
    if (g_sourceRedShift < 0) {
        r = (g_sourceEncodedColor & g_sourceRedMask) << -g_sourceRedShift;
    } else {
        r = (g_sourceEncodedColor & g_sourceRedMask) >> g_sourceRedShift;
    }
    if (g_sourceGreenShift < 0) {
        g = (g_sourceEncodedColor & g_sourceGreenMask) << -g_sourceGreenShift;
    } else {
        g = (g_sourceEncodedColor & g_sourceGreenMask) >> g_sourceGreenShift;
    }
    if (g_sourceBlueShift < 0) {
        b = (g_sourceEncodedColor & g_sourceBlueMask) << -g_sourceBlueShift;
    } else {
        b = (g_sourceEncodedColor & g_sourceBlueMask) >> g_sourceBlueShift;
    }
    if (g_sourceAlphaShift < 0) {
        a = (g_sourceEncodedColor & g_sourceAlphaMask) << -g_sourceAlphaShift;
    } else {
        a = (g_sourceEncodedColor & g_sourceAlphaMask) >> g_sourceAlphaShift;
    }
    if (g_sourceAlphaMask == 0) {
        a = 0xFF;
    }
    return (a << 24) | (r << 16) | (g << 8) | b;
}

/**
 * Reads the raw index of a source pixel.
 * @behavior Sets the source offset and runs the index hook, which updates the source pixel and colour index globals.
 * @param x column in pixels.
 * @param y row in pixels.
 * @return the palette index for indexed formats, or the pixel offset for direct colour.
 * @invariant Frontend_ConfigureImageConversion MUST have been given a source image.
 */
s32 Frontend_ReadSourcePixelIndex(s32 x, s32 y) {

    g_sourcePixelOffset = x + y * g_conversionSourceImage->width;
    g_readSourceIndex();
    return g_sourcePixelIndex;
}

/**
 * Reads one entry of the source colour buffer as 0xAARRGGBB.
 * @behavior Sets the source colour index, runs the colour hook and decodes the result.
 * @param index palette entry, or pixel offset for direct colour.
 * @return the colour, fully opaque when the format has no alpha mask.
 * @invariant Frontend_ConfigureImageConversion MUST have been given a source image.
 */
u32 Frontend_ReadSourceColorEntry(s32 index) {
    u32 r;
    u32 g;
    u32 b;
    u32 a;

    g_sourceColorIndex = index;
    g_readSourceColor();
    if (g_sourceRedShift < 0) {
        r = (g_sourceEncodedColor & g_sourceRedMask) << -g_sourceRedShift;
    } else {
        r = (g_sourceEncodedColor & g_sourceRedMask) >> g_sourceRedShift;
    }
    if (g_sourceGreenShift < 0) {
        g = (g_sourceEncodedColor & g_sourceGreenMask) << -g_sourceGreenShift;
    } else {
        g = (g_sourceEncodedColor & g_sourceGreenMask) >> g_sourceGreenShift;
    }
    if (g_sourceBlueShift < 0) {
        b = (g_sourceEncodedColor & g_sourceBlueMask) << -g_sourceBlueShift;
    } else {
        b = (g_sourceEncodedColor & g_sourceBlueMask) >> g_sourceBlueShift;
    }
    if (g_sourceAlphaShift < 0) {
        a = (g_sourceEncodedColor & g_sourceAlphaMask) << -g_sourceAlphaShift;
    } else {
        a = (g_sourceEncodedColor & g_sourceAlphaMask) >> g_sourceAlphaShift;
    }
    if (g_sourceAlphaMask == 0) {
        a = 0xFF;
    }
    return (a << 24) | (r << 16) | (g << 8) | b;
}

/**
 * Writes a colour into a destination pixel in the destination format.
 * @behavior Packs the colour into the encoded colour global, sets the colour index to the pixel offset and runs the store hook.
 * @param x column in pixels.
 * @param y row in pixels.
 * @param color colour as 0xAARRGGBB.
 * @invariant Frontend_ConfigureImageConversion MUST have been given a direct-colour destination image.
 */
void Frontend_WriteDestinationPixelColor(s32 x, s32 y, u32 color) {

    u32 r;
    u32 g;
    u32 b;
    u32 a;

    r = (color >> 16) & 0xFF;
    g = (color & 0xFF00) >> 8;
    b = color & 0xFF;
    a = color >> 24;
    if (g_destinationAlphaMask == 0) {
        a = 0xFF;
    }
    if (g_destinationRedShift < 0) {
        r = (r >> -g_destinationRedShift) & g_destinationRedMask;
    } else {
        r = (r << g_destinationRedShift) & g_destinationRedMask;
    }
    if (g_destinationGreenShift < 0) {
        g = (g >> -g_destinationGreenShift) & g_destinationGreenMask;
    } else {
        g = (g << g_destinationGreenShift) & g_destinationGreenMask;
    }
    if (g_destinationBlueShift < 0) {
        b = (b >> -g_destinationBlueShift) & g_destinationBlueMask;
    } else {
        b = (b << g_destinationBlueShift) & g_destinationBlueMask;
    }
    if (g_destinationAlphaShift < 0) {
        a = (a >> -g_destinationAlphaShift) & g_destinationAlphaMask;
    } else {
        a = (a << g_destinationAlphaShift) & g_destinationAlphaMask;
    }
    g_destinationEncodedColor = r | g | b | a;
    g_destinationColorIndex = x + y * g_conversionDestinationImage->width;
    g_writeDestinationColor();
}

/**
 * Writes a palette index into a destination pixel.
 * @behavior Sets the destination index and offset globals and runs the index writer.
 * @param x column in pixels.
 * @param y row in pixels.
 * @param value palette index. The 4-bit writer keeps only its low nibble.
 * @invariant Frontend_ConfigureImageConversion MUST have been given a destination with 4 or 8 bit indices.
 */
void Frontend_WriteDestinationPixelIndex(s32 x, s32 y, s32 value) {

    g_destinationPixelIndex = value;
    g_destinationPixelOffset = x + y * g_conversionDestinationImage->width;
    g_writeDestinationIndex();
}

/**
 * Writes a colour into one entry of the destination colour buffer.
 * @behavior Packs the colour and runs the store hook at the given entry.
 * @param index palette entry, or pixel offset for direct colour.
 * @param color colour as 0xAARRGGBB.
 * @invariant Frontend_ConfigureImageConversion MUST have been given a destination image.
 */
void Frontend_WriteDestinationColorEntry(s32 index, u32 color) {
    u32 r;
    u32 g;
    u32 b;
    u32 a;

    r = (color >> 16) & 0xFF;
    g = (color & 0xFF00) >> 8;
    b = color & 0xFF;
    a = color >> 24;
    if (g_destinationAlphaMask == 0) {
        a = 0xFF;
    }
    if (g_destinationRedShift < 0) {
        r = (r >> -g_destinationRedShift) & g_destinationRedMask;
    } else {
        r = (r << g_destinationRedShift) & g_destinationRedMask;
    }
    if (g_destinationGreenShift < 0) {
        g = (g >> -g_destinationGreenShift) & g_destinationGreenMask;
    } else {
        g = (g << g_destinationGreenShift) & g_destinationGreenMask;
    }
    if (g_destinationBlueShift < 0) {
        b = (b >> -g_destinationBlueShift) & g_destinationBlueMask;
    } else {
        b = (b << g_destinationBlueShift) & g_destinationBlueMask;
    }
    if (g_destinationAlphaShift < 0) {
        a = (a >> -g_destinationAlphaShift) & g_destinationAlphaMask;
    } else {
        a = (a << g_destinationAlphaShift) & g_destinationAlphaMask;
    }
    g_destinationColorIndex = index;
    g_destinationEncodedColor = r | g | b | a;
    g_writeDestinationColor();
}

/**
 * Packs a colour for a format chosen by table index.
 * @behavior Encodes without touching the conversion globals.
 * @param color colour as 0xAARRGGBB.
 * @param format valid index in the pixel format table.
 * @return the packed pixel value.
 */
u32 Frontend_EncodePixelColor(u32 color, s32 format) {
    return Frontend_EncodeFormatColor(color, &g_pixelFormatDescriptors[format]);
}

/**
 * Unpacks a pixel of a format chosen by table index.
 * @behavior Decodes without touching the conversion globals.
 * @param value packed pixel.
 * @param format valid index in the pixel format table.
 * @return the colour as 0xAARRGGBB, with alpha 0 when the format has no alpha mask.
 */
u32 Frontend_DecodePixelColor(u32 value, s32 format) {
    return Frontend_DecodeFormatColor(value, &g_pixelFormatDescriptors[format]);
}

/**
 * Colour hook for 16-bit source data.
 * @behavior Loads the halfword at the source colour index into the encoded source colour global.
 */
void Frontend_ReadSourceHalfwordPixel(void) {
    g_sourceEncodedColor = ((u16 *)g_sourceColorBuffer)[g_sourceColorIndex];
}

/**
 * Colour hook for 32-bit source data.
 * @behavior Loads the word at the source colour index into the encoded source colour global.
 */
void Frontend_ReadSourceWordPixel(void) {
    g_sourceEncodedColor = ((s32 *)g_sourceColorBuffer)[g_sourceColorIndex];
}

/**
 * Colour hook for packed 24-bit source data.
 * @behavior Joins the three bytes at the source colour index, first byte highest, into the encoded source colour global.
 */
void Frontend_ReadSourceThreeBytePixel(void) {
    g_sourceEncodedColor = (((u8 *)g_sourceColorBuffer)[g_sourceColorIndex * 3] << 16) | (((u8 *)g_sourceColorBuffer)[g_sourceColorIndex * 3 + 1] << 8) |
                 ((u8 *)g_sourceColorBuffer)[g_sourceColorIndex * 3 + 2];
}

/**
 * Store hook for 16-bit destination data.
 * @behavior Writes the low 16 bits of the encoded destination colour at the destination colour index.
 */
void Frontend_WriteDestinationHalfwordPixel(void) {
    ((u16 *)g_destinationColorBuffer)[g_destinationColorIndex] = (u16)g_destinationEncodedColor;
}

/**
 * Store hook for 32-bit destination data.
 * @behavior Writes the encoded destination colour at the destination colour index.
 */
void Frontend_WriteDestinationWordPixel(void) {
    ((s32 *)g_destinationColorBuffer)[g_destinationColorIndex] = g_destinationEncodedColor;
}

/**
 * Store hook for packed 24-bit destination data.
 * @behavior Writes the high, middle and low colour bytes to the three bytes at the destination colour index.
 */
void Frontend_WriteDestinationThreeBytePixel(void) {
    ((u8 *)g_destinationColorBuffer)[g_destinationColorIndex * 3] = g_destinationColorHighByte;
    ((u8 *)g_destinationColorBuffer)[g_destinationColorIndex * 3 + 1] = g_destinationColorMiddleByte;
    ((u8 *)g_destinationColorBuffer)[g_destinationColorIndex * 3 + 2] = g_destinationColorLowByte;
}

/**
 * Index hook for 8-bit palette indices.
 * @behavior Reads the byte at the source pixel offset into both the source pixel index and colour index.
 */
void Frontend_ReadSourceByteIndex(void) {
    s32 value = g_sourcePixelIndexBuffer[g_sourcePixelOffset];

    g_sourcePixelIndex = value;
    g_sourceColorIndex = value;
}

/**
 * Index hook for 4-bit palette indices.
 * @behavior Reads the nibble at the source pixel offset, high nibble first, into both the source pixel index and colour index.
 */
void Frontend_ReadSourceNibbleIndex(void) {
    s32 index = g_sourcePixelOffset;
    s32 value;

    if (index & 1) {
        value = g_sourcePixelIndexBuffer[index >> 1] & 0xF;
    } else {
        value = g_sourcePixelIndexBuffer[index >> 1] >> 4;
    }
    g_sourcePixelIndex = value;
    g_sourceColorIndex = value;
}

/**
 * Index hook for 16-bit direct colour, which needs no palette lookup.
 * @behavior Copies the source pixel offset into both the source pixel index and colour index.
 */
void Frontend_UseHalfwordPixelOffset(void) {
    s32 value = g_sourcePixelOffset;

    g_sourcePixelIndex = value;
    g_sourceColorIndex = value;
}

/**
 * Index hook for 24-bit direct colour, which needs no palette lookup.
 * @behavior Copies the source pixel offset into both the source pixel index and colour index.
 */
void Frontend_UseThreeBytePixelOffset(void) {
    s32 value = g_sourcePixelOffset;

    g_sourcePixelIndex = value;
    g_sourceColorIndex = value;
}

/**
 * Index hook for 32-bit direct colour, which needs no palette lookup.
 * @behavior Copies the source pixel offset into both the source pixel index and colour index.
 */
void Frontend_UseWordPixelOffset(void) {
    s32 value = g_sourcePixelOffset;

    g_sourcePixelIndex = value;
    g_sourceColorIndex = value;
}

/**
 * Index writer for 8-bit palette indices.
 * @behavior Stores the low byte of the destination pixel index at the destination pixel offset.
 */
void Frontend_WriteDestinationByteIndex(void) {
    g_destinationPixelIndexBuffer[g_destinationPixelOffset] = (u8)g_destinationPixelIndex;
}

/**
 * Index writer for 4-bit palette indices.
 * @behavior Replaces the nibble at the destination pixel offset, high nibble first, and keeps its neighbour.
 */
void Frontend_WriteDestinationNibbleIndex(void) {
    s32 index = g_destinationPixelOffset;

    if (index & 1) {
        g_destinationPixelIndexBuffer[index >> 1] = (g_destinationPixelIndexBuffer[index >> 1] & 0xF0) | ((u8)g_destinationPixelIndex & 0xF);
    } else {
        g_destinationPixelIndexBuffer[index >> 1] = (g_destinationPixelIndexBuffer[index >> 1] & 0xF) | (((u8)g_destinationPixelIndex & 0xF) << 4);
    }
}
