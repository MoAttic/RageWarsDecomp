#ifndef MENU_OPTIONS_TYPES_H
#define MENU_OPTIONS_TYPES_H
#include "Frontend/frontend.h"
#include "types.h"
struct MenuWidget;
struct MenuListWidget;
typedef struct Shared_OptionsScreen Shared_OptionsScreen;

/**
 * State of the options screen.
 * @behavior Page, state and message fields MUST only change through the screen's update and event handlers.
 */
struct Shared_OptionsScreen {
    s32 imageResource; /* background menu image, same layout as MenuImageState */
    s32 imageColor[3]; /* background tint */
    s32 imageStep; /* transition step */
    s32 imageFrame; /* transition frame */
    s32 imageState; /* 1 while in transition, 2 when complete */
    union {
        s32 cursor; /* selected row */
        s32 shown; /* message visibility */
        s32 choice; /* pending menu choice, 0 for none */
    };
    struct MenuWidget *leftTab; /* sliding left tab */
    s32 leftStep; /* left tab movement per frame */
    struct MenuWidget *rightTab; /* sliding right tab */
    s32 rightStep; /* right tab movement per frame */
    union {
        s32 page; /* page state of the open and close animation */
        s32 messageMode; /* message being shown */
    };
    union {
        s32 pages; /* animation frames left */
        s32 messageNextMode; /* message shown next */
    };
    void *title; /* flickering title widget */
    struct MenuWidget *marker; /* selection marker */
    struct MenuWidget *header; /* page header */
    union {
        struct MenuWidget *footer; /* page footer */
        void *window; /* message window */
    };
    struct MenuWidget *pakIcon; /* controller pak icon */
    union {
        struct MenuWidget *rumbleIcon; /* rumble pak icon */
        void *second_window; /* second message window */
    };
    union {
        void *slider; /* active slider */
        void *gammaSlider; /* gamma slider */
    };
    union {
        struct MenuListWidget *firstList; /* first option list */
        void *bloodModeList; /* blood mode list */
    };
    union {
        struct MenuListWidget *secondList; /* second option list */
        void *resolutionList; /* resolution list */
    };
    s32 state; /* screen state */
    union {
        s32 selection; /* screen to switch to */
        s32 timer; /* delay before leaving */
        s32 mode; /* option mode */
    };
    union {
        s32 sound; /* music setting saved on entry */
        s32 arena; /* selected arena */
    };
    struct MenuWidget *prompt; /* button prompt */
};
#endif
