#include "types.h"

/* One word after the menu image table. DE repeats a switch target from
 * German link data. The later builds repeat image and colour data. */
#if defined(VERSION_DE)
u32 g_menuImageFill = 0x0043C384;
#elif defined(VERSION_EU_X)
s32 g_menuImageFill = 24;
#elif defined(VERSION_US_REV1)
u8 g_menuImageFill[4] = { 0, 255, 0, 0 };
#endif
