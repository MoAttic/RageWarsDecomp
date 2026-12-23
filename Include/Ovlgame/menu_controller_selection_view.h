#ifndef OVLGAME_MENU_CONTROLLER_SELECTION_VIEW_H
#define OVLGAME_MENU_CONTROLLER_SELECTION_VIEW_H
#include "types.h"
/**
 * Menu field that holds the selected controller profile.
 * @behavior The controller selection menu stores the chosen profile through this layout.
 */
struct MenuControllerSelectionView {
    char pad0[0x20];
    s32 * controllerProfile;
};
#endif
