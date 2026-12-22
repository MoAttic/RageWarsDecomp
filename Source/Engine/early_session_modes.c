#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Like the retail data, the embedded image stores low callback
 * addresses alongside full addresses for runtime storage. */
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

const struct {
    u32 reserved;
    const u32 *callback;
    f32 parameters[4];
    char symbol[4];
} g_earlyFloorSurface = {
    0, g_earlyFloorSurfaceNoOp, { 3.0f, 0.0f, 0.0f, 0.0f }, "1equ",
};

/* Same mode order as g_screenModeHandlers. Two consecutive modes
 * share the active session update and draw callbacks. */
const struct {
    const u32 *schedulerBuffer;
    u32 bufferSize;
    s32 attractStartCount;
    s32 frontendInitialized;
    s32 expansionIntroEnabled;
    s32 introExitPending;
    s32 creditsReturnToFrontend;
    s32 creditsSelectSpawn;
    struct {
        const u32 *initialize;
        const u32 *update;
        const u32 *draw;
    } modes[21];
    u32 padding[2];
    f32 parameters[4];
    u8 record[4];
    u32 reserved[9];
    s32 enabled;
#if defined(VERSION_EU_X)
    char symbol[8];
#endif
} g_earlySessionModes = {
    g_earlySchedulerStateBuffer, 0x800,
    0, 0, 1, 1, 0, 0,
    {
        {
            g_earlySetN64InitializeFrontendScreenState,
            g_earlySetN64ExitSessionAndDisablePaks,
            g_earlySetN64DrawRoundTimeoutSession,
        },
        {
            g_earlySetN64ResetSceneForIntro,
            g_earlySetN64AdvanceIntroForMemorySize,
            g_earlySetN64DrawIntroBackdrop,
        },
        {
            g_earlySetN64InitializeIntroText,
            g_earlySetN64AdvanceIntroTextToOpeningCinema,
            g_earlySetN64DrawCenteredIntroText,
        },
        {
            g_earlySetN64ClearSessionPlayerPools,
            g_earlySetN64AdvanceLoadingToSplashImage,
            g_earlySetN64SetupLoadingBackdrop,
        },
        {
            g_earlySetN64ResetSplashImageEffects,
            g_earlySetN64AdvanceSplashImageToMainMenu,
            g_earlySetN64DrawSplashImage,
        },
        {
            g_earlySetN64StartOpeningCinema,
            g_earlySetN64HandleOpeningCinemaInput,
            g_earlySetN64DrawOpeningCinema,
        },
        {
            g_earlySetN64InitializeUnusedModeAfterOpeningCinema,
            g_earlySetN64UpdateUnusedModeAfterOpeningCinema,
            g_earlySetN64DrawUnusedModeAfterOpeningCinema,
        },
        {
            g_earlySetN64StartTitleMusic,
            g_earlySetN64HandleTitleScreenInput,
            g_earlySetN64DrawFullscreenBackdrop,
        },
        {
            g_earlySetN64InitializeMainMenuScene,
            g_earlySetN64UpdateMainMenu,
            g_earlySetN64DrawMainMenu,
        },
        {
            g_earlySetN64StartAttractCinema,
            g_earlySetN64HandleAttractCinemaInput,
            g_earlySetN64DrawAttractCinema,
        },
        {
            g_earlySetN64StartSkippablePreRoundCinema,
            g_earlySetN64HandleSkippablePreRoundCinemaInput,
            g_earlySetN64DrawSkippablePreRoundCinema,
        },
        {
            g_earlySetN64StartPreRoundCinema,
            g_earlySetN64HandlePreRoundCinemaInput,
            g_earlySetN64DrawPreRoundCinema,
        },
        {
            g_earlySetN64StartLevelIntroCinema,
            g_earlySetN64HandleLevelIntroCinemaInput,
            g_earlySetN64DrawLevelIntroCinema,
        },
        {
            g_earlySetN64StartRound,
            g_earlySetN64UpdateActiveSession,
            g_earlySetN64DrawSessionWithRoundTimeout,
        },
        {
            g_earlySetN64ResumeSelectedSession,
            g_earlySetN64UpdateActiveSession,
            g_earlySetN64DrawSessionWithRoundTimeout,
        },
        {
            g_earlySetN64InitializeUnusedModeAfterResume,
            g_earlySetN64UpdateUnusedModeAfterResume,
            g_earlySetN64DrawUnusedModeAfterResume,
        },
        {
            g_earlySetN64InitializeCreditsRoll,
            g_earlySetN64HandleCreditsRollInput,
            g_earlySetN64DrawCreditsRoll,
        },
        {
            g_earlySetN64InitializeSkippableCreditsRoll,
            g_earlySetN64HandleSkippableCreditsRollInput,
            g_earlySetN64DrawSkippableCreditsRoll,
        },
        {
            g_earlySetN64EmptyVideoModeHook,
            g_earlySetN64EmptyVideoModeHookSecond,
            g_earlyVisdataEmptyInitializeHook,
        },
        {
            g_earlyVisdataEmptyInitializeHookSecond,
            g_earlyVisdataEmptyReleaseHook,
            g_earlyVisdataEmptyReleaseHookSecond,
        },
        {
            g_earlySetN64InitializeTransitionMode,
            g_earlySetN64ConfigureVideoAndEnterMode,
            g_earlySetN64DrawTransitionMode,
        },
    },
    { 0 }, { 0.5f, 0.0f, 0.0f, 0.0f },
    { 0x94, 0x10, 0, 0x0B }, { 0 }, 1,
#if defined(VERSION_EU_X)
    "AI_ANIM_",
#endif
};

/* Only the first ratio from g_audiopitchratiocurve survives here. */
const struct {
    const u32 *firstHandle;
    const u32 *fifthHandle;
    const u32 *decodeStream;
    f32 ratio;
} g_earlyPitchCurve = {
    &g_earlyPoolSoundHandles[0], &g_earlyPoolSoundHandles[4],
    g_earlyDialogDecodeStream, 2.984375f,
};
#endif
