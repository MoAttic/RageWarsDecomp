#include "Resmgr/resmgr_string_memory.h"
#include "Menu/image_and_display_command_views.h"
#include "Frontend/layout.h"
#include "Frontend/text_render.h"
#include "Menu/Gfx/image.h"
#include "Frontend/image.h"
#include "Ui/Quag/E_SMem.h"

/**
 * Converts a float matrix to the RSP fixed point layout and appends a G_MTX command for it to the display list.
 * @param source Float matrix handed to guMtxF2L.
 * @behavior Takes a 64 byte frame heap block, converts into it and advances g_displayListCursor by one command
 * (first word 0xDA380003, second the block address). The block is valid only until the frame heap is reset.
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
 * Swaps the 32 bit halves of every 8 byte group on odd pixel rows, in place, for G_LOADBLOCK uploads.
 * @param image Image record: width a, height b and pixel data g.
 * @behavior Does nothing while g_imageSwizzleEnabled is zero or width or height is zero. Otherwise rewrites the
 * pixel data; even rows keep their order.
 * @note A G_LOADBLOCK with a nonzero dxt swaps the halves on odd rows itself; here the swap is baked into the data.
 * @note A row has width / 16, / 8 or / 4 groups for 4, 8 and 16 bit pixel types; other types give zero groups. The
 * remainder of a width that is not a multiple of the group is dropped.
 */
void Image_SwizzleImage(Config *image) {
    s32 *src;
    s32 *dst;
    s32 groups;
    s32 row;
    s32 i;
    s32 first;
    s32 second;

    if (g_imageSwizzleEnabled == 0 || image->a == 0 || image->b == 0) {
        return;
    }
    switch (Frontend_GetImagePixelType(image)) {
        case 4:
            groups = image->a / 16;
            break;
        case 8:
            groups = image->a / 8;
            break;
        case 16:
            groups = image->a / 4;
            break;
        default:
            groups = 0;
            break;
    }
    src = (s32 *)image->g;
    dst = src;
    for (row = 0; row < image->b; row++) {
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
 * Zeroes an owned image record without freeing its buffers.
 * @param image Address of the image record.
 * @behavior Calls Frontend_ClearOwnedImage, which clears the 32 byte record.
 */
void Image_ResetImage(void *image) {
    Frontend_ClearOwnedImage((int)image);
}

/**
 * Frees the pixel and palette buffers an image owns and clears its record.
 * @param image Owned image record.
 * @behavior Calls Frontend_ReleaseOwnedImageBuffers.
 */
void Image_ReleaseImage(struct OwnedImage *image) {
    Frontend_ReleaseOwnedImageBuffers(image);
}
