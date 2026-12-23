#ifndef COMMON_MATCH_SETTINGS_H
#define COMMON_MATCH_SETTINGS_H
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/active.h"
#include "Common/runtime_declarations.h"
#include "Ui/Tsmos/Screens/pakinterfacescreen.h"


extern void ScenarioSetup_HideResultCatalogueWidgets(void);


extern void Frontend_AwardResultMilestones(void);

struct Shared_Rec3;
/**
 * @behavior Per-player record exposing an active flag at offset 0x91 and the player's rank byte.
 */
struct Shared_Rec3 {
    char pad0[0x91];
    u8 flag;
    u8 rank;
    char pad93[0x3];
};

struct MenuFrontendUpdatePlayModeMenu;
struct StateFrontendUpdatePlayerCountScreen;
/**
 * @behavior State of the player count screen, holding its parent menu, option list widget, input delay and target value.
 */
struct StateFrontendUpdatePlayerCountScreen {
    struct MenuFrontendUpdatePlayModeMenu *menu;
    char pad4[0x8 - 0x4];
    struct MenuWidget *list;
    s32 delay;
    s32 target;
};

struct IntPair;


extern void Frontend_ContinueCupOrOpenResults(void);

struct MatchScoreScreen;
typedef struct MatchScoreScreen MatchScoreScreen;
typedef struct MatchScoreScreen MatchScoreScreenView;


struct ResourceBank;
typedef struct ResourceBank ResourceBank;

struct ResourceBank;
/**
 * @behavior Bank of twenty 16-bit resource identifiers.
 */
struct ResourceBank {
    u16 ids[20];
};


/**
 * @behavior Match score screen state with its transition values, embedded model preview, player rows and kill, score and ratio text.
 */
struct MatchScoreScreen {
    s32 transition[7];
    s32 active;
    char modelPreview[0xC0]; /* Preview_DrawMenuModelItem receives this embedded record. */
    void * window;
    s32 buttonAddress;
    s32 first, count;
    union { s32 players[8]; void *data; };
    s32 icons[8][2];
    char killText[4][25], scoreText[4][25], ratioText[4][25], valueText[4][25];
    char name[64];
    s32 phase, mode, dirty, selection;
};




struct Shared_Rec3;
typedef struct Shared_Rec3 Shared_Rec3;

extern void Frontend_AwardResultAchievements(void);



extern void Frontend_OpenControllerModeResults(void);




extern void Frontend_HideResultBadgeGroup(s32 rootWidgetId);


extern s32 Frontend_GetMatchEndReason(void);



extern void Frontend_InitMatchResultsMenu(void);

/* Results-screen group identifiers from each native menu resource set. */
#if defined(VERSION_DE)
enum { RESULTS_RANK_GROUP = 612, RESULTS_SECONDARY_GROUP = 617, RESULTS_MENU_SHIFT=-4, RESULTS_RIGHT_ITEM=618 };
#elif defined(VERSION_EU_X)
enum { RESULTS_RANK_GROUP = 621, RESULTS_SECONDARY_GROUP = 626, RESULTS_MENU_SHIFT=5, RESULTS_RIGHT_ITEM=627 };
#else
enum { RESULTS_RANK_GROUP = 617, RESULTS_SECONDARY_GROUP = 622, RESULTS_MENU_SHIFT=0, RESULTS_RIGHT_ITEM=615 };
#endif
#endif
