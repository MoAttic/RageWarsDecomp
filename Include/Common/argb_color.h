#ifndef COMMON_ARGB_COLOR_H
#define COMMON_ARGB_COLOR_H
#include "types.h"

/**
 * @behavior Big endian AARRGGBB color argument used by the rectangle renderer. Holds alpha at byte 0, then red, green and blue, with no padding.
 */
typedef struct ArgbColor {
    u8 a;
    u8 r;
    u8 g;
    u8 b;
} ArgbColor;

#endif
