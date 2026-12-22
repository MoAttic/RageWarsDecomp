#ifndef MENU_MISC_CMENUPROFILE_ACTIVATEFIRSTCONFIRMINGPLAYER_H
#define MENU_MISC_CMENUPROFILE_ACTIVATEFIRSTCONFIRMINGPLAYER_H
struct MenuBuildEntry;
#include "Menu/playersettings.h"
#include "Common/packed_callback_symbols.h"
struct ControllerProfile;
struct PlayerProfileMenuContext;
/* Frame timer of the menu, in seconds. */

extern void Confirming_SetMenuControllerPakEnabled(void *menu, s32 enabled);
#include "Menu/Misc/playerstate.h"
#endif
