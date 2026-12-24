#include "Engine/early_session_modes.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Like the retail data, the embedded image stores low callback
 * addresses alongside full addresses for runtime storage. */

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
    u32 zeroWordsAfterModes[2];
    f32 parameters[4];
    u8 record[4];
    u32 zeroWordsAfterRecord[9];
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
