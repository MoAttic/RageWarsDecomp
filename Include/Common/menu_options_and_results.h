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
 * @behavior Widgets and state read when the options menu commits, including the gamma slider and the blood mode, two player screen and resolution lists.
 */
struct OptionsCommitContext {
    void *menu;
    void *title;
    void * gammaSlider;
    void * bloodModeList;
    void * twoPlayerScreenList;
    void * resolutionList;
    s32 padBeforeValue[2];
    s32 value;
    s32 state;
};







struct MenuFrontendUpdatePlayModeMenu;







struct CompactOptionsCommitContext;
/**
 * @behavior Compact set of widgets read when options commit, with the gamma slider, blood mode list, resolution list and a flag word.
 */
struct CompactOptionsCommitContext { void *gammaSlider; void *bloodModeList; void *resolutionList; union { s32 flagWord; s32 state; }; };


struct OptionsCommitContext;
typedef struct OptionsCommitContext OptionsCommitContext;


extern int g_loadoutWeaponIds[];
extern int g_trialBonusWeaponIds[];
extern int g_trialSpecialWeaponIds[];




extern void Menu_ReleaseOptionsScene_Optiontransition();

extern s32 ScenarioSetup_IsCupSelected(void);
enum MatchEnd {
    MATCH_END_TIME_UP,
    MATCH_END_SCORE_LIMIT,
    MATCH_END_TAG_LIMIT,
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
