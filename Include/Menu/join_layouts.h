#ifndef MENU_JOIN_LAYOUTS_H
#define MENU_JOIN_LAYOUTS_H
#include "types.h"

#if (defined(VERSION_EU_X))
/**
 * Partial view of a join screen draw item whose alpha byte sits at offset 0x10.
 * @behavior Lets the join screen of the second European build read the opacity of an item.
 */
typedef struct { u8 pad0[0x10]; u8 alpha; } EuxDrawItem;
#endif
#endif
