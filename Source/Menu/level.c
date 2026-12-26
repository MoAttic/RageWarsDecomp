#include "Menu/menu.h"
#include "Menu/menu_address_symbols.h"
#include "Common/world.h"
#include "Common/level.h"

#if defined(VERSION_US_REV1)

/* Toggles bit 0 of the settings flag word g_gameSettings (through its scalar view) and returns 0. */
/**
 * Menu callback that flips the first game option flag.
 * @return 0.
 * @behavior XORs bit 0 of g_gameSettingsOptionFlags.
 */
s32 Level_ToggleGameFlagOne(void) {
    g_gameSettingsOptionFlags ^= 1;
    return 0;
}
#endif
