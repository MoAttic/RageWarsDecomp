#ifndef COMMON_MENU_OPTIONS_AND_RESULTS_H
#define COMMON_MENU_OPTIONS_AND_RESULTS_H
#include "Frontend/frontend.h"
#include "types.h"
#include "Menu/options_types.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
#include "Results/frontend_activateresultsaction.h"

struct CompactOptionsCommitContext;
typedef struct CompactOptionsCommitContext CompactOptionsCommitContext;

struct OptionsCommitContext;
/**
 * Widgets and state of the options screen.
 * @behavior Committing MUST copy each widget selection into the game settings.
 */
struct OptionsCommitContext {
    /** Parent fade widget. @behavior MUST be created with the screen. */
    void *menu;
    /** Title widget. @behavior MUST be created with the screen. */
    void *title;
    /** Gamma slider. @behavior Its item MUST become the lighting gamma. */
    void * gammaSlider;
    /** Blood mode list. @behavior Its selection MUST become the blood mode. */
    void * bloodModeList;
    /** Two player screen list. @behavior Its selection MUST become the split preference. */
    void * twoPlayerScreenList;
    /** Resolution list. @behavior Its selection MUST become the resolution. */
    void * resolutionList;
    /** Words no code uses. @behavior Readers MUST NOT depend on them. */
    s32 unusedAfterResolutionList[2];
    /** Pending menu value. @behavior MUST be -1 when the screen opens. */
    s32 value;
    /** Screen state. @behavior MUST drive the screen transition. */
    s32 state;
};

struct MenuFrontendUpdatePlayModeMenu;

struct CompactOptionsCommitContext;
/**
 * Widgets of the compact options screen.
 * @behavior Committing MUST copy each widget selection into the game settings.
 */
struct CompactOptionsCommitContext {
    /** Gamma slider. @behavior Its item MUST become the lighting gamma. */
    void *gammaSlider;
    /** Blood mode list. @behavior Its selection MUST become the blood mode. */
    void *bloodModeList;
    /** Resolution list. @behavior Its selection MUST become the resolution. */
    void *resolutionList;
    union {
        /** Flag word of the screen. @behavior MAY be read as the state. */
        s32 flagWord;
        /** Screen state. @behavior MUST drive the screen transition. */
        s32 state;
    }; /**< Screen phase. @behavior MUST be set when the screen opens. */
};

struct OptionsCommitContext;
typedef struct OptionsCommitContext OptionsCommitContext;

extern int g_loadoutWeaponIds[];
extern int g_trialBonusWeaponIds[];
extern int g_trialSpecialWeaponIds[];

extern void Menu_ReleaseOptionsScene_Optiontransition();

extern s32 ScenarioSetup_IsCupSelected(void);
/**
 * Reason a match ended.
 * @behavior The results screens MUST report the reason that ended the match.
 */
enum MatchEnd {
    /** The timer ran out. @behavior MUST end a timed match. */
    MATCH_END_TIME_UP,
    /** A score limit was reached. @behavior MUST end a scored match. */
    MATCH_END_SCORE_LIMIT,
    /** A tag limit was reached. @behavior MUST end a tag match. */
    MATCH_END_TAG_LIMIT,
    /** A point target was reached. @behavior MUST end a point match. */
    MATCH_END_POINT_TARGET
};
extern f32 g_resultBadgeDrawParameters[];
extern f32 g_resultBadgeDefaultAlpha;
extern void Frontend_DrawResultSelectionPreview(void);

extern char g_resultsBestTimeFormat[];
extern char g_resultsBestTimePlaceholder[];
extern void Random_ReplaceTextOccurrences(char *, char *, char *);

extern s32 Control_IsControllerConnected(s32);
#include "Menu/optionscene.h"
#endif
