#include "Resmgr/resmgr_string_memory.h"
#include "Menu/image_and_display_command_views.h"
#include "Frontend/frontend_configureimageconversion.h"
#include "Frontend/text_render.h"
#include "Menu/Gfx/image.h"

/**
 * Converts a floating point matrix to the RSP fixed point layout in a 64 byte frame heap block and appends a G_MTX
 * command that points at it to the display list.
 * @param source the floating point matrix handed to guMtxF2L
 * @note The block holds sixteen 16.16 fixed point values with the 16 integer halves first and the 16 fraction halves
 * after them. The command words are stored as 0xDA380003 and the block address in big endian order, the order
 * the VR4300 and the RSP both read.
 * @behavior Queues the matrix for the RSP, so the following draws use it. The block comes from the frame heap and lives for the frame.
 */
void Image_EmitMatrix(void *source) {
    void *allocation = ESmem_AllocateFrameHeapHigh(64);
    struct Command *command;

    guMtxF2L(source, allocation);
    command = g_displayListCursor++;
    command->words[0] = 0xDA380003;
    command->words[1] = (unsigned)allocation;
}

/**
 * Rewrites the pixel rows of an image in place so a G_LOADBLOCK upload fills texture memory in the order the texture
 * unit samples it. It does nothing while g_imageSwizzleEnabled is zero or when the image has no width or height.
 * @param image the image whose pixel rows are rewritten
 * @note G_LOADBLOCK copies the image as one linear run of 64 bit words and relies on its dxt value to swap the two
 * 32 bit halves of every word on odd rows. G_LOADTILE loads a rectangle row by row and needs no such swap. Here the
 * swap is baked into the data instead: even rows keep their order and odd rows swap the two big endian 32 bit words
 * of each 8 byte group.
 * @note The row length in 8 byte groups is width / 16 for 4 bit pixels, width / 8 for 8 bit pixels and width / 4 for
 * 16 bit pixels, as reported by Frontend_GetImagePixelType. Any other depth gives zero groups and leaves the image
 * unchanged. A width that is not a multiple of the group size loses the remainder to the integer division.
 * @behavior Reorders the pixel rows of the image so a texture block load fills texture memory correctly. The image data changes in place.
 */
void Image_SwizzleImage(SwizzledImageView *image) {
    s32 *src;
    s32 *dst;
    s32 groups;
    s32 row;
    s32 i;
    s32 first;
    s32 second;

    if (g_imageSwizzleEnabled == 0 || image->width == 0 || image->height == 0) {
        return;
    }
    switch (Frontend_GetImagePixelType(image)) {
        case 4:
            groups = image->width / 16;
            break;
        case 8:
            groups = image->width / 8;
            break;
        case 16:
            groups = image->width / 4;
            break;
        default:
            groups = 0;
            break;
    }
    src = image->pixels;
    dst = src;
    for (row = 0; row < image->height; row++) {
        if (row & 1) {
            for (i = 0; i < groups; i++) {
                first = *src++;
                second = *src++;
                *dst++ = second;
                *dst++ = first;
            }
        } else {
            if (src != dst) {
                XPlus_CopyBytes(dst, src, groups * 8);
            }
            dst += groups * 2;
            src += groups * 2;
        }
    }
}

struct OwnedImage;

/**
 * Clears an owned image through Frontend_ClearOwnedImage.
 * @param image the address of the owned image, passed as a plain pointer by the archive loader
 * @note The pointer is cast to an int because the archive loader forwards a raw address.
 * @behavior Returns an owned image to its cleared state.
 */
void Image_ResetImage(void *image) {
    Frontend_ClearOwnedImage((int)image);
}

/**
 * Releases the pixel and palette buffers of an owned image through Frontend_ReleaseOwnedImageBuffers.
 * @param image the owned image whose buffers are released
 * @behavior Frees the pixel and palette memory that the image owns.
 */
void Image_ReleaseImage(struct OwnedImage *image) {
    Frontend_ReleaseOwnedImageBuffers(image);
}
