#ifndef MENU_MENU_ADVANCEFADEMETER_H
#define MENU_MENU_ADVANCEFADEMETER_H
#include "Common/numberpadscreen.h"
#include "Common/struct_fade_meter_record.h"
#include "Menu/choice.h"
typedef struct ObjMenuUpdatePakActionMenu ObjMenuUpdatePakActionMenu;
extern s32 SmpSlider_GetTransitionMode(s32);
/**
 * A menu widget node as the fade meter reads it, up to its cell pointer.
 * @behavior The fade meter MUST reach the transition cell through this widget.
 */
struct ObjMenuUpdatePakActionMenu {
    char pad0[0x44];
    /** Cell that shows the menu transition. @behavior MUST NOT be null while the menu fades. */
    struct MenuWidget *transitionCell;
};
/**
 * The state of a choice menu with its slider, label flicker, transition cell and timer, and the next screen.
 * @behavior Tracks a choice menu while its labels flicker and it fades toward the next screen.
 */
typedef struct ChoiceMenuState {
    /** Parent fade widget. @behavior Its transition mode MUST drive the screen. */
    struct ObjMenuUpdatePakActionMenu *slider;
    /** Flicker widget of the labels. @behavior MUST be created with the screen. */
    s32 labelFlicker;
    /** Widget scrolled during the transition. @behavior MUST be valid while the menu fades. */
    struct MenuWidget *transitionCell;
    /** Frames until the next transition step. @behavior The update MUST count it down. */
    s32 transitionTimer;
    /** Screen to switch to, or -1. @behavior MUST be -1 until a choice is made. */
    s32 nextScreen;
} ChoiceMenuState;

#endif
