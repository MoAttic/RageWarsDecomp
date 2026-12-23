#ifndef MENU_CMENUPROFILE_OPENTIMEDPLAYERDIALOG_H
#define MENU_CMENUPROFILE_OPENTIMEDPLAYERDIALOG_H
#include "types.h"
/**
 * Partial view of the profile menu whose owner pointer sits at offset 0x1C.
 * @behavior Lets the profile mode label update reach the owner of the menu.
 */
struct MenuCMenuProfileUpdateProfileModeLabel {
    char pad[0x1C];
    struct OwnerCMenuProfileUpdateProfileModeLabel *owner;
};
#endif
