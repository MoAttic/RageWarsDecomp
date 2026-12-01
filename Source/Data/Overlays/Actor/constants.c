#include "Ai/Devices/actionai.h"
#include "Common/listheader.h"
#include "Engine/link.h"
#include "Ai/Devices/Movingai/movingai.h"
#include "Render/movingai.h"
#include "Render/triggered_updatetriggeredmotion.h"
#include "Data/Action_callbacks/actor_state_callback_address.h"
extern char addrLow_PlayerMatrix_ClearUnsupportedOpenFlag[];
extern char addrLow_PlayerMatrix_UpdateOpeningDelay[];
extern char addrLow_MovingAI_GetDeviceHealth[];
extern char addrLow_MovingAI_ClearActorStateActive[];
extern char addrLow_MovingAI_DisableTriggerActor[];
extern char addrLow_MovingAI_EnableTriggerActor[];
extern char addrLow_MovingAI_SetActorStateActive[];
extern char addrLow_SpawnAI_InitializeActionDelay[];
extern char addrLow_SpawnAI_InitializeActorDispatch[];
extern char addrLow_MovingAI_RequestInactiveOnEvent[];
extern char addrLow_SpawnAI_DispatchSpawnChoice[];
extern char addrLow_MovingAI_ChooseTriggerDelay[];
extern char addrLow_MovingAI_UpdateTriggerDelay[];
extern char addrLow_DamageAI_InitializeDispatch[];
extern char addrLow_DamageAI_RequestCurrentActorState[];
extern char addrLow_Device_EnableTriggerActor[];
extern char addrLow_Device_RequestAndSetActiveState[];
extern char addrLow_Link_CaptureActorTransform[];
extern char addrLow_Link_ClearActorFlagMask[];
extern char addrLow_Link_ClearActorStateBit[];
extern char addrLow_Link_DeactivateActorState[];
extern char addrLow_Link_SetActorFlagMask[];
extern char addrLow_Link_SetActorStateBit[];
extern char addrLow_DamageAI_GetDefinitionValue[];
extern char addrLow_Device_ClearCollisionFlagsOnHit[];
extern char addrLow_Device_RespondToActivation[];
extern char addrLow_DamageAI_ActivateActor[];
extern char addrLow_DamageAI_ClearCollisionFlagsOnHit[];
extern char addrLow_DamageAI_GetActivationMode[];
extern char addrLow_DamageAI_GetActivationSound[];
extern char addrLow_Action_DisableTriggerActor[];
extern char addrLow_Action_EnableTriggerActor[];
extern char addrLow_Action_RequestActiveState[];
extern char addrLow_Action_RequestInactiveState[];
extern char addrLow_Action_SetEnterHandler[];
extern char addrLow_Action_ToggleActorState[];
extern char addrLow_Action_DeactivateBreakable[];
extern char addrLow_Action_ResolveBreakableHit[];
extern char addrLow_Action_UpdateBreakableHit[];
extern char addrLow_Actionai_ClearMotionFlags[];
extern char addrLow_Actionai_SetDrawHandler[];
extern char addrLow_Action_UpdateBreakableProximity[];
extern char addrLow_Actionai_UpdateHealthFlag[];
extern char addrLow_Action_SetBreakableState[];
extern char addrLow_Actionai_UpdateTriggerFlag[];

/* G_ACTIONAIUPDATETRIGGERFLAGCALLBACK.CPP */
#if defined(VERSION_US_REV1)
void * g_actionaiUpdateTriggerFlagCallback[2] = {
    (void *)&g_defaultActorCollisionInfo, (void *)addrLow_Actionai_UpdateTriggerFlag
};
#endif

/* G_ACTIONAIUPDATETRIGGERFLAGANIMATIONFRAGMENT.CPP */
#if defined(VERSION_US_REV1)
struct {
    f32 scale;
    s32 threshold;
    u32 flags;
} g_actionaiUpdateTriggerFlagAnimationFragment __attribute__((aligned(4))) = {
    1.0f,
    0,
    0x0
};
typedef char g_actionaiUpdateTriggerFlagAnimationFragmentSizeCheck[
    (sizeof(g_actionaiUpdateTriggerFlagAnimationFragment) == 12) ? 1 : -1];
#endif

/* G_OVERLAYTHREEACTORSTATEENTRYFRAGMENTSETBREAKABLESTATE.CPP */
#if defined(VERSION_US_REV1)
struct {
    s32 id;
    void * enter;
} g_actorStateEntryFragmentSetBreakableState __attribute__((aligned(4))) = {
    1,
    (void *)addrLow_Action_SetBreakableState
};
typedef char g_actorStateEntryFragmentSetBreakableStateSizeCheck[
    (sizeof(g_actorStateEntryFragmentSetBreakableState) == 8) ? 1 : -1];
#endif

/* G_ACTORSTATEANIMATIONFRAGMENTENCODEDWORDS.CPP */
#if defined(VERSION_US_REV1)
void * g_ActorStateAnimationFragmentEncodedWords[3] = {
    (void *)addrLow_Action_UpdateBreakableProximity, (void *)&g_defaultActorCollisionInfo, (void *)addrLow_Actionai_UpdateHealthFlag
};

struct {
    f32 scale;
    s32 threshold;
    u32 flags;
} g_breakableProximityAnimationFragment __attribute__((aligned(4))) = {
    1.0f,
    0,
    0x0
};
typedef char g_breakableProximityAnimationFragmentSizeCheck[
    (sizeof(g_breakableProximityAnimationFragment) == 12) ? 1 : -1];
#endif

/* G_OVERLAYTHREEACTORSTATEENTRYFRAGMENTSETDRAWHANDLERCLEARMOTIONFLAGS.CPP */
#if defined(VERSION_US_REV1)
struct {
    s32 id;
    void * enter;
    void * update;
} g_actorStateEntryFragmentSetDrawHandlerClearMotionFlags __attribute__((aligned(4))) = {
    2,
    (void *)addrLow_Actionai_SetDrawHandler,
    (void *)addrLow_Actionai_ClearMotionFlags
};
typedef char g_actorStateEntryFragmentSetDrawHandlerClearMotionFlagsSizeCheck[
    (sizeof(g_actorStateEntryFragmentSetDrawHandlerClearMotionFlags) == 12) ? 1 : -1];
#endif

/* G_DEFAULTCOLLISIONINFONULLPAIR.CPP */
#if defined(VERSION_US_REV1)
void * g_defaultCollisionInfoNullPair[2] = {
    (void *)&g_defaultActorCollisionInfo, 0,
};
#endif

/* G_DEFAULTCOLLISIONINFONULLANIMATIONFRAGMENT.CPP */
#if defined(VERSION_US_REV1)
struct {
    f32 scale;
    s32 threshold;
    u32 flags;
} g_defaultCollisionInfoNullAnimationFragment __attribute__((aligned(4))) = {
    1.0f,
    0,
    0x0
};
typedef char g_defaultCollisionInfoNullAnimationFragmentSizeCheck[
    (sizeof(g_defaultCollisionInfoNullAnimationFragment) == 12) ? 1 : -1];
#endif

/* G_DEFAULTCOLLISIONINFONULLENDFRAGMENT.CPP */
#if defined(VERSION_US_REV1)
ActorEndFragment g_defaultCollisionInfoNullEndFragment __attribute__((aligned(4))) = {
    -1
};
typedef char g_defaultCollisionInfoNullEndFragmentSizeCheck[
    (sizeof(g_defaultCollisionInfoNullEndFragment) == 4) ? 1 : -1];
#endif

/* K_BREAKABLEACTIONHANDLERS.CPP */
#if defined(VERSION_US_REV1)
unsigned int k_breakableActionHandlers[42] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    ((unsigned int)Actionai_InitBreakableMotion - 0x80000000U),
    ((unsigned int)Action_ActivateBreakableState - 0x80000000U), 0x00000000, 0x00000000, ((unsigned int)Action_RequestStateOn - 0x80000000U),
    ((unsigned int)Actionai_EnableTrigger - 0x80000000U), ((unsigned int)Action_RequestStateOff - 0x80000000U), ((unsigned int)Actionai_DisableTrigger - 0x80000000U),
    ((unsigned int)Link_RequestOwnerTrack - 0x80000000U),
    ((unsigned int)Link_RequestGlobalTrack - 0x80000000U), ((unsigned int)Link_ClearActorFlagMask - 0x80000000U), 0x00000000,
    ((unsigned int)Link_PlayTriggerSoundCallback - 0x80000000U), ((unsigned int)Link_PlayTriggerSound - 0x80000000U),
    ((unsigned int)Link_DispatchTriggerAudio - 0x80000000U), ((unsigned int)Link_SelectTriggerMusic - 0x80000000U),
    ((unsigned int)Link_SetTriggerTrackCallback - 0x80000000U),
    ((unsigned int)Link_SetTriggerTrack - 0x80000000U), ((unsigned int)Link_ClearActorStateBit - 0x80000000U), 0x00000000,
    ((unsigned int)Link_SetActorStateBit - 0x80000000U), 0x00000000, ((unsigned int)Link_SetActorFlagMask - 0x80000000U), 0x00000000, 0x00000004,
    0x0004CCCC, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000,
};
#endif

/* G_DEFAULTCOLLISIONINFONULLENTRYFRAGMENT.CPP */
#if defined(VERSION_US_REV1)
char g_defaultCollisionInfoNullEntryFragment[8] __attribute__((aligned(4))) = "\000\000\000\000\000 Lh";
#endif

/* G_ACTIONUPDATEBREAKABLEHITCALLBACK.CPP */
#if defined(VERSION_US_REV1)
unsigned int g_actionUpdateBreakableHitCallback[3] = {
    (unsigned int)addrLow_Action_UpdateBreakableHit, (unsigned int)&g_secondaryCollisionContext[6], 0x00005212,
};
#endif

/* G_ACTIONUPDATEBREAKABLEHITANIMATIONFRAGMENT.CPP */
#if defined(VERSION_US_REV1)
struct {
    f32 scale;
    s32 threshold;
    u32 flags;
} g_actionUpdateBreakableHitAnimationFragment __attribute__((aligned(4))) = {
    1.0f,
    0,
    0x0
};
typedef char g_actionUpdateBreakableHitAnimationFragmentSizeCheck[
    (sizeof(g_actionUpdateBreakableHitAnimationFragment) == 12) ? 1 : -1];
#endif

/* G_OVERLAYTHREEACTORSTATEENTRYFRAGMENTDEACTIVATEBREAKABLERESOLVEBREAKABLEHIT.CPP */
#if defined(VERSION_US_REV1)
struct {
    s32 id;
    void * enter;
    void * update;
} g_actorStateEntryFragmentDeactivateBreakableResolveBreakableHit __attribute__((aligned(4))) = {
    1,
    (void *)addrLow_Action_DeactivateBreakable,
    (void *)addrLow_Action_ResolveBreakableHit
};
typedef char g_actorStateEntryFragmentDeactivateBreakableResolveBreakableHitSizeCheck[
    (sizeof(g_actorStateEntryFragmentDeactivateBreakableResolveBreakableHit) == 12) ? 1 : -1];
#endif

/* G_SECONDARYCOLLISIONCONTEXTANIMIDPAIR.CPP */
#if defined(VERSION_US_REV1)
unsigned int g_secondaryCollisionContextAnimIdPair[2] = {
    (unsigned int)&g_secondaryCollisionContext[6], 0x0000521C,
};

struct {
    f32 scale;
    s32 threshold;
    u32 flags;
} g_unitScaleZeroThresholdRecord __attribute__((aligned(4))) = {
    1.0f,
    0,
    0x0
};
typedef char g_unitScaleZeroThresholdRecordSizeCheck[(sizeof(g_unitScaleZeroThresholdRecord) == 12) ? 1 : -1];
#endif

/* G_SECONDARYCOLLISIONCONTEXTANIMIDENDFRAGMENT.CPP */
#if defined(VERSION_US_REV1)
ActorEndFragment g_secondaryCollisionContextAnimIdEndFragment __attribute__((aligned(4))) = {
    -1
};
typedef char g_secondaryCollisionContextAnimIdEndFragmentSizeCheck[
    (sizeof(g_secondaryCollisionContextAnimIdEndFragment) == 4) ? 1 : -1];
#endif

/* K_TRIGGERACTORACTIONHANDLERS.CPP */
#if defined(VERSION_US_REV1)
void * k_triggerActorActionHandlers[23] = {
    0, 0, 0, 0, 0, 0, 0, (void *)addrLow_Action_SetEnterHandler,
    (void *)addrLow_Action_ToggleActorState, 0, 0, (void *)addrLow_Action_RequestInactiveState, (void *)addrLow_Action_EnableTriggerActor,
    (void *)addrLow_Action_RequestActiveState, (void *)addrLow_Action_DisableTriggerActor, 0,
    0, 0, 0, 0, 0, 0, 0
};
#endif

/* G_DAMAGEAIGETACTIVATIONSOUNDCALLBACK.CPP */
#if defined(VERSION_US_REV1)
void * g_damageAIGetActivationSoundCallback[2] = {
    (void *)&g_defaultActorCollisionInfo, (void *)addrLow_DamageAI_GetActivationSound
};
#endif

/* G_DAMAGEAIGETACTIVATIONSOUNDANIMATIONFRAGMENT.CPP */
#if defined(VERSION_US_REV1)
struct {
    f32 scale;
    s32 threshold;
    u32 flags;
} g_damageAIGetActivationSoundAnimationFragment __attribute__((aligned(4))) = {
    1.0f,
    0,
    0x0
};
typedef char g_damageAIGetActivationSoundAnimationFragmentSizeCheck[
    (sizeof(g_damageAIGetActivationSoundAnimationFragment) == 12) ? 1 : -1];
#endif

/* G_DAMAGEAIGETACTIVATIONSOUNDENTRYFRAGMENT.CPP */
#if defined(VERSION_US_REV1)
struct {
    s32 id;
} g_damageAIGetActivationSoundEntryFragment __attribute__((aligned(4))) = {
    1
};
typedef char g_damageAIGetActivationSoundEntryFragmentSizeCheck[
    (sizeof(g_damageAIGetActivationSoundEntryFragment) == 4) ? 1 : -1];
#endif

/* G_DAMAGEAIACTIVATEACTORCALLBACKS.CPP */
#if defined(VERSION_US_REV1)
void * g_damageAIActivateActorCallbacks[4] = {
    (void *)addrLow_DamageAI_ActivateActor, (void *)addrLow_DamageAI_ClearCollisionFlagsOnHit, (void *)&g_defaultActorCollisionInfo,
    (void *)addrLow_DamageAI_GetActivationMode
};

struct {
    f32 scale;
    s32 threshold;
    u32 flags;
} g_damageAIActivateActorAnimationFragment __attribute__((aligned(4))) = {
    1.0f,
    0,
    0x0
};
typedef char g_damageAIActivateActorAnimationFragmentSizeCheck[
    (sizeof(g_damageAIActivateActorAnimationFragment) == 12) ? 1 : -1];
#endif

/* G_DAMAGEAIACTIVATEACTORENTRYFRAGMENT.CPP */
#if defined(VERSION_US_REV1)
struct {
    s32 id;
} g_damageAIActivateActorEntryFragment __attribute__((aligned(4))) = {
    2
};
typedef char g_damageAIActivateActorEntryFragmentSizeCheck[
    (sizeof(g_damageAIActivateActorEntryFragment) == 4) ? 1 : -1];
#endif

/* G_DEVICERESPONDTOACTIVATIONCALLBACKS.CPP */
#if defined(VERSION_US_REV1)
void * g_deviceRespondToActivationCallbacks[4] = {
    (void *)addrLow_Device_RespondToActivation, (void *)addrLow_Device_ClearCollisionFlagsOnHit, (void *)&g_defaultActorCollisionInfo,
    (void *)addrLow_DamageAI_GetDefinitionValue
};

struct {
    f32 scale;
    s32 threshold;
    u32 flags;
} g_deviceRespondToActivationAnimationFragment __attribute__((aligned(4))) = {
    1.0f,
    0,
    0x0
};
typedef char g_deviceRespondToActivationAnimationFragmentSizeCheck[
    (sizeof(g_deviceRespondToActivationAnimationFragment) == 12) ? 1 : -1];
#endif

/* G_DEVICERESPONDTOACTIVATIONENDFRAGMENT.CPP */
#if defined(VERSION_US_REV1)
ActorEndFragment g_deviceRespondToActivationEndFragment __attribute__((aligned(4))) = {
    -1
};
typedef char g_deviceRespondToActivationEndFragmentSizeCheck[
    (sizeof(g_deviceRespondToActivationEndFragment) == 4) ? 1 : -1];
#endif

/* G_MOVINGAICHOOSETRIGGERDELAYCALLBACKS.CPP */
#if defined(VERSION_US_REV1)
struct {
    unsigned int w0[27];
    unsigned short h1[30];
    unsigned int w2[8];
} g_damageActorStateDispatchRecord = {
    {
        0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        (unsigned int)addrLow_DamageAI_InitializeDispatch, (unsigned int)addrLow_DamageAI_RequestCurrentActorState, 0x00000000,
        0x00000000,
        (unsigned int)addrLow_Device_RequestAndSetActiveState, (unsigned int)addrLow_Device_EnableTriggerActor,
        (unsigned int)addrLow_Link_ClearActorStateBit, 0x00000000,
        (unsigned int)addrLow_Link_SetActorStateBit, 0x00000000, (unsigned int)addrLow_Link_ClearActorFlagMask, 0x00000000,
        (unsigned int)addrLow_Link_SetActorFlagMask, 0x00000000, (unsigned int)addrLow_Link_CaptureActorTransform, 0x00000000,
        (unsigned int)addrLow_Link_DeactivateActorState, 0x00000000, 0x420A3D70, 0x3FDD2F1C,
    },
    {
        0xFFFF, 0x0000, 0xFFFF, 0x0000, 0x06A5, 0x03E8, 0x06A6, 0x01F4, 0x06A7, 0x000A, 0xFFFF, 0x0000,
        0x06A6, 0x01F4, 0x06A7, 0x000A, 0xFFFF, 0x0000, 0x06B8, 0x03E8, 0x06BA, 0x01F4, 0x06BB, 0x000A,
        0xFFFF, 0x0000, 0xFFFF, 0x0000, 0xFFFF, 0x0000,
    },
    {
        0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    },
};

void * g_movingAIChooseTriggerDelayCallbacks[3] = {
    0, (void *)addrLow_MovingAI_ChooseTriggerDelay, (void *)addrLow_MovingAI_UpdateTriggerDelay
};
#endif

/* G_RESERVEDANIMATIONIDRECORD.CPP */
#if defined(VERSION_US_REV1)
struct {
    void * reserved;
    s32 animation;
} g_reservedAnimationIdRecord __attribute__((aligned(4))) = {
    0,
    21200
};
typedef char g_reservedAnimationIdRecordSizeCheck[(sizeof(g_reservedAnimationIdRecord) == 8) ? 1 : -1];
#endif

/* G_RESERVEDANIMATIONIDANIMATIONFRAGMENT.CPP */
#if defined(VERSION_US_REV1)
struct {
    f32 scale;
    s32 threshold;
    u32 flags;
} g_reservedAnimationIdAnimationFragment __attribute__((aligned(4))) = {
    1.0f,
    0,
    0x400
};
typedef char g_reservedAnimationIdAnimationFragmentSizeCheck[
    (sizeof(g_reservedAnimationIdAnimationFragment) == 12) ? 1 : -1];
#endif

/* G_RESERVEDANIMATIONIDENTRYFRAGMENT.CPP */
#if defined(VERSION_US_REV1)
struct {
    s32 id;
} g_reservedAnimationIdEntryFragment __attribute__((aligned(4))) = {
    1
};
typedef char g_reservedAnimationIdEntryFragmentSizeCheck[
    (sizeof(g_reservedAnimationIdEntryFragment) == 4) ? 1 : -1];
#endif

/* G_SPAWNAIDISPATCHSPAWNCHOICECALLBACKS.CPP */
#if defined(VERSION_US_REV1)
struct {
    void * enter;
    void * update;
    void * reserved;
    s32 animation;
} g_spawnAIDispatchSpawnChoiceCallbacks __attribute__((aligned(4))) = {
    (void *)addrLow_SpawnAI_DispatchSpawnChoice,
    (void *)addrLow_MovingAI_RequestInactiveOnEvent,
    0,
    21210
};
typedef char g_spawnAIDispatchSpawnChoiceCallbacksSizeCheck[
    (sizeof(g_spawnAIDispatchSpawnChoiceCallbacks) == 16) ? 1 : -1];

struct {
    f32 scale;
    s32 threshold;
    u32 flags;
} g_spawnAIDispatchSpawnChoiceAnimationFragment __attribute__((aligned(4))) = {
    1.0f,
    0,
    0x400
};
typedef char g_spawnAIDispatchSpawnChoiceAnimationFragmentSizeCheck[
    (sizeof(g_spawnAIDispatchSpawnChoiceAnimationFragment) == 12) ? 1 : -1];
#endif

/* G_SPAWNAIDISPATCHSPAWNCHOICEENDFRAGMENT.CPP */
#if defined(VERSION_US_REV1)
ActorEndFragment g_spawnAIDispatchSpawnChoiceEndFragment __attribute__((aligned(4))) = {
    -1
};
typedef char g_spawnAIDispatchSpawnChoiceEndFragmentSizeCheck[
    (sizeof(g_spawnAIDispatchSpawnChoiceEndFragment) == 4) ? 1 : -1];
#endif

/* G_ACTORSTATEENTRYFRAGMENTENCODEDWORDS.CPP */
#if defined(VERSION_US_REV1)
unsigned int g_ActorStateEntryFragmentEncodedWords[24] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    (unsigned int)addrLow_SpawnAI_InitializeActorDispatch,
    (unsigned int)addrLow_SpawnAI_InitializeActionDelay, 0x00000000, 0x00000000, (unsigned int)addrLow_MovingAI_SetActorStateActive,
    (unsigned int)addrLow_MovingAI_EnableTriggerActor, (unsigned int)addrLow_MovingAI_ClearActorStateActive,
    (unsigned int)addrLow_MovingAI_DisableTriggerActor, 0x41D70A3E,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};

char g_actorStateEntryFragmentGdBytes[12] __attribute__((aligned(4))) = "\000\000\000\000\000\000\000\000\000 gd";
#endif

/* G_MOVINGAIGETDEVICEHEALTHCALLBACK.CPP */
#if defined(VERSION_US_REV1)
void * g_movingAIGetDeviceHealthCallback[2] = {
    (void *)&g_defaultActorCollisionInfo, (void *)addrLow_MovingAI_GetDeviceHealth
};
#endif

/* G_MOVINGAIGETDEVICEHEALTHANIMATIONFRAGMENT.CPP */
#if defined(VERSION_US_REV1)
struct {
    f32 scale;
    s32 threshold;
    u32 flags;
} g_movingAIGetDeviceHealthAnimationFragment __attribute__((aligned(4))) = {
    1.0f,
    0,
    0x0
};
typedef char g_movingAIGetDeviceHealthAnimationFragmentSizeCheck[
    (sizeof(g_movingAIGetDeviceHealthAnimationFragment) == 12) ? 1 : -1];
#endif

/* G_MOVINGAIGETDEVICEHEALTHENDFRAGMENT.CPP */
#if defined(VERSION_US_REV1)
ActorEndFragment g_movingAIGetDeviceHealthEndFragment __attribute__((aligned(4))) = {
    -1
};
typedef char g_movingAIGetDeviceHealthEndFragmentSizeCheck[
    (sizeof(g_movingAIGetDeviceHealthEndFragment) == 4) ? 1 : -1];
#endif

/* G_MOVINGAIANDPLAYERMATRIXCALLBACKS.CPP */
#if defined(VERSION_US_REV1)
void * g_movingAIInitializeMotionDispatchCallbacks[35] = {
    0, 0, 0, 0, 0, 0, 0, (void *)((unsigned int)MovingAI_InitializeMotionDispatch - 0x80000000U),
    (void *)((unsigned int)MovingAI_InitializeDeviceHealth - 0x80000000U), 0, 0, (void *)((unsigned int)Triggered_StartTriggerAnimation - 0x80000000U), 0,
    (void *)((unsigned int)Triggered_ClearCollisionAndActivate - 0x80000000U), (void *)((unsigned int)Triggered_EnableTriggeredActorState - 0x80000000U),
    (void *)((unsigned int)Triggered_DeactivateForSequence - 0x80000000U),
    (void *)((unsigned int)Triggered_DisableTriggeredActorState - 0x80000000U), (void *)((unsigned int)Link_RequestOwnerTrack - 0x80000000U), (void *)((unsigned int)Link_RequestGlobalTrack - 0x80000000U),
    (void *)((unsigned int)Link_PlayTriggerSoundCallback - 0x80000000U), (void *)((unsigned int)Link_PlayTriggerSound - 0x80000000U), (void *)((unsigned int)Link_DispatchTriggerAudio - 0x80000000U),
    (void *)((unsigned int)Link_SelectTriggerMusic - 0x80000000U), (void *)((unsigned int)Link_SetTriggerTrackCallback - 0x80000000U),
    (void *)((unsigned int)Link_SetTriggerTrack - 0x80000000U), (void *)((unsigned int)Triggered_SetPairedDefinitionBytes - 0x80000000U), 0, 0, 0, 0, 0, 0,
    0, 0, 0
};

void * g_playerMatrixClearUnsupportedOpenFlagCallbacks[3] = {
    0, (void *)addrLow_PlayerMatrix_ClearUnsupportedOpenFlag, (void *)addrLow_PlayerMatrix_UpdateOpeningDelay
};
#endif

/* G_TRIGGEREDSELECTMOTIONSOUNDCALLBACK.CPP */
#if defined(VERSION_US_REV1)
unsigned int g_triggeredSelectMotionSoundCallback[2] = {
    0x801040B0, (unsigned int)addrLow_Triggered_SelectMotionSound,
};
#endif

/* G_TRIGGEREDSELECTMOTIONSOUNDANIMATIONFRAGMENT.CPP */
#if defined(VERSION_US_REV1)
struct {
    f32 scale;
    s32 threshold;
    u32 flags;
} g_triggeredSelectMotionSoundAnimationFragment __attribute__((aligned(4))) = {
    1.0f,
    0,
    0x400
};
typedef char g_triggeredSelectMotionSoundAnimationFragmentSizeCheck[
    (sizeof(g_triggeredSelectMotionSoundAnimationFragment) == 12) ? 1 : -1];
#endif
