#ifndef MENU_IMAGE_AND_DISPLAY_COMMAND_VIEWS_H
#define MENU_IMAGE_AND_DISPLAY_COMMAND_VIEWS_H
#include "types.h"
#include "Common/runtime_declarations.h"
/**
 * Partial view of a swizzled image with its width and height and its pixel pointer at offset 0x18.
 * @behavior Lets menu code read the size and pixels of an image that was swizzled for the display.
 */
struct SwizzledImageView {
    char pad0[8];
    s16 width;
    s16 height;
    char padC[0xC];
    s32 *pixels;
};
/**
 * One display list command of two words.
 * @behavior Holds a single graphics command that menu code writes into a display list.
 */
struct Command {
    unsigned words[2];
};
/**
 * A 16 byte display list vertex, read either with a colour or with a normal.
 * @behavior Holds one vertex of a menu model in the form the display list loads.
 */
union Vtx10 {
    Vtx_t v;
    Vtx_tn n;
    s64 force_structure_alignment;
};
#endif
