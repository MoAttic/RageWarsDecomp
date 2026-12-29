#include "Common/menulistscreen.h"
#include "Frontend/archivedata.h"
#include "Frontend/join_randomizejoinrequestentries.h"
#include "Common/menu_options_and_results.h"
#include "options.h"
#include "Scene/cache_allocateresourceat.h"
#include "Ui/Tsmos/Smp/smp_button.h"
#include "types.h"
#include "Menu/scroll.h"
#include "N64eng/n64eng.h"
#include "Common/level_goal.h"
#include "Frontend/menuimage.h"
#include "Frontend/widget_findwidgetatpoint.h"
#include "Common/widget_tree.h"
#include "Frontend/options_list_declarations.h"
#include "Frontend/match_options.h"
#include "Frontend/join.h"
#include "Frontend/node.h"
#include "Frontend/random.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

/* unit FRONTEND_ACTIVATEMATCHOPTIONACTION.CPP */
/**
 * Saves the match options screen's choices into the game settings.
 * @behavior Copies the four rule widget values into `players`, `laps`, `trialOther` and `trialScore`, and the select list row into the first rule byte.
 */
void Frontend_StoreMatchOptionWidgets(void) {
    Shared_Game *options;
    s32 value;

    value = N64Eng_GetNumericWidgetValue(g_matchOptionsScreen->widget28);
    options = &g_gameSettings;
    options->laps = value;
    options->players = N64Eng_GetNumericWidgetValue(g_matchOptionsScreen->widget24);
    options->trialOther = N64Eng_GetNumericWidgetValue(g_matchOptionsScreen->widget2C);
    options->trialScore = N64Eng_GetNumericWidgetValue(g_matchOptionsScreen->widget30);
    options->multiplayerRuleBytes[0] = SmpButton_GetListSelection(g_matchOptionsScreen->selectWidget);
}

/**
 * Shows the saved game settings in the match options widgets.
 * @behavior Sets the four rule widgets and the select list from the game settings, the count widget from the used join requests capped at the open-slot cap (the default when zero), and the rank list from the join request rank.
 */
void Frontend_LoadMatchOptionWidgets(void) {
    Shared_Game *opts;
    s32 count;
    s32 cap;

    opts = &g_gameSettings;
    N64Eng_SetNumericWidgetValue(g_matchOptionsScreen->widget24, opts->players);
    N64Eng_SetNumericWidgetValue(g_matchOptionsScreen->widget28, opts->laps);
    N64Eng_SetNumericWidgetValue(g_matchOptionsScreen->widget2C, opts->trialOther);
    N64Eng_SetNumericWidgetValue(g_matchOptionsScreen->widget30, opts->trialScore);
    count = Join_CountUsedSlots();
    cap = g_matchOptionsScreen->countCap;
    if (cap < count) {
        count = cap;
    }
    if (count == 0) {
        count = g_matchOptionsScreen->countDefault;
    }
    N64Eng_SetNumericWidgetValue(g_matchOptionsScreen->widget34, count);
    SmpButton_SelectListEntry(g_matchOptionsScreen->selectWidget, opts->multiplayerRuleBytes[0]);
    SmpButton_SelectListEntry(g_matchOptionsScreen->cursorWidget, Join_GetJoinRequestRank());
}

/**
 * Keeps the join request list in step with the chosen count and rank.
 * @behavior Empties the list when the count widget is 0 or less. Otherwise empties and re-rolls it when the count differs from the used entries or a rebuild is forced.
 * @param force 1 re-rolls even when the count is unchanged; 0 re-rolls only on a count change.
 */
void Frontend_SyncMatchJoinSlots(s32 force) {
    s32 selection;
    s32 count;

    selection = SmpButton_GetListSelection(g_matchOptionsScreen->cursorWidget);
    count = N64Eng_GetNumericWidgetValue(g_matchOptionsScreen->widget34);
    if (count <= 0) {
        Join_ResetJoinRequestEntries();
        return;
    }
    if (count != Join_CountUsedSlots() || force == 1) {
        Join_ResetJoinRequestEntries();
        Join_RandomizeJoinRequestEntries(count, selection);
    }
}

/**
 * Releases the match options screen.
 * @behavior Frees the screen block and nulls the global pointer to it.
 * @return always 0.
 */
s32 Frontend_DestroyMatchOptions(void) {
    Cache_FreeMemory(g_matchOptionsScreen);
    g_matchOptionsScreen = 0;
    return 0;
}

/**
 * Ignores a match options event.
 * @behavior Does nothing; the event is not marked handled.
 * @return always 0.
 */
s32 Frontend_ReturnMatchOptionsEventZero(void) {
    return 0;
}

/**
 * Resets the focused numeric option when its reset input arrives.
 * @behavior On event kind 3 with value 2, marks the event handled and sets the focused rule widget to 0, or the count widget to its default. Other focused elements are left unchanged.
 * @param element unused.
 * @param eventId unused.
 * @param eventData event word; the high 16 bits are the event kind.
 * @param eventValue event value; only 2 acts.
 * @return always 0.
 */
s32 Frontend_ResetMatchOptionOnEvent(s32 element, s32 eventId, u32 eventData, s32 eventValue) {
    u32 kind;
    void *widget;
    s32 value;

    kind = eventData >> 16;
    if ((kind == 3) && (eventValue == 2)) {
        MarkMenuEventHandled();
        switch (Menu_GetFocusedElementId()) {
#if defined(VERSION_DE)
        case 863:
#elif defined(VERSION_EU_X)
        case 871:
#else
        case 867:
#endif
            widget = g_matchOptionsScreen->widget24;
            value = 0;
            N64Eng_SetNumericWidgetValue(widget, value);
            break;
#if defined(VERSION_DE)
        case 861:
#elif defined(VERSION_EU_X)
        case 869:
#else
        case 865:
#endif
            widget = g_matchOptionsScreen->widget28;
            value = 0;
            N64Eng_SetNumericWidgetValue(widget, value);
            break;
#if defined(VERSION_DE)
        case 859:
#elif defined(VERSION_EU_X)
        case 867:
#else
        case 863:
#endif
            widget = g_matchOptionsScreen->widget2C;
            value = 0;
            N64Eng_SetNumericWidgetValue(widget, value);
            break;
#if defined(VERSION_DE)
        case 865:
#elif defined(VERSION_EU_X)
        case 873:
#else
        case 869:
#endif
            widget = g_matchOptionsScreen->widget30;
            value = 0;
            N64Eng_SetNumericWidgetValue(widget, value);
            break;
#if defined(VERSION_DE)
        case 872:
#elif defined(VERSION_EU_X)
        case 880:
#else
        case 876:
#endif
            widget = g_matchOptionsScreen->widget34;
            value = g_matchOptionsScreen->countDefault;
            N64Eng_SetNumericWidgetValue(widget, value);
            break;
        }
    }
    return 0;
}

/**
 * Carries out the focused button of the match options screen.
 * @behavior Cancel saves and replies -1. Continue, with a count above 0, saves, syncs the join list and replies 23. Start saves, syncs, seats the join requests, replies 25 and deactivates controller handling. Each then returns to the previous screen.
 * @return always 0.
 * @note Nothing but marking the event handled happens while the menu image is animating.
 */
s32 Frontend_ActivateMatchOptionAction(void) {
    MarkMenuEventHandled();
    if (Frontend_GetMenuImageState(g_matchOptionsScreen) == 1) {
        return 0;
    }
    switch (Menu_GetFocusedElementId()) {
#if defined(VERSION_DE)
    case 871:
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    case 875:
#elif defined(VERSION_EU_X)
    case 879:
#endif
        Frontend_StoreMatchOptionWidgets();
        Random_SetMenuChoiceResult(-1);
        Menu_ReturnToPreviousScreen();
        break;
#if defined(VERSION_DE)
    case 869:
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    case 873:
#elif defined(VERSION_EU_X)
    case 877:
#endif
        if (N64Eng_GetNumericWidgetValue(g_matchOptionsScreen->widget34) > 0) {
            Frontend_StoreMatchOptionWidgets();
            Frontend_SyncMatchJoinSlots(0);
            Random_SetMenuChoiceResult(23);
            Menu_ReturnToPreviousScreen();
        }
        break;
#if defined(VERSION_DE)
    case 870:
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    case 874:
#elif defined(VERSION_EU_X)
    case 878:
#endif
        Frontend_StoreMatchOptionWidgets();
        Frontend_SyncMatchJoinSlots(0);
        Join_SeatJoinRequests();
        Random_SetMenuChoiceResult(25);
        Menu_ReturnToPreviousScreen();
        Tsmos_DeactivateControllerState();
        break;
    }
    return 0;
}

/**
 * Saves the match options and backs out of the screen.
 * @behavior Marks the event handled, then, unless the menu image is animating, saves the widgets, replies -1 and returns to the previous screen.
 * @return always 0.
 */
s32 Frontend_ExitMatchOptions(void) {
    MarkMenuEventHandled();
    if (Frontend_GetMenuImageState(g_matchOptionsScreen) == 1) {
        return 0;
    }
    Frontend_StoreMatchOptionWidgets();
    Random_SetMenuChoiceResult(-1);
    Menu_ReturnToPreviousScreen();
    return 0;
}

/**
 * Rebuilds the join request list after input on the rank list.
 * @behavior When the value is 0, forces the join requests to be re-rolled for the current count and rank. Otherwise does nothing.
 * @param first unused.
 * @param second unused.
 * @param third unused.
 * @param fourth event value; only 0 acts.
 * @return always 0.
 * @note Bound to event 7 of the rank list on US, EU and EU-X; DE does not bind it.
 */
s32 Frontend_RefreshMatchSlotsOnZeroEvent(void *first, void *second, void *third, s32 fourth) {
    if (fourth == 0) {
        Frontend_SyncMatchJoinSlots(1);
        return 0;
    }
    return 0;
}

/**
 * Rebuilds the join request list after input on the rank list.
 * @behavior When the value is 0, forces the join requests to be re-rolled for the current count and rank. Otherwise does nothing.
 * @param first unused.
 * @param second unused.
 * @param third unused.
 * @param fourth event value; only 0 acts.
 * @return always 0.
 * @note Bound to event 8 of the rank list.
 */
s32 Frontend_RefreshMatchSlotsOnZeroEventAlt(void *first, void *second, void *third, s32 fourth) {
    if (fourth == 0) {
        Frontend_SyncMatchJoinSlots(1);
        return 0;
    }
    return 0;
}

/**
 * Routes a match options event to its handler from the match options table.
 * @behavior Calls the first handler whose row matches the event and has the widget's resource id or the 30000 wildcard; the handler's side effects apply. A null handler ends the table.
 * @param object widget the event targets; MUST NOT be null when a row matches the event.
 * @param event event identifier to match.
 * @param eventData first event argument, passed through.
 * @param eventValue second event argument, passed through.
 * @param eventContext third event argument, passed through.
 * @return the handler's result, or 0 when no row matches or the table is empty.
 */
s32 Frontend_DispatchMatchOptionsEvent(void *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext) {
    MatchOptionsEventCallback *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    struct MenuWidget *actor;

    if (g_matchOptionsEventCallbacks != 0) {
        wildcard = 30000;
        entry = &g_matchOptionsEventCallbacks;
        index = 0;
        do {
            if (g_matchOptionsEventCodes[index][0] == event) {
                actor = object;
                actor_kind = actor->resource;
                table_kind = g_matchOptionsActorKinds[index][0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(object, event, eventData, eventValue, eventContext);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}

#if defined(VERSION_EU_X)

/**
 * Turns the two EU-X match menu choice widgets into buttons.
 * @behavior Wraps widgets 477 and 478 of the current menu screen in button widgets, allocating one for each.
 * @return always 0.
 */
int Frontend_ClearEuxLoadingHints(void) { SmpButton_WrapButtonWidget(477); SmpButton_WrapButtonWidget(478); return 0; }
#endif

#if defined(VERSION_EU)

/**
 * Turns the two European match menu choice widgets into buttons.
 * @behavior Wraps widgets 473 and 474 of the current menu screen in button widgets, allocating one for each.
 * @return always 0.
 */
s32 Frontend_ClearEuLoadingHints(void) {
    SmpButton_WrapButtonWidget(473);
    SmpButton_WrapButtonWidget(474);
    return 0;
}
#endif

#if defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Turns the two match menu choice widgets into buttons.
 * @behavior Wraps widgets 473 and 474 of the current menu screen in button widgets, allocating one for each.
 * @return always 0.
 */
s32 Frontend_ClearLoadingHints(void) {
    SmpButton_WrapButtonWidget(473);
    SmpButton_WrapButtonWidget(474);
    return 0;
}
#endif

/* unit FRONTEND_CREATEMATCHOPTIONS_DATA.CPP */
#if defined(VERSION_DE)
struct {
    void * g_matchOptionsScreen;
} g_FrontendCreatematchoptionsWords __attribute__((aligned(4))) = {
    0
};
typedef char g_FrontendCreatematchoptionsWordsSizeCheck[(sizeof(g_FrontendCreatematchoptionsWords) == 4) ? 1 : -1];
#endif
#if defined(VERSION_EU)
struct {
    void * g_matchOptionsScreen;
} g_FrontendCreatematchoptionsWords __attribute__((aligned(4))) = {
    0
};
typedef char g_FrontendCreatematchoptionsWordsSizeCheck[(sizeof(g_FrontendCreatematchoptionsWords) == 4) ? 1 : -1];
#endif
#if defined(VERSION_EU_X)
struct {
    void * g_matchOptionsScreen;
} g_FrontendCreatematchoptionsWords __attribute__((aligned(4))) = {
    0
};
typedef char g_FrontendCreatematchoptionsWordsSizeCheck[(sizeof(g_FrontendCreatematchoptionsWords) == 4) ? 1 : -1];
#endif
#if defined(VERSION_US)
struct {
    void * g_matchOptionsScreen;
} g_FrontendCreatematchoptionsWords __attribute__((aligned(4))) = {
    0
};
typedef char g_FrontendCreatematchoptionsWordsSizeCheck[(sizeof(g_FrontendCreatematchoptionsWords) == 4) ? 1 : -1];
#endif
#if defined(VERSION_US_REV1)
struct {
    void * g_matchOptionsScreen;
} g_FrontendCreatematchoptionsWords __attribute__((aligned(4))) = {
    0
};
typedef char g_FrontendCreatematchoptionsWordsSizeCheck[(sizeof(g_FrontendCreatematchoptionsWords) == 4) ? 1 : -1];
#endif
#if !(defined(VERSION_US) || defined(VERSION_US_REV1))
#if defined(VERSION_DE)
struct {
    ResidentEventHandlerEntry eventHandlers0[7];
    u8 retainedRecordWords[8];
} g_frontendCreateMatchOptionsRecord __attribute__((aligned(4))) = {
    { { 3590, 21, RESIDENT_HANDLER_ADDRESS(Frontend_CreateMatchOptions) }, { 3587, 21, RESIDENT_HANDLER_ADDRESS(Frontend_DestroyMatchOptions) }, { 3594, 21, RESIDENT_HANDLER_ADDRESS(Frontend_ReturnMatchOptionsEventZero) }, { 2, 21, RESIDENT_HANDLER_ADDRESS(Frontend_ExitMatchOptions) }, { 1, 21, RESIDENT_HANDLER_ADDRESS(Frontend_ActivateMatchOptionAction) }, { 10, 21, RESIDENT_HANDLER_ADDRESS(Frontend_ResetMatchOptionOnEvent) }, { 8, 874, RESIDENT_HANDLER_ADDRESS(Frontend_RefreshMatchSlotsOnZeroEventAlt) } },
    { 0x0, 0x0, 0x0, 0x7, 0x0, 0x0, 0x3, 0x6a }
};
typedef char g_frontendCreateMatchOptionsRecordSizeCheck[(sizeof(g_frontendCreateMatchOptionsRecord) == 92) ? 1 : -1];
#endif
#if defined(VERSION_EU)
ResidentEventHandlerEntry g_frontendCreateMatchOptionsRecord[9] = {
    { 3590, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_CreateMatchOptions }, { 3587, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_MatchOptionsEvent0E03ScenarioSetupEvent0E08Handler }, { 3594, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_ReturnMatchOptionsEventZero }, { 2, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_ExitMatchOptions }, { 1, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_ActivateMatchOptionAction }, { 10, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_ResetMatchOptionOnEvent }, { 8, 878, (ResidentEventHandler)(void *)&addrLow_Frontend_RefreshMatchSlotsOnZeroEventAlt }, { 7, 878, (ResidentEventHandler)(void *)&addrLow_Frontend_RefreshMatchSlotsOnZeroEvent },
    { 0, 0, (ResidentEventHandler)0 }
};
#endif
#if defined(VERSION_EU_X)
ResidentEventHandlerEntry g_frontendCreateMatchOptionsRecord[9] = {
    { 3590, 21, RESIDENT_HANDLER_ADDRESS(Frontend_CreateMatchOptions) }, { 3587, 21, RESIDENT_HANDLER_ADDRESS(Frontend_DestroyMatchOptions) }, { 3594, 21, RESIDENT_HANDLER_ADDRESS(Frontend_ReturnMatchOptionsEventZero) }, { 2, 21, RESIDENT_HANDLER_ADDRESS(Frontend_ExitMatchOptions) }, { 1, 21, RESIDENT_HANDLER_ADDRESS(Frontend_ActivateMatchOptionAction) }, { 10, 21, RESIDENT_HANDLER_ADDRESS(Frontend_ResetMatchOptionOnEvent) }, { 8, 882, RESIDENT_HANDLER_ADDRESS(Frontend_RefreshMatchSlotsOnZeroEventAlt) }, { 7, 882, RESIDENT_HANDLER_ADDRESS(Frontend_RefreshMatchSlotsOnZeroEvent) },
    { 0, 0, (ResidentEventHandler)0 }
};
#endif
#endif
#if defined(VERSION_US) || defined(VERSION_US_REV1)
#if defined(VERSION_US)
ResidentEventHandlerEntry g_FrontendCreatematchoptionsPointerWords[9] = {
    { 3590, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_CreateMatchOptions2 }, { 3587, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_DestroyMatchOptions }, { 3594, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_ReturnMatchOptionsEventZero2 }, { 2, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_ExitMatchOptions2 }, { 1, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_ActivateMatchOptionAction2 }, { 10, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_ResetMatchOptionOnEvent2 }, { 8, 878, (ResidentEventHandler)(void *)&addrLow_Frontend_RefreshMatchSlotsOnZeroEventAlt2 }, { 7, 878, (ResidentEventHandler)(void *)&addrLow_Frontend_RefreshMatchSlotsOnZeroEvent2 },
    { 0, 0, (ResidentEventHandler)0 }
};
#endif
#if defined(VERSION_US_REV1)
ResidentEventHandlerEntry g_FrontendCreatematchoptionsPointerWords[9] = {
    { 3590, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_CreateMatchOptions2 }, { 3587, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_DestroyMatchOptions }, { 3594, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_ReturnMatchOptionsEventZero2 }, { 2, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_ExitMatchOptions2 }, { 1, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_ActivateMatchOptionAction2 }, { 10, 21, (ResidentEventHandler)(void *)&addrLow_Frontend_ResetMatchOptionOnEvent2 }, { 8, 878, (ResidentEventHandler)(void *)&addrLow_Frontend_RefreshMatchSlotsOnZeroEventAlt2 }, { 7, 878, (ResidentEventHandler)(void *)&addrLow_Frontend_RefreshMatchSlotsOnZeroEvent2 },
    { 0, 0, (ResidentEventHandler)0 }
};
#endif
#endif

/* unit FRONTEND_CREATEMATCHOPTIONS.CPP */
#define MO_LABEL0 g_matchOptionsSelectFirstLabel
#define MO_LABEL1 g_matchOptionsSelectSecondLabel
#define MO_LABEL2 g_matchOptionsCursorFirstLabel
#define MO_LABEL3 g_matchOptionsCursorSecondLabel
#define MO_LABEL4 g_matchOptionsCursorNormalLabel[0]
#define MO_LABEL5 g_matchOptionsCursorFourthLabel
#define MO_LABEL6 g_matchOptionsCursorFifthLabel
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#define MO_TEXT(i) (g_matchOptionsListLabelsByLanguage[i][settings->language])
#else
#define MO_TEXT(i) (MO_LABEL##i)
#endif

#if defined(VERSION_DE)
enum { OPTIONS_TEXT = 859 };
#else
#if defined(VERSION_EU_X)
enum { OPTIONS_TEXT = 867 };
#else
enum { OPTIONS_TEXT = 863 };
#endif
#endif

/**
 * Builds the match options screen and fills it from the saved settings.
 * @behavior Allocates the screen block, sets flag 0x100 on the rule widgets chosen by the result mode kind, creates the numeric widgets, two lists and three buttons, then loads the settings and syncs the join list.
 * @param root root widget of the match options menu; MUST NOT be null.
 * @return always 0.
 * @note Rule widgets range 0 to 100 and wrap. The count widget ranges from its default (1 when the cap is 3, else 0) to the open-slot cap.
 */
s32 Frontend_CreateMatchOptions(void *root) {
    struct MatchOptionsScreen *screen;
    Shared_Game *settings;
    void *selectList;
    void *cursorList;

    screen = Cache_AllocateMemory(64);
    g_matchOptionsScreen = screen;
    Frontend_InitMenuImage(screen->transition, 103, 0, 0, 0);
    g_matchOptionsScreen->countCap = Join_CountOpenPlayerSlots();
    switch (g_currentResultMode.kind) {
    case 1:
        Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(root, OPTIONS_TEXT + 0), 1);
        Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(root, OPTIONS_TEXT + 4), 1);
        break;
    case 0:
        Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(root, OPTIONS_TEXT + 6), 1);
        Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(root, OPTIONS_TEXT + 4), 1);
        break;
    case 2:
    case 3:
        Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(root, OPTIONS_TEXT + 0), 1);
        Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(root, OPTIONS_TEXT + 6), 1);
        break;
    }
    g_matchOptionsScreen->widget24 = N64Eng_CreateNumericWidget(OPTIONS_TEXT + 4, OPTIONS_TEXT + 5, 0, 100, 1);
    g_matchOptionsScreen->widget28 = N64Eng_CreateNumericWidget(OPTIONS_TEXT + 2, OPTIONS_TEXT + 3, 0, 100, 1);
    g_matchOptionsScreen->widget2C = N64Eng_CreateNumericWidget(OPTIONS_TEXT + 0, OPTIONS_TEXT + 1, 0, 100, 1);
    g_matchOptionsScreen->widget30 = N64Eng_CreateNumericWidget(OPTIONS_TEXT + 6, OPTIONS_TEXT + 7, 0, 100, 1);
    g_matchOptionsScreen->countDefault = 0;
    if (g_matchOptionsScreen->countCap == 3) {
        g_matchOptionsScreen->countDefault = 1;
    }
    g_matchOptionsScreen->widget34 = N64Eng_CreateNumericWidget(OPTIONS_TEXT + 13, OPTIONS_TEXT + 14, g_matchOptionsScreen->countDefault,
                                            g_matchOptionsScreen->countCap, 1);
    selectList = SmpButton_CreateListWidget(OPTIONS_TEXT + 8, OPTIONS_TEXT + 9);
    {void **slot = &g_matchOptionsScreen->selectWidget; *slot = selectList;}
    settings = &g_gameSettings;
    SmpButton_AppendListText(selectList, MO_TEXT(0));
    SmpButton_AppendListText(g_matchOptionsScreen->selectWidget, MO_TEXT(1));
    cursorList = SmpButton_CreateListWidget(OPTIONS_TEXT + 15, OPTIONS_TEXT + 16);
    {void **slot = &g_matchOptionsScreen->cursorWidget; *slot = cursorList;}
    SmpButton_AppendListText(cursorList, MO_TEXT(2));
    SmpButton_AppendListText(g_matchOptionsScreen->cursorWidget, MO_TEXT(3));
    SmpButton_AppendListText(g_matchOptionsScreen->cursorWidget, MO_TEXT(4));
    SmpButton_AppendListText(g_matchOptionsScreen->cursorWidget, MO_TEXT(5));
    SmpButton_AppendListText(g_matchOptionsScreen->cursorWidget, MO_TEXT(6));
    SmpButton_WrapButtonWidget(OPTIONS_TEXT + 10);
    SmpButton_WrapButtonWidget(OPTIONS_TEXT + 11);
    SmpButton_WrapButtonWidget(OPTIONS_TEXT + 12);
    Frontend_LoadMatchOptionWidgets();
    Frontend_SyncMatchJoinSlots(0);
    Frontend_LoadMatchOptionWidgets();
    return 0;
}
