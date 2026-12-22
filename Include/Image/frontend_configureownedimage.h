#ifndef IMAGE_FRONTEND_CONFIGUREOWNEDIMAGE_H
#define IMAGE_FRONTEND_CONFIGUREOWNEDIMAGE_H
#include "types.h"
#include "Common/texture.h"
struct SwizzledImageView;
extern int Frontend_GetImagePixelByteCount(int *value);
extern int Frontend_GetImagePaletteByteCount(int *value);

extern void Image_SwizzleImage(struct SwizzledImageView *image);
#endif
