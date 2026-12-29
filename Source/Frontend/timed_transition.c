#include "Common/menulistscreen.h"
#include "Frontend/timed_transition.h"
#include "Frontend/random.h"

/* unit TIMED_TRANSITION.CPP */
#if defined(VERSION_EU_X)

/**
 * Menu setup handler of the EU-X build that makes widgets 990 and 991 selectable buttons.
 * @behavior Wraps both widgets of the current screen in button wrappers.
 * @return always 0.
 */
int Frontend_WrapNodePairExtended(void) { SmpButton_WrapButtonWidget(990); SmpButton_WrapButtonWidget(991); return 0; }
#endif

#if defined(VERSION_DE)
enum { MENU_TIMED_TRANSITION_SWITCH_SCREEN = 980, MENU_TIMED_TRANSITION_RETURN = 981 };
#elif defined(VERSION_EU_X)
enum { MENU_TIMED_TRANSITION_SWITCH_SCREEN = 990, MENU_TIMED_TRANSITION_RETURN = 991 };
#else
enum { MENU_TIMED_TRANSITION_SWITCH_SCREEN = 986, MENU_TIMED_TRANSITION_RETURN = 987 };
#endif

/**
 * Select handler of a two button prompt, where one button moves to another screen and the other cancels.
 * @behavior Marks the menu event handled. The first button switches to screen 20, 15, 10 or 3, chosen by the
 *     controller mode setting (0; 2; 3 or 4; any other). The second reports menu choice -1 and returns to the
 *     previous screen. The button ids differ by build.
 * @return always 0.
 */
s32 Frontend_UpdateTimedTransition(void) {
    s32 time;

    MarkMenuEventHandled();
    switch (Menu_GetFocusedElementId()) {
    case MENU_TIMED_TRANSITION_SWITCH_SCREEN:
        switch (g_gameSettings.controllerMode) {
        case 0:
            time = 20;
            break;
        case 2:
            time = 15;
            break;
        case 3:
        case 4:
            time = 10;
            break;
        case 1:
        default:
            time = 3;
            break;
        }
        SmXlate_SwitchScreen(time);
        return 0;
    case MENU_TIMED_TRANSITION_RETURN:
        Random_SetMenuChoiceResult(-1);
        Menu_ReturnToPreviousScreen();
        return 0;
    }
    return 0;
}

/**
 * Back handler of the two button prompt.
 * @behavior Marks the menu event handled, reports menu choice -1 and returns to the previous screen.
 * @return always 0.
 */
s32 Frontend_CancelNodePairMenu(void) {
    MarkMenuEventHandled();
    Random_SetMenuChoiceResult(-1);
    Menu_ReturnToPreviousScreen();
    return 0;
}

/* Calls the handler registered for eventId (tables g_nodePairMenuEventIds, g_nodePairMenuEventActorKinds, g_nodePairMenuEventHandlers). A row matches when its event equals eventId and its kind equals the actor's kind or is the any-kind wildcard 0x7530. Returns the handler's result, or zero when no row matches. */


/**
 * Forwards an event of the two button prompt to its handler.
 * @behavior Scans the handler table for the first row with this event whose kind is the target's id or the 30000
 *     wildcard, and calls it with all five arguments.
 * @param eventTarget widget the event targets.
 * @param eventId event code to match.
 * @param eventCode first event argument.
 * @param eventValue second event argument.
 * @param repeatCount third event argument.
 * @return the handler's result, or 0 when no row matches.
 */
s32 Frontend_DispatchNodePairMenuEvent(struct Tree *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount) {
    char *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;

    if (g_nodePairMenuEventHandlers != 0) {
        wildcard = 30000;
        entry = (char *)&g_nodePairMenuEventHandlers;
        index = 0;
        do {
            if (g_nodePairMenuEventIds[index][0] == eventId) {
                actor_kind = eventTarget->id;
                table_kind = g_nodePairMenuEventActorKinds[index][0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*(NodePairMenuEventHandler *)entry)(eventTarget, eventId, eventCode, eventValue, repeatCount);
                }
            }
            entry += sizeof(ResidentEventHandlerEntry);
            index++;
        } while (*(NodePairMenuEventHandler *)entry != 0);
    }
    return 0;
}

/* unit G_FRONTENDENCODEDWORDS.CPP */
#if defined(VERSION_US_REV1)
unsigned int g_FrontendEncodedWords[3] = {
    0x0000003E, 0x00000000, 0x00000008,
};
#endif
