#ifndef COMMON_FORMAT_H
#define COMMON_FORMAT_H
#include "types.h"
extern int g_destinationGreenShift;

extern int g_sourceBlueShift;

extern int g_destinationBlueShift;

struct Format;
/**
 * @behavior Describes one pixel format with its flags, type, bit count and per channel masks and shifts.
 */
struct Format {
    s32 word0;
    s32 flags;
    s32 type;
    s32 bits;
    s32 word4;
    u32 mask[4];
    s32 shift[4];
};

struct Format;
extern struct Format g_pixelFormatDescriptors[];

extern int g_sourceGreenShift;

extern int g_destinationPixelIndex;

extern int g_sourceRedShift;

extern unsigned char g_destinationColorHighByte;

extern int g_sourceAlphaShift;

struct Format;
typedef struct Format Format;

extern int g_destinationAlphaShift;

extern unsigned char g_destinationColorLowByte;

/**
 * @behavior Describes an owned frontend image with its type, flags, dimensions and the size and pointer words that Frontend_ConfigureOwnedImage fills.
 */
typedef struct Config {
    unsigned char type;
    unsigned char flags;
    short last;
    short x;
    short y;
    short a;
    short b;
    int d;
    int e;
    int f;
    int g;
} Config;

extern int g_destinationRedShift;
#endif
