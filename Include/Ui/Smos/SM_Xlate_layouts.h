#ifndef UI_SMOS_SM_XLATE_LAYOUTS_H
#define UI_SMOS_SM_XLATE_LAYOUTS_H
#include "types.h"
#include "menu.h"
#include "Common/menu_screen_elements.h"

/**
 * Header of one screen definition in the menu resource archive.
 * @behavior Holds the owner id, flags, event handler and default focus of a screen, which the screen manager reads when it switches to that screen.
 */
struct Shared_MenuDefinition {
    struct Widget widget; /* 0x00: screen root; its id is the owner screen id, bit 12 of its flags marks a pushed screen */
    s32 linkedScreen; /* 0x3C: screen the default select action opens when widget flag 0x10 is set, 0 for none */
    MenuElementHandler handler; /* 0x40: screen event handler, returned by the screen manager's handler lookup on a switch */
    Shared_MenuDefinition *defaultFocus; /* 0x44: widget focused when the screen opens */
};
#endif
