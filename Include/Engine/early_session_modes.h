#ifndef ENGINE_EARLY_SESSION_MODES_H
#define ENGINE_EARLY_SESSION_MODES_H
#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Session callbacks at the addresses of the earlier image. */
extern const u32 g_earlyFloorSurfaceNoOp[];
extern const u32 g_earlySchedulerStateBuffer[];
extern const u32 g_earlyPoolSoundHandles[];
extern const u32 g_earlyDialogDecodeStream[];
extern const u32 g_earlySetN64InitializeFrontendScreenState[];
extern const u32 g_earlySetN64ExitSessionAndDisablePaks[];
extern const u32 g_earlySetN64DrawRoundTimeoutSession[];
extern const u32 g_earlySetN64ResetSceneForIntro[];
extern const u32 g_earlySetN64AdvanceIntroForMemorySize[];
extern const u32 g_earlySetN64DrawIntroBackdrop[];
extern const u32 g_earlySetN64InitializeIntroText[];
extern const u32 g_earlySetN64AdvanceIntroTextToOpeningCinema[];
extern const u32 g_earlySetN64DrawCenteredIntroText[];
extern const u32 g_earlySetN64ClearSessionPlayerPools[];
extern const u32 g_earlySetN64AdvanceLoadingToSplashImage[];
extern const u32 g_earlySetN64SetupLoadingBackdrop[];
extern const u32 g_earlySetN64ResetSplashImageEffects[];
extern const u32 g_earlySetN64AdvanceSplashImageToMainMenu[];
extern const u32 g_earlySetN64DrawSplashImage[];
extern const u32 g_earlySetN64StartOpeningCinema[];
extern const u32 g_earlySetN64HandleOpeningCinemaInput[];
extern const u32 g_earlySetN64DrawOpeningCinema[];
extern const u32 g_earlySetN64InitializeUnusedModeAfterOpeningCinema[];
extern const u32 g_earlySetN64UpdateUnusedModeAfterOpeningCinema[];
extern const u32 g_earlySetN64DrawUnusedModeAfterOpeningCinema[];
extern const u32 g_earlySetN64StartTitleMusic[];
extern const u32 g_earlySetN64HandleTitleScreenInput[];
extern const u32 g_earlySetN64DrawFullscreenBackdrop[];
extern const u32 g_earlySetN64InitializeMainMenuScene[];
extern const u32 g_earlySetN64UpdateMainMenu[];
extern const u32 g_earlySetN64DrawMainMenu[];
extern const u32 g_earlySetN64StartAttractCinema[];
extern const u32 g_earlySetN64HandleAttractCinemaInput[];
extern const u32 g_earlySetN64DrawAttractCinema[];
extern const u32 g_earlySetN64StartSkippablePreRoundCinema[];
extern const u32 g_earlySetN64HandleSkippablePreRoundCinemaInput[];
extern const u32 g_earlySetN64DrawSkippablePreRoundCinema[];
extern const u32 g_earlySetN64StartPreRoundCinema[];
extern const u32 g_earlySetN64HandlePreRoundCinemaInput[];
extern const u32 g_earlySetN64DrawPreRoundCinema[];
extern const u32 g_earlySetN64StartLevelIntroCinema[];
extern const u32 g_earlySetN64HandleLevelIntroCinemaInput[];
extern const u32 g_earlySetN64DrawLevelIntroCinema[];
extern const u32 g_earlySetN64StartRound[];
extern const u32 g_earlySetN64UpdateActiveSession[];
extern const u32 g_earlySetN64DrawSessionWithRoundTimeout[];
extern const u32 g_earlySetN64ResumeSelectedSession[];
extern const u32 g_earlySetN64InitializeUnusedModeAfterResume[];
extern const u32 g_earlySetN64UpdateUnusedModeAfterResume[];
extern const u32 g_earlySetN64DrawUnusedModeAfterResume[];
extern const u32 g_earlySetN64InitializeCreditsRoll[];
extern const u32 g_earlySetN64HandleCreditsRollInput[];
extern const u32 g_earlySetN64DrawCreditsRoll[];
extern const u32 g_earlySetN64InitializeSkippableCreditsRoll[];
extern const u32 g_earlySetN64HandleSkippableCreditsRollInput[];
extern const u32 g_earlySetN64DrawSkippableCreditsRoll[];
extern const u32 g_earlySetN64EmptyVideoModeHook[];
extern const u32 g_earlySetN64EmptyVideoModeHookSecond[];
extern const u32 g_earlyVisdataEmptyInitializeHook[];
extern const u32 g_earlyVisdataEmptyInitializeHookSecond[];
extern const u32 g_earlyVisdataEmptyReleaseHook[];
extern const u32 g_earlyVisdataEmptyReleaseHookSecond[];
extern const u32 g_earlySetN64InitializeTransitionMode[];
extern const u32 g_earlySetN64ConfigureVideoAndEnterMode[];
extern const u32 g_earlySetN64DrawTransitionMode[];
#endif
#endif
