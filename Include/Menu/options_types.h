#ifndef MENU_OPTIONS_TYPES_H
#define MENU_OPTIONS_TYPES_H
#include "Frontend/frontend.h"
#include "types.h"
struct MenuWidget;
struct MenuListWidget;
typedef struct Shared_OptionsScreen Shared_OptionsScreen;
/**
 * The options screen with its cursor, tabs, page, title, header, footer, icons, sliders, lists, state and prompt.
 * @behavior Holds the whole state of the options screen and its message mode, which the options code reads and updates as the player moves through pages.
 */
struct Shared_OptionsScreen {
    s32 imageResource;
    s32 imageColor[3];
    s32 imageStep;
    s32 imageFrame;
    s32 imageState;
    union { s32 cursor; s32 shown; s32 choice; };
    struct MenuWidget *leftTab;
    s32 leftStep;
    struct MenuWidget *rightTab;
    s32 rightStep;
    union { s32 page; s32 messageMode; };
    union { s32 pages; s32 messageNextMode; };
    void *title;
    struct MenuWidget *marker;
    struct MenuWidget *header;
    union { struct MenuWidget *footer; void *window; };
    struct MenuWidget *pakIcon;
    union { struct MenuWidget *rumbleIcon; void *second_window; };
    union { void *slider; void *gammaSlider; };
    union { struct MenuListWidget *firstList; void *bloodModeList; };
    union { struct MenuListWidget *secondList; void *resolutionList; };
    s32 state;
    union { s32 selection; s32 timer; s32 mode; };
    union { s32 sound; s32 arena; };
    struct MenuWidget *prompt;
};
#endif
