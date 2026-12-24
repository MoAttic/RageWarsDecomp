#include "Frontend/frontend_configureimageconversion.h"
#include "Frontend/frontend_configureownedimage.h"
#include "Menu/teammenu.h"
#include "fx.h"
#include "Image/frontend_configureownedimage.h"
#include "Ui/smp.h"

/**
 * Copies an image and reorders its pixel rows for a block load when it is too large to be loaded otherwise.
 * @behavior Copies src into dst when they differ, then calls Image_SwizzleImage on dst when it has a palette and
 *   more than 0x800 bytes of pixels, or no palette and more than 0x1000 bytes. Image_SwizzleImage does nothing
 *   while the swizzle switch is off.
 * @param dst Destination image; its rows are rewritten in place.
 * @param src Source image; may equal dst.
 * @return Always 0.
 * @note The limits follow the 4096 byte texture memory, half of which holds the palette of a paletted texture.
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
 * Enables or disables the pixel row swizzle of images.
 * @behavior Writes g_imageSwizzleEnabled.
 * @param value Nonzero enables Image_SwizzleImage; 0 disables it.
 */
void Smp_SetImageStateWord(int value) {
    g_imageSwizzleEnabled = value;
}
