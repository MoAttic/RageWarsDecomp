#include "Common/runtime_declarations.h"
#include "Engine/defs.h"
#include "Data/g_unlockgatedlistscreen.h"
#include "Frontend/widget_findwidgetatpoint.h"
#include "Scene/cache_allocateresourceat.h"
#include "Common/playerprofiles.h"
#include "Menu/menu_advancefademeter.h"
#include "Common/menuselectionmessage.h"
#include "Data/g_titlebuttonscreen.h"
#include "Menu/unlocklist.h"
#include "Frontend/node.h"
#include "Ui/Tsmos/Smp/smp_fade.h"
#if ((defined(VERSION_EU_X)))
#endif

#if defined(VERSION_US) || defined(VERSION_US_REV1) || defined(VERSION_EU_X) || defined(VERSION_EU) || defined(VERSION_DE)

/**
 * Converts a US resource id of the unlock gated list screen to the id used by the build.
 * @param id Resource id as numbered in the US builds.
 * @return id + 4 on EU-X, id - 2 on DE, id unchanged otherwise.
 * @behavior Pure calculation with no side effects.
 */
static inline s32 unlockRes_menuCreateunlockgatedlistscreen(s32 id) {
#if defined(VERSION_EU_X)
    return id + 4;
#elif defined(VERSION_DE)
    return id - 2;
#else
    return id;
#endif
}

/**
 * Builds the list screen whose character selection row stays locked until profile 0 has its first level bit.
 * @param window Root widget of the screen; it MUST contain the screen's widgets.
 * @return Always 0.
 * @behavior Allocates 24 bytes into g_unlockGatedListScreen (not freed here) and creates its fade and flicker
 * widgets. Sets widget flag 0x100 on row 314 when bit 0 of g_profileModePlayedLevels[0] is clear. Sets widget 312
 * to alpha 15 as the scrolling text, with a 3 frame scroll delay and no target screen (-1). Ids are the US ones;
 * EU-X adds 4 and DE subtracts 2.
 */
s32 Menu_CreateUnlockGatedListScreen(void *window) {
    void *obj;

    g_unlockGatedListScreen = (Shared_MenuWidgetState *)Cache_AllocateMemory(24);
    g_unlockGatedListScreen->list = (s32)SmpFade_CreateFadeWidget(unlockRes_menuCreateunlockgatedlistscreen(310), unlockRes_menuCreateunlockgatedlistscreen(311));
    g_unlockGatedListScreen->seen = 0;

    if (Defs_TestBit(g_profileModePlayedLevels[0], 0) == 0) {
        Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(window, unlockRes_menuCreateunlockgatedlistscreen(314)), 1);
    }

    g_unlockGatedListScreen->resourceWidget = SmpFlicker_CreateFlickerWidget(unlockRes_menuCreateunlockgatedlistscreen(313), 110);

    obj = Node_FindWidgetByResourceId(window, unlockRes_menuCreateunlockgatedlistscreen(312));
    g_unlockGatedListScreen->item = obj;
    ((MenuWidget *)obj)->alpha = 15;

    g_unlockGatedListScreen->scrollDelay = 3;
    g_unlockGatedListScreen->nextScreen = -1;
    return 0;
}
#endif

#if defined(VERSION_DE)
/**
 * Resource id of the highlight widget inside an option row.
 * @behavior Row highlighting MUST look this id up.
 */
enum {
    /** Highlight widget id of this build. @behavior MUST exist in every row. */
    MENU_RESOURCE = 313
};
#elif defined(VERSION_EU)
/**
 * Resource id of the highlight widget inside an option row.
 * @behavior Row highlighting MUST look this id up.
 */
enum {
    /** Highlight widget id of this build. @behavior MUST exist in every row. */
    MENU_RESOURCE = 315
};
#elif defined(VERSION_EU_X)
/**
 * Resource id of the highlight widget inside an option row.
 * @behavior Row highlighting MUST look this id up.
 */
enum {
    /** Highlight widget id of this build. @behavior MUST exist in every row. */
    MENU_RESOURCE = 319
};
#elif defined(VERSION_US_REV1) || defined(VERSION_US)
/**
 * Resource id of the highlight widget inside an option row.
 * @behavior Row highlighting MUST look this id up.
 */
enum {
    /** Highlight widget id of this build. @behavior MUST exist in every row. */
    MENU_RESOURCE = 315
};
#endif

/**
 * Releases the unlock gated list screen state.
 * @return Always 0.
 * @behavior Frees g_unlockGatedListScreen and sets it to null.
 */
s32 Menu_FreeScrollingChoiceScreen(void) {
    Cache_FreeMemory(g_unlockGatedListScreen);
    g_unlockGatedListScreen = 0;
    return 0;
}

/**
 * Turns the three choice rows of the list screen into buttons.
 * @return Always 0.
 * @behavior Wraps widgets 315, 314 and 316 (DE 313, 312 and 314; EU-X 319, 318 and 320) of the current screen as
 * button widgets, which allocates the wrappers.
 */
s32 Menu_WrapScrollingChoiceNodes(void) {
#if defined(VERSION_DE)
    SmpButton_WrapButtonWidget(313);
    SmpButton_WrapButtonWidget(312);
    SmpButton_WrapButtonWidget(314);
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    SmpButton_WrapButtonWidget(315);
    SmpButton_WrapButtonWidget(314);
    SmpButton_WrapButtonWidget(316);
#elif defined(VERSION_EU_X)
    SmpButton_WrapButtonWidget(319);
    SmpButton_WrapButtonWidget(318);
    SmpButton_WrapButtonWidget(320);
#endif
    return 0;
}

/**
 * Per-frame handler of the list screen: sets the initial focus, scrolls the text and switches screens after the
 * fade.
 * @return Always 0.
 * @behavior In transition mode 1, once per screen, focuses row 315 (DE 313, EU-X 319) if bit 0 of profile 0's first
 * level flags is clear. In mode 3, every third call moves the text widget up one unit and, when it has fully left
 * the top, sets its y to the height of the fade widget's frame. In mode 4, marks the event handled and switches to
 * the target screen, or screen 3 when the target is -1.
 */
s32 Menu_UpdateScrollingChoiceScreen(void) {
    s32 result;
    s32 target;

    switch (result = SmpSlider_GetTransitionMode(((struct StateMenuUpdateScrollingChoiceScreen *)g_unlockGatedListScreen)->menu)) {
    case 1:
        if (g_unlockGatedListScreen->seen != 0) {
            return 0;
        }
        g_unlockGatedListScreen->seen = result;
        if (Defs_TestBit(((Profile *)g_localPlayerProfiles)->levelFlags[0], 0) != 0) {
            return 0;
        }
        Menu_SetFocusedElement(MENU_RESOURCE);
        return 0;
    case 3:
        if (--((struct StateMenuUpdateScrollingChoiceScreen *)g_unlockGatedListScreen)->delay <= 0) {
            ((struct StateMenuUpdateScrollingChoiceScreen *)g_unlockGatedListScreen)->list->y--;
            if (((struct StateMenuUpdateScrollingChoiceScreen *)g_unlockGatedListScreen)->list->y + ((struct StateMenuUpdateScrollingChoiceScreen *)g_unlockGatedListScreen)->list->height < 0) {
                ((struct StateMenuUpdateScrollingChoiceScreen *)g_unlockGatedListScreen)->list->y = ((struct StateMenuUpdateScrollingChoiceScreen *)g_unlockGatedListScreen)->menu->list->height;
            }
            ((struct StateMenuUpdateScrollingChoiceScreen *)g_unlockGatedListScreen)->delay = result;
        }
        break;
    case 4:
        MarkMenuEventHandled();
        target = ((struct StateMenuUpdateScrollingChoiceScreen *)g_unlockGatedListScreen)->target;
        if (target == -1) {
            target = 3;
        }
        SmXlate_SwitchScreen(target);
        break;
    default:
        return 0;
    }
    return 0;
}

/**
 * Back-button handler of the list screen.
 * @return Always 0.
 * @behavior Marks the event handled, sets the target to -1 (screen 3) and starts the fade out (transition mode 2).
 */
s32 Menu_CancelScrollingChoiceScreen(void) {
    struct StateMenuUpdateScrollingChoiceScreen *state;

    MarkMenuEventHandled();
    state = g_unlockGatedListScreen;
    state->target = -1;
    SmpSlider_SetTransitionMode(state->menu, 2);
    return 0;
}

/**
 * Confirm-button handler of the list screen: picks the target screen from the focused row and leaves.
 * @return Always 0.
 * @behavior Marks the event handled. Row 314 points g_activeProfileCharacterSelections at profile 0's selections
 * and targets screen 10; row 315 targets screen 7, or 30 once bit 0 of g_profileModePlayedLevels[0] is set; row 316
 * sets -1. Any other element leaves the target unchanged. In every case starts the fade out (transition mode 2).
 * @note Row ids are the US and EU ones; DE subtracts 2 and EU-X adds 4.
 */
s32 Menu_HandleScrollingChoice(void) {
    s32 focusedElementIdResult;
    s32 unusedInteger1;
    MarkMenuEventHandled();
    focusedElementIdResult = Menu_GetFocusedElementId();
    switch (focusedElementIdResult) { /* irregular */
#if defined(VERSION_DE)
    case 312 + 2:
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    case 314 + 2:
#elif defined(VERSION_EU_X)
    case 318 + 2:
#endif
        ((struct StateMenuUpdateScrollingChoiceScreen *)g_unlockGatedListScreen)->target = -1;
        break;
#if defined(VERSION_DE)
    case 312 + 1:
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    case 314 + 1:
#elif defined(VERSION_EU_X)
    case 318 + 1:
#endif
        if (Defs_TestBit(g_profileModePlayedLevels[0], 0) == 0) {
            ((struct StateMenuUpdateScrollingChoiceScreen *)g_unlockGatedListScreen)->target = 7;
        } else {
            ((struct StateMenuUpdateScrollingChoiceScreen *)g_unlockGatedListScreen)->target = 30;
        }
        break;
#if defined(VERSION_DE)
    case 312:
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    case 314:
#elif defined(VERSION_EU_X)
    case 318:
#endif
        g_activeProfileCharacterSelections = g_profileCharacterSelections[0];
        ((struct StateMenuUpdateScrollingChoiceScreen *)g_unlockGatedListScreen)->target = 10;
        break;
    }
    SmpSlider_SetTransitionMode(((struct StateMenuUpdateScrollingChoiceScreen *)g_unlockGatedListScreen)->menu, 2);
    return 0;
}

#if defined(VERSION_DE)
/**
 * Routes a widget event to the list screen's handler table on DE.
 * @param eventObject Widget that received the event; its resource id is the actor kind.
 * @param eventId Event code.
 * @param eventPayload First handler argument, passed through.
 * @param eventValue Second handler argument, passed through.
 * @param eventExtra Third handler argument, passed through.
 * @return The first matching handler's result, or 0 when none matches or the table is empty.
 * @behavior Calls the first table row whose event equals eventId and whose actor kind equals the widget's resource
 * id or the wildcard 30000, passing all five arguments.
 */
s32 Menu_DispatchSettingsColumnEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra) {
    MenuChoiceEventHandler *entry;
    MenuWidget *actor;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    s32 actorKind;
    s32 tableKind;

    if (g_settingsColumnEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_settingsColumnEventHandlers;
        index = 0;
        do {
            if (g_settingsColumnEventIds[index][0] == eventId) {
                actor = eventObject;
                actor_kind = actor->resource;
                table_kind = g_settingsColumnEventKinds[index][0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(eventObject, eventId, eventPayload, eventValue, eventExtra);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}
#endif

#if !(defined(VERSION_DE) || defined(VERSION_EU_X))

/**
 * Routes a widget event to the list screen's handler table on the US and EU builds.
 * @param eventObject Widget that received the event; its resource id is the actor kind.
 * @param eventId Event code.
 * @param eventPayload First handler argument, passed through.
 * @param eventValue Second handler argument, passed through.
 * @param eventExtra Third handler argument, passed through.
 * @return The first matching handler's result, or 0 when none matches or the table is empty.
 * @behavior Calls the first table row whose event equals eventId and whose actor kind equals the widget's resource
 * id or the wildcard 30000, passing all five arguments.
 */
s32 Menu_DispatchScrollingChoiceEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra) {
    MenuChoiceEventHandler *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    MenuWidget *actor;

    if (g_scrollingChoiceEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_scrollingChoiceEventHandlers;
        index = 0;
        do {
            if (g_scrollingChoiceEventIds[index].event == eventId) {
                actor = eventObject;
                actor_kind = actor->resource;
                table_kind = g_scrollingChoiceEventKinds[index][0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(eventObject, eventId, eventPayload, eventValue, eventExtra);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}
#endif

#if defined(VERSION_EU_X)

/**
 * Routes a widget event to the list screen's handler table on EU-X.
 * @param pThis Widget that received the event; its resource id is the actor kind.
 * @param event Event code.
 * @param eventPayload First handler argument, passed through.
 * @param eventValue Second handler argument, passed through.
 * @param eventExtra Third handler argument, passed through.
 * @return The first matching handler's result, or 0 when no row matches.
 * @behavior Walks the table up to the null handler and calls the first row whose event equals event and whose actor
 * kind equals the widget's resource id or the wildcard 30000.
 */
s32 Menu_DispatchSettingsTableEvent(MenuWidget *pThis, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra) {
    s32 i;
    for (i = 0; g_scrollingChoiceEventIds[i].handler != 0; i++) {
        if (g_scrollingChoiceEventIds[i].event == event &&
            (g_scrollingChoiceEventIds[i].actorKind == pThis->resource || g_scrollingChoiceEventIds[i].actorKind == 30000)) {
            return g_scrollingChoiceEventIds[i].handler(pThis, event, eventPayload, eventValue, eventExtra);
        }
    }
    return 0;
}
#endif

/**
 * Builds the two-button title screen: its state, title fade, flicker and scrolling text.
 * @param list Root widget of the screen; it MUST contain the screen's widgets.
 * @return Always 0.
 * @behavior Allocates 20 bytes into g_titleButtonScreen (not freed here), creates the fade and flicker widgets,
 * sets the scrolling widget to alpha 15 with a 3 frame scroll delay and no next screen (-1).
 * @note Widget ids start at 972 (DE 966, EU-X 976).
 */
s32 Menu_CreateTitleButtonScreen(void *list) {
    struct MenuWidget *item;
    g_titleButtonScreen = Cache_AllocateMemory(20);
#if defined(VERSION_DE)
    ((struct MenuMenuCreateTitleButtonScreen *)g_titleButtonScreen)->title = SmpFade_CreateFadeWidget(966, 966 + 1);
    ((struct MenuMenuCreateTitleButtonScreen *)g_titleButtonScreen)->button = SmpFlicker_CreateFlickerWidget(966 + 3, 110);
    item = Node_FindWidgetByResourceId(list, 966 + 2);
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    ((struct MenuMenuCreateTitleButtonScreen *)g_titleButtonScreen)->title = SmpFade_CreateFadeWidget(972, 972 + 1);
    ((struct MenuMenuCreateTitleButtonScreen *)g_titleButtonScreen)->button = SmpFlicker_CreateFlickerWidget(972 + 3, 110);
    item = Node_FindWidgetByResourceId(list, 972 + 2);
#elif defined(VERSION_EU_X)
    ((struct MenuMenuCreateTitleButtonScreen *)g_titleButtonScreen)->title = SmpFade_CreateFadeWidget(976, 976 + 1);
    ((struct MenuMenuCreateTitleButtonScreen *)g_titleButtonScreen)->button = SmpFlicker_CreateFlickerWidget(976 + 3, 110);
    item = Node_FindWidgetByResourceId(list, 976 + 2);
#endif
    ((struct MenuMenuCreateTitleButtonScreen *)g_titleButtonScreen)->item = item;
    item->alpha = 15;
    ((struct MenuMenuCreateTitleButtonScreen *)g_titleButtonScreen)->count = 3;
    ((struct MenuMenuCreateTitleButtonScreen *)g_titleButtonScreen)->selection = -1;
    return 0;
}

/**
 * Releases the title button screen state.
 * @return Always 0.
 * @behavior Frees g_titleButtonScreen and sets it to null.
 */
s32 Menu_FreeTitleButtonScreen(void) {
    Cache_FreeMemory(g_titleButtonScreen);
    g_titleButtonScreen = 0;
    return 0;
}

#if !(defined(VERSION_DE) || defined(VERSION_EU_X))
/**
 * Turns the two choice rows of the title button screen into buttons.
 * @return Always 0.
 * @behavior Wraps widgets 976 and 977 of the current screen as button widgets, which allocates the wrappers.
 */
s32 Menu_WrapTitleButtonScreenNodes(void) {
    SmpButton_WrapButtonWidget(976);
    SmpButton_WrapButtonWidget(977);
    return 0;
}
#endif

#if defined(VERSION_DE)
/**
 * Turns the two choice rows of the title button screen into buttons on DE.
 * @return Always 0.
 * @behavior Wraps widgets 970 and 971 of the current screen as button widgets, which allocates the wrappers.
 */
s32 Menu_WrapSettingsNodePair(void) {
#if defined(VERSION_DE)
    SmpButton_WrapButtonWidget(970);
    SmpButton_WrapButtonWidget(971);
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    SmpButton_WrapButtonWidget(976);
    SmpButton_WrapButtonWidget(977);
#elif defined(VERSION_EU_X)
    SmpButton_WrapButtonWidget(980);
    SmpButton_WrapButtonWidget(981);
#endif
    return 0;
}
#endif
