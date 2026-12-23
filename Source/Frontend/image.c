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
 * Finds the index of the pixel format descriptor with the same flags, type and channel masks as the given format.
 * @param format format to look up.
 * @return the matching table index, or 0 when none matches.
 * @behavior Returns the table index of the pixel format that matches the given format, or reports no match.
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
 * Decodes a packed pixel of the given format into a 0xAARRGGBB colour using its channel masks and signed shifts.
 * @param value packed pixel value.
 * @param format format whose masks and shifts apply.
 * @return the colour as alpha, red, green and blue bytes.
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
 * Encodes a 0xAARRGGBB colour into a packed pixel of the given format using its channel shifts and masks.
 * @param color colour as alpha, red, green and blue bytes.
 * @param format format whose shifts and masks apply.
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
 * Converts a packed pixel from one format of the descriptor table to another through the intermediate 0xAARRGGBB colour.
 * @param value packed pixel in the source format.
 * @param from table index of the source format.
 * @param to table index of the destination format.
 * @return the packed pixel in the destination format.
 * @behavior Returns the same colour packed for the target format. Detail lost by a narrower target is not recovered.
 */
u32 Frontend_ConvertPixelFormat(u32 value, s32 from, s32 to) {
    return Frontend_EncodeFormatColor(Frontend_DecodeFormatColor(value, &g_pixelFormatDescriptors[from]), &g_pixelFormatDescriptors[to]);
}

/**
 * Resets the conversion state and, for each image given, selects its buffers, the pixel read or write hooks for its bit depth and index type, and its channel masks and shifts.
 * @param destination image that conversion writes to, or 0 to leave the destination cleared.
 * @param source image that conversion reads from, or 0 to leave the source cleared.
 * @behavior Prepares the shared conversion state for a copy from the source image to the destination image. Later pixel reads and writes use the formats chosen here.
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
 * Zeroes the 32-byte image record.
 * @param value address of the image record to clear.
 * @behavior Blanks the image record so it owns no pixel or palette data.
 */
void Frontend_ClearOwnedImage(int value) {
    XPlus_FillBytes(value, 0, 32);
}

/**
 * Frees the pixel buffer and the palette buffer the image owns, then clears the whole record.
 * @param res image record to release.
 * @behavior Frees the pixel and palette memory the image owns and leaves an empty record.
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
 * Handler placeholder that reports false.
 * @return always zero.
 * @behavior Does nothing and returns false.
 */
int Frontend_ReturnImageZero(void) {
    return 0;
}

/**
 * Releases what the destination image owns, then copies the source header, pixel data and palette into newly allocated buffers.
 * @param dst image that receives the copy.
 * @param src image that is copied.
 * @return 1 when an allocation fails, leaving the destination cleared, otherwise 0.
 * @behavior Makes the destination an independent copy of the source image. Whatever the destination held before is freed first.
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
 * Reads the format byte at the start of an image record.
 * @param record image record.
 * @return the first byte of the record.
 * @behavior Returns the format code of the image record.
 */
u8 Frontend_GetOwnedImageFormat(u8 *record) {
    return record[0];
}

/**
 * Looks up the pixel type of the image's format in the format table.
 * @param imageRecord image record whose first byte selects the format.
 * @return the type field of that table entry.
 * @behavior Returns the pixel type that the image's format code stands for.
 */
s32 Frontend_GetImagePixelType(const void *imageRecord) {
    const u8 *record = imageRecord;
    return g_frontendImageFormatTable[*record][0];
}

/**
 * Looks up the bits per pixel of the image's format in the record value table.
 * @param record image record whose first byte selects the format.
 * @return the table word for that format.
 * @behavior Returns how many bits one pixel of the image's format takes.
 */
s32 Frontend_GetImageBitsPerPixel(u8 *record) {
    return g_frontendImageRecordValues[record[0] * 13];
}

/**
 * Reads the width of an image record.
 * @param record image record.
 * @return the width field.
 * @behavior Returns the image width in pixels.
 */
s16 Frontend_GetOwnedImageWidth(s16 *record) {
    return ((OwnedImage *)record)->width;
}

/**
 * Reads the height of an image record.
 * @param record image record.
 * @return the height field.
 * @behavior Returns the image height in pixels.
 */
s16 Frontend_GetOwnedImageHeight(s16 *record) {
    return ((OwnedImage *)record)->height;
}

/**
 * Reads the stride of an image record.
 * @param record image record.
 * @return the stride field.
 * @behavior Returns the distance between the starts of two pixel rows of the image.
 */
s16 Frontend_GetOwnedImageStride(s16 *record) {
    return ((OwnedImage *)record)->stride;
}

/**
 * Reads the row count of an image record.
 * @param record image record.
 * @return the row count field.
 * @behavior Returns how many pixel rows the image stores.
 */
s16 Frontend_GetOwnedImageRowCount(s16 *record) {
    return ((OwnedImage *)record)->rowCount;
}

/**
 * Reads the palette entry count of an image record.
 * @param record image record.
 * @return the palette entries field.
 * @behavior Returns how many colours the image palette holds.
 */
s16 Frontend_GetOwnedImagePaletteCount(s16 *record) {
    return ((OwnedImage *)record)->paletteEntries;
}

/* unit FRONTEND_CONFIGUREOWNEDIMAGE.CPP */
/* The same table as Frontend_GetImagePixelType reads, at the field 24 bytes into the 52-byte record. The
   debugger returned 1 on every one of 400 calls, so the observed records all carry a non-zero
   value here and the zero arm is untested by execution. */

/**
 * Reads the palette size in bytes from an image header.
 * @param value image header words.
 * @return the fifth word, the palette byte count.
 * @behavior Returns the size of the image palette in bytes.
 */
int Frontend_GetImagePaletteByteCount(int *value) {
    return value[4];
}

/**
 * Reads the pixel data size in bytes from an image header.
 * @param value image header words.
 * @return the fourth word, the pixel byte count.
 * @behavior Returns the size of the image pixel data in bytes.
 */
int Frontend_GetImagePixelByteCount(int *value) {
    return value[3];
}

/**
 * Reads the pixel buffer address of an image record.
 * @param record image record.
 * @return the pixels field as an integer.
 * @behavior Returns the address of the image's pixel data.
 */
s32 Frontend_GetOwnedImagePixels(s32 *record) {
    return (s32)((OwnedImage *)record)->pixels;
}

/**
 * Reads the palette buffer address of an image record.
 * @param record image record.
 * @return the palette field as an integer.
 * @behavior Returns the address of the image's palette data.
 */
s32 Frontend_GetOwnedImagePalette(s32 *record) {
    return (s32)((OwnedImage *)record)->palette;
}

/**
 * Tests whether an image record has palette entries.
 * @param object image record.
 * @return nonzero when the palette count is above zero.
 * @behavior Returns nonzero when the image carries a palette.
 */
int Frontend_HasOwnedImagePalette(void *object) {
    OwnedImage *record = object;
    return record->paletteCount > 0;
}

/**
 * Tests the first channel flag of the image's format in the format flag table.
 * @param record image record whose first byte selects the format.
 * @return nonzero when that flag is set.
 * @behavior Returns nonzero when the image's format has the first channel flag set.
 */
s32 Frontend_HasImageFormatMaskComponent(u8 *record) {
    return g_frontendImageRecordFlags[*record][0] != 0;
}

/**
 * Reads the palette ownership flag of an image record.
 * @param record image record.
 * @return 1 when the image owns its palette, otherwise 0.
 * @behavior Returns nonzero when the image is responsible for freeing its palette.
 */
u8 Frontend_OwnsImagePalette(u8 *record) {
    return (record[1] >> 1) & 1;
}

/**
 * Reads the pixel ownership flag of an image record.
 * @param record image record.
 * @return 1 when the image owns its pixel data, otherwise 0.
 * @behavior Returns nonzero when the image is responsible for freeing its pixel data.
 */
u8 Frontend_OwnsImagePixels(u8 *record) {
    return record[1] & 1;
}

/**
 * Fills an image configuration record from the given fields and sets its ownership flags from the two enable arguments.
 * @param out configuration record to fill.
 * @param type image type.
 * @param x horizontal size or position.
 * @param y vertical size or position.
 * @param a first image parameter.
 * @param b second image parameter.
 * @param enable1 nonzero sets flag 1.
 * @param d third image parameter.
 * @param e fourth image parameter, stored in the g field.
 * @param enable2 nonzero sets flag 2.
 * @param f fifth image parameter, stored in the e field.
 * @param g sixth image parameter, stored in the f field.
 * @param last final image parameter.
 * @behavior Describes an image in the configuration record and marks which of its buffers the image will own.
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
 * Copies a descriptor from the pixel format table.
 * @param index table index of the format.
 * @param out receives the descriptor.
 * @behavior Copies the descriptor of one pixel format out of the format table.
 */
void Frontend_GetPixelFormatDescriptor(s32 index, struct Format *out) {
    *out = g_pixelFormatDescriptors[index];
}

/* unit FRONTEND_READSOURCEPIXELCOLOR.CPP */
/* The pixel buffers the format hooks read from (g_sourceColorBuffer) and write to (g_destinationColorBuffer); each hook reads
   them as the 16-bit, 32-bit or packed 24-bit pixels of its format. */

/**
 * Reads the pixel at the given position of the source image and returns it as a 0xAARRGGBB colour, using full alpha when the format has no alpha mask.
 * @param x column of the pixel.
 * @param y row of the pixel.
 * @return the decoded colour.
 * @behavior Returns the colour of a source pixel as 0xAARRGGBB. Formats without alpha read as fully opaque.
 */
u32 Frontend_ReadSourcePixelColor(s32 x, s32 y) {
    extern ImageDescriptor *g_conversionSourceImage;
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
 * Sets the source read offset to the given position and returns the palette index the format's index reader produces.
 * @param x column of the pixel.
 * @param y row of the pixel.
 * @return the pixel's index value.
 * @behavior Returns the palette index stored at a source pixel.
 */
s32 Frontend_ReadSourcePixelIndex(s32 x, s32 y) {
    extern struct ImageDescriptor *g_conversionSourceImage;
    g_sourcePixelOffset = x + y * g_conversionSourceImage->width;
    g_readSourceIndex();
    return g_sourcePixelIndex;
}

/**
 * Reads a palette or colour entry through the source colour hook and returns it as a 0xAARRGGBB colour, using full alpha when the format has no alpha mask.
 * @param index entry index to fetch.
 * @return the decoded colour.
 * @behavior Returns one source palette entry as 0xAARRGGBB. Formats without alpha read as fully opaque.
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
 * Encodes a colour for the destination format and writes it to the pixel at the given position through the format's store hook.
 * @param x column of the pixel.
 * @param y row of the pixel.
 * @param color colour as alpha, red, green and blue bytes.
 * @behavior Writes a 0xAARRGGBB colour into a destination pixel, packed in the destination format.
 */
void Frontend_WriteDestinationPixelColor(s32 x, s32 y, u32 color) {
    extern ImageDescriptor *g_conversionDestinationImage;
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
 * Stores a palette index at the given position of the destination image through the format's index writer.
 * @param x column of the pixel.
 * @param y row of the pixel.
 * @param value index to store.
 * @behavior Writes a palette index into a destination pixel.
 */
void Frontend_WriteDestinationPixelIndex(s32 x, s32 y, s32 value) {
    extern struct ImageDescriptor *g_conversionDestinationImage;
    g_destinationPixelIndex = value;
    g_destinationPixelOffset = x + y * g_conversionDestinationImage->width;
    g_writeDestinationIndex();
}

/**
 * Encodes a colour for the destination format and writes it to the given colour entry through the store hook.
 * @param index entry index to write.
 * @param color colour as alpha, red, green and blue bytes.
 * @behavior Writes a 0xAARRGGBB colour into one destination palette entry, packed in the destination format.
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
 * Encodes a 0xAARRGGBB colour into the packed form of a table format.
 * @param color colour as alpha, red, green and blue bytes.
 * @param format table index of the target format.
 * @return the packed pixel value.
 * @behavior Packs a 0xAARRGGBB colour into the layout of the chosen table format.
 */
u32 Frontend_EncodePixelColor(u32 color, s32 format) {
    return Frontend_EncodeFormatColor(color, &g_pixelFormatDescriptors[format]);
}

/**
 * Decodes a packed pixel of a table format into a 0xAARRGGBB colour.
 * @param value packed pixel value.
 * @param format table index of the pixel's format.
 * @return the decoded colour.
 * @behavior Unpacks a pixel of the chosen table format into a 0xAARRGGBB colour.
 */
u32 Frontend_DecodePixelColor(u32 value, s32 format) {
    return Frontend_DecodeFormatColor(value, &g_pixelFormatDescriptors[format]);
}

/**
 * Loads the 16-bit source colour at the current colour index into the encoded colour register.
 * @behavior Fetches the 16 bit source colour at the current colour index for the conversion in progress.
 */
void Frontend_ReadSourceHalfwordPixel(void) {
    g_sourceEncodedColor = ((u16 *)g_sourceColorBuffer)[g_sourceColorIndex];
}

/**
 * Loads the 32-bit source colour at the current colour index into the encoded colour register.
 * @behavior Fetches the 32 bit source colour at the current colour index for the conversion in progress.
 */
void Frontend_ReadSourceWordPixel(void) {
    g_sourceEncodedColor = ((s32 *)g_sourceColorBuffer)[g_sourceColorIndex];
}

/**
 * Loads the packed 24-bit source colour at the current colour index into the encoded colour register.
 * @behavior Fetches the packed 24 bit source colour at the current colour index for the conversion in progress.
 */
void Frontend_ReadSourceThreeBytePixel(void) {
    g_sourceEncodedColor = (((u8 *)g_sourceColorBuffer)[g_sourceColorIndex * 3] << 16) | (((u8 *)g_sourceColorBuffer)[g_sourceColorIndex * 3 + 1] << 8) |
                 ((u8 *)g_sourceColorBuffer)[g_sourceColorIndex * 3 + 2];
}

/**
 * Stores the encoded colour as a 16-bit pixel at the current destination colour index.
 * @behavior Stores the converted colour as a 16 bit pixel at the destination colour index.
 */
void Frontend_WriteDestinationHalfwordPixel(void) {
    ((u16 *)g_destinationColorBuffer)[g_destinationColorIndex] = (u16)g_destinationEncodedColor;
}

/**
 * Stores the encoded colour as a 32-bit pixel at the current destination colour index.
 * @behavior Stores the converted colour as a 32 bit pixel at the destination colour index.
 */
void Frontend_WriteDestinationWordPixel(void) {
    ((s32 *)g_destinationColorBuffer)[g_destinationColorIndex] = g_destinationEncodedColor;
}

/**
 * Stores the three colour bytes as a packed 24-bit pixel at the current destination colour index.
 * @behavior Stores the converted colour as a packed 24 bit pixel at the destination colour index.
 */
void Frontend_WriteDestinationThreeBytePixel(void) {
    ((u8 *)g_destinationColorBuffer)[g_destinationColorIndex * 3] = g_destinationColorHighByte;
    ((u8 *)g_destinationColorBuffer)[g_destinationColorIndex * 3 + 1] = g_destinationColorMiddleByte;
    ((u8 *)g_destinationColorBuffer)[g_destinationColorIndex * 3 + 2] = g_destinationColorLowByte;
}

/**
 * Loads the byte at the source pixel offset into both the source pixel index and colour index.
 * @behavior Reads a one byte palette index from the source and uses it as both the pixel index and the colour index.
 */
void Frontend_ReadSourceByteIndex(void) {
    s32 value = g_sourcePixelIndexBuffer[g_sourcePixelOffset];

    g_sourcePixelIndex = value;
    g_sourceColorIndex = value;
}

/**
 * Loads the 4-bit index at the source pixel offset, high nibble first, into both the source pixel index and colour index.
 * @behavior Reads a four bit palette index from the source, high nibble first, and uses it as both the pixel index and the colour index.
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
 * Uses the source pixel offset itself as both the pixel index and colour index.
 * @behavior Treats the source pixel offset as the pixel index and the colour index, for formats that store colour directly.
 */
void Frontend_UseHalfwordPixelOffset(void) {
    s32 value = g_sourcePixelOffset;

    g_sourcePixelIndex = value;
    g_sourceColorIndex = value;
}

/**
 * Uses the source pixel offset itself as both the pixel index and colour index.
 * @behavior Treats the source pixel offset as the pixel index and the colour index, for formats that store colour directly.
 */
void Frontend_UseThreeBytePixelOffset(void) {
    s32 value = g_sourcePixelOffset;

    g_sourcePixelIndex = value;
    g_sourceColorIndex = value;
}

/**
 * Uses the source pixel offset itself as both the pixel index and colour index.
 * @behavior Treats the source pixel offset as the pixel index and the colour index, for formats that store colour directly.
 */
void Frontend_UseWordPixelOffset(void) {
    s32 value = g_sourcePixelOffset;

    g_sourcePixelIndex = value;
    g_sourceColorIndex = value;
}

/**
 * Stores the destination pixel index as a byte at the destination pixel offset.
 * @behavior Stores the destination palette index as one byte at the destination pixel.
 */
void Frontend_WriteDestinationByteIndex(void) {
    g_destinationPixelIndexBuffer[g_destinationPixelOffset] = (u8)g_destinationPixelIndex;
}

/**
 * Stores the destination pixel index as a 4-bit value at the destination pixel offset, high nibble first.
 * @behavior Stores the destination palette index as a four bit value at the destination pixel, high nibble first.
 */
void Frontend_WriteDestinationNibbleIndex(void) {
    s32 index = g_destinationPixelOffset;

    if (index & 1) {
        g_destinationPixelIndexBuffer[index >> 1] = (g_destinationPixelIndexBuffer[index >> 1] & 0xF0) | ((u8)g_destinationPixelIndex & 0xF);
    } else {
        g_destinationPixelIndexBuffer[index >> 1] = (g_destinationPixelIndexBuffer[index >> 1] & 0xF) | (((u8)g_destinationPixelIndex & 0xF) << 4);
    }
}
