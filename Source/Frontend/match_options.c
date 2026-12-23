#include "Common/menulistscreen.h"
#include "Frontend/archivedata.h"
#include "Frontend/join_randomizejoinrequestentries.h"
#include "Frontend/frontend_activatematchoptionaction.h"
#include "Scene/cache_allocateresourceat.h"
#include "Ui/Tsmos/Smp/smp_button.h"
#include "Smp/smp_button.h"
#include "N64eng/n64eng.h"
#include "MatchOptions/frontend_creatematchoptions.h"
#include "Common/level_goal.h"
#include "Frontend/menuimage.h"
#include "Widget/widget_findwidgetatpoint.h"
#include "Frontend/options_list_declarations.h"

/* unit FRONTEND_ACTIVATEMATCHOPTIONACTION.CPP */
/**
 * Copies the numeric widget values and the list selection of the match options screen into the game settings.
 * @behavior Saves what the player picked on the match options screen into the game settings.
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
 * Loads the stored game settings into the match option widgets, limiting the player count widget to the open slot cap and selecting the stored rule and current rank.
 * @behavior Shows the saved game settings in the match options widgets. The player count cannot exceed the number of open slots.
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
 * Clears the join request list when no entries are wanted, otherwise rebuilds it for the chosen count and rank when the count changed or a rebuild is forced.
 * @param force 1 rebuilds the list even when the count is unchanged.
 * @behavior Keeps the list of joining opponents in step with the chosen player count and rank. A forced call rebuilds it even when the count is unchanged.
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
 * Frees the match options screen and clears the pointer to it.
 * @return always zero.
 * @behavior Closes the match options screen and releases its memory.
 */
s32 Frontend_DestroyMatchOptions(void) {
    Cache_FreeMemory(g_matchOptionsScreen);
    g_matchOptionsScreen = 0;
    return 0;
}

/**
 * Event handler placeholder that ignores the event.
 * @return always zero.
 * @behavior Does nothing and reports the event as not handled.
 */
s32 Frontend_ReturnMatchOptionsEventZero(void) {
    return 0;
}

/**
 * On a type 3 event with value 2, sets the numeric widget the focused element belongs to back to zero, or to its default for the count widget.
 * @param element unused menu element.
 * @param eventId unused event identifier.
 * @param eventData event data whose high 16 bits give the event kind.
 * @param eventValue event value, only 2 acts.
 * @return always zero.
 * @behavior Resets the numeric option under focus to its zero or default value when the reset control is pressed.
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
 * Handles the focused match options element unless the screen image is busy: closes with -1, continues with 23 when entries exist, or seats the join requests and sends 25.
 * @return always zero.
 * @behavior Acts on the focused match options element. It either cancels, continues to the next screen or seats the joining opponents and starts the match. The call is ignored while the screen image is still busy.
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
 * Stores the option widgets, sends menu choice result -1 and returns to the previous screen unless the screen image is busy.
 * @return always zero.
 * @behavior Saves the options, reports a cancel result and returns to the previous screen. The call is ignored while the screen image is busy.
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
 * Rebuilds the join slots when the event value is zero.
 * @param first unused.
 * @param second unused.
 * @param third unused.
 * @param fourth event value, only 0 acts.
 * @return always zero.
 * @behavior Rebuilds the joining opponent list when the event carries a zero value.
 */
s32 Frontend_RefreshMatchSlotsOnZeroEvent(void *first, void *second, void *third, s32 fourth) {
    if (fourth == 0) {
        Frontend_SyncMatchJoinSlots(1);
        return 0;
    }
    return 0;
}

/**
 * Rebuilds the join slots when the event value is zero, through the alternate event binding.
 * @param first unused.
 * @param second unused.
 * @param third unused.
 * @param fourth event value, only 0 acts.
 * @return always zero.
 * @behavior Rebuilds the joining opponent list when the event carries a zero value. It is the entry used by the alternate event binding.
 */
s32 Frontend_RefreshMatchSlotsOnZeroEventAlt(void *first, void *second, void *third, s32 fourth) {
    if (fourth == 0) {
        Frontend_SyncMatchJoinSlots(1);
        return 0;
    }
    return 0;
}

/**
 * Calls the match options handler whose event code matches and whose actor kind equals the widget's resource or the 30000 wildcard.
 * @param object widget the event targets.
 * @param event event identifier to match.
 * @param eventData first event argument passed to the handler.
 * @param eventValue second event argument passed to the handler.
 * @param eventContext third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Routes a match options event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.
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
            if (g_matchOptionsEventCodes[index].value == event) {
                actor = object;
                actor_kind = actor->resource;
                table_kind = g_matchOptionsActorKinds[index].value;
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
 * Wraps the two loading hint buttons of the EU-X screen.
 * @return always zero.
 * @behavior Wraps the two loading hint buttons of the EU-X screen so they follow the menu layout.
 */
int Frontend_ClearEuxLoadingHints(void) { SmpButton_WrapButtonWidget(477); SmpButton_WrapButtonWidget(478); return 0; }
#endif

#if defined(VERSION_EU)
/* Marks two loading-screen hint slots (0x1D9 and 0x1DA) blank. */

/**
 * Wraps the two loading hint buttons of the European screen.
 * @return always zero.
 * @behavior Wraps the two loading hint buttons of the European screen so they follow the menu layout.
 */
s32 Frontend_ClearEuLoadingHints(void) {
    SmpButton_WrapButtonWidget(473);
    SmpButton_WrapButtonWidget(474);
    return 0;
}
#endif

#if defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Wraps the two loading hint buttons.
 * @return always zero.
 * @behavior Wraps the two loading hint buttons so they follow the menu layout.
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
 * Builds the match options screen: the numeric widgets for the rule values and player count, the select and rank lists, wrapped buttons, then loads and syncs the widgets.
 * @param root root widget of the match options menu.
 * @return always zero.
 * @behavior Builds the match options screen with its rule widgets, lists and buttons, filled from the saved game settings.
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
