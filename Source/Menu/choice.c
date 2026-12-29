#include "Frontend/archivedata.h"
#include "Menu/menu_advancefademeter.h"
#include "Scene/cache_allocateresourceat.h"
#include "Ui/smp_slider.h"
#include "Menu/Choice/menu_advancefademeter_symbols.h"
#include "Menu/choice.h"
#include "Smp/smp_slider.h"
#include "Frontend/node.h"
#include "Ui/Tsmos/Smp/smp_fade.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

#if defined(VERSION_DE)
#define ID_SCREEN 920
#define ID_SCREEN_B 921
#define ID_ROW0 927
#define ID_ROW1 926
#define ID_ROW2 929
#define ID_ROW3 925
#define ID_ROW4 924
#define ID_ROW5 928
#define ID_WINDOW 922
#define ID_LABEL 923
#elif defined(VERSION_EU_X)
#define ID_SCREEN 930
#define ID_SCREEN_B 931
#define ID_ROW0 939
#define ID_ROW1 935
#define ID_ROW2 938
#define ID_ROW3 936
#define ID_ROW4 937
#define ID_ROW5 934
#define ID_WINDOW 932
#define ID_LABEL 933
#else
#define ID_SCREEN 926
#define ID_SCREEN_B 927
#define ID_ROW0 933
#define ID_ROW1 932
#define ID_ROW2 935
#define ID_ROW3 931
#define ID_ROW4 930
#define ID_ROW5 934
#define ID_WINDOW 928
#define ID_LABEL 929
#endif

/**
 * Builds the Controller Pak action menu: its state, fade, six buttons, scrolling text and label flicker.
 * @param root Root widget of the screen; it MUST contain the menu's widgets.
 * @return Always 0.
 * @behavior Allocates 20 bytes into g_pakActionMenuState (not freed here), activates controller handling, creates
 * and enables the fade widget, wraps six row widgets as buttons, sets the scrolling widget to alpha 15, creates the
 * flicker widget and sets a 3 frame scroll delay.
 * @note nextScreen is not initialised here; the choice and cancel handlers set it before starting the fade out.
 */
s32 Menu_CreatePakActionMenu(s32 root) {
    s32 screen;
    MenuWidget *window;

    g_pakActionMenuState = (ChoiceMenuState *) Cache_AllocateMemory(20);
    Tsmos_ActivateControllerState();
    screen = SmpFade_CreateFadeWidget(ID_SCREEN, ID_SCREEN_B);
    g_pakActionMenuState->slider = (struct ObjMenuUpdatePakActionMenu *) screen;
    SmpSlider_EnableTransition(screen);
    SmpButton_WrapButtonWidget(ID_ROW0);
    SmpButton_WrapButtonWidget(ID_ROW1);
    SmpButton_WrapButtonWidget(ID_ROW2);
    SmpButton_WrapButtonWidget(ID_ROW3);
    SmpButton_WrapButtonWidget(ID_ROW4);
    SmpButton_WrapButtonWidget(ID_ROW5);
    window = Node_FindWidgetByResourceId(root, ID_WINDOW);
    g_pakActionMenuState->transitionCell = (struct MenuWidget *) window;
    window->alpha = 15;
    g_pakActionMenuState->labelFlicker = SmpFlicker_CreateFlickerWidget(ID_LABEL, 110);
    g_pakActionMenuState->transitionTimer = 3;
    return 0;
}

/**
 * Releases the Controller Pak action menu state.
 * @return Always 0.
 * @behavior Frees g_pakActionMenuState and sets it to null.
 */
s32 Menu_DestroyPakActionMenu(void) {
    Cache_FreeMemory(g_pakActionMenuState);
    g_pakActionMenuState = 0;
    return 0;
}

/**
 * Per-frame handler of the Pak action menu: suspends input while a selection message is up, scrolls the text and
 * leaves after the fade.
 * @return Always 0.
 * @behavior When g_selectionMessageStage is 2 or more, deactivates controller handling and does nothing else.
 * Otherwise activates it. In transition mode 3, every third call moves the text widget up one unit and wraps it to
 * the height of the fade widget's frame once it has left the top. In mode 4, marks the event handled and switches
 * to nextScreen, or screen 3 when it is -1.
 */
s32 Menu_UpdatePakActionMenu(void) {
    s32 transitionModeResult;
    s32 remainingFrames;
    s32 nextScreen;
    MenuWidget *choiceCell;
    MenuWidget *decrementedChoiceCell;

    if (g_selectionMessageStage >= 2) {
        Tsmos_DeactivateControllerState();
        return 0;
    }
    Tsmos_ActivateControllerState();
    transitionModeResult = SmpSlider_GetTransitionMode(g_pakActionMenuState->slider);
    switch (transitionModeResult) {
    case 3:
        remainingFrames = g_pakActionMenuState->transitionTimer - 1;
        g_pakActionMenuState->transitionTimer = remainingFrames;
        if (remainingFrames <= 0) {
            decrementedChoiceCell = g_pakActionMenuState->transitionCell;
            decrementedChoiceCell->y = (u16) (decrementedChoiceCell->y - 1);
            choiceCell = g_pakActionMenuState->transitionCell;
            if (((s16) choiceCell->y + choiceCell->height) < 0) {
                choiceCell->y = (u16) g_pakActionMenuState->slider->transitionCell->height;
            }
            g_pakActionMenuState->transitionTimer = transitionModeResult;
        }
        return 0;
    case 4:
        MarkMenuEventHandled();
        nextScreen = g_pakActionMenuState->nextScreen;
        if (nextScreen == -1) {
            nextScreen = 3;
        }
        SmXlate_SwitchScreen(nextScreen);
        return 0;
    default:
        return 0;
    }
}

/**
 * Screen phases the pak action menu requests from the pak interface screen.
 * @behavior A phase MUST be passed to PAKInterface_SetScreenPhase.
 */
enum PakScreenPhase {
    /** Default phase. @behavior MUST match the screen panel mode. */
    PAK_PHASE_DEFAULT = 0,
    /** Profile selection. @behavior MUST match the screen panel mode. */
    PAK_PHASE_PROFILE_SELECT = 1,
    /** Pak event. @behavior MUST match the screen panel mode. */
    PAK_PHASE_PAK_EVENT = 2,
    /** Timed reset. @behavior MUST match the screen panel mode. */
    PAK_PHASE_TIMED_RESET = 3,
    /** Pak dialog. @behavior MUST match the screen panel mode. */
    PAK_PHASE_PAK_DIALOG = 4
};

/**
 * Rows of the pak action menu in the order of their focused element ids.
 * @behavior Each build MUST list the rows in its own screen order.
 */
enum PakActionRow {
#if defined(VERSION_EU_X)
    /** Cancel row. @behavior MUST follow the focused element order. */
    PAK_ACTION_ROW_CANCEL,
    /** Default row. @behavior MUST follow the focused element order. */
    PAK_ACTION_ROW_DEFAULT,
    /** Timed reset row. @behavior MUST follow the focused element order. */
    PAK_ACTION_ROW_TIMED_RESET,
    /** Pak dialog row. @behavior MUST follow the focused element order. */
    PAK_ACTION_ROW_PAK_DIALOG,
    /** Pak event row. @behavior MUST follow the focused element order. */
    PAK_ACTION_ROW_PAK_EVENT,
    /** Profile select row. @behavior MUST follow the focused element order. */
    PAK_ACTION_ROW_PROFILE_SELECT,
#else
    /** Pak dialog row. @behavior MUST follow the focused element order. */
    PAK_ACTION_ROW_PAK_DIALOG,
    /** Timed reset row. @behavior MUST follow the focused element order. */
    PAK_ACTION_ROW_TIMED_RESET,
    /** Default row. @behavior MUST follow the focused element order. */
    PAK_ACTION_ROW_DEFAULT,
    /** Profile select row. @behavior MUST follow the focused element order. */
    PAK_ACTION_ROW_PROFILE_SELECT,
    /** Cancel row. @behavior MUST follow the focused element order. */
    PAK_ACTION_ROW_CANCEL,
    /** Pak event row. @behavior MUST follow the focused element order. */
    PAK_ACTION_ROW_PAK_EVENT,
#endif
    PAK_ACTION_ROW_COUNT
};

/**
 * Confirm-button handler of the Pak action menu: requests the Pak screen phase of the focused row and leaves.
 * @return Always 0.
 * @behavior Marks the event handled. For a focused element outside the six rows returns without more effect. The
 * cancel row sets nextScreen to -1; each other row passes its phase to PAKInterface_SetScreenPhase and sets
 * nextScreen to 19. Then starts the fade out (transition mode 2).
 * @note Row ids start at 930 (DE 924, EU-X 934); EU-X orders the rows differently.
 */
s32 Menu_ChoosePakActionOption(void) {
    s32 phase;
    u32 row;
    MarkMenuEventHandled();
#if defined(VERSION_DE)
    row = Menu_GetFocusedElementId() - 924;
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    row = Menu_GetFocusedElementId() - 930;
#elif defined(VERSION_EU_X)
    row = Menu_GetFocusedElementId() - 934;
#endif
    if (row >= PAK_ACTION_ROW_COUNT) {
        return 0;
    }
    switch (row) {
    case PAK_ACTION_ROW_PAK_DIALOG: goto choose_pak_dialog;
    case PAK_ACTION_ROW_TIMED_RESET: goto choose_timed_reset;
    case PAK_ACTION_ROW_DEFAULT: goto choose_default;
    case PAK_ACTION_ROW_PROFILE_SELECT: goto choose_profile_select;
    case PAK_ACTION_ROW_CANCEL: goto cancel;
    case PAK_ACTION_ROW_PAK_EVENT: goto choose_pak_event;
    }
choose_default:
    phase = PAK_PHASE_DEFAULT;
    goto choose;
choose_profile_select:
    phase = PAK_PHASE_PROFILE_SELECT;
    goto choose;
choose_timed_reset:
    phase = PAK_PHASE_TIMED_RESET;
    goto choose;
choose_pak_dialog:
    phase = PAK_PHASE_PAK_DIALOG;
    goto choose;
choose_pak_event:
    phase = PAK_PHASE_PAK_EVENT;
    goto choose;
choose:
    PAKInterface_SetScreenPhase(phase);
    g_pakActionMenuState->nextScreen = 19;
    goto close;
cancel:
    g_pakActionMenuState->nextScreen = -1;
close:
    SmpSlider_SetTransitionMode(g_pakActionMenuState->slider, 2);
    return 0;
}

/**
 * Back-button handler of the Pak action menu.
 * @return Always 0.
 * @behavior Marks the event handled, sets nextScreen to -1 (screen 3) and starts the fade out (transition mode 2).
 */
s32 Menu_CancelPakActionMenu(void) {
    ChoiceMenuState *state;

    MarkMenuEventHandled();
    state = g_pakActionMenuState;
    state->nextScreen = -1;
    SmpSlider_SetTransitionMode(state->slider, 2);
    return 0;
}

/**
 * Routes a widget event to the Pak action menu's handler table.
 * @param menuActor Widget that received the event; its resource id is the actor kind.
 * @param eventKind Event code.
 * @param eventDataOne First handler argument, passed through.
 * @param eventDataTwo Second handler argument, passed through.
 * @param eventDataThree Third handler argument, passed through.
 * @return The first matching handler's result, or 0 when none matches or the table is empty.
 * @behavior Calls the first table row whose event equals eventKind and whose actor kind equals the widget's
 * resource id or the wildcard 30000, passing all five arguments.
 */
s32 Menu_DispatchPakActionEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree) {
    char *entry;
    s32 offset;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;

    if (g_pakActionMenuEventHandlers != 0) {
        wildcard = 30000;
        entry = (char *)&g_pakActionMenuEventHandlers;
        offset = 0;
        do {
            if (((s32 *) (((char *) (&g_pakActionMenuEventKinds)) + offset))[0] == eventKind) {
                actor_kind = ((struct MenuWidget *) ((char *) menuActor))->resource;
                table_kind = ((s32 *) (((char *) (&g_pakActionMenuActorKinds)) + offset))[0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*(WidgetEventHandler *)entry)(menuActor, eventKind, eventDataOne, eventDataTwo, eventDataThree);
                }
            }
            entry += sizeof(ResidentEventHandlerEntry);
            offset += 12;
        } while (*(WidgetEventHandler *)entry != 0);
    }
    return 0;
}

/**
 * Reports whether a fade meter has reached its end.
 * @param record Meter to read; MUST NOT be null.
 * @return The meter's done field: 1 once finished, 0 while running.
 * @behavior Reads the meter without changing it.
 */
s32 Menu_GetFadeMeterDone(struct Meter *record) {
    return record->done;
}

/**
 * Changes a fade meter's direction and restarts it from the matching end.
 * @param timer Meter to change; MUST NOT be null.
 * @param mode 0 to fade the value up from 0, nonzero to fade it down from 1000.
 * @behavior Does nothing when mode equals the current falling field, even if the meter is done. Otherwise stores
 * mode, sets amount to 0 (mode 0) or 1000 and clears done. The bar widget is not touched.
 */
void Menu_SetFadeMeterDirection(struct Meter *timer, s32 mode) {
    if (timer->falling != mode) {
        timer->falling = mode;
        if (mode == 0) {
            timer->amount = 0;
        } else {
            timer->amount = 1000;
        }
        timer->done = 0;
    }
}

/**
 * Steps a fade meter and writes the matching 0 to 255 level to its bar widget.
 * @param meter Meter to advance; meter and its bar MUST NOT be null.
 * @param step Amount added when rising or subtracted when falling, on a 0 to 1000 scale; SHOULD be positive.
 * @return The meter's done field: 1 once finished, 0 otherwise.
 * @behavior Does nothing once done. While amount is short of its end, writes amount scaled by the fade constant to
 * the bar's value and then moves amount by step. On the first call that finds amount at or past the end, writes 255
 * (rising) or 0 (falling), sets done, activates controller handling and still moves amount.
 */
s32 Menu_AdvanceFadeMeter(struct Meter *meter, s32 step) {
    struct MenuWidget *bar;
    s32 level;
    f32 value;

    if (meter->done == 0) {
        if (meter->falling == 0) {
            if (meter->amount < 1000) {
                value = (f32)meter->amount * k_menuFadeInConstants;
                bar = meter->bar;
                if (!(value >= *(&k_menuFadeInConstants + 1))) {
                    level = (s32)value;
                } else {
                    level = (s32)(value - *(&k_menuFadeInConstants + 1)) | 0x80000000U;
                }
                bar->alpha = level;
            } else {
                meter->bar->alpha = 0xFF;
                meter->done = 1;
                Tsmos_ActivateControllerState();
            }
            meter->amount = meter->amount + step;
        } else {
            if (meter->amount > 0) {
                value = (f32)meter->amount * k_menuFadeOutConstants;
                bar = meter->bar;
                if (!(value >= *(&k_menuFadeOutConstants + 1))) {
                    level = (s32)value;
                } else {
                    level = (s32)(value - *(&k_menuFadeOutConstants + 1)) | 0x80000000U;
                }
                bar->alpha = level;
            } else {
                meter->bar->alpha = 0;
                meter->done = 1;
                Tsmos_ActivateControllerState();
            }
            meter->amount = meter->amount - step;
        }
    }
    return meter->done;
}

/**
 * Resets a fade meter, attaches its bar and suspends controller handling.
 * @param record Meter storage viewed as FadeMeterRecord; MUST NOT be null.
 * @param value Word stored at offset 0x0C, the slot the fade meter layout uses for its bar widget.
 * @behavior Zeroes the first three words (amount, done and direction in the meter layout), stores value, sets the
 * word at 0x10 to 1 and deactivates controller handling.
 */
void Menu_InitializeFadeMeter(struct FadeMeterRecord *record, s32 value) {
    record->resetState[1] = 0;
    record->resetState[0] = 0;
    record->resetState[2] = 0;
    record->value = value;
    record->initialized = 1;
    Tsmos_DeactivateControllerState();
}

#if defined(VERSION_US)
unsigned int k_MenuAdvancefademeterEncodedWords[2] = {
    0x000F000A, 0x00040000,
};
#endif

#if defined(VERSION_EU_X)
unsigned int k_menuAdvancefademeterFragment[2] = {
    0x0044333C, 0x0044333C,
};
#endif

#if defined(VERSION_EU)
unsigned int k_menuAdvancefademeterFragment[2] = {
    0x0800FFB6, 0x0800FFB7,
};
#endif

#if defined(VERSION_DE)
unsigned int k_menuAdvancefademeterFragment[2] = {
    0x3E828F5D, 0x4F000000,
};
#endif
#undef ID_SCREEN
#undef ID_SCREEN_B
#undef ID_ROW0
#undef ID_ROW1
#undef ID_ROW2
#undef ID_ROW3
#undef ID_ROW4
#undef ID_ROW5
#undef ID_WINDOW
#undef ID_LABEL
#undef PAK_ACTION_CANCEL

const unsigned int k_menuAdvancefademeterDataFloatConstantWords[4] = {
    0x3E828F5D, 0x4F000000, 0x3E828F5D, 0x4F000000,
};

#if defined(VERSION_US_REV1)
unsigned int g_choiceConstantWords[2] = {
    0x00442454, 0x00442454,
};
#endif
