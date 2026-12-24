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
 * A menu fade meter and the widget that draws it.
 * @behavior Each step MUST move the amount toward its end.
 */
typedef struct Meter {
    /** Current fill amount. @behavior MUST stay within the meter range. */
    s32 amount;
    /** Nonzero when the fade has finished. @behavior MUST be set at either end. */
    s32 done;
    /** Direction of the fade. @behavior MUST be nonzero while the amount falls. */
    s32 falling;
    /** Widget that draws the bar. @behavior SHOULD follow the amount. */
    struct ResourceSmpFlickerCreateFlickerWidget *bar;
} Meter;

extern float k_menuFadeOutConstants;

/**
 * The extra options screen with its option lists and number pad.
 * @behavior The screen MUST apply a code only once all digits are entered.
 */
struct NumberPadScreen {
    union {
        /** Screen identifier. @behavior MAY be read as the title word. */
        s32 dialog;
        /** Title fade widget. @behavior MUST be created when the screen opens. */
        void *title;
    }; /**< Title of the screen. @behavior MUST name one title. */
    /** Flicker list widget. @behavior MUST be created when the screen opens. */
    void *list;
    /** Screen window. @behavior Widgets MUST be looked up under it. */
    void *window;
    /** The four option list widgets. @behavior Each MUST mirror one setting flag. */
    void *buttons[4];
    /** Word no code uses. @behavior Readers MUST NOT depend on it. */
    void *unusedAfterButtons;
    /** Number pad widget. @behavior MUST be hidden while the options are shown. */
    struct MenuWidget *keypadWidget;
    /** Word no code uses. @behavior Readers MUST NOT depend on it. */
    s32 unusedAfterKeypadWidget;
    /** Number of digits to enter. @behavior MUST bound the entry. */
    s32 length;
    /** Entry mode. @behavior MUST be 1 while the number pad is open. */
    s32 mode;
    /** Number entered so far. @behavior MUST be cleared when the pad opens. */
    s32 value;
    union {
        /** Nonzero while the screen is opening. @behavior MUST be set when the screen is created. */
        s32 open;
        /** Digit position. @behavior MUST be cleared when the pad opens. */
        s32 cursor;
    }; /**< Screen phase or digit position. @behavior MUST follow the current mode. */
    union {
        /** Nonzero once the entry is accepted. @behavior MUST unlock the matching options. */
        s32 confirmed;
        /** Nonzero when every option is unlocked. @behavior MUST skip the achievement count. */
        s32 full;
    }; /**< Result of the entry. @behavior MUST be cleared when the screen opens. */
};

struct Triple;

#include "Menu/extraoptions.h"
#include "Menu/optionscene.h"
#endif
