#ifndef MENU_MENU_BOX_H
#define MENU_MENU_BOX_H
#include "types.h"
struct MenuBoxCorner;
/**
 * One corner of the unit box a menu frame is drawn from: x/y/z offsets and an RGB colour.
 * @behavior Defines one vertex of the box that menu initialization copies into the vertex banks of a new menu.
 */
typedef struct MenuBoxCorner {
    s32 x, y, z;
    s32 red, green, blue;
} MenuBoxCorner;
/* The eight corners (front face z 0, back face z -2) Menu_InitializeMenu copies into both vertex
   banks of a new menu. */
extern struct MenuBoxCorner g_menuBoxCorners[8];
#endif
