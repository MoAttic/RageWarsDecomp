#ifndef COMMON_MATCH_SETTINGS_H
#define COMMON_MATCH_SETTINGS_H
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/active.h"
#include "Common/runtime_declarations.h"
#include "Ui/Tsmos/Screens/pakinterfacescreen.h"


extern void ScenarioSetup_HideResultCatalogueWidgets(void);


extern void Frontend_AwardResultMilestones(void);

struct MenuFrontendUpdatePlayModeMenu;
struct StateFrontendUpdatePlayerCountScreen;
/**
 * State of the player count screen.
 *
 * @behavior Head of the player count screen state: the slide-out menu, its widgets and the countdown that leads to the next screen.
 */
struct StateFrontendUpdatePlayerCountScreen {
    struct MenuFrontendUpdatePlayModeMenu *menu; /* 0x00: slider menu of the screen */
    s32 button; /* 0x04: flicker widget of the screen */
    struct MenuWidget *list; /* 0x08: widget that scrolls out on exit */
    s32 delay; /* 0x0C: ticks left before scrolling */
    s32 target; /* 0x10: screen to switch to, -1 for none */
};

struct IntPair;


extern void Frontend_ContinueCupOrOpenResults(void);

struct MatchScoreScreen;
typedef struct MatchScoreScreen MatchScoreScreen;


struct ResourceBank;
typedef struct ResourceBank ResourceBank;

struct ResourceBank;
/**
 * Table of resource identifiers.
 *
 * @behavior Bank of twenty 16-bit resource identifiers.
 */
struct ResourceBank {
    u16 ids[20]; /* resource ids */
};


/**
 * State of the match score screen.
 *
 * @behavior Match score screen state with its transition values, embedded model preview, player rows and kill, score and ratio text.
 */
struct MatchScoreScreen {
    s32 transition[7]; /* menu image transition record */
    s32 active; /* non-zero while the screen runs */
    char modelPreview[0xC0]; /* model preview record that the preview draw receives */
    void * window; /* root widget of the screen */
    s32 buttonAddress; /* button widget flagged while the results prompt is resolved */
    s32 first; /* first result row shown */
    s32 count; /* number of result rows */
    union { s32 players[8]; void *data; }; /* ranked player indices, -1 for unused */
    s32 icons[8][2]; /* earned award ids of each player, -1 for none */
    char killText[4][25]; /* kill column of the visible rows */
    char scoreText[4][25]; /* score column */
    char ratioText[4][25]; /* ratio column */
    char valueText[4][25]; /* value column */
    char name[64]; /* heading text */
    s32 phase; /* results prompt phase */
    s32 mode; /* result layout chosen by the game type */
    s32 dirty; /* non-zero draws the model preview */
    s32 selection; /* model id to preview, -1 for none */
};




extern void Frontend_AwardResultAchievements(void);



extern void Frontend_OpenControllerModeResults(void);




extern void Frontend_HideResultBadgeGroup(s32 rootWidgetId);


extern s32 Frontend_GetMatchEndReason(void);



extern void Frontend_InitMatchResultsMenu(void);

/* Results-screen group identifiers from each native menu resource set. */
#if defined(VERSION_DE)
/**
 * Ids of the results screen widget groups.
 * @behavior Numbered for this version's menu resources; RESULTS_MENU_SHIFT is added to the other results widget ids.
 */
enum { RESULTS_RANK_GROUP = 612, RESULTS_SECONDARY_GROUP = 617, RESULTS_MENU_SHIFT=-4, RESULTS_RIGHT_ITEM=618 };
#elif defined(VERSION_EU_X)
/**
 * Ids of the results screen widget groups.
 * @behavior Numbered for this version's menu resources; RESULTS_MENU_SHIFT is added to the other results widget ids.
 */
enum { RESULTS_RANK_GROUP = 621, RESULTS_SECONDARY_GROUP = 626, RESULTS_MENU_SHIFT=5, RESULTS_RIGHT_ITEM=627 };
#else
/**
 * Ids of the results screen widget groups.
 * @behavior Numbered for this version's menu resources; RESULTS_MENU_SHIFT is added to the other results widget ids.
 */
enum { RESULTS_RANK_GROUP = 617, RESULTS_SECONDARY_GROUP = 622, RESULTS_MENU_SHIFT=0, RESULTS_RIGHT_ITEM=615 };
#endif
#endif
