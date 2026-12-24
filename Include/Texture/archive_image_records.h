#ifndef TEXTURE_ARCHIVE_IMAGE_RECORDS_H
#define TEXTURE_ARCHIVE_IMAGE_RECORDS_H
#include "types.h"

/**
 * Header of an archived image with its pixel data behind it.
 * @behavior Sprite setup MUST size a sprite from this header.
 */
struct ImageHeader {
    /** Texture format of the header. @behavior SHOULD describe the texture variant. */
    u8 textureFormat;
    /** Animation playback speed. @behavior MAY be zero for a still image. */
    u8 playbackSpeed;
    /** Texture width as a power of two shift. @behavior MUST be applied when the sprite extent is computed. */
    unsigned char widthShift;
    /** Texture height as a power of two shift. @behavior MUST be applied when the sprite extent is computed. */
    unsigned char heightShift;
    /** Texture effect. @behavior MAY be zero. */
    u8 effect;
    /** Texture effect mode. @behavior MAY be zero. */
    u8 effectMode;
    /** Bytes no code reads. @behavior Readers MUST NOT depend on them. */
    u8 unusedBeforeScale[0x17];
    /** Scale of the image. @behavior Sprite extent MUST be multiplied by it. */
    unsigned char scale;
    /** Bytes no code reads. @behavior Readers MUST NOT depend on them. */
    u8 unusedBeforeWidth[3];
    /** Image width. @behavior MUST give the sprite width before scaling. */
    unsigned char width;
    /** Image height. @behavior MUST give the sprite height before scaling. */
    unsigned char height;
    /** Pixel format. @behavior Sprite setup MUST copy it. */
    unsigned char format;
    /** Start of the pixel data. @behavior MUST follow the header directly. */
    char data[1];
};
typedef struct ImageHeader ImageHeader;

#endif
