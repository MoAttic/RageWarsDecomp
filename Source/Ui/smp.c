#include "Frontend/frontend_configureimageconversion.h"
#include "Frontend/frontend_configureownedimage.h"
#include "Menu/teammenu.h"
#include "fx.h"
#include "Image/frontend_configureownedimage.h"
#include "Ui/smp.h"

/**
 * Copies image src into dst when they differ, then fixes the pixel rows of dst through Image_SwizzleImage when the
 * image is large enough to need the G_LOADBLOCK row swap.
 * @param dst the destination image, which also receives the row fix
 * @param src the source image, or the same image as dst for an in place fix
 * @return always zero
 * @note A paletted image is fixed above 0x800 bytes of pixels and a true color image above 0x1000 bytes. The two
 * limits match the 4096 byte texture memory, which a palette shares with the pixels.
 * @behavior Leaves dst holding the pixels of src with its rows fixed for texture memory when the image is large enough to need it. Always reports zero.
 */
s32 Smp_CopyAndSwizzleImage(GameImage *dst, GameImage *src) {
    s32 palette;
    s32 size;
    s32 fix;

    if (dst != src) {
        Frontend_CopyOwnedImage(dst, src);
    }
    src = dst;
    palette = Frontend_GetImagePaletteByteCount(src);
    size = Frontend_GetImagePixelByteCount(src);
    fix = 0;
    if (palette > 0) {
        fix = size > 0x800;
    }
    if (palette == 0 && size > 0x1000) {
        fix = 1;
    }
    if (fix) {
        Image_SwizzleImage(src);
    }
    return 0;
}

/**
 * Sets the switch that lets Image_SwizzleImage rewrite pixel rows.
 * @param value nonzero enables the row fix and zero disables it
 * @behavior Turns the pixel row fix on or off for the images copied afterwards.
 */
void Smp_SetImageStateWord(int value) {
    g_imageSwizzleEnabled = value;
}
