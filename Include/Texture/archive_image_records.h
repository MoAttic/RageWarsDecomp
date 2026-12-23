#ifndef TEXTURE_ARCHIVE_IMAGE_RECORDS_H
#define TEXTURE_ARCHIVE_IMAGE_RECORDS_H
#include "types.h"

/**
 * Entry of the archive texture data.
 * @behavior The texture loader reads the flags of an entry through this layout.
 */
struct ArchiveTextureDataEntryView {
    s32 unused;
    s32 flags;
    char rest[20];
};

/**
 * Header of an image.
 * @behavior Texture code reads the shifts, scale, size, format and data of the image through this layout.
 */
struct ImageHeader {
    char pad0[2];
    unsigned char widthShift;
    unsigned char heightShift;
    char pad4[0x1D - 4];
    unsigned char scale;
    char pad1E[0x21 - 0x1E];
    unsigned char width;
    unsigned char height;
    unsigned char format;
    char data[1];
};
typedef struct ImageHeader ImageHeader;

#endif
