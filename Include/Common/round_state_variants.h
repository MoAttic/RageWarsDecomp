#ifndef COMMON_ROUND_STATE_VARIANTS_H
#define COMMON_ROUND_STATE_VARIANTS_H
#include "types.h"
struct MenuMatchGlobals;
extern struct MenuMatchGlobals g_frontendScreenStatus;
extern void TextLoad_ResetArtsendTextureState(void), Tengine_UpdateArtsendTexturePreview(void);
/* us-rev1 only: StartRound and ResumeSelectedSession store 0 here; the ROM holds no absolute load of it. */
extern s32 g_roundStartClearedWord;
extern f32 g_roundTransitionTimer, g_roundTransitionTimerDe;
extern void InitFrontendMenus(void), Tsmos_InitializeEuropeanFrontend(void);
/**
 * Resets the artsend texture state, in the us-rev1 build only.
 */
static inline void resetRoundExtra(void) {
#if defined(VERSION_US_REV1)
TextLoad_ResetArtsendTextureState();
#endif
}
/**
 * Clears the round start word, in the us-rev1 build only.
 */
static inline void clearRoundExtra(void) {
#if defined(VERSION_US_REV1)
g_roundStartClearedWord = 0;
#endif
}
/**
 * Returns the round transition timer constant of the build.
 * @return The round transition timer.
 */
static inline f32 roundTimerConstant(void) {
#if defined(VERSION_US_REV1)
return g_roundTransitionTimer;
#else
return g_roundTransitionTimerDe;
#endif
}
/* Round transitions share the platform's player gate and localized messages. */
#if defined(VERSION_DE)
/**
 * Stops the round platform by initializing the frontend menus.
 */
static inline void stopRoundPlatform(void) { InitFrontendMenus(); }
/**
 * Tells whether the round transition runs, taking the player flag as is.
 * @param flag Player gate flag.
 * @return The flag value.
 */
static inline s32 gameplayTransitionEnabled(u8 flag) { return flag; }
extern u8 *g_gameplayResetMessage, *g_pickupEffectClearedText;
/**
 * Returns the round reset message text.
 * @param language Language index, unused.
 * @return The reset message.
 */
static inline u8 *gameplayResetMessage(u8 language) { return g_gameplayResetMessage; }
/**
 * Returns the pickup effect cleared message text.
 * @param language Language index, unused.
 * @return The release message.
 */
static inline u8 *gameplayReleaseMessage(u8 language) { return g_pickupEffectClearedText; }
/**
 * Returns the message context: the frontend screen status.
 * @param context Caller context, unused.
 * @return Pointer to the frontend screen status.
 */
static inline void *gameplayMessageContext(s32 *context) { return &g_frontendScreenStatus; }
#elif defined(VERSION_EU)
extern u8 *g_gameplayResetMessagesEu[], *g_pickupEffectClearedText[];
/**
 * Stops the round platform by initializing the European frontend.
 */
static inline void stopRoundPlatform(void) { Tsmos_InitializeEuropeanFrontend(); }
/**
 * Tells whether the round transition runs: always enabled.
 * @param flag Player gate flag, unused.
 * @return 1.
 */
static inline s32 gameplayTransitionEnabled(u8 flag) { return 1; }
/**
 * Returns the round reset message of a language.
 * @param language Language index.
 * @return The reset message.
 */
static inline u8 *gameplayResetMessage(u8 language) { return g_gameplayResetMessagesEu[language]; }
/**
 * Returns the pickup effect cleared message of a language.
 * @param language Language index.
 * @return The release message.
 */
static inline u8 *gameplayReleaseMessage(u8 language) { return g_pickupEffectClearedText[language]; }
/**
 * Returns the caller's message context.
 * @param context Caller context.
 * @return The context passed in.
 */
static inline void *gameplayMessageContext(s32 *context) { return context; }
#elif defined(VERSION_EU_X)
extern u8 *g_gameplayResetMessagesEuX[], *g_pickupEffectClearedText[];
/**
 * Stops the round platform by initializing the frontend menus.
 */
static inline void stopRoundPlatform(void) { InitFrontendMenus(); }
/**
 * Tells whether the round transition runs, taking the player flag as is.
 * @param flag Player gate flag.
 * @return The flag value.
 */
static inline s32 gameplayTransitionEnabled(u8 flag) { return flag; }
/**
 * Returns the round reset message of a language.
 * @param language Language index.
 * @return The reset message.
 */
static inline u8 *gameplayResetMessage(u8 language) { return g_gameplayResetMessagesEuX[language]; }
/**
 * Returns the pickup effect cleared message of a language.
 * @param language Language index.
 * @return The release message.
 */
static inline u8 *gameplayReleaseMessage(u8 language) { return g_pickupEffectClearedText[language]; }
/**
 * Returns the caller's message context.
 * @param context Caller context.
 * @return The context passed in.
 */
static inline void *gameplayMessageContext(s32 *context) { return context; }
#else
extern u8 *g_gameplayResetMessage, *g_pickupEffectClearedText;
/**
 * Stops the round platform by initializing the frontend menus.
 */
static inline void stopRoundPlatform(void) { InitFrontendMenus(); }
/**
 * Tells whether the round transition runs: always enabled.
 * @param flag Player gate flag, unused.
 * @return 1.
 */
static inline s32 gameplayTransitionEnabled(u8 flag) { return 1; }
/**
 * Returns the round reset message text.
 * @param language Language index, unused.
 * @return The reset message.
 */
static inline u8 *gameplayResetMessage(u8 language) { return g_gameplayResetMessage; }
/**
 * Returns the pickup effect cleared message text.
 * @param language Language index, unused.
 * @return The release message.
 */
static inline u8 *gameplayReleaseMessage(u8 language) { return g_pickupEffectClearedText; }
/**
 * Returns the message context: the frontend screen status.
 * @param context Caller context, unused.
 * @return Pointer to the frontend screen status.
 */
static inline void *gameplayMessageContext(s32 *context) { return &g_frontendScreenStatus; }
#endif
#endif
