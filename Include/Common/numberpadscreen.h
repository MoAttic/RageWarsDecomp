#ifndef COMMON_NUMBERPADSCREEN_H
#define COMMON_NUMBERPADSCREEN_H
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"


extern float k_menuFadeInConstants;







struct MenuWidget;
struct NumberPadScreen;

struct NumberPadScreen;
typedef struct NumberPadScreen NumberPadScreen;



struct ResourceSmpFlickerCreateFlickerWidget;
/**
 * @behavior Holds a menu meter with its amount, done and falling state and the flicker widget that draws the bar.
 */
typedef struct Meter {
    s32 amount;
    s32 done;
    s32 falling;
    struct ResourceSmpFlickerCreateFlickerWidget *bar;
} Meter;



extern float k_menuFadeOutConstants;


/**
 * @behavior Holds the number pad dialog with its window, list, four buttons, keypad widget, entry length, mode, value and cursor.
 */
struct NumberPadScreen {
    union { s32 dialog; void *title; };
    void *list;
    void *window;
    void *buttons[4];
    char pad1C[4];
    struct MenuWidget *keypadWidget;
    char pad24[4];
    s32 length;
    s32 mode;
    s32 value;
    union { s32 open; s32 cursor; };
    union { s32 confirmed; s32 full; };
};



struct Triple;

#include "Menu/extraoptions.h"
#include "Menu/optionscene.h"
#endif
