#ifndef MENU_MENU_ADVANCEFADEMETER_H
#define MENU_MENU_ADVANCEFADEMETER_H
#include "Common/numberpadscreen.h"
#include "Common/struct_fade_meter_record.h"
#include "Menu/choice.h"
extern s32 SmpSlider_GetTransitionMode(s32);
struct ObjMenuUpdatePakActionMenu {
    char pad[0x44];
    struct MenuWidget *transitionCell;
};
typedef struct ChoiceMenuState {
    struct ObjMenuUpdatePakActionMenu *slider;
    s32 labelFlicker;
    struct MenuWidget *transitionCell;
    s32 transitionTimer;
    s32 nextScreen;
} ChoiceMenuState;

#endif
