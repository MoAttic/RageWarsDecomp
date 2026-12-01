#include "Menu/Level/level_symbols.h"
extern u32 g_gameSettingsOptionFlags; /* the option word at the start of g_gameSettings */

#if defined(VERSION_US_REV1)

/* Toggles bit 0 of the settings flag word g_gameSettings (through its scalar view) and returns 0. */
s32 Level_ToggleGameFlagOne(void) {
    g_gameSettingsOptionFlags ^= 1;
    return 0;
}
#endif
