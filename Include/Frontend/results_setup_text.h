#ifndef FRONTEND_RESULTS_SETUP_TEXT_H
#define FRONTEND_RESULTS_SETUP_TEXT_H
#include "Common/shared_gameslot.h"
#include "Common/packed_callback_symbols.h"
struct ResultsHeadingCharacter;
struct Shared_Game;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
extern struct ResultsHeadingCharacter g_resultCharacterHeadingTranslations[];
extern char *g_resultCharacterUnlockTranslations[], *g_resultPreviouslyCompletedTranslations[], *g_resultCampaignCompleteTranslations[], *g_resultTrialsCompleteTranslations[];
extern char *g_resultUnavailableTranslations[], *g_resultTeamHeadingTranslations[], *g_resultModeHeadingTranslations[], *g_resultTrialModeTranslations[], *g_resultChallengeModeTranslations[];
/**
 * Returns the unavailable text of the results screen for the language of the game settings.
 * @param game Game settings record whose language picks the text.
 * @return The unavailable text.
 */
static inline char *resultsUnavailable(struct Shared_Game *game) { return g_resultUnavailableTranslations[game->language]; }
/**
 * Returns the team heading text of the results screen.
 * @return The heading text.
 */
static inline char *resultsFirstHeading(void) { return g_resultTeamHeadingTranslations[g_languageIndex]; }
/**
 * Returns the mode heading text of the results screen.
 * @return The heading text.
 */
static inline char *resultsSecondHeading(void) { return g_resultModeHeadingTranslations[g_languageIndex]; }
/**
 * Returns the trial mode heading text of the results screen.
 * @return The heading text.
 */
static inline char *resultsThirdHeading(void) { return g_resultTrialModeTranslations[g_languageIndex]; }
/**
 * Returns the challenge mode heading text of the results screen.
 * @return The heading text.
 */
static inline char *resultsFourthHeading(void) { return g_resultChallengeModeTranslations[g_languageIndex]; }
#else
extern char *g_resultUnavailableText, *g_resultTeamHeadingText, *g_resultModeHeadingText, *g_resultTrialModeText, *g_resultChallengeModeText;
/**
 * Returns the single unavailable text of the results screen.
 * @param game Game settings record, unused here.
 * @return The unavailable text.
 */
static inline char *resultsUnavailable(struct Shared_Game *game) { return g_resultUnavailableText; }
/**
 * Returns the team heading text of the results screen.
 * @return The heading text.
 */
static inline char *resultsFirstHeading(void) { return g_resultTeamHeadingText; }
/**
 * Returns the mode heading text of the results screen.
 * @return The heading text.
 */
static inline char *resultsSecondHeading(void) { return g_resultModeHeadingText; }
/**
 * Returns the trial mode heading text of the results screen.
 * @return The heading text.
 */
static inline char *resultsThirdHeading(void) { return g_resultTrialModeText; }
/**
 * Returns the challenge mode heading text of the results screen.
 * @return The heading text.
 */
static inline char *resultsFourthHeading(void) { return g_resultChallengeModeText; }
#endif
#if defined(VERSION_DE)
enum { RESULTS_HEADING1=567, RESULTS_HEADING2=566 };
#elif defined(VERSION_EU_X)
enum { RESULTS_HEADING1=575, RESULTS_HEADING2=576 };
#else
enum { RESULTS_HEADING1=570, RESULTS_HEADING2=571 };
#endif
#endif
