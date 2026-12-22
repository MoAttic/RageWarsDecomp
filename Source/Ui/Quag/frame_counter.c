#include "types.h"

/* N64Eng_GetFrameCounter and N64Eng_AdvanceFrameCounter use one word.
 * The four bytes before the widget event table vary by build. */
int g_uiFrameCounter = 0;

#if defined(VERSION_DE)
u8 g_uiFrameCounterTail[4] = { 0, 0, 0, 15 };
#elif defined(VERSION_EU)
u8 g_uiFrameCounterTail[4] = { 0 };
#elif defined(VERSION_EU_X)
u8 g_uiFrameCounterTail[4] = "t";
#elif defined(VERSION_US)
u8 g_uiFrameCounterTail[4] = "PACT";
#elif defined(VERSION_US_REV1)
u8 g_uiFrameCounterTail[4] = " bor";
#endif
