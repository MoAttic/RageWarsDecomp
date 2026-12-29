#include "Menu/teammenu.h"
#include "Ui/ui_address_symbols.h"
#include "Achieve/achieve.h"
#include "Frontend/widget_findwidgetatpoint.h"
#include "Menu/menu.h"
#include "Menu/event.h"
#include "Data/Ovltbl/menu_openoptionskeypad_data.h"
#include "Menu/Extraoptions/menu_openoptionskeypad_data_symbols.h"
#include "Frontend/options_list_declarations.h"
#include "Menu/Extraoptions/menu_openruletogglescreen_symbols.h"
#include "Common/pakqueuestate.h"
#include "Scene/cache_allocateresourceat.h"
#include "Menu/menu_advancefademeter.h"
#include "Common/numberpadscreen.h"
#include "Menu/extraoptions.h"
#include "types.h"
#include "Menu/scroll.h"
#include "Ui/Tsmos/Smp/smp_button.h"
#include "Frontend/node.h"
#include "Frontend/widget.h"
#include "Ui/Tsmos/Smp/smp_fade.h"

#if defined(VERSION_DE)
/**
 * Lock widget ids of the four extra option tiers for this language build.
 * @behavior Lock refresh MUST use these ids.
 */
enum { k_extraOptionHighTierLockId = 935, k_extraOptionTopTierLockId = 937, k_extraOptionLowTierLockId = 939, k_extraOptionLowestTierLockId = 942 };
#elif defined(VERSION_EU_X)
/**
 * Lock widget ids of the four extra option tiers for this language build.
 * @behavior Lock refresh MUST use these ids.
 */
enum { k_extraOptionHighTierLockId = 950, k_extraOptionTopTierLockId = 952, k_extraOptionLowTierLockId = 947, k_extraOptionLowestTierLockId = 944 };
#else
/**
 * Lock widget ids of the four extra option tiers for this language build.
 * @behavior Lock refresh MUST use these ids.
 */
enum { k_extraOptionHighTierLockId = 941, k_extraOptionTopTierLockId = 943, k_extraOptionLowTierLockId = 945, k_extraOptionLowestTierLockId = 948 };
#endif

#if defined(VERSION_DE)
/**
 * Widget ids of the number pad for this language build.
 * @behavior Opening the pad MUST hide the first and label the digits from the second.
 */
enum { k_keypadHiddenWidget = 933, k_keypadDigitWidgetBase = 946 };
#elif defined(VERSION_EU_X)
/**
 * Widget ids of the number pad for this language build.
 * @behavior Opening the pad MUST hide the first and label the digits from the second.
 */
enum { k_keypadHiddenWidget = 943, k_keypadDigitWidgetBase = 956 };
#else
/**
 * Widget ids of the number pad for this language build.
 * @behavior Opening the pad MUST hide the first and label the digits from the second.
 */
enum { k_keypadHiddenWidget = 939, k_keypadDigitWidgetBase = 952 };
#endif

/** Game flag bits driven by the four extra option buttons, in button order. */
#define EXTRA_OPTION_FLAG_BUTTON_0 0x08000000
#define EXTRA_OPTION_FLAG_BUTTON_1 0x10000000
#define EXTRA_OPTION_FLAG_BUTTON_2 0x8
#define EXTRA_OPTION_FLAG_BUTTON_3 0x20000000

/** Earned achievement totals that unlock each extra option tier. */
#define EXTRA_OPTION_LOWEST_TIER_MIN_EARNED 6
#define EXTRA_OPTION_LOW_TIER_MIN_EARNED 10
#define EXTRA_OPTION_HIGH_TIER_MIN_EARNED 12
#define EXTRA_OPTION_TOP_TIER_MIN_EARNED 14

/** Earned total reported when the frontend's extra-limit flag unlocks everything. */
#define EXTRA_OPTION_ALL_UNLOCKED_EARNED 40

/**
 * Commits the four extra option toggle buttons of the open extra options screen to the game settings.
 * @behavior For buttons 0 to 3 in order, clears the matching bit of g_gameSettings.flags when the button's list
 * selection is 0 and sets it otherwise. The bits are 0x08000000, 0x10000000, 0x8 and 0x20000000.
 * @note g_extraOptionsScreen MUST be allocated and its four buttons created.
 */
void Menu_ApplyExtraOptionFlags(void) {
    if (SmpButton_GetListSelection(g_extraOptionsScreen->buttons[0]) == 0) {
        g_gameSettings.flags &= ~EXTRA_OPTION_FLAG_BUTTON_0;
    } else {
        g_gameSettings.flags |= EXTRA_OPTION_FLAG_BUTTON_0;
    }
    if (SmpButton_GetListSelection(g_extraOptionsScreen->buttons[1]) == 0) {
        g_gameSettings.flags &= ~EXTRA_OPTION_FLAG_BUTTON_1;
    } else {
        g_gameSettings.flags |= EXTRA_OPTION_FLAG_BUTTON_1;
    }
    if (SmpButton_GetListSelection(g_extraOptionsScreen->buttons[2]) == 0) {
        g_gameSettings.flags &= ~EXTRA_OPTION_FLAG_BUTTON_2;
    } else {
        g_gameSettings.flags |= EXTRA_OPTION_FLAG_BUTTON_2;
    }
    if (SmpButton_GetListSelection(g_extraOptionsScreen->buttons[3]) == 0) {
        g_gameSettings.flags &= ~EXTRA_OPTION_FLAG_BUTTON_3;
    } else {
        g_gameSettings.flags |= EXTRA_OPTION_FLAG_BUTTON_3;
    }
}

/**
 * Locks or unlocks the four extra option buttons according to the achievements earned across the profiles in use.
 * @behavior Sums Achieve_CountEarnedAchievements over every profile 0 to 3 whose g_profileSlotIndices entry is not
 * negative, or uses 40 when the screen's full field is 1. Sets widget flag 0x100 on the four option widgets, then
 * clears it for buttons 0, 1, 2 and 3 when the total is at least 6, 10, 12 and 14 respectively.
 * @note g_extraOptionsScreen MUST be allocated and its window MUST contain the four option widgets.
 */
void Menu_RefreshExtraOptionLocks(void) {
    s32 total;
    s32 i;

    total = 0;
    for (i = 0; i < 4; i++) {
        if (g_profileSlotIndices[i][0] >= 0) {
            total += Achieve_CountEarnedAchievements(i);
        }
    }
    if (g_extraOptionsScreen->full == 1) {
        total = EXTRA_OPTION_ALL_UNLOCKED_EARNED;
    }
    Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_extraOptionLowestTierLockId), 1);
    Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_extraOptionLowTierLockId), 1);
    Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_extraOptionHighTierLockId), 1);
    Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_extraOptionTopTierLockId), 1);
    if (total >= EXTRA_OPTION_LOW_TIER_MIN_EARNED) {
        Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_extraOptionLowTierLockId), 0);
    }
    if (total >= EXTRA_OPTION_LOWEST_TIER_MIN_EARNED) {
        Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_extraOptionLowestTierLockId), 0);
    }
    if (total >= EXTRA_OPTION_HIGH_TIER_MIN_EARNED) {
        Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_extraOptionHighTierLockId), 0);
    }
    if (total >= EXTRA_OPTION_TOP_TIER_MIN_EARNED) {
        Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_extraOptionTopTierLockId), 0);
    }
}

/**
 * Starts the scrolling credits of the extra options screen (named a keypad in this code) from the beginning.
 * @behavior Shows the screen's scroller widget and hides the option panel widget. Sets the scroll countdown to 1,
 * the leading row count to 8, the credits line index to 0 and the panel-open flag to 0. Sets alpha 150 and a null
 * text on the ten row widgets, then fills the first rows with Menu_AdvanceTextRows.
 * @note The row widgets are resource ids 952 to 961 (946 to 955 on DE, 956 to 965 on EU-X).
 */
void Menu_OpenOptionsKeypad(void) {
    MenuWidget *item;
    s32 key;

    Widget_SetWidgetFlag08(g_extraOptionsScreen->keypadWidget, 1);
    Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_keypadHiddenWidget), 0);
    g_extraOptionsScreen->mode = 1;
    g_extraOptionsScreen->length = 8;
    g_extraOptionsScreen->value = 0;
    g_extraOptionsScreen->cursor = 0;
    for (key = 0; key < 10; key++) {
        switch (key) {
        case 1:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_keypadDigitWidgetBase + 1);
            break;
        case 2:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_keypadDigitWidgetBase + 2);
            break;
        case 3:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_keypadDigitWidgetBase + 3);
            break;
        case 4:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_keypadDigitWidgetBase + 4);
            break;
        case 5:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_keypadDigitWidgetBase + 5);
            break;
        case 6:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_keypadDigitWidgetBase + 6);
            break;
        case 7:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_keypadDigitWidgetBase + 7);
            break;
        case 8:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_keypadDigitWidgetBase + 8);
            break;
        case 9:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_keypadDigitWidgetBase + 9);
            break;
        case 0:
        default:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, k_keypadDigitWidgetBase);
            break;
        }
        item->alpha = 150;
        item->word38 = 0;
    }
    Menu_AdvanceTextRows();
}

#if defined(VERSION_EU) || defined(VERSION_EU_X)
#define CREDITS_LINES g_creditsLocalizedLines[g_languageIndex]
#else
#define CREDITS_LINES g_creditsLocalizedLines[0]
#endif
#if defined(VERSION_DE)
#define ID_ROW0 946
#define ID_CLOSE 933
#elif defined(VERSION_EU_X)
#define ID_ROW0 956
#define ID_CLOSE 943
#else
#define ID_ROW0 952
#define ID_CLOSE 939
#endif
/**
 * Feeds the next credits lines into the ten row widgets of the scroller and ends the credits once the line table
 * runs out.
 * @behavior Starting at the row given by the screen's length field, assigns successive credits lines (from the
 * current line index, stopping at the null terminator, after which rows get null) to the remaining rows up to row
 * 9. If the line at the current index is not null and length is 0, advances the index by one. If it is null, hides
 * the scroller, shows the option panel widget and sets the panel-open flag to 1. Finally decrements length when it
 * is positive.
 * @invariant length MUST be between 0 and 9.
 * @note The line table is g_creditsLocalizedLines[g_languageIndex] on EU and EU-X and entry 0 of it elsewhere.
 */
void Menu_AdvanceTextRows(void) {
    MenuWidget *item;
    char *text;
    s32 line;
    s32 index;

    line = g_extraOptionsScreen->length;
    index = g_extraOptionsScreen->value;
    do {
        text = CREDITS_LINES[index];

        if (text != 0) {
            index++;
        }
        item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, ID_ROW0);
        switch (line) {
        case 0:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, ID_ROW0);
            break;
        case 1:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, ID_ROW0 + 1);
            break;
        case 2:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, ID_ROW0 + 2);
            break;
        case 3:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, ID_ROW0 + 3);
            break;
        case 4:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, ID_ROW0 + 4);
            break;
        case 5:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, ID_ROW0 + 5);
            break;
        case 6:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, ID_ROW0 + 6);
            break;
        case 7:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, ID_ROW0 + 7);
            break;
        case 8:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, ID_ROW0 + 8);
            break;
        case 9:
            item = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, ID_ROW0 + 9);
            break;
        }
        item->text = text;
        line++;
    } while (line < 10);
        if (CREDITS_LINES[g_extraOptionsScreen->value] != 0)

    {
        if (g_extraOptionsScreen->length == 0) {
            g_extraOptionsScreen->value++;
        }
    } else {
        Widget_SetWidgetFlag08(g_extraOptionsScreen->keypadWidget, 0);
        Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_extraOptionsScreen->window, ID_CLOSE), 1);
        g_extraOptionsScreen->cursor = 1;
    }
    if (g_extraOptionsScreen->length > 0) {
        g_extraOptionsScreen->length--;
    }
}
#undef CREDITS_LINES
#undef ID_ROW0
#undef ID_CLOSE

#if defined(VERSION_EU)
/**
 * Zero initialised storage of the extra options screen pointer.
 * @behavior The pointer MUST start null.
 */
struct {
    /** The extra options screen. @behavior MUST start null. */
    void * g_extraOptionsScreen;
} k_MenuOpenoptionskeypadZeroWords __attribute__((aligned(4))) = {
    0
};
typedef char k_MenuOpenoptionskeypadZeroWordsSizeCheck[(sizeof(k_MenuOpenoptionskeypadZeroWords) == 4) ? 1 : -1];
#endif
#if defined(VERSION_EU_X)
/**
 * Zero initialised storage of the extra options screen pointer.
 * @behavior The pointer MUST start null.
 */
struct {
    /** The extra options screen. @behavior MUST start null. */
    void * g_extraOptionsScreen;
} k_MenuOpenoptionskeypadZeroWords __attribute__((aligned(4))) = {
    0
};
typedef char k_MenuOpenoptionskeypadZeroWordsSizeCheck[(sizeof(k_MenuOpenoptionskeypadZeroWords) == 4) ? 1 : -1];
#endif
#if defined(VERSION_US)
/**
 * Zero initialised storage of the extra options screen pointer.
 * @behavior The pointer MUST start null.
 */
struct {
    /** The extra options screen. @behavior MUST start null. */
    void * g_extraOptionsScreen;
} k_MenuOpenoptionskeypadZeroWords __attribute__((aligned(4))) = {
    0
};
typedef char k_MenuOpenoptionskeypadZeroWordsSizeCheck[(sizeof(k_MenuOpenoptionskeypadZeroWords) == 4) ? 1 : -1];
#endif
#if defined(VERSION_US_REV1)
/**
 * Zero initialised storage of the extra options screen pointer.
 * @behavior The pointer MUST start null.
 */
struct {
    /** The extra options screen. @behavior MUST start null. */
    void * g_extraOptionsScreen;
} k_MenuOpenoptionskeypadZeroWords __attribute__((aligned(4))) = {
    0
};
typedef char k_MenuOpenoptionskeypadZeroWordsSizeCheck[(sizeof(k_MenuOpenoptionskeypadZeroWords) == 4) ? 1 : -1];
#endif
#if !(defined(VERSION_US) || defined(VERSION_US_REV1))
#if defined(VERSION_EU)
/**
 * Event handler table of the extra options screen with the word retained after it.
 * @behavior Events are matched against the rows until the null handler.
 */
struct {
    /** Event rows of the screen. @behavior A null handler MUST end the list. */
    ResidentEventHandlerEntry handlers[6];
    /** Word retained after the table. @behavior MUST stay in place. */
    u32 retainedInstructionWord[1];
} g_menuOpenOptionsKeypadRecord __attribute__((aligned(4))) = {
    { { 3592, 28, (ResidentEventHandler)(void *)&addrLow_Menu_UpdateExtraOptionsMenu }, { 3590, 28, (ResidentEventHandler)(void *)&addrLow_Menu_OpenRuleToggleScreen }, { 3587, 28, (ResidentEventHandler)(void *)&addrLow_Menu_DestroyExtraOptionsMenu }, { 2, 28, (ResidentEventHandler)(void *)&addrLow_Menu_ConfirmExtraOptions }, { 1, 28, (ResidentEventHandler)(void *)&addrLow_Menu_HandleExtraOptionsChoice }, { 0, 0, (ResidentEventHandler)0 } },
    { 0x8C850320 }
};
#endif
#if defined(VERSION_EU_X)
/**
 * Event handler table of the extra options screen with the word retained after it.
 * @behavior Events are matched against the rows until the null handler.
 */
struct {
    /** Event rows of the screen. @behavior A null handler MUST end the list. */
    ResidentEventHandlerEntry handlers[6];
    /** Word retained after the table. @behavior MUST stay in place. */
    u32 zeroTail[1];
} g_menuOpenOptionsKeypadRecord __attribute__((aligned(4))) = {
    { { 3592, 28, (ResidentEventHandler)(void *)(g_Selection_DispatchCharacterSelectionEventAddress + 2956) }, { 3590, 28, (ResidentEventHandler)(void *)(g_Selection_DispatchCharacterSelectionEventAddress + 144) }, { 3587, 28, (ResidentEventHandler)(void *)(g_Selection_DispatchCharacterSelectionEventAddress + 2908) }, { 2, 28, (ResidentEventHandler)(void *)(g_Selection_DispatchCharacterSelectionEventAddress + 3264) }, { 1, 28, (ResidentEventHandler)(void *)(g_Selection_DispatchCharacterSelectionEventAddress + 3120) }, { 0, 0, (ResidentEventHandler)0 } },
    { 0x00000000 }
};
#endif
#endif
#if defined(VERSION_US) || defined(VERSION_US_REV1)
#if defined(VERSION_US)
ResidentEventHandlerEntry g_MenuOpenoptionskeypadEncodedWords[6] = {
    { 3592, 28, (ResidentEventHandler)(void *)&g_menu_UpdateExtraOptionsMenuEntry }, { 3590, 28, (ResidentEventHandler)(void *)&g_menu_OpenRuleToggleScreenEntry }, { 3587, 28, (ResidentEventHandler)(void *)&g_menu_DestroyExtraOptionsMenuEntry }, { 2, 28, (ResidentEventHandler)(void *)&g_menu_ConfirmExtraOptionsEntry }, { 1, 28, (ResidentEventHandler)(void *)&g_menu_HandleExtraOptionsChoiceEntry }, { 0, 0, (ResidentEventHandler)0 }
};
#endif
#if defined(VERSION_US_REV1)
ResidentEventHandlerEntry g_MenuOpenoptionskeypadEncodedWords[6] = {
    { 3592, 28, (ResidentEventHandler)(void *)&g_menu_UpdateExtraOptionsMenuEntry }, { 3590, 28, (ResidentEventHandler)(void *)&g_menu_OpenRuleToggleScreenEntry }, { 3587, 28, (ResidentEventHandler)(void *)&g_menu_DestroyExtraOptionsMenuEntry }, { 2, 28, (ResidentEventHandler)(void *)&g_menu_ConfirmExtraOptionsEntry }, { 1, 28, (ResidentEventHandler)(void *)&g_menu_HandleExtraOptionsChoiceEntry }, { 0, 0, (ResidentEventHandler)0 }
};
#endif
#endif
#if defined(VERSION_US)
/**
 * Retained US bytes that follow the extra options data.
 * @behavior No code of this unit reads them; they MUST stay in place.
 */
struct {
    /** Retained bytes. @behavior MUST stay in place. */
    u8 retainedEosTagWords[4];
} g_MenuOpenoptionskeypadTrailingWord __attribute__((aligned(4))) = {
    { 0x75, 0x04, 0x2E, 0x65 }
};
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Per-language label pointer tables, indexed by the settings language. */
#define SETTINGS_DECL Shared_Game *settings;
#define SETTINGS_INIT settings = &g_gameSettings;
#define SETTINGS_FLAGS (settings->flags)
#define LABEL0 g_optionsOffLabels[settings->language]
#define LABEL1 g_alternateSettingsControlLabels[settings->language]
#else
#define SETTINGS_DECL
#define SETTINGS_INIT
#define SETTINGS_FLAGS (g_gameSettings.flags)
#define LABEL0 g_toggleListClearLabel[0]
#define LABEL1 g_toggleListSetLabel[0]
#endif

/* The hub spells the allocator, the window item lookup and the list builder; these helpers stay. */
#if defined(VERSION_DE)
#define ID(n) ((n) - 6)
#define TITLE_HEIGHT 134
#elif defined(VERSION_EU_X)
/* EU-X numbers the same widgets in a different order. */
#define ID(n) ((n) == 936 ? 940 : (n) == 937 ? 941 : (n) == 938 ? 942 : (n) == 940 ? 954 : \
               (n) == 941 ? 950 : (n) == 942 ? 951 : (n) == 943 ? 952 : (n) == 944 ? 953 : \
               (n) == 945 ? 947 : (n) == 946 ? 948 : (n) == 948 ? 944 : (n) == 949 ? 945 : \
               (n) == 950 ? 946 : 955)
#define TITLE_HEIGHT 134
#else
#define ID(n) (n)
#define TITLE_HEIGHT 136
#endif
/**
 * Builds the extra options screen: its state, the four option toggles seeded from the game flags, and the lock
 * state.
 * @param window Root widget of the screen; it MUST contain the screen's widgets.
 * @return Always 0.
 * @behavior Allocates 60 bytes into g_extraOptionsScreen (not freed here), sets the height of one title widget, creates the
 * title fade widget, wraps two plain buttons, creates four two-entry list buttons selected from flag bits
 * 0x08000000, 0x10000000, 0x8 and 0x20000000 of g_gameSettings, creates a flicker widget, marks the option panel
 * open and calls Menu_RefreshExtraOptionLocks.
 * @note EU and EU-X take the two list labels from the settings language; other builds use entry 0.
 */
s32 Menu_OpenRuleToggleScreen(void *window) {
    struct OptionsOpenScreen *screen;
    void *button;
    SETTINGS_DECL

    screen = (struct OptionsOpenScreen *) Cache_AllocateMemory(60);
    g_extraOptionsScreen = screen;
    screen->window = window;
    screen->full = 0;
    ((MenuWidget *) Node_FindWidgetByResourceId(window, ID(936)))->height = TITLE_HEIGHT;
    g_extraOptionsScreen->title = SmpFade_CreateFadeWidget(ID(936), ID(937));
    SmpButton_WrapButtonWidget(ID(950));

    SETTINGS_INIT
    SmpButton_AppendListText(g_extraOptionsScreen->buttons[0] = SmpButton_CreateListWidget(ID(948), ID(949)), LABEL0);
    SmpButton_AppendListText(g_extraOptionsScreen->buttons[0], LABEL1);
    if (SETTINGS_FLAGS & 0x8000000) {
        SmpButton_SelectListEntry(g_extraOptionsScreen->buttons[0], 1);
    } else {
        SmpButton_SelectListEntry(g_extraOptionsScreen->buttons[0], 0);
    }

    SETTINGS_INIT
    SmpButton_AppendListText(g_extraOptionsScreen->buttons[1] = SmpButton_CreateListWidget(ID(945), ID(946)), LABEL0);
    SmpButton_AppendListText(g_extraOptionsScreen->buttons[1], LABEL1);
    if (SETTINGS_FLAGS & 0x10000000) {
        SmpButton_SelectListEntry(g_extraOptionsScreen->buttons[1], 1);
    } else {
        SmpButton_SelectListEntry(g_extraOptionsScreen->buttons[1], 0);
    }

    SETTINGS_INIT
    SmpButton_AppendListText(g_extraOptionsScreen->buttons[2] = SmpButton_CreateListWidget(ID(941), ID(942)), LABEL0);
    SmpButton_AppendListText(g_extraOptionsScreen->buttons[2], LABEL1);
    if (SETTINGS_FLAGS & 0x8) {
        SmpButton_SelectListEntry(g_extraOptionsScreen->buttons[2], 1);
    } else {
        SmpButton_SelectListEntry(g_extraOptionsScreen->buttons[2], 0);
    }

    SETTINGS_INIT
    SmpButton_AppendListText(g_extraOptionsScreen->buttons[3] = SmpButton_CreateListWidget(ID(943), ID(944)), LABEL0);
    SmpButton_AppendListText(g_extraOptionsScreen->buttons[3], LABEL1);
    if (SETTINGS_FLAGS & 0x20000000) {
        SmpButton_SelectListEntry(g_extraOptionsScreen->buttons[3], 1);
    } else {
        SmpButton_SelectListEntry(g_extraOptionsScreen->buttons[3], 0);
    }

    SmpButton_WrapButtonWidget(ID(940));
    g_extraOptionsScreen->keypadWidget = Node_FindWidgetByResourceId(window, ID(951));
    g_extraOptionsScreen->length = 0;
    g_extraOptionsScreen->mode = 0;
    g_extraOptionsScreen->open = 1;
    /* the hub publishes the list builder as returning the word naming the list; the member stores it */
    g_extraOptionsScreen->list = (void *) SmpFlicker_CreateFlickerWidget(ID(938), 110);
    Menu_RefreshExtraOptionLocks();
    return 0;
}
#undef SETTINGS_DECL
#undef SETTINGS_INIT
#undef SETTINGS_FLAGS
#undef LABEL0
#undef LABEL1
#undef ID
#undef TITLE_HEIGHT

/**
 * Leaves the credits scroller and returns to the option panel.
 * @behavior Hides the scroller widget, shows the option panel widget (939, DE 933, EU-X 943) and sets the
 * panel-open flag to 1.
 */
void Menu_ShowExtraOptionsPanel(void) {
    Widget_SetWidgetFlag08(g_extraOptionsScreen->keypadWidget, 0);
#if defined(VERSION_DE)
    Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_extraOptionsScreen->window, 933), 1);
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_extraOptionsScreen->window, 939), 1);
#elif defined(VERSION_EU_X)
    Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_extraOptionsScreen->window, 943), 1);
#endif
    g_extraOptionsScreen->open = 1;
}

/**
 * Scrolls the credits of the extra options screen by one step.
 * @behavior Decrements the scroll countdown; when it reaches 0 or less, moves the scroller widget up one unit and
 * resets the countdown to 1. Once the widget's y plus the height of the first row widget is negative, sets y to 2
 * and calls Menu_AdvanceTextRows.
 */
void Menu_ScrollOptionsKeypad(void) {
    s32 currentMode;
    MenuWidget *scrollingPad;
    MenuWidget *wrappedPad;
    MenuWidget *textRow;
    currentMode = g_extraOptionsScreen->mode - 1;
    g_extraOptionsScreen->mode = currentMode;
    if (currentMode <= 0) {
#if defined(VERSION_DE)
        textRow = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, 946);
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
        textRow = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, 952);
#elif defined(VERSION_EU_X)
        textRow = Node_FindWidgetByResourceId(g_extraOptionsScreen->window, 956);
#endif
        scrollingPad = g_extraOptionsScreen->keypadWidget;
        scrollingPad->y = (u16) (scrollingPad->y - 1);
        wrappedPad = g_extraOptionsScreen->keypadWidget;
        if (((s16) wrappedPad->y + textRow->height) < 0) {
            wrappedPad->y = 2U;
            Menu_AdvanceTextRows();
        }
        g_extraOptionsScreen->mode = 1;
    }
}

/**
 * Releases the extra options screen state.
 * @return Always 0.
 * @behavior Frees g_extraOptionsScreen and sets it to null.
 */
s32 Menu_DestroyExtraOptionsMenu(void) {
    Cache_FreeMemory(g_extraOptionsScreen);
    g_extraOptionsScreen = 0;
    return 0;
}

/**
 * Per-frame handler of the extra options screen: scrolls the credits, checks the unlock button combination and
 * leaves the screen after the fade.
 * @return Always 0.
 * @behavior In transition mode 3, scrolls the credits while the option panel is closed; otherwise, when
 * g_combinedControllerProfile.buttons equals exactly 0x433, sets the screen's full field to 1 (unlocking all
 * options) and refreshes the locks. In mode 4, marks the event handled and switches to screen 3. Other modes do
 * nothing.
 */
s32 Menu_UpdateExtraOptionsMenu(void) {
    switch (SmpSlider_GetTransitionMode(g_extraOptionsScreen->dialog)) {
    case 3:
        if (g_extraOptionsScreen->open == 0) {
            Menu_ScrollOptionsKeypad();
            return 0;
        }
        if (g_combinedControllerProfile.buttons != 0x433) {
            return 0;
        }
        g_extraOptionsScreen->confirmed = 1;
        Menu_RefreshExtraOptionLocks();
        return 0;
    case 4:
        MarkMenuEventHandled();
        SmXlate_SwitchScreen(3);
        return 0;
    }
    return 0;
}

#if defined(VERSION_EU_X)
/**
 * Confirm-button handler of the extra options screen on EU-X.
 * @return Always 0.
 * @behavior Marks the event handled. While the credits are showing, returns to the option panel. Otherwise, focused
 * element 954 starts the fade out (transition mode 2) and commits the option flags, element 946 starts the credits,
 * and other elements do nothing.
 */
s32 Menu_HandleEuxExtraOptionsChoice(void) {
    s32 message;
    MarkMenuEventHandled();
    if (g_extraOptionsScreen->open == 0) {
        Menu_ShowExtraOptionsPanel();
    } else {
        message = Menu_GetFocusedElementId();
        switch (message) {
        case 954:
            SmpSlider_SetTransitionMode(g_extraOptionsScreen->dialog, 2);
            Menu_ApplyExtraOptionFlags();
            break;
        case 946:
            Menu_OpenOptionsKeypad();
            break;
        }
    }
    return 0;
}
#endif
#if defined(VERSION_DE)
/**
 * Widget resource ids of the German extra options screen.
 * @behavior German handlers MUST look widgets up by these ids.
 */
enum { menuId3ac = 934, menuId3b6 = 944 };
/**
 * Confirm-button handler of the extra options screen on DE.
 * @return Always 0.
 * @behavior Does nothing, leaving the event unhandled, unless the transition mode is 3. Then marks the event
 * handled. While the credits are showing, returns to the option panel. Otherwise, focused element 934 starts the
 * fade out (transition mode 2) and commits the option flags, element 944 starts the credits, and other elements do
 * nothing.
 */
s32 Menu_HandleGermanExtraOptionsChoice(void) {
    if (SmpSlider_GetTransitionMode(g_extraOptionsScreen->dialog) != 3) {
        return 0;
    }
    MarkMenuEventHandled();
    if (g_extraOptionsScreen->open == 0) {
        Menu_ShowExtraOptionsPanel();
    } else {
        switch (Menu_GetFocusedElementId()) {
        case menuId3ac:
            SmpSlider_SetTransitionMode(g_extraOptionsScreen->dialog, 2);
            Menu_ApplyExtraOptionFlags();
            break;
        case menuId3b6:
            Menu_OpenOptionsKeypad();
            break;
        }
    }
    return 0;
}
#endif

#if !(defined(VERSION_DE) || defined(VERSION_EU_X))
/** Widget ids of the confirm button and the code entry button on the extra options panel. */
#define EXTRA_OPTIONS_CONFIRM_ITEM 940
#define EXTRA_OPTIONS_CODE_ENTRY_ITEM 950

/**
 * Confirm-button handler of the extra options screen on the US and EU builds.
 * @return Always 0.
 * @behavior Marks the event handled. While the credits are showing, returns to the option panel. Otherwise, focused
 * element 940 starts the fade out (transition mode 2) and commits the option flags, element 950 starts the credits,
 * and other elements do nothing.
 */
s32 Menu_HandleExtraOptionsChoice(void) {
    MarkMenuEventHandled();
    if (g_extraOptionsScreen->open == 0) {
        Menu_ShowExtraOptionsPanel();
    } else {
        switch (Menu_GetFocusedElementId()) {
        case EXTRA_OPTIONS_CONFIRM_ITEM:
            SmpSlider_SetTransitionMode(g_extraOptionsScreen->dialog, 2);
            Menu_ApplyExtraOptionFlags();
            break;
        case EXTRA_OPTIONS_CODE_ENTRY_ITEM:
            Menu_OpenOptionsKeypad();
            break;
        }
    }
    return 0;
}
#endif

#if !(defined(VERSION_DE))
/**
 * Back-button handler of the extra options screen: closes the credits, or saves the options and leaves.
 * @return Always 0.
 * @behavior Marks the event handled. When the panel-open flag (read through the open field) is 0, returns to the
 * option panel. Otherwise starts the fade out (transition mode 2) and commits the option flags.
 */
s32 Menu_ConfirmExtraOptions(void) {
    struct NumberPadScreen *state;

    MarkMenuEventHandled();
    state = g_extraOptionsScreen;
    if (state->open == 0) {
        Menu_ShowExtraOptionsPanel();
    } else {
        SmpSlider_SetTransitionMode(state->title, 2);
        Menu_ApplyExtraOptionFlags();
    }
    return 0;
}
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Routes a widget event to the extra options screen's handler table.
 * @param object Widget that received the event; its resource id is the actor kind matched against the table.
 * @param event Event code.
 * @param eventData First handler argument, passed through.
 * @param eventValue Second handler argument, passed through.
 * @param eventContext Third handler argument, passed through.
 * @return The first matching handler's result, or 0 when none matches or the table is empty.
 * @behavior Calls the first table row whose event code equals event and whose actor kind equals the widget's
 * resource id or the wildcard 30000, passing all five arguments.
 */
s32 Menu_DispatchExtraOptionsEvent(void *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext) {
    char *entry;
    s32 offset;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;

    if (g_extraOptionsEventCallbacks != 0) {
        wildcard = 30000;
        entry = (char *)&g_extraOptionsEventCallbacks;
        offset = 0;
        do {
            if (((s32 *) (((char *) (&g_extraOptionsEventCodes)) + offset))[0] == event) {
                actor_kind = ((struct MenuWidget *) ((char *) object))->resource;
                table_kind = ((s32 *) (((char *) (&g_extraOptionsActorKinds)) + offset))[0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*(WidgetEventHandler *)entry)(object, event, eventData, eventValue, eventContext);
                }
            }
            entry += sizeof(ResidentEventHandlerEntry);
            offset += 12;
        } while (*(WidgetEventHandler *)entry != 0);
    }
    return 0;
}
#endif
