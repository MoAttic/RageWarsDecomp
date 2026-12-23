#ifndef MENU_OPTION_LAYOUTS_H
#define MENU_OPTION_LAYOUTS_H
#include "types.h"

#if (defined(VERSION_EU_X))
/**
 * Partial view of an option row of the second European build with its id and its text list at offset 0x14.
 * @behavior Gives the options screen the id and strings of a row.
 */
typedef struct { s32 id; u8 pad4[0x10]; char **text; } OptionRowEux;
#endif
#endif
