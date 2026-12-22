#ifndef DATA_DATA_ADDRESS_SYMBOLS_H
#define DATA_DATA_ADDRESS_SYMBOLS_H
#include "types.h"
#include "Data/rest_source_records.h"
#include "Fx/eu_screen_message_setup.h"
#include "Fx/sky_postscaledscreenmessage_data.h"
extern char g_videoModeDefaultLabel[];
extern char addrLow_CMenuProfile_ControllerSelectionReturnZero[];
extern char addrLow_CMenuProfile_SetFirstResultLabel[];
extern char addrLow_CMenuProfile_SetSecondResultLabel[];
extern char addrLow_Frontend_CancelEquipmentSelection[];
extern char addrLow_Frontend_ConfirmEquipmentSelection[];
extern char addrLow_Frontend_FreeEquipmentScreen[];
extern char addrLow_Frontend_RestoreEquipmentSelections[];
extern char addrLow_Frontend_SelectNextEquipmentChoice[];
extern char addrLow_Frontend_SelectNextEquipmentColumn[];
extern char addrLow_Frontend_SelectPreviousEquipmentChoice[];
extern char addrLow_Frontend_SelectPreviousEquipmentColumn[];
extern char addrLow_Frontend_AcknowledgeProfileResetEvent[];
extern char addrLow_Frontend_CancelNodePairMenu[];
extern char addrLow_Frontend_FreeProfileResetScreen[];
extern char addrLow_Frontend_PulseProfileResetWidget[];
extern char addrLow_Frontend_UpdateTimedTransition[];
extern char addrLow_ProfileReset_ReturnUnhandledEvent[];
extern char addrLow_Menu_SoundOptionsReturnZero[];
extern char addrLow_Menu_UpdateSoundOptionsScreen[];
extern char addrLow_Achieve_AcknowledgeResultsEvent[];
extern char addrLow_Achieve_CreateResultsScreen[];
extern char addrLow_Achieve_HandleResultsMenuChoice[];
extern char addrLow_Achieve_ResultScreenReturnZero[];
extern char addrLow_Achieve_UpdateResultSelectionMessage[];
extern char addrLow_Achieve_UpdateResultsScreen[];
extern char addrLow_CPlayerPreview_CloseSelectionMessageScreen[];
extern char addrLow_Menu_ApplySoundSliders[];
extern char addrLow_Menu_CancelSoundSliderPopup[];
extern char addrLow_Menu_ConfirmSoundSliderPopup[];
extern char addrLow_Menu_CreateSoundSliders[];
extern char addrLow_Menu_FreeSoundSliders[];
extern char addrLow_Menu_SoundSliderReturnZero[];
#if !(defined(VERSION_US) || defined(VERSION_US_REV1)) && defined(VERSION_DE)
extern char addrLow_Player_CancelAlternatePlayerSettingsEntry[];
extern char addrLow_Player_CancelPlayerSettingsEntry[];
extern char addrLow_Player_ConfirmAlternatePlayerSettingsEntry[];
extern char addrLow_Player_ConfirmPlayerSettingsEntry[];
extern char addrLow_Player_EmptyAlternateSettingsEntryHook[];
extern char addrLow_Player_EmptyAlternateSettingsExitHook[];
extern char addrLow_Player_EmptySettingsConfirmHook[];
extern char addrLow_Player_FreeAlternatePlayerSettingsScreen[];
extern char addrLow_Player_FreePlayerSettingsScreen[];
extern char addrLow_Player_InitPlayerSettingsScreen[];
extern char addrLow_Player_SelectNextAlternatePlayerSettingsEntry[];
extern char addrLow_Player_SelectNextPlayerSettingsEntry[];
extern char addrLow_Player_SelectPreviousAlternatePlayerSettingsEntry[];
extern char addrLow_Player_SelectPreviousPlayerSettingsEntry[];
#endif
#if (defined(VERSION_DE) || defined(VERSION_EU_X)) && defined(VERSION_DE)
extern char addrLow_Frontend_CreateProfileResetScreenGerman[];
extern char addrLow_Frontend_DispatchProfileResetEvent_case0[];
extern char addrLow_Frontend_WrapNodePairGerman[];
#endif
#if (defined(VERSION_EU) || defined(VERSION_EU_X)) && defined(VERSION_EU)
extern char addrLow_Menu_CreateUnlockGatedListScreen[];
#endif
#if (defined(VERSION_EU) || defined(VERSION_EU_X)) && defined(VERSION_EU_X)
extern char addrLow_Menu_UpdateScrollingChoiceScreen[];
extern char addrLow_Menu_WrapScrollingChoiceNodes[];
extern char addrLow_Menu_FreeScrollingChoiceScreen[];
extern char addrLow_Menu_HandleScrollingChoice[];
extern char addrLow_Menu_CancelScrollingChoiceScreen[];
extern char addrLow_Menu_UpdateTitleButtonScreen[];
extern char addrLow_Menu_CreateTitleButtonScreen[];
extern char addrLow_Menu_FreeTitleButtonScreen[];
extern char addrLow_Menu_HandleTitleButtonChoice[];
extern char addrLow_Menu_CancelTitleButtonScreen[];
#endif
extern char g_Frontend_CancelEquipmentSelectionAddress[];
extern char g_Frontend_ConfirmEquipmentSelectionAddress[];
extern char g_Frontend_FreeEquipmentScreenAddress[];
extern char g_Frontend_RestoreEquipmentSelectionsAddress[];
extern char g_Frontend_SelectNextEquipmentChoiceAddress[];
extern char g_Frontend_SelectNextEquipmentColumnAddress[];
extern char g_Frontend_SelectPreviousEquipmentChoiceAddress[];
extern char addrLow_Frontend_SelectPreviousEquipmentChoice2[];
extern char addrLow_Player_CreateFourPlayerResults[];
extern char addrLow_Player_DrawFourPlayerResults[];
extern char addrLow_Player_StartFourPlayerResults[];
extern char addrLow_Player_UpdateFourPlayerResults[];
extern char g_cMenuProfile_ResetRoundEndDelayEntry[];
extern char g_menuPaged_Menu_DrawMenuEntries[];
extern char g_menuPaged_Menu_DrawMenuItemLabel[];
extern char g_menuPaged_Menu_DrawMenuOptionSprite[];
extern char g_firstPlayerName[];
#if defined(VERSION_DE)
extern char addrLow_Menu_WrapSettingsNodePair[];
#endif
extern u8 g_menuResidentRegionStart[];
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
extern char addrLow_Nav_SelectPlayerState[];
extern char addrLow_Nav_RebuildRequestedGoalRoute[];
extern char addrLow_Nav_CollectEnemyTargets[];
extern char addrLow_Nav_RefineBallisticAim[];
extern char addrLow_Target_UpdateTargetSelection[];
extern char addrLow_Wheel_AdvanceWheelProbe[];
extern char addrLow_Link_DispatchTriggerAudio[];
extern char addrLow_Link_PlayTriggerSound[];
extern char addrLow_Link_PlayTriggerSoundCallback[];
extern char addrLow_Playerai_BeginRoundEndWait[];
#if defined(VERSION_US_REV1)
extern char addrLow_Nav_InitVisiblePursuit[];
extern char addrLow_Nav_UpdateVisiblePursuit[];
#endif
extern char addrLow_Gsky_FloorSurfaceNoOp_de[];
extern char addrLow_Weapon_ApplyScaledSideYaw_de[];
extern char addrLow_Weapon_ApplySideDependentYaw_de[];
extern char addrLow_Weapon_EaseSpinAndUpdateFeedback_de[];
extern char addrLow_Weapon_TranslateEventSixByPitch_de[];
extern char addrLow_Weaponai_DecaySpinAndActivateEffect_de_eu[];
extern char addrLow_Weapon_UpdateHeldAlternateFire[];
#if defined(VERSION_EU)
extern char addrLow_Weapon_ReleaseLinkedActorHandles[];
#endif
#if defined(VERSION_US_REV1)
extern char s_justinText[8];
#endif
extern char addrLow_Timer_UpdateOperationChoiceLabel[];
extern char addrLow_Timer_UpdateOwnerChannelLabel[];
#if defined(VERSION_US_REV1)
extern void *g_skyPostscaledscreenmessageDataAddressWords[3];
#endif
#if defined(VERSION_DE)
extern s32 g_artsendNextTextureHoldCount;
extern s32 g_artsendPreviousTextureHoldCount;
#endif
#if defined(VERSION_US) && defined(VERSION_US)
extern char s_BarrelSpawneffectsfrommaskCBHoleTTText[12];
#endif
#if (defined(VERSION_DE) || defined(VERSION_US)) && defined(VERSION_US) && defined(VERSION_US)
extern unsigned int k_OverlaysLinkGapConstantsZeroWords[1];
#endif
#if defined(VERSION_US_REV1)
extern char g_defaultActorCollisionInfo[];
extern s32 g_globalGameplayFlags[];
extern char addrLow_Playerai_InitializeActorModelEffect[];
extern char addrLow_Playerai_OffsetActorForForceMarker[];
#endif
#if defined(VERSION_DE)
extern char *g_resultTrialsCompleteTranslations[];
#endif
#if !(defined(VERSION_US) || defined(VERSION_US_REV1)) && defined(VERSION_DE)
extern char addrLow_ScenarioSetup_EndSetupInput[];
#endif
#if defined(VERSION_US) || defined(VERSION_US_REV1)
extern char *g_playModeAbbreviationSlots[4];
#endif
#if defined(VERSION_US_REV1)
extern char addrLow_Weapon_TranslateEventSixByPitch[];
#endif
#if defined(VERSION_US)
extern char s_audioRetainedTextFragment_us[4] __attribute__((aligned(4)));
#endif
#if defined(VERSION_DE)
extern s32 g_CinemaSetplaybackflag[4];
#endif
#if defined(VERSION_US_REV1)
extern SliderDimEventRecordUsRev1Layout g_sliderDimEventRecordUsRevision;
#endif
extern char addrLow_Pickup_ApplyLifePoints[];
#if defined(VERSION_DE)
extern CommonConstantWordsLayout g_commonConstant;
#endif
#if defined(VERSION_US_REV1)
extern s32 g_TsmosUpdatefrontend[2];
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
extern const u32 g_earlyVersionSlot0[];
extern const u32 g_earlyVersionDefault[];
extern const u32 g_earlyVersionSlot8[];
extern const u32 g_earlyVersionSlot10[];
extern const u32 g_earlyVersionSlot11[];
extern const u32 g_earlyVersionSlot40[];
extern const u32 g_earlyVersionSlot41[];
extern const u32 g_earlyVersionSlot42[];
extern const u32 g_earlyVersionSlot43[];
extern const u32 g_earlyVersionSlot44[];
extern const u32 g_earlyVersionSlot45[];
extern const u32 g_earlyVersionSlot46[];
extern const u32 g_earlyVersionSlot47[];
extern const u32 g_earlyBitLengthSlot0[];
extern const u32 g_earlyBitLengthSlot1[];
extern const u32 g_earlyBitLengthSlot2[];
extern const u32 g_earlyBitLengthSlot3[];
extern const u32 g_earlyBitLengthSlot4[];
extern const u32 g_earlyBitLengthSlot5[];
extern const u32 g_earlyBitLengthSlot6[];
extern const u32 g_earlyBitLengthSlot7[];
extern const u32 g_earlyBitLengthSlot8[];
extern const u32 g_earlyFxSmallRoom[];
extern const u32 g_earlyFxBigRoom[];
extern const u32 g_earlyFxChorus[];
extern const u32 g_earlyFxFlange[];
extern const u32 g_earlyFxEcho[];
extern const u32 g_earlyFxCustom[];
extern const u32 g_earlyVoiceFree[];
extern const u32 g_earlyVoiceOther[];
extern const u32 g_earlyVoiceUpdate[];
extern const u32 g_earlyVoiceAlternateStart[];
extern const u32 g_earlyVoiceStart[];
extern const u32 g_earlyVoiceStop[];
extern const u32 g_earlyResampleSource[];
extern const u32 g_earlyResampleIgnore[];
extern const u32 g_earlyResampleReset[];
extern const u32 g_earlyResampleRatio[];
extern const u32 g_earlyResampleUnity[];
extern const u32 g_earlyResampleMotion[];
extern const u32 g_earlyDeviceLoopback[];
extern const u32 g_earlyDeviceRead[];
extern const u32 g_earlyDeviceWrite[];
extern const u32 g_earlyDeviceOther[];
extern const u32 g_earlyDeviceExtendedRead[];
extern const u32 g_earlyDeviceExtendedWrite[];
extern const u32 g_earlyPrintfPercent[];
extern const u32 g_earlyPrintfOther[];
extern const u32 g_earlyPrintfFloat[];
extern const u32 g_earlyPrintfUnsigned[];
extern const u32 g_earlyPrintfChar[];
extern const u32 g_earlyPrintfSigned[];
extern const u32 g_earlyPrintfCount[];
extern const u32 g_earlyPrintfPointer[];
extern const u32 g_earlyPrintfString[];
#endif
#if defined(VERSION_EU)
extern BossActivTextLayout g_bossActivText;
#endif
#if defined(VERSION_US_REV1)
extern char addrLow_Level_GetScreenEventTablePlayerCountCase[];
extern char addrLow_Level_GetScreenEventTablePakActionCase[];
extern char addrLow_Level_GetScreenEventTableExtraOptionsCase[];
extern char addrLow_Weapon_ApproachSpinPhaseAndRelease[];
extern char addrLow_Weapon_EmptyAlternateFireHook[];
extern char addrLow_Weapon_EnterChargeStateWithCues[];
extern char addrLow_Weapon_InitializeFireStateCallbacks[];
extern char addrLow_Weapon_PlayStartupCue80C[];
extern char addrLow_Weapon_RequestReleaseOnEnabledEvent[];
extern char addrLow_Weapon_SetDelayAndRequestAlternateFireState[];
extern char addrLow_Weapon_UpdateAlternateTriggerCompletion[];
extern char addrLow_Weapon_UpdateHeldAlternateFire_Ovl1F[];
extern char addrLow_Weapon_UpdateSpecialFireAndAmmo[];
extern char addrLow_Weaponai_ToggleFiringModeWithAmmoCheck[];
extern char addrLow_Weaponai_TryEnterAlternateAmmoMode[];
extern char addrLow_Weaponai_TryEnterAlternateFireState[];
extern char addrLow_Weaponai_TryEnterAmmoCostState[];
extern char addrLow_Weaponai_TryEnterChargedAlternateMode[];
extern char addrLow_Weaponai_UpdateAnimatedFiringMode[];
extern char addrLow_Weaponai_UpdateForceMarkerTrigger[];
extern char addrLow_Weaponai_UpdateHeldFire[];
extern char addrLow_Weaponai_UpdateSpinAndRepeatCue[];
#endif
extern float g_directionMatrixDefaultUp[3];
#if defined(VERSION_EU_X)
extern void * k_enemyFragment[1];
#endif
#if defined(VERSION_US_REV1)
extern float g_engineLinkUnitScaleFloats[3];
extern unsigned int g_characterUnlocksRetainedWord[1];
#endif
#if !defined(VERSION_US_REV1)
extern float g_aiDistanceBounds[2];
#endif
#if defined(VERSION_US)
extern unsigned int k_FrontendEncodedWords[3];
extern char g_frontendStaleTagText[8];
#endif
#if !(defined(VERSION_US) || defined(VERSION_US_REV1)) && defined(VERSION_EU)
extern ScreenMessageSetupDataEU k_SkyPostscaledscreenmessageEncodedWords;
#endif
#if defined(VERSION_EU)
extern EuScreenMessageTextData s_SkyPostscaledscreenmessageScreenMessageTextEu;
#endif
#endif
