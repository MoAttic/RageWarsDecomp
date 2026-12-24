#ifndef COMMON_MENULISTSCREEN_H
#define COMMON_MENULISTSCREEN_H
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/resident_event_handler.h"
#include "Common/runtime_declarations.h"
struct FieldRow;
struct MenuFrontendUpdatePlayModeMenu;
struct StateMenuUpdateScrollingChoiceScreen;
/**
 * State of the scrolling choice screen, the record g_unlockGatedListScreen points at.
 * @behavior The screen update MUST scroll the list and leave for the target screen.
 */
struct StateMenuUpdateScrollingChoiceScreen {
    /** Parent fade widget. @behavior Screen transitions MUST be set on it. */
    struct MenuFrontendUpdatePlayModeMenu *menu;
    /** Flicker widget of the screen. @behavior MUST be created with the screen. */
    s32 flickerWidget;
    /** Scrolling list widget. @behavior The update MUST wrap it when it leaves the view. */
    struct MenuWidget *list;
    /** Frames until the next scroll step. @behavior The update MUST count it down. */
    s32 delay;
    /** Screen to switch to, or -1. @behavior MUST be -1 to go back. */
    s32 target;
    /** Nonzero once the screen has been shown. @behavior The update MUST record it. */
    s32 seen;
};

struct MenuMenuCreateTitleButtonScreen;
struct ResourceSmpFlickerCreateFlickerWidget;
/**
 * State of the title button screen.
 * @behavior The screen MUST keep its widgets and choice here.
 */
struct MenuMenuCreateTitleButtonScreen {
    /** Fade widget of the screen. @behavior Screen transitions MUST be set on it. */
    void *title;
    /** Flicker widget of the screen. @behavior MUST be created with the screen. */
    void *button;
    /** Flickering item. @behavior MUST hold its item count value. */
    struct ResourceSmpFlickerCreateFlickerWidget *item;
    /** Number of items. @behavior Selection MUST stay below it. */
    s32 count;
    /** Chosen item, or -1. @behavior MUST be -1 until a choice is made. */
    s32 selection;
};

struct MenuListScreen;
typedef struct MenuListScreen MenuListScreen;

struct Label;

struct MenuListScreen;
/**
 * State of the alternate player settings screen, the record g_alternatePlayerSettingsScreen points at.
 * @behavior Selecting and storing a player MUST go through its list and slider widgets.
 */
struct MenuListScreen {
    /** Horizontal and vertical sensitivity sliders. @behavior MUST hold the settings of the current player. */
    void *sliders[2];
    /** Look spring list. @behavior MUST hold the setting of the current player. */
    void *lookSpringList;
    /** Control type list. @behavior MUST hold the setting of the current player. */
    void *controlTypeList;
    /** Weapon selection list. @behavior MUST hold the setting of the current player. */
    void *weaponSelectList;
    /** Player being edited, 0 to 3. @behavior MUST stay within the four players. */
    s32 currentPlayer;
    /** Player number label widget. @behavior MUST belong to the screen root. */
    struct Label *numberLabel;
    /** Formatted player number. @behavior The label MUST NOT outlive it. */
    char numberText[0x34];
};

/**
 * State of the player settings screen, the record g_playerSettingsScreen points at.
 * @behavior The screen MUST keep its widgets, current player and pending screen change here.
 */
typedef struct StateMenuSelectPlayerSettingsEntry {
    /** Parent fade widget. @behavior Screen transitions MUST be set on it. */
    void *menu;
    /** Flicker widget of the screen. @behavior MUST be created with the screen. */
    void *flickerWidget;
    /** Horizontal sensitivity slider. @behavior MUST hold the setting of the current player. */
    void *horizontalSlider;
    /** Vertical sensitivity slider. @behavior MUST hold the setting of the current player. */
    void *verticalSlider;
    /** Look spring list. @behavior MUST hold the setting of the current player. */
    void *lookSpringList;
    /** Control type list. @behavior MUST hold the setting of the current player. */
    void *controlTypeList;
    /** Weapon selection list. @behavior MUST hold the setting of the current player. */
    void *weaponSelectList;
    char pad1C[0x20 - 0x1C];
    /** Screen to switch to, or -1. @behavior MUST be -1 to go back. */
    s32 nextScreen;
    /** Transition phase set when the screen opens. @behavior MUST start at 3. */
    s32 transitionState;
    /** Player being edited, 0 to 3. @behavior MUST stay within the four players. */
    s32 currentPlayer;
    /** Player number label widget. @behavior Its text MUST point at numberText. */
    struct Label *numberLabel;
    /** Formatted player number. @behavior The label MUST NOT outlive it. */
    char numberText[0x34];
} StateMenuSelectPlayerSettingsEntry;

extern s32 g_playerSettingsSlotNumberFormat;
extern s32 g_playerSettingsSlotNumberTranslations[];

extern void Random_SetMenuChoiceResult(s32);

extern struct ResidentEventHandlerEntry g_scrollingChoiceEventIds[];
extern struct FieldRow g_scrollingChoiceEventKinds[];
#endif
