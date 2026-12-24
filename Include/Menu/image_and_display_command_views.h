#ifndef MENU_IMAGE_AND_DISPLAY_COMMAND_VIEWS_H
#define MENU_IMAGE_AND_DISPLAY_COMMAND_VIEWS_H
#include "types.h"
#include "Common/runtime_declarations.h"
typedef union Vtx10 Vtx10;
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
