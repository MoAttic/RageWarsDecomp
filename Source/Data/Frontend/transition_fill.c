#include "types.h"

/* The gap by the transition literals contains copies from unrelated
 * records. In US revision 1 it precedes the literals. */
#if defined(VERSION_DE)
/* Model preview values in German link data. */
f32 g_timedTransitionFill[3] = { 0.0035f, 5.0f, -100.0f };
#elif defined(VERSION_EU)
/* Graphics microcode at byte offset 0x2A4, retained as data. */
u32 g_timedTransitionFill[3] = { 0x8C4B0024, 0x01695824, 0x11700056 };
#elif defined(VERSION_EU_X)
/* Image table masks. */
u32 g_timedTransitionFill[3] = { 0x03E0, 0x001F, 0 };
#elif defined(VERSION_US_REV1)
s32 g_timedTransitionFill[2] = { 22, 1 };
#endif
