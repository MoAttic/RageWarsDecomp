#ifndef UI_TSMOS_SCREENS_SCENARIOSETUPSCREEN_H
#define UI_TSMOS_SCREENS_SCENARIOSETUPSCREEN_H
#include "types.h"
/**
 * One arena of the scenario setup catalogue.
 * @behavior Names the widget of an arena entry so the setup screen can show, hide and select it.
 */
typedef struct ArenaCatalogueEntry {
    s32 key;
    s32 other;
    s32 reserved;
    s32 value;
} ArenaCatalogueEntry;
typedef s32 (*ScenarioCatalogueEventHandler)(void *, s32, s32, s32, s32);
#include "Menu/Extraoptions/menu_openoptionskeypad_data_symbols.h"
#include "Common/runtime_declarations.h"
#include "Achieve/match_getresulttext.h"
#include "types.h"
#include "Common/packed_callback_symbols.h"
#include "Common/effectrender.h"
#include "Multi/player_slots.h"
struct ResourceBank;
extern struct ResourceBank g_scenarioResultRowWidgetIds[];

/**
 * Selection and trigger words of a menu transition event.
 * @behavior Carries which entry was chosen and what triggered the change, so a screen transition handler can react.
 */
typedef struct { s32 selection; s32 trigger; } MenuTransitionSignal;

/**
 * Returns the image word of the cooperative talisman acquired item text, localized by language in the PAL builds.
 * @return The image word.
 */
static inline s32 previewModelImage(void) {
#if defined(VERSION_EU)
return (s32)g_acquiredItemTextsEu[ACQUIRED_TEXT_COOPERATIVE_TALISMAN][g_languageIndex];
#elif defined(VERSION_EU_X)
return (s32)g_acquiredItemTextsEuX[ACQUIRED_TEXT_COOPERATIVE_TALISMAN][g_languageIndex];
#else
return (s32)g_acquiredItemTexts[ACQUIRED_TEXT_COOPERATIVE_TALISMAN];
#endif
}

/* PAL resources provide a string per selected language. */
#if defined(VERSION_EU) || defined(VERSION_EU_X)
extern const char g_resultsNumberFormat[], g_resultsPercentFormat[];
/**
 * Returns the format string for a result number.
 * @return The format string.
 */
static inline const char *resultsNumberFormat(void) { return g_resultsNumberFormat; }
/**
 * Returns the format string for a result percentage.
 * @return The format string.
 */
static inline const char *resultsPercentFormat(void) { return g_resultsPercentFormat; }
/**
 * Returns the rank text of a result row.
 * @param rank Rank index.
 * @return The rank text, per language in the PAL builds.
 */
static inline char *resultsRankText(s32 rank) { return g_resultsRankTexts[rank][g_languageIndex]; }
#else
extern const unsigned char g_resultRowIntFormat[];
extern const char g_resultRowPercentFormat[];
/**
 * Returns the format string for a result number.
 * @return The format string.
 */
static inline const char *resultsNumberFormat(void) { return g_resultRowIntFormat; }
/**
 * Returns the format string for a result percentage.
 * @return The format string.
 */
static inline const char *resultsPercentFormat(void) { return g_resultRowPercentFormat; }
/**
 * Returns the rank text of a result row.
 * @param rank Rank index.
 * @return The rank text, per language in the PAL builds.
 */
static inline char *resultsRankText(s32 rank) { return g_resultsRankTexts[rank][0]; }
#endif

extern void ScenarioSetup_SetCatalogueAlpha(s32 alpha);
extern void ScenarioSetup_RefreshSelectedArenaLabel(void);
extern void ScenarioSetup_StartSelectedScenario(void);
extern s32 ScenarioSetup_IsCupComplete(void);
extern int ScenarioSetup_GetCategoryEntryCount(int index);
extern s32 ScenarioSetup_ResolveArenaFromSelection(s32, s32);
extern s32 ScenarioSetup_ReturnSetupEventZero(void);
extern s32 ScenarioSetup_CloseSetupScreen(void);
extern s32 ScenarioSetup_ReturnSetupEventZeroAlt(void);
extern s32 ScenarioSetup_BeginSetupConfirmation(s32 element, s32 eventId, s32 eventPayload, s32 eventValue);
extern s32 ScenarioSetup_SelectPreviousCatalogueItem(void *element, void *eventId, void *eventPayload, s32 event);
extern s32 ScenarioSetup_SelectNextSetupItem(void *element, void *eventId, void *eventPayload, s32 event);
extern s32 ScenarioSetup_SelectPreviousCatalogueCategory(void *element, void *eventId, void *eventPayload, s32 event);
extern s32 ScenarioSetup_SelectNextCatalogueCategory(void *element, void *eventId, void *eventPayload, s32 event);
extern s32 ScenarioSetup_EndSetupInput(void);
extern s32 ScenarioSetup_RefreshSetupScreen(void);

extern void ScenarioSetup_SortResultsPlayers(void);
extern void ScenarioSetup_InitResultModelPreview(void);
s32 ScenarioSetup_OpenResultsScreen(void *root);
/* Catalogue widget pairs, catalogue event handlers and the per-profile-slot tables the scenario setup screen reads. */
extern float g_scenarioPreviewOffsetY;
extern ArenaCatalogueEntry g_scenarioCatalogueWidgetPairs[];
extern ScenarioCatalogueEventHandler g_scenarioCatalogueEventHandlers;

extern s32 PAKInterface_GetNextPlayerToChooseName(void);
#endif
