#ifndef MENU_OPTION_LAYOUTS_H
#define MENU_OPTION_LAYOUTS_H
#include "types.h"

#if (defined(VERSION_EU_X))
typedef struct { s32 id; u8 pad4[0x10]; char **text; } OptionRowEux;
#endif
#endif
