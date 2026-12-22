#if defined(VERSION_EU)
#include "Menu/Build/earlier_menu.h"

/* Paged targets of the earlier image. The field names describe the
 * same menu positions in the two retained builds. */
extern char addrLow_CItemValue_BindItemValueField[];
extern char addrLow_CMenuProfile_AdjustControllerSelection_Objectdata[];
extern char addrLow_CMenuProfile_BindSelectedDebugField_Objectdata[];
extern char addrLow_CMenuProfile_EnableControllerPakAndClearState_Objectdata[];
extern char addrLow_CMenuProfile_EnableOwnerControllerPak_Objectdata[];
extern char addrLow_CMenuProfile_FormatProfileQuantityLabel_Objectdata[];
extern char addrLow_CMenuProfile_GameSpeedReturnZero_Objectdata[];
extern char addrLow_CMenuProfile_HasDialogRoundProgress_Objectdata[];
extern char addrLow_CMenuProfile_HasProfileRoundProgress_Objectdata[];
extern char addrLow_CMenuProfile_HasRoundProgress[];
extern char addrLow_CMenuProfile_HasSavedRoundProgress_Objectdata[];
extern char addrLow_CMenuProfile_OpenAlternatePlayerDialog_Objectdata[];
extern char addrLow_CMenuProfile_OpenPrimaryPlayerDialog_Objectdata[];
extern char addrLow_CMenuProfile_OpenPrimaryProfileMenu_Objectdata[];
extern char addrLow_CMenuProfile_OpenSecondaryProfileMenu_Objectdata[];
extern char addrLow_CMenuProfile_OpenTimedPlayerDialog_Objectdata[];
extern char addrLow_CMenuProfile_ProfileModeReturnZero[];
extern char addrLow_CMenuProfile_ResetPlayerControllerProfile_Objectdata[];
extern char addrLow_CMenuProfile_ToggleProfileMode_Objectdata[];
extern char addrLow_CMenuProfile_UpdatePlayerAnimationChoice_Objectdata[];
extern char addrLow_CMenuProfile_UpdateProfileModeLabel_Objectdata[];
extern char addrLow_Encoded_ApplyCheatCode_Objectdata[];
extern char addrLow_Encoded_DeletePreviousTextEntryCharacter_Objectdata[];
extern char addrLow_Encoded_DrawTextEntryCursor_Objectdata[];
extern char addrLow_Encoded_HandleUnlockedLevelSelection_Objectdata[];
extern char addrLow_Encoded_InsertTextEntryCharacter_Objectdata[];
extern char addrLow_Encoded_ResetTextEntryResult_Objectdata[];
extern char addrLow_Encoded_SetTextEntryResultLabel[];
extern char addrLow_Encoded_TextEntryReturnZero_Objectdata[];
extern char addrLow_Encoded_UpdateTextEntryCursor_Objectdata[];
extern char addrLow_Frontend_SelectPakConfirmationLabel[];
extern char addrLow_Frontend_SelectPakOperationTextFive[];
extern char addrLow_Frontend_SelectPakOperationTextFour[];
extern char addrLow_Frontend_SelectPakOperationTextThree[];
extern char addrLow_Frontend_SelectPakOperationTextTwo[];
extern char addrLow_Initial_EnableMenuControllerPak_Objectdata[];
extern char addrLow_Initial_OpenDialogAfterTimerReset_Objectdata[];
extern char addrLow_Initial_OpenDialogBottomRow_eu[];
extern char addrLow_Initial_OpenDialogMiddleRow_eu[];
extern char addrLow_Initial_OpenDialogTopRow_eu[];
extern char addrLow_Initial_OpenDialogWithControllerPak[];
extern char addrLow_Initial_OpenLocalPlayerSetup_Objectdata[];
extern char addrLow_Initial_OpenMatchSetupMenu_Objectdata[];
extern char addrLow_Initial_OpenTrackPreviewMenu_Objectdata[];
extern char addrLow_Initial_ProbeMenuControllerPak_Objectdata[];
extern char addrLow_Initial_RequestTransitionWithPakDisabled_Objectdata[];
extern char addrLow_Initial_ResetPlayerGameOverTimer_Objectdata[];
extern char addrLow_Initial_SelectInitialController_Objectdata[];
extern char addrLow_Initial_ToggleMenuRowOption_Objectdata[];
extern char addrLow_Initial_UpdateMultiplayerAvailability[];
extern char addrLow_Items_AdjustBloodColor[];
extern char addrLow_Items_AdjustGameOption1F_eu[];
extern char addrLow_Items_AdjustLanguage_Objectdata[];
extern char addrLow_Items_AdjustPackedGameOption_Objectdata[];
extern char addrLow_Items_AdjustPlayerOption79_eu[];
extern char addrLow_Items_AdjustPlayerOption7A_eu[];
extern char addrLow_Items_AdjustPlayerOption7B_eu[];
extern char addrLow_Items_AdjustPlayerOption7C_eu[];
extern char addrLow_Items_AdjustPlayerOption7D_eu[];
extern char addrLow_Items_AdjustPlayerOption7E_eu[];
extern char addrLow_Items_CycleSceneMask_Objectdata[];
extern char addrLow_Items_FormatPackedGameOption_Objectdata[];
extern char addrLow_Items_FormatPlayerOption79Step_eu[];
extern char addrLow_Items_FormatPlayerOption7AStep_eu[];
extern char addrLow_Items_ForwardRulesLock[];
extern char addrLow_Items_HandleSessionOptionPage[];
extern char addrLow_Items_PrepareControllerReturn_Objectdata[];
extern char addrLow_Items_RequestScreenModeFade_Objectdata[];
extern char addrLow_Items_ResetScreenModeFadeCooldown_Objectdata[];
extern char addrLow_Items_SelectBloodColorText[];
extern char addrLow_Items_SelectGameOption1FText_eu[];
extern char addrLow_Items_SelectOptionRowLabel[];
extern char addrLow_Items_SelectPlayerFlag82Text_eu[];
extern char addrLow_Items_SelectPlayerOption7BText_eu[];
extern char addrLow_Items_SelectPlayerOption7CText_eu[];
extern char addrLow_Items_SelectPlayerOption7DText_eu[];
extern char addrLow_Items_SelectPlayerOption7EText_eu[];
extern char addrLow_Items_SelectSceneMaskText[];
extern char addrLow_Items_TogglePlayerFlag82_eu[];
extern char addrLow_Items_UpdateScreenModeMenuItem_Objectdata[];
extern char addrLow_Menu_DrawLocalizedMenuItemText_Objectdata[];
extern char addrLow_Menu_DrawMenuEntries[];
extern char addrLow_Menu_DrawMenuItemLabel[];
extern char addrLow_Menu_DrawMenuModel_Objectdata[];
extern char addrLow_Menu_DrawMenuOptionSprite[];
extern char addrLow_Menu_FormatLocalizedPakStatus[];
extern char addrLow_Menu_SelectEuropeanPakActionLabel[];
extern char addrLow_Menu_SelectPakOperationActionLabel[];
extern char addrLow_Menu_SetSelectedLevelLabel[];
extern char addrLow_Menu_TryCreateMenu[];
extern char addrLow_Multi_CompleteGameOverDelay_Objectdata[];
extern char addrLow_Multi_CreateMenuWithDefaultMusicGain_Objectdata[];
extern char addrLow_Multi_DecreaseGameOverTimer_Objectdata[];
extern char addrLow_Multi_EmptyItemHook_Objectdata[];
extern char addrLow_Option_ToggleOptionBit10_Objectdata[];
extern char addrLow_Option_ToggleOptionBit11_Objectdata[];
extern char addrLow_Option_ToggleOptionBit12_Objectdata[];
extern char addrLow_Option_ToggleOptionBit13_Objectdata[];
extern char addrLow_Option_ToggleOptionBit14_Objectdata[];
extern char addrLow_Option_ToggleOptionBit15_Objectdata[];
extern char addrLow_Option_ToggleOptionBit2_Objectdata[];
extern char addrLow_Option_ToggleOptionBit3_Objectdata[];
extern char addrLow_Option_ToggleOptionBit4_Objectdata[];
extern char addrLow_Option_ToggleOptionBit5_Objectdata[];
extern char addrLow_Option_ToggleOptionBit6_Objectdata[];
extern char addrLow_Option_ToggleOptionBit8_Objectdata[];
extern char addrLow_Option_ToggleOptionBit9_Objectdata[];
extern char addrLow_Option_ToggleOptionInfiniteLives[];
extern char addrLow_Option_UpdateOptionBit0Item_Objectdata[];
extern char addrLow_Option_UpdateOptionBit10Item_Objectdata[];
extern char addrLow_Option_UpdateOptionBit11Item_Objectdata[];
extern char addrLow_Option_UpdateOptionBit12Item_Objectdata[];
extern char addrLow_Option_UpdateOptionBit13Item_Objectdata[];
extern char addrLow_Option_UpdateOptionBit14Item_Objectdata[];
extern char addrLow_Option_UpdateOptionBit15Item_Objectdata[];
extern char addrLow_Option_UpdateOptionBit2Item_Objectdata[];
extern char addrLow_Option_UpdateOptionBit3Item_Objectdata[];
extern char addrLow_Option_UpdateOptionBit4Item_Objectdata[];
extern char addrLow_Option_UpdateOptionBit5Item_Objectdata[];
extern char addrLow_Option_UpdateOptionBit6Item_Objectdata[];
extern char addrLow_Option_UpdateOptionBit7Item_Objectdata[];
extern char addrLow_Option_UpdateOptionBit8Item_Objectdata[];
extern char addrLow_Option_UpdateOptionBit9Item_Objectdata[];
extern char addrLow_Option_UpdateOptionInfiniteLivesItem[];
extern char addrLow_Pak_AdjustMusicVolume[];
extern char addrLow_Pak_AdjustPackedButtonOption_Objectdata[];
extern char addrLow_Pak_AdjustSfxVolume_Objectdata[];
extern char addrLow_Pak_AdjustThirdVolume_Objectdata[];
extern char addrLow_Pak_CancelPakAction[];
extern char addrLow_Pak_CheckOperationPakChange[];
extern char addrLow_Pak_ClosePromptByKind[];
extern char addrLow_Pak_ConfirmPendingOperation[];
extern char addrLow_Pak_ConfirmProfileOrDeleteNote[];
extern char addrLow_Pak_DisableOperationHeading[];
extern char addrLow_Pak_EnableOperationHeading[];
extern char addrLow_Pak_EnterPlayerOptions_Objectdata[];
extern char addrLow_Pak_FormatMusicPreview_Objectdata[];
extern char addrLow_Pak_FormatOperationChannelLabel[];
extern char addrLow_Pak_FormatPackedButtonOption_Objectdata[];
extern char addrLow_Pak_FormatPreviewFourDigitValue[];
extern char addrLow_Pak_FormatSfxVolume_Objectdata[];
extern char addrLow_Pak_OpenMusicPreviewMenu[];
extern char addrLow_Pak_OpenPakChannel[];
extern char addrLow_Pak_OpenPakStatusPrompt[];
extern char addrLow_Pak_OpenProfileActionPrompt[];
extern char addrLow_Pak_RenderMenuEntryCallback_Objectdata[];
extern char addrLow_Pak_RestoreAudioAndCloseMenu_Objectdata[];
extern char addrLow_Pak_RestoreControllerSetup_Objectdata[];
extern char addrLow_Pak_ResumeMenuAudio_Objectdata[];
extern char addrLow_Pak_ReturnCallbackSuccess_Objectdata[];
extern char addrLow_Pak_SelectModalPromptLabel[];
extern char addrLow_Pak_SelectMusicPreview_Objectdata[];
extern char addrLow_Pak_SelectOperationDescription[];
extern char addrLow_Pak_SelectOperationHeading[];
extern char addrLow_Pak_SelectPakLoadHeading[];
extern char addrLow_Pak_SelectPakOperationFour[];
extern char addrLow_Pak_SelectPakOperationOne[];
extern char addrLow_Pak_SelectPakOperationTextOne[];
extern char addrLow_Pak_SelectPakOperationThree[];
extern char addrLow_Pak_SelectPakOperationTwo[];
extern char addrLow_Pak_SelectPakOperationZero[];
extern char addrLow_Pak_SelectProfilePrompt[];
extern char addrLow_Pak_SelectProfilePromptWithSavePending[];
extern char addrLow_Pak_SelectPromptActionHeading[];
extern char addrLow_Pak_SelectPromptKindEight[];
extern char addrLow_Pak_SelectPromptKindEleven[];
extern char addrLow_Pak_SelectPromptKindFifteen[];
extern char addrLow_Pak_SelectPromptKindFour[];
extern char addrLow_Pak_SelectPromptKindFourteen[];
extern char addrLow_Pak_SelectPromptKindOne[];
extern char addrLow_Pak_SelectPromptKindSeven[];
extern char addrLow_Pak_SelectPromptKindSix[];
extern char addrLow_Pak_SelectPromptKindTen[];
extern char addrLow_Pak_SelectPromptKindThirteen[];
extern char addrLow_Pak_SelectPromptKindThree[];
extern char addrLow_Pak_SelectPromptKindTwelve[];
extern char addrLow_Pak_SelectPromptKindTwo[];
extern char addrLow_Pak_SelectPromptKindZero[];
extern char addrLow_Pak_SelectPromptTextGroupFive[];
extern char addrLow_Pak_SelectPromptTextGroupFour[];
extern char addrLow_Pak_SelectPromptTextGroupOne[];
extern char addrLow_Pak_SelectPromptTextGroupTwo[];
extern char addrLow_Pak_SetRecordType_Objectdata[];
extern char addrLow_Pak_StopMusicAndResetMatch_Objectdata[];
extern char addrLow_Pak_ToggleTextChoice_Objectdata[];
extern char addrLow_Pak_UpdateFirstVolumeLabel_Objectdata[];
extern char addrLow_Pak_UpdateProfileActionLabel[];
extern char addrLow_Pak_UpdateThirdVolumeLabel_Objectdata[];
extern char addrLow_Player_ConfigureAndProbeControllerPak_Objectdata[];
extern char addrLow_Player_ConfigureControllerPakMenu_Objectdata[];
extern char addrLow_Player_ConfigurePlayerMenuFlags_Objectdata[];
extern char addrLow_Player_DrawPulsingMenuSprite_Objectdata[];
extern char addrLow_Player_FormatPlayerPartnerStatus[];
extern char addrLow_Player_RespawnItemPlayer_Objectdata[];
extern char addrLow_Player_UpdatePlayerRespawnDelay_Objectdata[];
extern char addrLow_Setup_AppendNameCharacter_Objectdata[];
extern char addrLow_Setup_CommitPlayerName_Objectdata[];
extern char addrLow_Setup_DeleteNameCharacter_Objectdata[];
extern char addrLow_Setup_DrawNameCursor_Objectdata[];
extern char addrLow_Setup_HasActiveGameCounters_Objectdata[];
extern char addrLow_Setup_SetupNameSpinner_Objectdata[];
extern char addrLow_Setup_UpdateNameCursor_Objectdata[];
extern char addrLow_Snapshot_BeginBlockLoad[];
extern char addrLow_Snapshot_BeginProfileLoad[];
extern char addrLow_Snapshot_BeginProfileSave[];
extern char addrLow_Snapshot_BeginSnapshotSave[];
extern char addrLow_Snapshot_CheckEuropeanSaveAvailability[];
extern char addrLow_Snapshot_CloseNoteBrowser[];
extern char addrLow_Snapshot_HandleMenuAction[];
extern char addrLow_Snapshot_SelectNote[];
extern char addrLow_Snapshot_UpdateNoteLabel[];
extern char addrLow_Snapshot_UpdateSpaceLabel[];
extern char addrLow_Timer_CancelPendingOperation[];
extern char addrLow_Timer_CheckChangedMenuChannel[];
extern char addrLow_Timer_CheckMenuPakChange[];
extern char addrLow_Timer_ClearProfilePreview[];
extern char addrLow_Timer_DisableAlternatePrompt[];
extern char addrLow_Timer_DisablePreviewSelection[];
extern char addrLow_Timer_DispatchPreviewHandle[];
extern char addrLow_Timer_EnableAlternatePrompt[];
extern char addrLow_Timer_EnableProfilePreview[];
extern char addrLow_Timer_FormatPreviewDottedTriple[];
extern char addrLow_Timer_FormatPreviewPageCount[];
extern char addrLow_Timer_FormatPreviewValue[];
extern char addrLow_Timer_OpenSelectedPrompt[];
extern char addrLow_Timer_SetManagerHeading[];
extern char addrLow_Timer_UpdateAlternateActionLabel_Objectdata[];
extern char addrLow_Timer_UpdateAlternatePromptLabel[];
extern char addrLow_Timer_UpdateManagerChannelLabel[];
extern char addrLow_Timer_UpdateManagerStatus[];
extern char addrLow_Timer_UpdateOperationChoiceLabel[];
extern char addrLow_Timer_UpdateOwnerChannelLabel[];
extern char addrLow_Timer_UpdatePreviewDepthLabel[];
extern char addrLow_pakAllocateMenuSlotHandlers_[];
extern char g_earlierCMenuProfile_EnableControllerPakAndClearState[];
extern char g_earlierControllerReturnInitializeScreen1[];
extern char g_earlierMultiplayerDrawItem4[];
extern char g_earlierOptionBitsInitializeScreen1[];
extern char g_earlierPak_SelectPromptKindFive[];
extern char g_earlierPak_SelectPromptKindFiveVariant2[];
extern char g_earlierPak_SelectPromptTextGroupThree[];
extern char g_earlierPlayerOptionsSelectItem10[];
extern char g_earlierPlayerOptionsSelectItem11[];
extern char g_earlierPlayerOptionsSelectItem6[];
extern char g_earlierPlayerOptionsSelectItem7[];
extern char g_earlierPlayerOptionsSelectItem9[];
extern char g_earlierProfilePreviewUpdateItem3[];
extern char g_earlierProfilePreviewUpdateItem6[];
extern char g_earlierTimerPromptSelectItem9[];

struct {
    unsigned int resource;
    unsigned int count;
    unsigned int reserved[2];
    float origin[2];
    float scale[3];
    unsigned int width;
    unsigned int height;
    float angleStep;
} g_menuSpinningModelView = {
    1120, 11, { 0, 0 }, { -50.0f, -900.0f },
    { 2.0f, 2.0f, 2.0f }, 50, 80, 0.087266475f
};

float g_menuTenthStepRamp[16] = {
    -0.5f, -0.4f, -0.3f, -0.2f, -0.1f, 0.0f, 0.1f, 0.2f,
    0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f, 1.0f
};

EarlierOptionFlag g_optionFlagRows[12] = {
    { &g_earlierOptionWords[39], &g_earlierMenuLabels[326], 0x20, 1 },
    { &g_earlierOptionWords[35], &g_earlierMenuLabels[328], 0x80, 1 },
    { &g_earlierOptionWords[33], &g_earlierMenuLabels[329], 0x100, 1 },
    { &g_earlierOptionWords[30], &g_earlierMenuLabels[327], 0x40, 1 },
    { &g_earlierOptionWords[27], &g_earlierMenuLabels[330], 0x200, 1 },
    { &g_earlierOptionWords[22], &g_earlierMenuLabels[331], 0x400, 1 },
    { &g_earlierOptionWords[19], &g_earlierMenuLabels[332], 0x800, 1 },
    { &g_earlierOptionWords[17], &g_earlierMenuLabels[333], 0x1000, 1 },
    { &g_earlierOptionWords[14], &g_earlierMenuLabels[335], 0x4000, 1 },
    { &g_earlierOptionWords[11], &g_earlierMenuLabels[336], 0x8000, 1 },
    { &g_earlierOptionWords[5], g_earlierAllOptionsName, 0xFFFFFFFF, 1 },
    { &g_earlierOptionWords[0], g_earlierDefaultOptionsName, 0x400C7E0, 1 },
};

unsigned int g_codeEntryFlagsFill = 0x00010201;
unsigned int g_optionScreenPadding = 0;
unsigned int g_initialMenuPadding = 0;
unsigned int g_gameOverItemFlagsFill = 0x00010041;
unsigned int g_multiplayerItemFill[2] = { 0, 0x00024110 };
const void *g_controllerReturnCallbackFill = addrLow_Setup_SetupNameSpinner_Objectdata;
unsigned int g_sceneMaskPadding[2] = { 0, 0 };
unsigned int g_playerOptionParameterFill[2] = { 0, 0x10E00001 };
unsigned int g_nameSpinnerPadding[3] = { 0, 0, 0 };
char g_menuAmmoMemberNameFragment[8] = "m_pAmmoI";
float g_menuPiAndHalfPi[2] = { 3.1415927f, 1.5707964f };

extern EarlierMenuScreen g_earlierSavedProfileScreens[1];
extern EarlierMenuScreen g_earlierOwnerPakScreens[2];
extern EarlierMenuScreen g_earlierMatchSetupScreens[1];
extern EarlierMenuScreen g_earlierInitialPlayersScreens[1];
extern EarlierMenuScreen g_earlierPlayerOptionsScreens[1];
extern EarlierMenuScreen g_earlierSceneMaskScreens[1];

EarlierMenuItem g_earlierSnapshotItems[22] = {
    { 1, 0, 0x90000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000041, 0, 10, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[82], addrLow_Menu_DrawMenuItemLabel, addrLow_Timer_UpdateOwnerChannelLabel, 0, 0 },
    { 0, 0, 0x10041, 0, -8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[104], addrLow_Menu_DrawMenuItemLabel, addrLow_Timer_UpdateOperationChoiceLabel, 0, 0 },
    { 0, 0, 0x11001, 0, 6, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[83], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[84], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[85], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[86], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[87], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[88], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[89], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[90], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[91], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[92], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[93], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[94], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[95], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[96], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[97], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[98], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 3, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Snapshot_UpdateSpaceLabel, 0, 0 },
    { 0, 0, 0x10041, 0, 10, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Timer_UpdateManagerChannelLabel, addrLow_Snapshot_HandleMenuAction, 0 },
    { 0, 0, 0x10041, 0, 4, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[108], addrLow_Menu_DrawMenuItemLabel, addrLow_Timer_SetManagerHeading, addrLow_Snapshot_CloseNoteBrowser, 0 },
};

EarlierMenuScreen g_earlierSnapshotScreens[5] = {
    { g_earlierSnapshotItems, sizeof(g_earlierSnapshotItems) / sizeof(g_earlierSnapshotItems[0]), 0, addrLow_Snapshot_BeginProfileLoad, 0, addrLow_Menu_DrawMenuEntries, addrLow_Timer_CheckMenuPakChange, 21, 0, 0, 0, 0 },
    { g_earlierSnapshotItems, sizeof(g_earlierSnapshotItems) / sizeof(g_earlierSnapshotItems[0]), 0, addrLow_Snapshot_BeginProfileSave, 0, addrLow_Menu_DrawMenuEntries, addrLow_Timer_CheckMenuPakChange, 20, 0, 0, 0, 0 },
    { g_earlierSnapshotItems, sizeof(g_earlierSnapshotItems) / sizeof(g_earlierSnapshotItems[0]), 0, addrLow_Snapshot_BeginBlockLoad, 0, addrLow_Menu_DrawMenuEntries, addrLow_Timer_CheckChangedMenuChannel, 21, 0, 0, 0, 0 },
    { g_earlierSnapshotItems, sizeof(g_earlierSnapshotItems) / sizeof(g_earlierSnapshotItems[0]), 0, addrLow_Snapshot_BeginSnapshotSave, 0, addrLow_Menu_DrawMenuEntries, addrLow_Timer_CheckChangedMenuChannel, 20, 0, 0, 0, 0 },
    { g_earlierSnapshotItems, sizeof(g_earlierSnapshotItems) / sizeof(g_earlierSnapshotItems[0]), 0, addrLow_Snapshot_CheckEuropeanSaveAvailability, 0, addrLow_Menu_DrawMenuEntries, addrLow_Timer_UpdateManagerStatus, 20, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierTimerPromptItems[10] = {
    { 1, 0, 0x90000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000801, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[129], addrLow_Menu_DrawMenuItemLabel, addrLow_Timer_UpdateAlternatePromptLabel, 0, 0 },
    { 0, 0, 0x10041, 0, 20, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Timer_DispatchPreviewHandle, 0, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[136], addrLow_Menu_DrawMenuItemLabel, addrLow_Timer_FormatPreviewDottedTriple, 0, 0 },
    { 0, 0, 0x10041, 0, 10, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Timer_UpdatePreviewDepthLabel, 0, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[134], addrLow_Menu_DrawMenuItemLabel, addrLow_Timer_FormatPreviewPageCount, 0, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[135], addrLow_Menu_DrawMenuItemLabel, addrLow_Timer_FormatPreviewValue, 0, 0 },
    { 0, 0, 0x10041, 0, 20, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[146], addrLow_Menu_DrawMenuItemLabel, addrLow_Timer_UpdateAlternateActionLabel_Objectdata, 0, 0 },
    { 0, 0, 0x10040, 125, 10, { 0, 1, 0, 0 }, (int)&g_earlierMenuLabels[306], addrLow_Menu_DrawMenuItemLabel, 0, g_earlierTimerPromptSelectItem9, 0 },
    { 0, 0, 0x24040, 10, 0, { 255, 0, 0, 0 }, (int)&g_earlierMenuLabels[307], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Timer_OpenSelectedPrompt, 0 },
};

EarlierMenuScreen g_earlierTimerPromptScreens[2] = {
    { g_earlierTimerPromptItems, sizeof(g_earlierTimerPromptItems) / sizeof(g_earlierTimerPromptItems[0]), 0, addrLow_Timer_EnableAlternatePrompt, 0, addrLow_Menu_DrawMenuEntries, 0, 8, 0, 0, 0, 0 },
    { g_earlierTimerPromptItems, sizeof(g_earlierTimerPromptItems) / sizeof(g_earlierTimerPromptItems[0]), 0, addrLow_Timer_DisableAlternatePrompt, 0, addrLow_Menu_DrawMenuEntries, 0, 9, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierProfilePreviewItems[9] = {
    { 1, 0, 0x90000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000021, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[137], addrLow_Menu_DrawMenuItemLabel, g_earlierPak_SelectPromptKindFive, 0, 0 },
    { 0, 0, 0x10041, 0, 50, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, g_earlierProfilePreviewUpdateItem3, 0, 0 },
    { 0, 0, 0x10041, 0, 2, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[143], addrLow_Menu_DrawMenuItemLabel, addrLow_Menu_FormatLocalizedPakStatus, 0, 0 },
    { 0, 0, 0x10041, 0, 2, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[144], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_FormatPreviewFourDigitValue, 0, 0 },
    { 0, 0, 0x10041, 0, 2, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[145], addrLow_Menu_DrawMenuItemLabel, g_earlierProfilePreviewUpdateItem6, 0, 0 },
    { 0, 0, 0x10041, 0, 16, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[146], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_UpdateProfileActionLabel, 0, 0 },
    { 0, 0, 0x10040, 125, 10, { 0, 1, 0, 0 }, (int)&g_earlierMenuLabels[306], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Pak_ConfirmProfileOrDeleteNote, 0 },
    { 0, 0, 0x24040, 10, 0, { 255, 0, 0, 0 }, (int)&g_earlierMenuLabels[307], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Pak_OpenProfileActionPrompt, 0 },
};

EarlierMenuScreen g_earlierProfilePreviewScreens[3] = {
    { g_earlierProfilePreviewItems, sizeof(g_earlierProfilePreviewItems) / sizeof(g_earlierProfilePreviewItems[0]), 0, addrLow_Timer_EnableProfilePreview, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierProfilePreviewItems, sizeof(g_earlierProfilePreviewItems) / sizeof(g_earlierProfilePreviewItems[0]), 0, addrLow_Timer_ClearProfilePreview, 0, addrLow_Menu_DrawMenuEntries, 0, 8, 0, 0, 0, 0 },
    { g_earlierProfilePreviewItems, sizeof(g_earlierProfilePreviewItems) / sizeof(g_earlierProfilePreviewItems[0]), 0, addrLow_Timer_DisablePreviewSelection, 0, addrLow_Menu_DrawMenuEntries, 0, 8, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierPakPromptItems[8] = {
    { 1, 0, 0x90000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000021, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_SelectPromptActionHeading, 0, 0 },
    { 0, 0, 0x10041, 0, 30, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_SelectPromptTextGroupOne, 0, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_SelectPromptTextGroupTwo, 0, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, g_earlierPak_SelectPromptTextGroupThree, 0, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_SelectPromptTextGroupFour, 0, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_SelectPromptTextGroupFive, 0, 0 },
    { 0, 0, 0x10041, 0, 25, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[151], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_SelectModalPromptLabel, addrLow_Pak_ClosePromptByKind, 0 },
};

EarlierMenuScreen g_earlierPakPromptScreens[17] = {
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindZero, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindOne, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindTwo, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindThree, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindFour, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, g_earlierPak_SelectPromptKindFiveVariant2, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindSix, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindSeven, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindEight, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectProfilePrompt, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectProfilePromptWithSavePending, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindTen, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindEleven, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindTwelve, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindFifteen, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindThirteen, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindFourteen, 0, addrLow_Menu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierPakHeadingItems[8] = {
    { 1, 0, 0x90000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000021, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[233], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10041, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_SelectOperationHeading, 0, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_SelectOperationDescription, 0, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_FormatOperationChannelLabel, 0, 0 },
    { 0, 0, 0x10041, 0, 20, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[240], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Pak_OpenPakChannel, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[241], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Pak_OpenPakStatusPrompt, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_SelectPakLoadHeading, addrLow_Pak_CancelPakAction, 0 },
};

EarlierMenuScreen g_earlierPakHeadingScreens[2] = {
    { g_earlierPakHeadingItems, sizeof(g_earlierPakHeadingItems) / sizeof(g_earlierPakHeadingItems[0]), 0, addrLow_Pak_EnableOperationHeading, 0, addrLow_Menu_DrawMenuEntries, addrLow_Pak_CheckOperationPakChange, 7, 0, 0, 0, 0 },
    { g_earlierPakHeadingItems, sizeof(g_earlierPakHeadingItems) / sizeof(g_earlierPakHeadingItems[0]), 0, addrLow_Pak_DisableOperationHeading, 0, addrLow_Menu_DrawMenuEntries, addrLow_Pak_CheckOperationPakChange, 5, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierPakOperationItems[8] = {
    { 1, 0, 0x90000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000801, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_SelectPakOperationTextOne, 0, 0 },
    { 0, 0, 0x10041, 0, 35, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Frontend_SelectPakOperationTextTwo, 0, 0 },
    { 0, 0, 0x10041, 0, 4, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Frontend_SelectPakOperationTextThree, 0, 0 },
    { 0, 0, 0x10041, 0, 4, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Frontend_SelectPakOperationTextFour, 0, 0 },
    { 0, 0, 0x10041, 0, 4, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Frontend_SelectPakOperationTextFive, 0, 0 },
    { 0, 0, 0x12001, 0, 35, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[272], addrLow_Menu_DrawMenuItemLabel, addrLow_Frontend_SelectPakConfirmationLabel, addrLow_Pak_ConfirmPendingOperation, 0 },
    { 0, 0, 0x12001, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[273], addrLow_Menu_DrawMenuItemLabel, addrLow_Menu_SelectEuropeanPakActionLabel, addrLow_Timer_CancelPendingOperation, 0 },
};

EarlierMenuScreen g_earlierPakOperationScreens[5] = {
    { g_earlierPakOperationItems, sizeof(g_earlierPakOperationItems) / sizeof(g_earlierPakOperationItems[0]), 0, addrLow_Pak_SelectPakOperationZero, 0, addrLow_Menu_DrawMenuEntries, addrLow_Menu_SelectPakOperationActionLabel, 7, 0, 0, 0, 0 },
    { g_earlierPakOperationItems, sizeof(g_earlierPakOperationItems) / sizeof(g_earlierPakOperationItems[0]), 0, addrLow_Pak_SelectPakOperationOne, 0, addrLow_Menu_DrawMenuEntries, addrLow_Menu_SelectPakOperationActionLabel, 7, 0, 0, 0, 0 },
    { g_earlierPakOperationItems, sizeof(g_earlierPakOperationItems) / sizeof(g_earlierPakOperationItems[0]), 0, addrLow_Pak_SelectPakOperationTwo, 0, addrLow_Menu_DrawMenuEntries, addrLow_Menu_SelectPakOperationActionLabel, 7, 0, 0, 0, 0 },
    { g_earlierPakOperationItems, sizeof(g_earlierPakOperationItems) / sizeof(g_earlierPakOperationItems[0]), 0, addrLow_Pak_SelectPakOperationThree, 0, addrLow_Menu_DrawMenuEntries, addrLow_Menu_SelectPakOperationActionLabel, 7, 0, 0, 0, 0 },
    { g_earlierPakOperationItems, sizeof(g_earlierPakOperationItems) / sizeof(g_earlierPakOperationItems[0]), 0, addrLow_Pak_SelectPakOperationFour, 0, addrLow_Menu_DrawMenuEntries, addrLow_Menu_SelectPakOperationActionLabel, 7, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierCodeEntryItems[33] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000801, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[311], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x210041, 0, 20, { 0, 0, 255, 1 }, (int)g_earlierCodeEntryText, addrLow_Encoded_DrawTextEntryCursor_Objectdata, addrLow_Encoded_UpdateTextEntryCursor_Objectdata, addrLow_Encoded_TextEntryReturnZero_Objectdata, 0 },
    { 0, 0, 0x10050, 80, 20, { 6, 1, 255, 7 }, (int)&g_earlierMenuKeys[0], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 254, 7 }, (int)&g_earlierMenuKeys[1], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 253, 7 }, (int)&g_earlierMenuKeys[2], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 252, 7 }, (int)&g_earlierMenuKeys[3], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 251, 7 }, (int)&g_earlierMenuKeys[4], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 250, 7 }, (int)&g_earlierMenuKeys[5], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 250, 249, 7 }, (int)&g_earlierMenuKeys[6], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x10050, 80, 8, { 6, 1, 249, 7 }, (int)&g_earlierMenuKeys[7], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[8], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[9], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[10], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[11], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[12], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 250, 249, 7 }, (int)&g_earlierMenuKeys[13], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x10050, 80, 8, { 6, 1, 249, 7 }, (int)&g_earlierMenuKeys[14], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[15], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[16], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[17], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[18], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[19], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 250, 249, 7 }, (int)&g_earlierMenuKeys[20], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x10050, 80, 8, { 6, 1, 249, 8 }, (int)&g_earlierMenuKeys[21], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[22], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 6 }, (int)&g_earlierMenuKeys[23], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 5 }, (int)&g_earlierMenuKeys[24], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 4 }, (int)&g_earlierMenuKeys[25], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_InsertTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 3 }, (int)&g_earlierMenuKeys[37], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_DeletePreviousTextEntryCharacter_Objectdata, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 250, 249, 2 }, (int)&g_earlierMenuKeys[38], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Encoded_ApplyCheatCode_Objectdata, 0 },
    { 0, 0, 0x11001, 0, 20, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Encoded_SetTextEntryResultLabel, 0, 0 },
    { 0, 0, 0x310201, 0, 24, { 0, 0, 254, 226 }, (int)&g_earlierMenuLabels[315], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Menu_TryCreateMenu, 0 },
};

EarlierMenuScreen g_earlierCodeEntryScreens[1] = {
    { g_earlierCodeEntryItems, sizeof(g_earlierCodeEntryItems) / sizeof(g_earlierCodeEntryItems[0]), 0, addrLow_Encoded_ResetTextEntryResult_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 2, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierOptionBitsItems[20] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000021, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[308], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x411001, 0, 12, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[349], addrLow_Menu_DrawMenuItemLabel, addrLow_Option_UpdateOptionBit0Item_Objectdata, addrLow_Pak_ToggleTextChoice_Objectdata, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[351], addrLow_Menu_DrawMenuItemLabel, addrLow_Option_UpdateOptionInfiniteLivesItem, addrLow_Option_ToggleOptionInfiniteLives, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[353], addrLow_Menu_DrawMenuItemLabel, addrLow_Option_UpdateOptionBit2Item_Objectdata, addrLow_Option_ToggleOptionBit2_Objectdata, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[355], addrLow_Menu_DrawMenuItemLabel, addrLow_Option_UpdateOptionBit3Item_Objectdata, addrLow_Option_ToggleOptionBit3_Objectdata, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[357], addrLow_Menu_DrawMenuItemLabel, addrLow_Option_UpdateOptionBit4Item_Objectdata, addrLow_Option_ToggleOptionBit4_Objectdata, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[359], addrLow_Menu_DrawMenuItemLabel, addrLow_Option_UpdateOptionBit5Item_Objectdata, addrLow_Option_ToggleOptionBit5_Objectdata, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[361], addrLow_Menu_DrawMenuItemLabel, addrLow_Option_UpdateOptionBit6Item_Objectdata, addrLow_Option_ToggleOptionBit6_Objectdata, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[365], addrLow_Menu_DrawMenuItemLabel, addrLow_Option_UpdateOptionBit8Item_Objectdata, addrLow_Option_ToggleOptionBit8_Objectdata, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[363], addrLow_Menu_DrawMenuItemLabel, addrLow_Option_UpdateOptionBit7Item_Objectdata, g_earlierCMenuProfile_EnableControllerPakAndClearState, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[367], addrLow_Menu_DrawMenuItemLabel, addrLow_Option_UpdateOptionBit9Item_Objectdata, addrLow_Option_ToggleOptionBit9_Objectdata, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[369], addrLow_Menu_DrawMenuItemLabel, addrLow_Option_UpdateOptionBit10Item_Objectdata, addrLow_Option_ToggleOptionBit10_Objectdata, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[371], addrLow_Menu_DrawMenuItemLabel, addrLow_Option_UpdateOptionBit11Item_Objectdata, addrLow_Option_ToggleOptionBit11_Objectdata, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[373], addrLow_Menu_DrawMenuItemLabel, addrLow_Option_UpdateOptionBit12Item_Objectdata, addrLow_Option_ToggleOptionBit12_Objectdata, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[375], addrLow_Menu_DrawMenuItemLabel, addrLow_Option_UpdateOptionBit13Item_Objectdata, addrLow_Option_ToggleOptionBit13_Objectdata, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[377], addrLow_Menu_DrawMenuItemLabel, addrLow_Option_UpdateOptionBit14Item_Objectdata, addrLow_Option_ToggleOptionBit14_Objectdata, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[379], addrLow_Menu_DrawMenuItemLabel, addrLow_Option_UpdateOptionBit15Item_Objectdata, addrLow_Option_ToggleOptionBit15_Objectdata, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Menu_SetSelectedLevelLabel, addrLow_Encoded_HandleUnlockedLevelSelection_Objectdata, 0 },
    { 0, 0, 0x201, 0, 192, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[315], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Menu_TryCreateMenu, 0 },
};

EarlierMenuScreen g_earlierOptionBitsScreens[1] = {
    { g_earlierOptionBitsItems, sizeof(g_earlierOptionBitsItems) / sizeof(g_earlierOptionBitsItems[0]), 0, g_earlierOptionBitsInitializeScreen1, 0, addrLow_Menu_DrawMenuEntries, 0, 19, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierRulesItems[3] = {
    { 0, 0, 0x21, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[316], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10081, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[306], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Items_ForwardRulesLock, 0 },
    { 0, 0, 0x10081, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[307], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Items_HandleSessionOptionPage, 0 },
};

EarlierMenuScreen g_earlierRulesScreens[1] = {
    { g_earlierRulesItems, sizeof(g_earlierRulesItems) / sizeof(g_earlierRulesItems[0]), 0, 0, 0, addrLow_Menu_DrawMenuEntries, 0, 1, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierControllerProfileItems[8] = {
    { 0, 0, 0x11001, 0, 0, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[52], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[53], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[54], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[55], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[56], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[57], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[58], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[51], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_CMenuProfile_ResetPlayerControllerProfile_Objectdata, 0 },
};

EarlierMenuScreen g_earlierControllerProfileScreens[1] = {
    { g_earlierControllerProfileItems, sizeof(g_earlierControllerProfileItems) / sizeof(g_earlierControllerProfileItems[0]), 0, 0, 0, addrLow_Menu_DrawMenuEntries, addrLow_CMenuProfile_HasRoundProgress, 7, 0, 0, 0, &g_earlierSavedProfileScreens[0] },
};

EarlierMenuItem g_earlierSavedProfileItems[5] = {
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 2 }, (int)&g_earlierMenuLabels[40], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_CMenuProfile_OpenPrimaryProfileMenu_Objectdata, 0 },
    { 0, 0, 0x10101, 0, 8, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[41], addrLow_Menu_DrawMenuItemLabel, addrLow_CMenuProfile_BindSelectedDebugField_Objectdata, 0, 0 },
    { 0, 0, 0x411001, 0, 8, { 0, 0, 254, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_CMenuProfile_FormatProfileQuantityLabel_Objectdata, addrLow_CMenuProfile_AdjustControllerSelection_Objectdata, 0 },
    { 0, 0, 0x411001, 0, 2, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[48], addrLow_Menu_DrawMenuItemLabel, addrLow_CMenuProfile_UpdateProfileModeLabel_Objectdata, addrLow_CMenuProfile_ToggleProfileMode_Objectdata, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[51], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_CMenuProfile_OpenSecondaryProfileMenu_Objectdata, 0 },
};

EarlierMenuScreen g_earlierSavedProfileScreens[1] = {
    { g_earlierSavedProfileItems, sizeof(g_earlierSavedProfileItems) / sizeof(g_earlierSavedProfileItems[0]), 0, 0, 0, addrLow_Menu_DrawMenuEntries, addrLow_CMenuProfile_HasSavedRoundProgress_Objectdata, 4, 0, 0, 0, &g_earlierOwnerPakScreens[0] },
};

EarlierMenuItem g_earlierOwnerPakItems[3] = {
    { 1, 0, 0x30000000, 0, 0, { 0, 0, 255, 1 }, 903, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 3, 0, 0x410021, 0, 0, { 0, 0, 255, 1 }, (int)&g_menuSpinningModelView, addrLow_Menu_DrawMenuModel_Objectdata, addrLow_CMenuProfile_GameSpeedReturnZero_Objectdata, addrLow_CMenuProfile_UpdatePlayerAnimationChoice_Objectdata, 0 },
    { 0, 0, 0x10081, 0, 25, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[39], addrLow_Menu_DrawMenuItemLabel, addrLow_CMenuProfile_ProfileModeReturnZero, addrLow_CMenuProfile_OpenTimedPlayerDialog_Objectdata, 0 },
};

EarlierMenuScreen g_earlierOwnerPakScreens[2] = {
    { g_earlierOwnerPakItems, sizeof(g_earlierOwnerPakItems) / sizeof(g_earlierOwnerPakItems[0]), 0, addrLow_CMenuProfile_EnableOwnerControllerPak_Objectdata, 0, addrLow_Menu_DrawMenuEntries, addrLow_CMenuProfile_HasProfileRoundProgress_Objectdata, 1, 0, 0, 0, 0 },
    { g_earlierOwnerPakItems, sizeof(g_earlierOwnerPakItems) / sizeof(g_earlierOwnerPakItems[0]), 0, addrLow_CMenuProfile_EnableControllerPakAndClearState_Objectdata, 0, addrLow_Menu_DrawMenuEntries, addrLow_CMenuProfile_HasProfileRoundProgress_Objectdata, 1, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierProfileDialogItems[4] = {
    { 1, 0, 0x30000000, 0, 0, { 0, 0, 255, 1 }, 903, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x10081, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[60], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10101, 0, 12, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[61], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_CMenuProfile_OpenPrimaryPlayerDialog_Objectdata, 0 },
    { 0, 0, 0x10101, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[62], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_CMenuProfile_OpenAlternatePlayerDialog_Objectdata, 0 },
};

EarlierMenuScreen g_earlierProfileDialogScreens[1] = {
    { g_earlierProfileDialogItems, sizeof(g_earlierProfileDialogItems) / sizeof(g_earlierProfileDialogItems[0]), 0, 0, 0, addrLow_Menu_DrawMenuEntries, addrLow_CMenuProfile_HasDialogRoundProgress_Objectdata, 2, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierSessionOptionsItems[11] = {
    { 1, 0, 0x10000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000201, 0, 12, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[477], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x410041, 0, 30, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectOptionRowLabel, addrLow_Initial_ToggleMenuRowOption_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectOptionRowLabel, addrLow_Initial_ToggleMenuRowOption_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectOptionRowLabel, addrLow_Initial_ToggleMenuRowOption_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectOptionRowLabel, addrLow_Initial_ToggleMenuRowOption_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectOptionRowLabel, addrLow_Initial_ToggleMenuRowOption_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectOptionRowLabel, addrLow_Initial_ToggleMenuRowOption_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectOptionRowLabel, addrLow_Initial_ToggleMenuRowOption_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectOptionRowLabel, addrLow_Initial_ToggleMenuRowOption_Objectdata, 0 },
    { 0, 0, 0x10201, 0, 45, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[315], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Menu_TryCreateMenu, 0 },
};

EarlierMenuScreen g_earlierSessionOptionsScreens[1] = {
    { g_earlierSessionOptionsItems, sizeof(g_earlierSessionOptionsItems) / sizeof(g_earlierSessionOptionsItems[0]), 0, 0, 0, addrLow_Menu_DrawMenuEntries, 0, 10, 0, 0, 0, &g_earlierMatchSetupScreens[0] },
};

EarlierMenuItem g_earlierMatchSetupItems[4] = {
    { 1, 0, 0x10000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000021, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[434], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10081, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[477], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Initial_OpenMatchSetupMenu_Objectdata, 0 },
    { 0, 0, 0x10201, 0, 56, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[315], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Menu_TryCreateMenu, 0 },
};

EarlierMenuScreen g_earlierMatchSetupScreens[1] = {
    { g_earlierMatchSetupItems, sizeof(g_earlierMatchSetupItems) / sizeof(g_earlierMatchSetupItems[0]), 0, 0, 0, addrLow_Menu_DrawMenuEntries, 0, 2, 0, 0, 0, &g_earlierInitialPlayersScreens[0] },
};

EarlierMenuItem g_earlierInitialPakItems[5] = {
    { 1, 0, 0x10000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000801, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[430], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10081, 0, 54, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[431], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Initial_OpenDialogWithControllerPak, 0 },
    { 0, 0, 0x10081, 0, 4, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[432], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Initial_OpenDialogAfterTimerReset_Objectdata, 0 },
    { 0, 0, 0x10201, 0, 73, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[37], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Initial_RequestTransitionWithPakDisabled_Objectdata, 0 },
};

EarlierMenuScreen g_earlierInitialPakScreens[2] = {
    { g_earlierInitialPakItems, sizeof(g_earlierInitialPakItems) / sizeof(g_earlierInitialPakItems[0]), 0, addrLow_Initial_ProbeMenuControllerPak_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 2, 0, 0, 0, 0 },
    { g_earlierInitialPakItems, sizeof(g_earlierInitialPakItems) / sizeof(g_earlierInitialPakItems[0]), 0, addrLow_Initial_EnableMenuControllerPak_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 2, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierInitialBackdropItems[1] = {
    { 1, 0, 0x10000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
};

EarlierMenuScreen g_earlierInitialBackdropScreens[1] = {
    { g_earlierInitialBackdropItems, sizeof(g_earlierInitialBackdropItems) / sizeof(g_earlierInitialBackdropItems[0]), 0, 0, 0, addrLow_Menu_DrawMenuEntries, 0, 2, 0, 0, 0, &g_earlierInitialPlayersScreens[0] },
};

EarlierMenuItem g_earlierInitialPlayersItems[7] = {
    { 1, 0, 0x10000000, 0, 0, { 0, 0, 255, 1 }, 900, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x81, 0, 30, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[430], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Initial_SelectInitialController_Objectdata, 0 },
    { 0, 0, 0x10081, 0, 12, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[433], addrLow_Menu_DrawMenuItemLabel, addrLow_Initial_UpdateMultiplayerAvailability, addrLow_Initial_OpenLocalPlayerSetup_Objectdata, 0 },
    { 0, 0, 0x10081, 0, 12, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[311], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Initial_OpenDialogTopRow_eu, 0 },
    { 0, 0, 0x10081, 0, 12, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[504], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Initial_OpenDialogMiddleRow_eu, 0 },
    { 0, 0, 0x10081, 0, 12, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[503], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Initial_OpenDialogBottomRow_eu, 0 },
    { 0, 0, 0x10081, 0, 12, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[507], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Initial_OpenTrackPreviewMenu_Objectdata, 0 },
};

EarlierMenuScreen g_earlierInitialPlayersScreens[1] = {
    { g_earlierInitialPlayersItems, sizeof(g_earlierInitialPlayersItems) / sizeof(g_earlierInitialPlayersItems[0]), 0, 0, 0, addrLow_Menu_DrawMenuEntries, 0, 1, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierGameOverItems[2] = {
    { 1, 0, 0, 0, 0, { 0, 0, 0, 0 }, 100, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x89, 0, 40, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[592], addrLow_Menu_DrawMenuItemLabel, addrLow_Multi_DecreaseGameOverTimer_Objectdata, 0, 0 },
};

EarlierMenuScreen g_earlierGameOverScreens[1] = {
    { g_earlierGameOverItems, sizeof(g_earlierGameOverItems) / sizeof(g_earlierGameOverItems[0]), 0, addrLow_Initial_ResetPlayerGameOverTimer_Objectdata, 0, addrLow_Menu_DrawMenuEntries, addrLow_Multi_CompleteGameOverDelay_Objectdata, 1, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierMultiplayerItems[49] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000801, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[76], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10080, 35, 22, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[533], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2000, g_earlierMultiplayerDrawItem4, 0, 0, 0x10D60000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2000, g_earlierMultiplayerDrawItem4, 0, 0, 0x10D60001 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2000, g_earlierMultiplayerDrawItem4, 0, 0, 0x10D60002 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2001, g_earlierMultiplayerDrawItem4, 0, 0, 0x10E00000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2001, g_earlierMultiplayerDrawItem4, 0, 0, 0x10E00001 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2001, g_earlierMultiplayerDrawItem4, 0, 0, 0x10E00002 },
    { 1, 0, 0x24010, 41, 0, { 0, 0, 0, 0 }, 2020, g_earlierMultiplayerDrawItem4, 0, 0, 0x11080000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2080, g_earlierMultiplayerDrawItem4, 0, 0, 0x11940000 },
    { 0, 0, 0x10080, 35, 3, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[534], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2002, g_earlierMultiplayerDrawItem4, 0, 0, 0x10EA0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2002, g_earlierMultiplayerDrawItem4, 0, 0, 0x10EA0001 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2002, g_earlierMultiplayerDrawItem4, 0, 0, 0x10EA0002 },
    { 1, 0, 0x24010, 60, 0, { 0, 0, 0, 0 }, 2061, g_earlierMultiplayerDrawItem4, 0, 0, 0x11320000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2041, g_earlierMultiplayerDrawItem4, 0, 0, 0x111E0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2021, g_earlierMultiplayerDrawItem4, 0, 0, 0x11090000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2080, g_earlierMultiplayerDrawItem4, 0, 0, 0x11940001 },
    { 0, 0, 0x10080, 35, 3, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[535], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2003, g_earlierMultiplayerDrawItem4, 0, 0, 0x10F40000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2003, g_earlierMultiplayerDrawItem4, 0, 0, 0x10F40001 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2003, g_earlierMultiplayerDrawItem4, 0, 0, 0x10F40002 },
    { 1, 0, 0x24010, 60, 0, { 0, 0, 0, 0 }, 2063, g_earlierMultiplayerDrawItem4, 0, 0, 0x11300000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2040, g_earlierMultiplayerDrawItem4, 0, 0, 0x111C0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2022, g_earlierMultiplayerDrawItem4, 0, 0, 0x110A0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2080, g_earlierMultiplayerDrawItem4, 0, 0, 0x11940002 },
    { 0, 0, 0x10080, 35, 3, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[536], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2004, g_earlierMultiplayerDrawItem4, 0, 0, 0x10FE0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2004, g_earlierMultiplayerDrawItem4, 0, 0, 0x10FE0001 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2004, g_earlierMultiplayerDrawItem4, 0, 0, 0x10FE0002 },
    { 1, 0, 0x24010, 60, 0, { 0, 0, 0, 0 }, 2062, g_earlierMultiplayerDrawItem4, 0, 0, 0x11340000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2044, g_earlierMultiplayerDrawItem4, 0, 0, 0x11200000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2023, g_earlierMultiplayerDrawItem4, 0, 0, 0x110B0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2080, g_earlierMultiplayerDrawItem4, 0, 0, 0x11940003 },
    { 0, 0, 0x10080, 35, 3, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[537], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2004, g_earlierMultiplayerDrawItem4, 0, 0, 0x10FE0003 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2004, g_earlierMultiplayerDrawItem4, 0, 0, 0x10FE0004 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2004, g_earlierMultiplayerDrawItem4, 0, 0, 0x10FE0005 },
    { 1, 0, 0x24010, 60, 0, { 0, 0, 0, 0 }, 2060, g_earlierMultiplayerDrawItem4, 0, 0, 0x11330000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2043, g_earlierMultiplayerDrawItem4, 0, 0, 0x111F0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2024, g_earlierMultiplayerDrawItem4, 0, 0, 0x110C0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2080, g_earlierMultiplayerDrawItem4, 0, 0, 0x11940004 },
    { 0, 0, 0x10080, 35, 3, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[538], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 1, 0, 0x24010, 117, 0, { 0, 0, 0, 0 }, 2064, g_earlierMultiplayerDrawItem4, 0, 0, 0x11310000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2042, g_earlierMultiplayerDrawItem4, 0, 0, 0x111D0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2025, g_earlierMultiplayerDrawItem4, 0, 0, 0x110D0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2080, g_earlierMultiplayerDrawItem4, 0, 0, 0x11940005 },
    { 0, 0, 0x10081, 0, 30, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[77], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Multi_CreateMenuWithDefaultMusicGain_Objectdata, 0 },
};

EarlierMenuScreen g_earlierMultiplayerScreens[1] = {
    { g_earlierMultiplayerItems, sizeof(g_earlierMultiplayerItems) / sizeof(g_earlierMultiplayerItems[0]), 0, addrLow_Multi_EmptyItemHook_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 48, 0, 0, 0, &g_earlierPlayerOptionsScreens[0] },
};

EarlierMenuItem g_earlierControllerReturnItems[1] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
};

EarlierMenuScreen g_earlierControllerReturnScreens[2] = {
    { g_earlierControllerReturnItems, sizeof(g_earlierControllerReturnItems) / sizeof(g_earlierControllerReturnItems[0]), 0, g_earlierControllerReturnInitializeScreen1, 0, addrLow_Menu_DrawMenuEntries, 0, 9, 0, 0, 0, &g_earlierSceneMaskScreens[0] },
    { g_earlierControllerReturnItems, sizeof(g_earlierControllerReturnItems) / sizeof(g_earlierControllerReturnItems[0]), 0, addrLow_Items_PrepareControllerReturn_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 9, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierPlayerOneItems[3] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x401, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[394], addrLow_Menu_DrawMenuItemLabel, addrLow_Player_FormatPlayerPartnerStatus, 0, 0 },
    { 1, 0, 0x20010001, 0, 0, { 0, 0, 0, 1 }, 301, addrLow_Player_DrawPulsingMenuSprite_Objectdata, 0, addrLow_Player_RespawnItemPlayer_Objectdata, 0 },
};

EarlierMenuItem g_earlierPlayerTwoItems[3] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x401, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[402], addrLow_Menu_DrawMenuItemLabel, addrLow_Player_FormatPlayerPartnerStatus, 0, 0 },
    { 1, 0, 0x20010001, -20, 0, { 236, 0, 0, 1 }, 301, addrLow_Player_DrawPulsingMenuSprite_Objectdata, 0, addrLow_Player_RespawnItemPlayer_Objectdata, 0 },
};

EarlierMenuItem g_earlierPlayerThreeItems[3] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x401, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[410], addrLow_Menu_DrawMenuItemLabel, addrLow_Player_FormatPlayerPartnerStatus, 0, 0 },
    { 1, 0, 0x20010001, 0, 0, { 0, 0, 0, 1 }, 301, addrLow_Player_DrawPulsingMenuSprite_Objectdata, 0, addrLow_Player_RespawnItemPlayer_Objectdata, 0 },
};

EarlierMenuItem g_earlierPlayerFourItems[3] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x401, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[418], addrLow_Menu_DrawMenuItemLabel, addrLow_Player_FormatPlayerPartnerStatus, 0, 0 },
    { 1, 0, 0x20010001, 0, 0, { 0, 0, 0, 1 }, 301, addrLow_Player_DrawPulsingMenuSprite_Objectdata, 0, addrLow_Player_RespawnItemPlayer_Objectdata, 0 },
};

EarlierMenuScreen g_earlierPlayerScreens[12] = {
    { g_earlierPlayerOneItems, sizeof(g_earlierPlayerOneItems) / sizeof(g_earlierPlayerOneItems[0]), 0, addrLow_Player_ConfigurePlayerMenuFlags_Objectdata, 0, addrLow_Menu_DrawMenuEntries, addrLow_Player_UpdatePlayerRespawnDelay_Objectdata, 2, 0, 0, 0, 0 },
    { g_earlierPlayerTwoItems, sizeof(g_earlierPlayerTwoItems) / sizeof(g_earlierPlayerTwoItems[0]), 0, addrLow_Player_ConfigurePlayerMenuFlags_Objectdata, 0, addrLow_Menu_DrawMenuEntries, addrLow_Player_UpdatePlayerRespawnDelay_Objectdata, 2, 0, 0, 0, 0 },
    { g_earlierPlayerThreeItems, sizeof(g_earlierPlayerThreeItems) / sizeof(g_earlierPlayerThreeItems[0]), 0, addrLow_Player_ConfigurePlayerMenuFlags_Objectdata, 0, addrLow_Menu_DrawMenuEntries, addrLow_Player_UpdatePlayerRespawnDelay_Objectdata, 2, 0, 0, 0, 0 },
    { g_earlierPlayerFourItems, sizeof(g_earlierPlayerFourItems) / sizeof(g_earlierPlayerFourItems[0]), 0, addrLow_Player_ConfigurePlayerMenuFlags_Objectdata, 0, addrLow_Menu_DrawMenuEntries, addrLow_Player_UpdatePlayerRespawnDelay_Objectdata, 2, 0, 0, 0, 0 },
    { g_earlierPlayerOneItems, sizeof(g_earlierPlayerOneItems) / sizeof(g_earlierPlayerOneItems[0]), 0, addrLow_Player_ConfigureAndProbeControllerPak_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerTwoItems, sizeof(g_earlierPlayerTwoItems) / sizeof(g_earlierPlayerTwoItems[0]), 0, addrLow_Player_ConfigureAndProbeControllerPak_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerThreeItems, sizeof(g_earlierPlayerThreeItems) / sizeof(g_earlierPlayerThreeItems[0]), 0, addrLow_Player_ConfigureAndProbeControllerPak_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerFourItems, sizeof(g_earlierPlayerFourItems) / sizeof(g_earlierPlayerFourItems[0]), 0, addrLow_Player_ConfigureAndProbeControllerPak_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerOneItems, sizeof(g_earlierPlayerOneItems) / sizeof(g_earlierPlayerOneItems[0]), 0, addrLow_Player_ConfigureControllerPakMenu_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerTwoItems, sizeof(g_earlierPlayerTwoItems) / sizeof(g_earlierPlayerTwoItems[0]), 0, addrLow_Player_ConfigureControllerPakMenu_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerThreeItems, sizeof(g_earlierPlayerThreeItems) / sizeof(g_earlierPlayerThreeItems[0]), 0, addrLow_Player_ConfigureControllerPakMenu_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerFourItems, sizeof(g_earlierPlayerFourItems) / sizeof(g_earlierPlayerFourItems[0]), 0, addrLow_Player_ConfigureControllerPakMenu_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierSceneMaskItems[17] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000021, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[503], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x400041, 0, 42, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[3], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectSceneMaskText, addrLow_Items_CycleSceneMask_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[6], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectPlayerOption7BText_eu, addrLow_Items_AdjustPlayerOption7B_eu, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[9], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectPlayerOption7CText_eu, addrLow_Items_AdjustPlayerOption7C_eu, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[11], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectPlayerOption7DText_eu, addrLow_Items_AdjustPlayerOption7D_eu, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[14], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectPlayerOption7EText_eu, addrLow_Items_AdjustPlayerOption7E_eu, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[15], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectBloodColorText, addrLow_Items_AdjustBloodColor, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[18], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectGameOption1FText_eu, addrLow_Items_AdjustGameOption1F_eu, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[22], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_FormatPackedGameOption_Objectdata, addrLow_Items_AdjustPackedGameOption_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[24], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_FormatPlayerOption79Step_eu, addrLow_Items_AdjustPlayerOption79_eu, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[26], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_FormatPlayerOption7AStep_eu, addrLow_Items_AdjustPlayerOption7A_eu, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[28], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectPlayerFlag82Text_eu, addrLow_Items_TogglePlayerFlag82_eu, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[29], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_UpdateScreenModeMenuItem_Objectdata, addrLow_Items_RequestScreenModeFade_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[35], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_FormatPackedButtonOption_Objectdata, addrLow_Pak_AdjustPackedButtonOption_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[36], addrLow_Menu_DrawMenuItemLabel, addrLow_CItemValue_BindItemValueField, addrLow_Items_AdjustLanguage_Objectdata, 0 },
    { 0, 0, 0x10201, 0, 19, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[37], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Menu_TryCreateMenu, 0 },
};

EarlierMenuScreen g_earlierSceneMaskScreens[1] = {
    { g_earlierSceneMaskItems, sizeof(g_earlierSceneMaskItems) / sizeof(g_earlierSceneMaskItems[0]), 0, addrLow_Items_ResetScreenModeFadeCooldown_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 16, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierRecordTypeItems[5] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000041, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[75], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x101, 0, 93, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[304], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10101, 0, 10, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[306], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Pak_StopMusicAndResetMatch_Objectdata, 0 },
    { 0, 0, 0x10101, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[307], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Menu_TryCreateMenu, 0 },
};

EarlierMenuScreen g_earlierRecordTypeScreens[1] = {
    { g_earlierRecordTypeItems, sizeof(g_earlierRecordTypeItems) / sizeof(g_earlierRecordTypeItems[0]), 0, addrLow_Pak_SetRecordType_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 4, 0, 0, 0, &g_earlierPlayerOptionsScreens[0] },
};

EarlierMenuItem g_earlierVolumeItems[7] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8002001, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[507], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x410041, 0, 50, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[511], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_UpdateFirstVolumeLabel_Objectdata, addrLow_Pak_AdjustMusicVolume, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[515], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_FormatSfxVolume_Objectdata, addrLow_Pak_AdjustSfxVolume_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[519], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_UpdateThirdVolumeLabel_Objectdata, addrLow_Pak_AdjustThirdVolume_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[520], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_FormatMusicPreview_Objectdata, addrLow_Pak_SelectMusicPreview_Objectdata, 0 },
    { 0, 0, 0x410401, 0, 68, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[37], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Pak_RestoreAudioAndCloseMenu_Objectdata, 0 },
};

EarlierMenuScreen g_earlierVolumeScreens[1] = {
    { g_earlierVolumeItems, sizeof(g_earlierVolumeItems) / sizeof(g_earlierVolumeItems[0]), 0, 0, 0, addrLow_Menu_DrawMenuEntries, 0, 2, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierPlayerOptionsItems[11] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000041, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[67], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10041, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[68], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Pak_ResumeMenuAudio_Objectdata, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[69], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Pak_ReturnCallbackSuccess_Objectdata, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[70], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_pakAllocateMenuSlotHandlers_, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[71], addrLow_Menu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem6, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[73], addrLow_Menu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem7, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[507], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Pak_OpenMusicPreviewMenu, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[311], addrLow_Menu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem9, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[74], addrLow_Menu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem10, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[75], addrLow_Menu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem11, 0 },
};

EarlierMenuScreen g_earlierPlayerOptionsScreens[1] = {
    { g_earlierPlayerOptionsItems, sizeof(g_earlierPlayerOptionsItems) / sizeof(g_earlierPlayerOptionsItems[0]), 0, addrLow_Pak_EnterPlayerOptions_Objectdata, addrLow_Pak_RestoreControllerSetup_Objectdata, addrLow_Pak_RenderMenuEntryCallback_Objectdata, 0, 2, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierNameSpinnerItems[45] = {
    { 0, 0, 0x41, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[293], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x210101, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierPlayerNames[0], addrLow_Setup_DrawNameCursor_Objectdata, addrLow_Setup_UpdateNameCursor_Objectdata, 0, 0 },
    { 0, 0, 0x210101, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierPlayerNames[1], addrLow_Setup_DrawNameCursor_Objectdata, addrLow_Setup_UpdateNameCursor_Objectdata, 0, 0 },
    { 0, 0, 0x210101, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierPlayerNames[2], addrLow_Setup_DrawNameCursor_Objectdata, addrLow_Setup_UpdateNameCursor_Objectdata, 0, 0 },
    { 0, 0, 0x210101, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierPlayerNames[3], addrLow_Setup_DrawNameCursor_Objectdata, addrLow_Setup_UpdateNameCursor_Objectdata, 0, 0 },
    { 0, 0, 0x10110, 0, 10, { 7, 1, 32, 8 }, (int)&g_earlierMenuKeys[0], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierMenuKeys[1], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierMenuKeys[2], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierMenuKeys[3], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierMenuKeys[4], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierMenuKeys[5], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierMenuKeys[6], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 249, 32, 8 }, (int)&g_earlierMenuKeys[7], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x10110, 0, 4, { 7, 1, 248, 8 }, (int)&g_earlierMenuKeys[8], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[9], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[10], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[11], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[12], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[13], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[14], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 249, 248, 8 }, (int)&g_earlierMenuKeys[15], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x10110, 0, 4, { 7, 1, 248, 8 }, (int)&g_earlierMenuKeys[16], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[17], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[18], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[19], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[20], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[21], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[22], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 249, 248, 8 }, (int)&g_earlierMenuKeys[23], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x10110, 0, 4, { 7, 1, 248, 8 }, (int)&g_earlierMenuKeys[24], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[25], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[26], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[27], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[28], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[29], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[30], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 249, 248, 8 }, (int)&g_earlierMenuKeys[31], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x10110, 0, 4, { 7, 1, 248, 224 }, (int)&g_earlierMenuKeys[32], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierMenuKeys[33], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierMenuKeys[34], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierMenuKeys[35], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierMenuLabels[531], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierMenuKeys[36], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierMenuKeys[37], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_DeleteNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 249, 248, 224 }, (int)&g_earlierMenuKeys[38], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_CommitPlayerName_Objectdata, 0 },
};

EarlierMenuScreen g_earlierNameSpinnerScreens[1] = {
    { g_earlierNameSpinnerItems, sizeof(g_earlierNameSpinnerItems) / sizeof(g_earlierNameSpinnerItems[0]), 0, addrLow_Setup_SetupNameSpinner_Objectdata, 0, addrLow_Menu_DrawMenuEntries, addrLow_Setup_HasActiveGameCounters_Objectdata, 5, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierPartnerStatusItems[11] = {
    { 0, 0, 0x401, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[391], addrLow_Menu_DrawMenuItemLabel, addrLow_Player_FormatPlayerPartnerStatus, 0, 0 },
    { 1, 0, 0x20010001, 0, 0, { 0, 0, 0, 1 }, 301, addrLow_Player_DrawPulsingMenuSprite_Objectdata, 0, addrLow_Player_RespawnItemPlayer_Objectdata, 0 },
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x401, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[399], addrLow_Menu_DrawMenuItemLabel, addrLow_Player_FormatPlayerPartnerStatus, 0, 0 },
    { 1, 0, 0x20010001, -20, 0, { 236, 0, 0, 1 }, 301, addrLow_Player_DrawPulsingMenuSprite_Objectdata, 0, addrLow_Player_RespawnItemPlayer_Objectdata, 0 },
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x401, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[407], addrLow_Menu_DrawMenuItemLabel, addrLow_Player_FormatPlayerPartnerStatus, 0, 0 },
    { 1, 0, 0x20010001, 0, 0, { 0, 0, 0, 1 }, 301, addrLow_Player_DrawPulsingMenuSprite_Objectdata, 0, addrLow_Player_RespawnItemPlayer_Objectdata, 0 },
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x401, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[415], addrLow_Menu_DrawMenuItemLabel, addrLow_Player_FormatPlayerPartnerStatus, 0, 0 },
    { 1, 0, 0x20010001, 0, 0, { 0, 0, 0, 1 }, 301, addrLow_Player_DrawPulsingMenuSprite_Objectdata, 0, addrLow_Player_RespawnItemPlayer_Objectdata, 0 },
};

EarlierMenuScreen g_earlierPriorPlayerScreens[12] = {
    { g_earlierPlayerOneItems, sizeof(g_earlierPlayerOneItems) / sizeof(g_earlierPlayerOneItems[0]), 0, addrLow_Player_ConfigurePlayerMenuFlags_Objectdata, 0, addrLow_Menu_DrawMenuEntries, addrLow_Player_UpdatePlayerRespawnDelay_Objectdata, 2, 0, 0, 0, 0 },
    { g_earlierPlayerTwoItems, sizeof(g_earlierPlayerTwoItems) / sizeof(g_earlierPlayerTwoItems[0]), 0, addrLow_Player_ConfigurePlayerMenuFlags_Objectdata, 0, addrLow_Menu_DrawMenuEntries, addrLow_Player_UpdatePlayerRespawnDelay_Objectdata, 2, 0, 0, 0, 0 },
    { g_earlierPlayerThreeItems, sizeof(g_earlierPlayerThreeItems) / sizeof(g_earlierPlayerThreeItems[0]), 0, addrLow_Player_ConfigurePlayerMenuFlags_Objectdata, 0, addrLow_Menu_DrawMenuEntries, addrLow_Player_UpdatePlayerRespawnDelay_Objectdata, 2, 0, 0, 0, 0 },
    { g_earlierPlayerFourItems, sizeof(g_earlierPlayerFourItems) / sizeof(g_earlierPlayerFourItems[0]), 0, addrLow_Player_ConfigurePlayerMenuFlags_Objectdata, 0, addrLow_Menu_DrawMenuEntries, addrLow_Player_UpdatePlayerRespawnDelay_Objectdata, 2, 0, 0, 0, 0 },
    { g_earlierPlayerOneItems, sizeof(g_earlierPlayerOneItems) / sizeof(g_earlierPlayerOneItems[0]), 0, addrLow_Player_ConfigureAndProbeControllerPak_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerTwoItems, sizeof(g_earlierPlayerTwoItems) / sizeof(g_earlierPlayerTwoItems[0]), 0, addrLow_Player_ConfigureAndProbeControllerPak_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerThreeItems, sizeof(g_earlierPlayerThreeItems) / sizeof(g_earlierPlayerThreeItems[0]), 0, addrLow_Player_ConfigureAndProbeControllerPak_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerFourItems, sizeof(g_earlierPlayerFourItems) / sizeof(g_earlierPlayerFourItems[0]), 0, addrLow_Player_ConfigureAndProbeControllerPak_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerOneItems, sizeof(g_earlierPlayerOneItems) / sizeof(g_earlierPlayerOneItems[0]), 0, addrLow_Player_ConfigureControllerPakMenu_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerTwoItems, sizeof(g_earlierPlayerTwoItems) / sizeof(g_earlierPlayerTwoItems[0]), 0, addrLow_Player_ConfigureControllerPakMenu_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerThreeItems, sizeof(g_earlierPlayerThreeItems) / sizeof(g_earlierPlayerThreeItems[0]), 0, addrLow_Player_ConfigureControllerPakMenu_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerFourItems, sizeof(g_earlierPlayerFourItems) / sizeof(g_earlierPlayerFourItems[0]), 0, addrLow_Player_ConfigureControllerPakMenu_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierPriorSceneMaskItems[17] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000021, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[500], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x400041, 0, 42, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[0], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectSceneMaskText, addrLow_Items_CycleSceneMask_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[3], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectPlayerOption7BText_eu, addrLow_Items_AdjustPlayerOption7B_eu, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[6], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectPlayerOption7CText_eu, addrLow_Items_AdjustPlayerOption7C_eu, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[8], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectPlayerOption7DText_eu, addrLow_Items_AdjustPlayerOption7D_eu, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[11], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectPlayerOption7EText_eu, addrLow_Items_AdjustPlayerOption7E_eu, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[12], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectBloodColorText, addrLow_Items_AdjustBloodColor, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[15], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectGameOption1FText_eu, addrLow_Items_AdjustGameOption1F_eu, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[19], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_FormatPackedGameOption_Objectdata, addrLow_Items_AdjustPackedGameOption_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[21], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_FormatPlayerOption79Step_eu, addrLow_Items_AdjustPlayerOption79_eu, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[23], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_FormatPlayerOption7AStep_eu, addrLow_Items_AdjustPlayerOption7A_eu, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[25], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_SelectPlayerFlag82Text_eu, addrLow_Items_TogglePlayerFlag82_eu, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[26], addrLow_Menu_DrawMenuItemLabel, addrLow_Items_UpdateScreenModeMenuItem_Objectdata, addrLow_Items_RequestScreenModeFade_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[32], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_FormatPackedButtonOption_Objectdata, addrLow_Pak_AdjustPackedButtonOption_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[33], addrLow_Menu_DrawMenuItemLabel, addrLow_CItemValue_BindItemValueField, addrLow_Items_AdjustLanguage_Objectdata, 0 },
    { 0, 0, 0x10201, 0, 19, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[34], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Menu_TryCreateMenu, 0 },
};

EarlierMenuScreen g_earlierPriorSceneMaskScreens[1] = {
    { g_earlierSceneMaskItems, sizeof(g_earlierSceneMaskItems) / sizeof(g_earlierSceneMaskItems[0]), 0, addrLow_Items_ResetScreenModeFadeCooldown_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 16, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierPriorRecordTypeItems[5] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000041, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[72], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x101, 0, 93, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[301], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10101, 0, 10, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[303], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Pak_StopMusicAndResetMatch_Objectdata, 0 },
    { 0, 0, 0x10101, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[304], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Menu_TryCreateMenu, 0 },
};

EarlierMenuScreen g_earlierPriorRecordTypeScreens[1] = {
    { g_earlierRecordTypeItems, sizeof(g_earlierRecordTypeItems) / sizeof(g_earlierRecordTypeItems[0]), 0, addrLow_Pak_SetRecordType_Objectdata, 0, addrLow_Menu_DrawMenuEntries, 0, 4, 0, 0, 0, &g_earlierPlayerOptionsScreens[0] },
};

EarlierMenuItem g_earlierPriorVolumeItems[7] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8002001, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[504], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x410041, 0, 50, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[508], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_UpdateFirstVolumeLabel_Objectdata, addrLow_Pak_AdjustMusicVolume, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[512], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_FormatSfxVolume_Objectdata, addrLow_Pak_AdjustSfxVolume_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[516], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_UpdateThirdVolumeLabel_Objectdata, addrLow_Pak_AdjustThirdVolume_Objectdata, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[517], addrLow_Menu_DrawMenuItemLabel, addrLow_Pak_FormatMusicPreview_Objectdata, addrLow_Pak_SelectMusicPreview_Objectdata, 0 },
    { 0, 0, 0x410401, 0, 68, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[34], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Pak_RestoreAudioAndCloseMenu_Objectdata, 0 },
};

EarlierMenuScreen g_earlierPriorVolumeScreens[1] = {
    { g_earlierVolumeItems, sizeof(g_earlierVolumeItems) / sizeof(g_earlierVolumeItems[0]), 0, 0, 0, addrLow_Menu_DrawMenuEntries, 0, 2, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierPriorPlayerOptionsItems[11] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, addrLow_Menu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000041, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[64], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10041, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[65], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Pak_ResumeMenuAudio_Objectdata, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[66], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Pak_ReturnCallbackSuccess_Objectdata, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[67], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_pakAllocateMenuSlotHandlers_, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[68], addrLow_Menu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem6, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[70], addrLow_Menu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem7, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[504], addrLow_Menu_DrawMenuItemLabel, 0, addrLow_Pak_OpenMusicPreviewMenu, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[308], addrLow_Menu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem9, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[71], addrLow_Menu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem10, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[72], addrLow_Menu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem11, 0 },
};

EarlierMenuScreen g_earlierPriorPlayerOptionsScreens[1] = {
    { g_earlierPlayerOptionsItems, sizeof(g_earlierPlayerOptionsItems) / sizeof(g_earlierPlayerOptionsItems[0]), 0, addrLow_Pak_EnterPlayerOptions_Objectdata, addrLow_Pak_RestoreControllerSetup_Objectdata, addrLow_Pak_RenderMenuEntryCallback_Objectdata, 0, 2, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierPriorNameSpinnerItems[45] = {
    { 0, 0, 0x41, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[290], addrLow_Menu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x210101, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierPriorPlayerNames[0], addrLow_Setup_DrawNameCursor_Objectdata, addrLow_Setup_UpdateNameCursor_Objectdata, 0, 0 },
    { 0, 0, 0x210101, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierPriorPlayerNames[1], addrLow_Setup_DrawNameCursor_Objectdata, addrLow_Setup_UpdateNameCursor_Objectdata, 0, 0 },
    { 0, 0, 0x210101, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierPriorPlayerNames[2], addrLow_Setup_DrawNameCursor_Objectdata, addrLow_Setup_UpdateNameCursor_Objectdata, 0, 0 },
    { 0, 0, 0x210101, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierPriorPlayerNames[3], addrLow_Setup_DrawNameCursor_Objectdata, addrLow_Setup_UpdateNameCursor_Objectdata, 0, 0 },
    { 0, 0, 0x10110, 0, 10, { 7, 1, 32, 8 }, (int)&g_earlierPriorMenuKeys[0], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierPriorMenuKeys[1], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierPriorMenuKeys[2], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierPriorMenuKeys[3], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierPriorMenuKeys[4], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierPriorMenuKeys[5], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierPriorMenuKeys[6], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 249, 32, 8 }, (int)&g_earlierPriorMenuKeys[7], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x10110, 0, 4, { 7, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[8], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[9], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[10], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[11], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[12], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[13], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[14], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 249, 248, 8 }, (int)&g_earlierPriorMenuKeys[15], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x10110, 0, 4, { 7, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[16], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[17], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[18], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[19], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[20], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[21], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[22], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 249, 248, 8 }, (int)&g_earlierPriorMenuKeys[23], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x10110, 0, 4, { 7, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[24], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[25], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[26], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[27], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[28], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[29], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierPriorMenuKeys[30], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 249, 248, 8 }, (int)&g_earlierPriorMenuKeys[31], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x10110, 0, 4, { 7, 1, 248, 224 }, (int)&g_earlierPriorMenuKeys[32], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierPriorMenuKeys[33], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierPriorMenuKeys[34], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierPriorMenuKeys[35], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierMenuLabels[528], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierPriorMenuKeys[36], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_AppendNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierPriorMenuKeys[37], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_DeleteNameCharacter_Objectdata, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 249, 248, 224 }, (int)&g_earlierPriorMenuKeys[38], addrLow_Menu_DrawLocalizedMenuItemText_Objectdata, 0, addrLow_Setup_CommitPlayerName_Objectdata, 0 },
};

EarlierMenuScreen g_earlierPriorNameSpinnerScreens[1] = {
    { g_earlierNameSpinnerItems, sizeof(g_earlierNameSpinnerItems) / sizeof(g_earlierNameSpinnerItems[0]), 0, addrLow_Setup_SetupNameSpinner_Objectdata, 0, addrLow_Menu_DrawMenuEntries, addrLow_Setup_HasActiveGameCounters_Objectdata, 5, 0, 0, 0, 0 },
};
#endif
