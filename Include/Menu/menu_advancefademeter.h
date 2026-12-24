#ifndef MENU_MENU_ADVANCEFADEMETER_H
#define MENU_MENU_ADVANCEFADEMETER_H
#include "Common/numberpadscreen.h"
#include "Common/struct_fade_meter_record.h"
#include "Menu/choice.h"
typedef struct ObjMenuUpdatePakActionMenu ObjMenuUpdatePakActionMenu;
extern s32 SmpSlider_GetTransitionMode(s32);
/**
 * Partial view of the pak action menu whose transition cell sits at offset 0x44.
 * @behavior Lets the fade meter reach the cell that shows the menu transition.
 */
struct ObjMenuUpdatePakActionMenu {
    char pad[0x44];
    struct MenuWidget *transitionCell;
};
/**
 * The state of a choice menu with its slider, label flicker, transition cell and timer, and the next screen.
 * @behavior Tracks a choice menu while its labels flicker and it fades toward the next screen.
 */
typedef struct ChoiceMenuState {
    struct ObjMenuUpdatePakActionMenu *slider;
    s32 labelFlicker;
    struct MenuWidget *transitionCell;
    s32 transitionTimer;
    s32 nextScreen;
} ChoiceMenuState;

#endif
