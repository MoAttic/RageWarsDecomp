#include "types.h"

/* Runtime menu handles precede their event tables in the resident data segment.
 * The screens allocate their state when opened. */
struct PlayModeMenuState *g_playModeMenuState = 0;
struct MatchScoreScreen *g_matchResultBadgeScreen = 0;
struct PlayerCountScreenState *g_playerCountScreen = 0;
int g_pakProfileRequestedPhase = 0;
struct PakMenuController *g_pakProfileScreenState = 0;
s32 *g_pauseMenuState = 0;
struct MenuRules *g_pauseTimedMenu = 0;
s32 g_residentChoiceScreen = 0;
struct StateMenuSelectPlayerSettingsEntry *g_playerSettingsScreen = 0;
struct MenuListScreen *g_alternatePlayerSettingsScreen = 0;
struct SelectionMessageScreen *g_resultsModelPreviewScreen = 0;
struct HudCue *g_soundOptionsScreen = 0;
void **g_soundOptionSliders = 0;
struct Pulse *g_profileResetScreen = 0;
