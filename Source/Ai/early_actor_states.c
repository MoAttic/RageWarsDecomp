#include "Ai/early_actor_states.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The earlier actor tables use low callback addresses and full runtime
 * collision pointers. The selector can be a fixed id or a callback. */
typedef struct EarlyActorState {
    s32 id;
    EarlyMovementTargets targets;
    u32 selector;
    f32 scale;
    s32 threshold;
    u32 flags;
} EarlyActorState;

const struct {
    u32 header[8];
    EarlyActorState states[4];
    s32 deathId;
    EarlyMovementTargets death;
} g_earlyTurretStates = {
    { 0 },
    {
        { 0, { 0, 0, g_earlyTurretCollision },
          (u32)g_earlyTurretAnimACTIVATE, 0.0f, 5, 0 },
        { 1, { 0, g_earlyTurretCodeACTIVATE, g_earlyTurretCollision },
          (u32)g_earlyTurretAnimACTIVATE, 1.0f, 5, 0 },
        { 62, { 0, g_earlyTurretCodeIDLE, g_earlyTurretCollision },
          12100, 1.0f, 5, 0 },
        { 63, { 0, g_earlyTurretCodeFIRE, g_earlyTurretCollision },
          12110, 1.0f, 5, 0 },
    },
    64,
    { g_earlyTurretSetupDEATH, g_earlyTurretCodeDEATH, g_earlyTurretCollision },
};

const struct {
    const u32 *turretHandlers[8];
    u32 header[9];
    EarlyActorState states[4];
    const u32 *handlers[24];
} g_earlyBreakableStates = {
    {
        g_earlyTurretConstruct, g_earlyTurretSetup,
        0, 0,
        g_earlyTurretLinkEffectActivate, 0,
        g_earlyTurretLinkEffectMakeVisible, 0,
    },
    { 0 },
    {
        { 0, { g_earlyActionClearBreakableState, 0, g_earlyDefaultCollision },
          (u32)g_earlyActionaiUpdateTriggerFlag, 1.0f, 0, 0 },
        { 1, { g_earlyActionSetBreakableState, g_earlyActionUpdateBreakableProximity, g_earlyDefaultCollision },
          (u32)g_earlyActionaiUpdateHealthFlag, 1.0f, 0, 0 },
        { 2, { g_earlyActionaiSetDrawHandler, g_earlyActionaiClearMotionFlags, g_earlyDefaultCollision },
          0, 1.0f, 0, 0 },
        { -1, { 0, 0, 0 },
          0, 0.0f, 0, 0 },
    },
    {
        g_earlyActionaiInitBreakableMotion, g_earlyActionActivateBreakableState,
        0, 0,
        g_earlyActionRequestStateOn, g_earlyActionaiEnableTrigger,
        g_earlyActionRequestStateOff, g_earlyActionaiDisableTrigger,
        g_earlyLinkRequestOwnerTrack, g_earlyLinkRequestGlobalTrack,
        g_earlyLinkClearActorFlagMask, 0,
        g_earlyLinkPlayTriggerSoundCallback, g_earlyLinkPlayTriggerSound,
        g_earlyLinkDispatchTriggerAudio, g_earlyLinkSelectTriggerMusic,
        g_earlyLinkSetTriggerTrackCallback, g_earlyLinkSetTriggerTrack,
        g_earlyLinkClearActorStateBit, 0,
        g_earlyLinkSetActorStateBit, 0,
        g_earlyLinkSetActorFlagMask, 0,
    },
};

const struct {
    u32 header[8];
    EarlyActorState initial;
    s32 damagedId;
    EarlyMovementTargets damaged;
} g_earlyBreakableHit = {
    { 0 },
    { 0, { g_earlyActionActivateActorAndClearMotion, g_earlyActionUpdateBreakableHit, g_earlyFlyCollision },
          21010, 1.0f, 0, 0 },
    1,
    { g_earlyActionDeactivateBreakable, g_earlyActionResolveBreakableHit, g_earlyFlyCollision },
};

const struct {
    const u32 *actionHandlers[8];
    u32 header[8];
    EarlyActorState states[4];
    const u32 *handlers[18];
} g_earlyDeviceStates = {
    {
        g_earlyActionSetEnterHandler, g_earlyActionToggleActorState,
        0, 0,
        g_earlyActionRequestInactiveState, g_earlyActionEnableTriggerActor,
        g_earlyActionRequestActiveState, g_earlyActionDisableTriggerActor,
    },
    { 0 },
    {
        { 0, { 0, 0, g_earlyDefaultCollision },
          (u32)g_earlyDamageAIGetActivationSound, 1.0f, 0, 0 },
        { 1, { g_earlyDamageAIActivateActor, g_earlyDamageAIClearCollisionFlagsOnHit, g_earlyDefaultCollision },
          (u32)g_earlyDamageAIGetActivationMode, 1.0f, 0, 0 },
        { 2, { g_earlyDeviceRespondToActivation, g_earlyDeviceClearCollisionFlagsOnHit, g_earlyDefaultCollision },
          (u32)g_earlyDamageAIGetDefinitionValue, 1.0f, 0, 0 },
        { -1, { 0, 0, 0 },
          0, 0.0f, 0, 0 },
    },
    {
        g_earlyDamageAIInitializeDispatch, g_earlyDamageAIRequestCurrentActorState,
        0, 0,
        g_earlyDeviceRequestAndSetActiveState, g_earlyDeviceEnableTriggerActor,
        g_earlyLinkClearActorStateBit, 0,
        g_earlyLinkSetActorStateBit, 0,
        g_earlyLinkClearActorFlagMask, 0,
        g_earlyLinkSetActorFlagMask, 0,
        g_earlyLinkCaptureActorTransform, 0,
        g_earlyLinkDeactivateActorState, 0,
    },
};

const struct {
    EarlyMovementTargets delay;
    u32 animation;
    f32 scale;
    s32 threshold;
    u32 flags;
    s32 nextId;
    const u32 *dispatch[2];
} g_earlySpawnDelay = {
    { g_earlyMovingAIChooseTriggerDelay, g_earlyMovingAIUpdateTriggerDelay, 0 },
    21200, 1.0f, 0, 0x400, 1,
    {
        g_earlySpawnAIDispatchSpawnChoice, g_earlyMovingAIRequestInactiveOnEvent,
    },
};

const u32 *const g_earlySpawnHandlers[8] = {
        g_earlySpawnAIInitializeActorDispatch, g_earlySpawnAIInitializeActionDelay,
        0, 0,
        g_earlyMovingAISetActorStateActive, g_earlyMovingAIEnableTriggerActor,
        g_earlyMovingAIClearActorStateActive, g_earlyMovingAIDisableTriggerActor,
    };

const struct {
    u32 header[8];
    EarlyActorState health[2];
    const u32 *healthHandlers[20];
    u32 motionHeader[8];
    EarlyActorState motion[6];
    const u32 *motionHandlers[24];
    f32 angles[3];
    u32 record;
} g_earlyTriggeredStates = {
    { 0 },
    {
        { 0, { 0, g_earlyMovingAIDeviceHealthNoOp, g_earlyDefaultCollision },
          (u32)g_earlyMovingAIGetDeviceHealth, 1.0f, 0, 0 },
        { -1, { 0, 0, 0 },
          0, 0.0f, 0, 0 },
    },
    {
        g_earlyMovingAIInitializeMotionDispatch, g_earlyMovingAIInitializeDeviceHealth,
        0, 0,
        g_earlyTriggeredStartTriggerAnimation, 0,
        g_earlyTriggeredClearCollisionAndActivate, g_earlyTriggeredEnableTriggeredActorState,
        g_earlyTriggeredDeactivateForSequence, g_earlyTriggeredDisableTriggeredActorState,
        g_earlyLinkRequestOwnerTrack, g_earlyLinkRequestGlobalTrack,
        g_earlyLinkPlayTriggerSoundCallback, g_earlyLinkPlayTriggerSound,
        g_earlyLinkDispatchTriggerAudio, g_earlyLinkSelectTriggerMusic,
        g_earlyLinkSetTriggerTrackCallback, g_earlyLinkSetTriggerTrack,
        g_earlyTriggeredSetPairedDefinitionBytes, 0,
    },
    { 0 },
    {
        { 0, { g_earlyPlayerMatrixClearUnsupportedOpenFlag, g_earlyPlayerMatrixUpdateOpeningDelay, g_earlyMotionCollision },
          (u32)g_earlyTriggeredSelectMotionSound, 1.0f, 0, 0x400 },
        { 1, { g_earlyPlayerMatrixDispatchOpenLinks, g_earlyPlayerMatrixAdvanceOpening, g_earlyMotionCollision },
          (u32)g_earlyTriggeredSelectMotionSound, 1.0f, 0, 0 },
        { 2, { g_earlyPlayerMatrixClearUnsupportedCloseFlag, g_earlyPlayerMatrixUpdateClosingDelay, g_earlyMotionCollision },
          (u32)g_earlyTriggeredSelectMotionSound, 1.0f, 0, 0x400 },
        { 3, { g_earlyPlayerMatrixDispatchCloseLinks, g_earlyPlayerMatrixAdvanceClosing, g_earlyMotionCollision },
          (u32)g_earlyTriggeredSelectMotionSound, 1.0f, 0, 0 },
        { 4, { 0, g_earlyTriggeredAdvancePathMotion, g_earlyMotionCollision },
          (u32)g_earlyTriggeredSelectMotionSound, 1.0f, 0, 0 },
        { -1, { 0, 0, 0 },
          0, 0.0f, 0, 0 },
    },
    {
        g_earlyTriggeredInitializeMotionState, g_earlyTriggeredResetMotionState,
        0, 0,
        g_earlyPlayerMatrixRequestOpen, 0,
        g_earlyPlayerMatrixRequestClose, 0,
        g_earlyPlayerMatrixDeactivateMotion, g_earlyPlayerMatrixDisableEventActor,
        g_earlyPlayerMatrixActivateMotion, g_earlyPlayerMatrixEnableEventActor,
        g_earlyPlayerMatrixEnableCollisionFlags, 0,
        g_earlyPlayerMatrixMarkOpenAndResetTimer, 0,
        g_earlyPlayerMatrixMarkCloseRequested, 0,
        g_earlyPlayerMatrixClearCollisionBit, 0,
        g_earlyLinkCaptureActorTransform, 0,
        g_earlyLinkDeactivateActorState, 0,
    },
    { 1.22173047f, 0.87266463f, 0.52359879f },
    0x0A000400,
};

/* One directory selects the first handler pair, the other selects
 * the remaining handlers. Unused entries share the empty pair. */
const struct {
    const u32 *empty[2];
    const u32 *const *handlers[15];
    u32 reserved;
    char animationTag[8];
    f32 parameters[9];
} g_earlyActorActions = {
    { 0, 0 },
    {
        g_earlyActorActions.empty,
        g_earlyActorActions.empty,
        &g_earlyTriggeredStates.motionHandlers[2],
        &g_earlySpawnHandlers[2],
        &g_earlyBreakableStates.turretHandlers[2],
        g_earlyActorActions.empty,
        &g_earlyDeviceStates.actionHandlers[2],
        &g_earlyDeviceStates.handlers[2],
        g_earlyActorActions.empty,
        &g_earlyTriggeredStates.healthHandlers[2],
        &g_earlyBreakableStates.handlers[2],
        g_earlyActorActions.empty,
        g_earlyActorActions.empty,
        g_earlyActorActions.empty,
        g_earlyActorActions.empty,
    },
    0,
    "NIM_GROU",
    { 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1024.0f, 204.799988f, 0.899999976f, 0.0399999991f },
};

const u32 *const *const g_earlyActorInitializers[11] = {
    0, 0,
    g_earlyTriggeredStates.motionHandlers,
    g_earlySpawnHandlers,
    g_earlyBreakableStates.turretHandlers,
    0,
    g_earlyDeviceStates.actionHandlers,
    g_earlyDeviceStates.handlers,
    0,
    g_earlyTriggeredStates.healthHandlers,
    g_earlyBreakableStates.handlers,
};
#endif
