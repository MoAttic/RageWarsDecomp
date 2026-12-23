#include "Menu/menu.h"
#include "Menu/menu_address_symbols.h"
#include "Common/level.h"

#if defined(VERSION_US_REV1)

/* Toggles bit 0 of the settings flag word g_gameSettings (through its scalar view) and returns 0. */
/**
 * Flips the first game option flag.
 * @return zero.
 * @behavior Turns the flag on when it is off and off when it is on.
 */
s32 Level_ToggleGameFlagOne(void) {
    g_gameSettingsOptionFlags ^= 1;
    return 0;
}
#endif
