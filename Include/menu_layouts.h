#ifndef MENU_LAYOUTS_H
#define MENU_LAYOUTS_H
#include "types.h"

#if (defined(VERSION_DE))
/**
 * Menu item that shows the label of a pak operation.
 * @behavior The pak menu reads the label text pointer of the item from this layout.
 */
typedef struct { char pad0[0x14]; char *text; } PakOperationLabelItem;
#endif
#endif
