#if defined(VERSION_DE)
#include "Menu/Build/earlier_menu.h"

/* Paged targets of the earlier image. The field names describe the
 * same menu positions in the two retained builds. */
extern char addrLow_Frontend_SelectPakConfirmationLabel[];
extern char addrLow_Frontend_SelectPakOperationTextFive[];
extern char addrLow_Frontend_SelectPakOperationTextFour[];
extern char addrLow_Frontend_SelectPakOperationTextThree[];
extern char addrLow_Frontend_SelectPakOperationTextTwo[];
extern char addrLow_Pak_CancelPakAction[];
extern char addrLow_Pak_CheckOperationPakChange[];
extern char addrLow_Pak_ClosePromptByKind[];
extern char addrLow_Pak_ConfirmPendingOperation[];
extern char addrLow_Pak_ConfirmProfileOrDeleteNote[];
extern char addrLow_Pak_DisableOperationHeading[];
extern char addrLow_Pak_EnableOperationHeading[];
extern char addrLow_Pak_FormatOperationChannelLabel[];
extern char addrLow_Pak_FormatPreviewFourDigitValue[];
extern char addrLow_Pak_OpenPakChannel[];
extern char addrLow_Pak_OpenPakStatusPrompt[];
extern char addrLow_Pak_OpenProfileActionPrompt[];
extern char addrLow_Pak_SelectModalPromptLabel[];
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
extern char addrLow_Pak_SelectPromptTextGroupThree[];
extern char addrLow_Pak_SelectPromptTextGroupTwo[];
extern char addrLow_Pak_UpdateProfileActionLabel[];
extern char addrLow_Snapshot_BeginBlockLoad[];
extern char addrLow_Snapshot_BeginProfileLoad[];
extern char addrLow_Snapshot_BeginProfileSave[];
extern char addrLow_Snapshot_BeginSnapshotSave[];
extern char addrLow_Snapshot_CloseNoteBrowser[];
extern char addrLow_Snapshot_HandleMenuAction[];
extern char addrLow_Snapshot_SelectNote[];
extern char addrLow_Snapshot_UpdateNoteLabel[];
extern char addrLow_Snapshot_UpdateSpaceLabel[];
extern char addrLow_Timer_CancelPendingOperation[];
extern char addrLow_Timer_CheckChangedMenuChannel[];
extern char addrLow_Timer_CheckMenuPakChange[];
extern char addrLow_Timer_ClearProfilePreview[];
extern char addrLow_Timer_DisablePreviewSelection[];
extern char addrLow_Timer_DispatchPreviewHandle[];
extern char addrLow_Timer_EnableAlternatePrompt[];
extern char addrLow_Timer_EnableProfilePreview[];
extern char addrLow_Timer_FormatPreviewDottedTriple[];
extern char addrLow_Timer_FormatPreviewPageCount[];
extern char addrLow_Timer_FormatPreviewValue[];
extern char addrLow_Timer_OpenSelectedPrompt[];
extern char addrLow_Timer_SetManagerHeading[];
extern char addrLow_Timer_UpdateAlternatePromptLabel[];
extern char addrLow_Timer_UpdateManagerChannelLabel[];
extern char addrLow_Timer_UpdateManagerStatus[];
extern char addrLow_Timer_UpdateOwnerChannelLabel[];
extern char addrLow_Timer_UpdatePreviewDepthLabel[];
extern char g_earlierCMenuProfile_EnableControllerPakAndClearState[];
extern char g_earlierEncoded_ApplyCheatCode[];
extern char g_earlierEncoded_DeletePreviousTextEntryCharacter[];
extern char g_earlierEncoded_DrawTextEntryCursor[];
extern char g_earlierEncoded_HandleUnlockedLevelSelection[];
extern char g_earlierEncoded_InsertTextEntryCharacter[];
extern char g_earlierEncoded_ResetTextEntryResult[];
extern char g_earlierEncoded_SetTextEntryResultLabel[];
extern char g_earlierEncoded_TextEntryReturnZero[];
extern char g_earlierEncoded_UpdateTextEntryCursor[];
extern char g_earlierMenu_DrawLocalizedMenuItemText[];
extern char g_earlierMenu_DrawMenuEntries[];
extern char g_earlierMenu_DrawMenuItemLabel[];
extern char g_earlierMenu_DrawMenuOptionSprite[];
extern char g_earlierMenu_FormatLocalizedPakStatus[];
extern char g_earlierMenu_SelectEuropeanPakActionLabel[];
extern char g_earlierMenu_SelectPakOperationActionLabel[];
extern char g_earlierMenu_SetSelectedLevelLabel[];
extern char g_earlierMenu_TryCreateMenu[];
extern char g_earlierOptionBitsInitializeScreen1[];
extern char g_earlierOption_ToggleOptionAllMap[];
extern char g_earlierOption_ToggleOptionAllSpecialObjects[];
extern char g_earlierOption_ToggleOptionAllWeapons[];
extern char g_earlierOption_ToggleOptionBigHandsFeetMode[];
extern char g_earlierOption_ToggleOptionBigHeadMode[];
extern char g_earlierOption_ToggleOptionBlackout[];
extern char g_earlierOption_ToggleOptionFrootyStripes[];
extern char g_earlierOption_ToggleOptionGouraudMode[];
extern char g_earlierOption_ToggleOptionInfiniteLives[];
extern char g_earlierOption_ToggleOptionJuansCheat[];
extern char g_earlierOption_ToggleOptionPenAndInkMode[];
extern char g_earlierOption_ToggleOptionTinyMode[];
extern char g_earlierOption_ToggleOptionUnlimitedAmmo[];
extern char g_earlierOption_ToggleOptionZachAttackCheat[];
extern char g_earlierOption_UpdateOptionAllMapItem[];
extern char g_earlierOption_UpdateOptionAllSpecialObjectsItem[];
extern char g_earlierOption_UpdateOptionAllWeaponsItem[];
extern char g_earlierOption_UpdateOptionBigHandsFeetModeItem[];
extern char g_earlierOption_UpdateOptionBigHeadModeItem[];
extern char g_earlierOption_UpdateOptionBlackoutItem[];
extern char g_earlierOption_UpdateOptionFrootyStripesItem[];
extern char g_earlierOption_UpdateOptionGouraudModeItem[];
extern char g_earlierOption_UpdateOptionInfiniteLivesItem[];
extern char g_earlierOption_UpdateOptionInvincibilityItem[];
extern char g_earlierOption_UpdateOptionJuansCheatItem[];
extern char g_earlierOption_UpdateOptionPenAndInkModeItem[];
extern char g_earlierOption_UpdateOptionStickModeItem[];
extern char g_earlierOption_UpdateOptionTinyModeItem[];
extern char g_earlierOption_UpdateOptionUnlimitedAmmoItem[];
extern char g_earlierOption_UpdateOptionZachAttackCheatItem[];
extern char g_earlierPak_SelectPromptKindFive[];
extern char g_earlierPak_SelectPromptKindFiveVariant2[];
extern char g_earlierPak_SelectPromptTextGroupThreeVariant2[];
extern char g_earlierPak_ToggleTextChoice[];
extern char g_earlierProfilePreviewUpdateItem3[];
extern char g_earlierProfilePreviewUpdateItem6[];
extern char g_earlierSetup_AppendNameCharacter[];
extern char g_earlierSetup_CommitPlayerName[];
extern char g_earlierSetup_DeleteNameCharacter[];
extern char g_earlierSetup_DrawNameCursor[];
extern char g_earlierSetup_HasActiveGameCounters[];
extern char g_earlierSetup_SetupNameSpinner[];
extern char g_earlierSetup_UpdateNameCursor[];
extern char g_earlierSnapshot_CheckEuropeanSaveAvailability[];
extern char g_earlierTimerPromptSelectItem9[];
extern char g_earlierTimer_UpdateAlternateActionLabel[];
extern char g_earlierTimer_UpdateAlternateActionLabelVariant2[];
extern char g_earlierTimer_UpdatePreviewKindLabel[];

EarlierOptionFlag g_optionFlagRows[12] = {
    { &g_earlierOptionWords[39], &g_earlierMenuLabels[323], 0x20, 1 },
    { &g_earlierOptionWords[35], &g_earlierMenuLabels[325], 0x80, 1 },
    { &g_earlierOptionWords[33], &g_earlierMenuLabels[326], 0x100, 1 },
    { &g_earlierOptionWords[30], &g_earlierMenuLabels[324], 0x40, 1 },
    { &g_earlierOptionWords[27], &g_earlierMenuLabels[327], 0x200, 1 },
    { &g_earlierOptionWords[22], &g_earlierMenuLabels[328], 0x400, 1 },
    { &g_earlierOptionWords[19], &g_earlierMenuLabels[329], 0x800, 1 },
    { &g_earlierOptionWords[17], &g_earlierMenuLabels[330], 0x1000, 1 },
    { &g_earlierOptionWords[14], &g_earlierMenuLabels[332], 0x4000, 1 },
    { &g_earlierOptionWords[11], &g_earlierMenuLabels[333], 0x8000, 1 },
    { &g_earlierOptionWords[5], g_earlierAllOptionsName, 0xFFFFFFFF, 1 },
    { &g_earlierOptionWords[0], g_earlierDefaultOptionsName, 0x400C7E0, 1 },
};

EarlierMenuItem g_earlierSnapshotItems[22] = {
    { 1, 0, 0x90000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000041, 0, 10, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[79], g_earlierMenu_DrawMenuItemLabel, addrLow_Timer_UpdateOwnerChannelLabel, 0, 0 },
    { 0, 0, 0x10041, 0, -8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[101], g_earlierMenu_DrawMenuItemLabel, g_earlierTimer_UpdateAlternateActionLabel, 0, 0 },
    { 0, 0, 0x11001, 0, 6, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[80], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[81], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[82], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[83], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[84], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[85], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[86], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[87], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[88], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[89], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[90], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[91], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[92], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[93], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[94], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[95], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateNoteLabel, addrLow_Snapshot_SelectNote, 0 },
    { 0, 0, 0x11001, 0, 3, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Snapshot_UpdateSpaceLabel, 0, 0 },
    { 0, 0, 0x10041, 0, 10, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Timer_UpdateManagerChannelLabel, addrLow_Snapshot_HandleMenuAction, 0 },
    { 0, 0, 0x10041, 0, 4, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[105], g_earlierMenu_DrawMenuItemLabel, addrLow_Timer_SetManagerHeading, addrLow_Snapshot_CloseNoteBrowser, 0 },
};

EarlierMenuScreen g_earlierSnapshotScreens[5] = {
    { g_earlierSnapshotItems, sizeof(g_earlierSnapshotItems) / sizeof(g_earlierSnapshotItems[0]), 0, addrLow_Snapshot_BeginProfileLoad, 0, g_earlierMenu_DrawMenuEntries, addrLow_Timer_CheckMenuPakChange, 21, 0, 0, 0, 0 },
    { g_earlierSnapshotItems, sizeof(g_earlierSnapshotItems) / sizeof(g_earlierSnapshotItems[0]), 0, addrLow_Snapshot_BeginProfileSave, 0, g_earlierMenu_DrawMenuEntries, addrLow_Timer_CheckMenuPakChange, 20, 0, 0, 0, 0 },
    { g_earlierSnapshotItems, sizeof(g_earlierSnapshotItems) / sizeof(g_earlierSnapshotItems[0]), 0, addrLow_Snapshot_BeginBlockLoad, 0, g_earlierMenu_DrawMenuEntries, addrLow_Timer_CheckChangedMenuChannel, 21, 0, 0, 0, 0 },
    { g_earlierSnapshotItems, sizeof(g_earlierSnapshotItems) / sizeof(g_earlierSnapshotItems[0]), 0, addrLow_Snapshot_BeginSnapshotSave, 0, g_earlierMenu_DrawMenuEntries, addrLow_Timer_CheckChangedMenuChannel, 20, 0, 0, 0, 0 },
    { g_earlierSnapshotItems, sizeof(g_earlierSnapshotItems) / sizeof(g_earlierSnapshotItems[0]), 0, g_earlierSnapshot_CheckEuropeanSaveAvailability, 0, g_earlierMenu_DrawMenuEntries, addrLow_Timer_UpdateManagerStatus, 20, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierTimerPromptItems[10] = {
    { 1, 0, 0x90000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000801, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[126], g_earlierMenu_DrawMenuItemLabel, addrLow_Timer_UpdateAlternatePromptLabel, 0, 0 },
    { 0, 0, 0x10041, 0, 20, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Timer_DispatchPreviewHandle, 0, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[133], g_earlierMenu_DrawMenuItemLabel, addrLow_Timer_FormatPreviewDottedTriple, 0, 0 },
    { 0, 0, 0x10041, 0, 10, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Timer_UpdatePreviewDepthLabel, 0, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[131], g_earlierMenu_DrawMenuItemLabel, addrLow_Timer_FormatPreviewPageCount, 0, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[132], g_earlierMenu_DrawMenuItemLabel, addrLow_Timer_FormatPreviewValue, 0, 0 },
    { 0, 0, 0x10041, 0, 20, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[143], g_earlierMenu_DrawMenuItemLabel, g_earlierTimer_UpdateAlternateActionLabelVariant2, 0, 0 },
    { 0, 0, 0x10040, 125, 10, { 0, 1, 0, 0 }, (int)&g_earlierMenuLabels[303], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierTimerPromptSelectItem9, 0 },
    { 0, 0, 0x24040, 10, 0, { 255, 0, 0, 0 }, (int)&g_earlierMenuLabels[304], g_earlierMenu_DrawMenuItemLabel, 0, addrLow_Timer_OpenSelectedPrompt, 0 },
};

EarlierMenuScreen g_earlierTimerPromptScreens[2] = {
    { g_earlierTimerPromptItems, sizeof(g_earlierTimerPromptItems) / sizeof(g_earlierTimerPromptItems[0]), 0, addrLow_Timer_EnableAlternatePrompt, 0, g_earlierMenu_DrawMenuEntries, 0, 8, 0, 0, 0, 0 },
    { g_earlierTimerPromptItems, sizeof(g_earlierTimerPromptItems) / sizeof(g_earlierTimerPromptItems[0]), 0, g_earlierTimer_UpdatePreviewKindLabel, 0, g_earlierMenu_DrawMenuEntries, 0, 9, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierProfilePreviewItems[9] = {
    { 1, 0, 0x90000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000021, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[134], g_earlierMenu_DrawMenuItemLabel, g_earlierPak_SelectPromptKindFive, 0, 0 },
    { 0, 0, 0x10041, 0, 50, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, g_earlierProfilePreviewUpdateItem3, 0, 0 },
    { 0, 0, 0x10041, 0, 2, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[140], g_earlierMenu_DrawMenuItemLabel, g_earlierMenu_FormatLocalizedPakStatus, 0, 0 },
    { 0, 0, 0x10041, 0, 2, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[141], g_earlierMenu_DrawMenuItemLabel, addrLow_Pak_FormatPreviewFourDigitValue, 0, 0 },
    { 0, 0, 0x10041, 0, 2, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[142], g_earlierMenu_DrawMenuItemLabel, g_earlierProfilePreviewUpdateItem6, 0, 0 },
    { 0, 0, 0x10041, 0, 16, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[143], g_earlierMenu_DrawMenuItemLabel, addrLow_Pak_UpdateProfileActionLabel, 0, 0 },
    { 0, 0, 0x10040, 125, 10, { 0, 1, 0, 0 }, (int)&g_earlierMenuLabels[303], g_earlierMenu_DrawMenuItemLabel, 0, addrLow_Pak_ConfirmProfileOrDeleteNote, 0 },
    { 0, 0, 0x24040, 10, 0, { 255, 0, 0, 0 }, (int)&g_earlierMenuLabels[304], g_earlierMenu_DrawMenuItemLabel, 0, addrLow_Pak_OpenProfileActionPrompt, 0 },
};

EarlierMenuScreen g_earlierProfilePreviewScreens[3] = {
    { g_earlierProfilePreviewItems, sizeof(g_earlierProfilePreviewItems) / sizeof(g_earlierProfilePreviewItems[0]), 0, addrLow_Timer_EnableProfilePreview, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierProfilePreviewItems, sizeof(g_earlierProfilePreviewItems) / sizeof(g_earlierProfilePreviewItems[0]), 0, addrLow_Timer_ClearProfilePreview, 0, g_earlierMenu_DrawMenuEntries, 0, 8, 0, 0, 0, 0 },
    { g_earlierProfilePreviewItems, sizeof(g_earlierProfilePreviewItems) / sizeof(g_earlierProfilePreviewItems[0]), 0, addrLow_Timer_DisablePreviewSelection, 0, g_earlierMenu_DrawMenuEntries, 0, 8, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierPakPromptItems[8] = {
    { 1, 0, 0x90000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000801, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Pak_SelectPromptActionHeading, 0, 0 },
    { 0, 0, 0x10041, 0, 30, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Pak_SelectPromptTextGroupOne, 0, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Pak_SelectPromptTextGroupTwo, 0, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Pak_SelectPromptTextGroupThree, 0, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Pak_SelectPromptTextGroupFour, 0, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Pak_SelectPromptTextGroupFive, 0, 0 },
    { 0, 0, 0x10041, 0, 25, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[148], g_earlierMenu_DrawMenuItemLabel, addrLow_Pak_SelectModalPromptLabel, addrLow_Pak_ClosePromptByKind, 0 },
};

EarlierMenuScreen g_earlierPakPromptScreens[17] = {
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindZero, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, g_earlierPak_SelectPromptTextGroupThreeVariant2, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindTwo, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindThree, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindFour, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, g_earlierPak_SelectPromptKindFiveVariant2, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindSix, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindSeven, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindEight, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectProfilePrompt, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectProfilePromptWithSavePending, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindTen, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindEleven, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindTwelve, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindFifteen, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindThirteen, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
    { g_earlierPakPromptItems, sizeof(g_earlierPakPromptItems) / sizeof(g_earlierPakPromptItems[0]), 0, addrLow_Pak_SelectPromptKindFourteen, 0, g_earlierMenu_DrawMenuEntries, 0, 7, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierPakHeadingItems[8] = {
    { 1, 0, 0x90000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000021, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[230], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10041, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Pak_SelectOperationHeading, 0, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Pak_SelectOperationDescription, 0, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Pak_FormatOperationChannelLabel, 0, 0 },
    { 0, 0, 0x10041, 0, 20, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[237], g_earlierMenu_DrawMenuItemLabel, 0, addrLow_Pak_OpenPakChannel, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[238], g_earlierMenu_DrawMenuItemLabel, 0, addrLow_Pak_OpenPakStatusPrompt, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Pak_SelectPakLoadHeading, addrLow_Pak_CancelPakAction, 0 },
};

EarlierMenuScreen g_earlierPakHeadingScreens[2] = {
    { g_earlierPakHeadingItems, sizeof(g_earlierPakHeadingItems) / sizeof(g_earlierPakHeadingItems[0]), 0, addrLow_Pak_EnableOperationHeading, 0, g_earlierMenu_DrawMenuEntries, addrLow_Pak_CheckOperationPakChange, 7, 0, 0, 0, 0 },
    { g_earlierPakHeadingItems, sizeof(g_earlierPakHeadingItems) / sizeof(g_earlierPakHeadingItems[0]), 0, addrLow_Pak_DisableOperationHeading, 0, g_earlierMenu_DrawMenuEntries, addrLow_Pak_CheckOperationPakChange, 5, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierPakOperationItems[8] = {
    { 1, 0, 0x90000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000801, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Pak_SelectPakOperationTextOne, 0, 0 },
    { 0, 0, 0x10041, 0, 35, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Frontend_SelectPakOperationTextTwo, 0, 0 },
    { 0, 0, 0x10041, 0, 4, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Frontend_SelectPakOperationTextThree, 0, 0 },
    { 0, 0, 0x10041, 0, 4, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Frontend_SelectPakOperationTextFour, 0, 0 },
    { 0, 0, 0x10041, 0, 4, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, addrLow_Frontend_SelectPakOperationTextFive, 0, 0 },
    { 0, 0, 0x12001, 0, 35, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[269], g_earlierMenu_DrawMenuItemLabel, addrLow_Frontend_SelectPakConfirmationLabel, addrLow_Pak_ConfirmPendingOperation, 0 },
    { 0, 0, 0x12001, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[270], g_earlierMenu_DrawMenuItemLabel, g_earlierMenu_SelectEuropeanPakActionLabel, addrLow_Timer_CancelPendingOperation, 0 },
};

EarlierMenuScreen g_earlierPakOperationScreens[5] = {
    { g_earlierPakOperationItems, sizeof(g_earlierPakOperationItems) / sizeof(g_earlierPakOperationItems[0]), 0, addrLow_Pak_SelectPakOperationZero, 0, g_earlierMenu_DrawMenuEntries, g_earlierMenu_SelectPakOperationActionLabel, 7, 0, 0, 0, 0 },
    { g_earlierPakOperationItems, sizeof(g_earlierPakOperationItems) / sizeof(g_earlierPakOperationItems[0]), 0, addrLow_Pak_SelectPakOperationOne, 0, g_earlierMenu_DrawMenuEntries, g_earlierMenu_SelectPakOperationActionLabel, 7, 0, 0, 0, 0 },
    { g_earlierPakOperationItems, sizeof(g_earlierPakOperationItems) / sizeof(g_earlierPakOperationItems[0]), 0, addrLow_Pak_SelectPakOperationTwo, 0, g_earlierMenu_DrawMenuEntries, g_earlierMenu_SelectPakOperationActionLabel, 7, 0, 0, 0, 0 },
    { g_earlierPakOperationItems, sizeof(g_earlierPakOperationItems) / sizeof(g_earlierPakOperationItems[0]), 0, addrLow_Pak_SelectPakOperationThree, 0, g_earlierMenu_DrawMenuEntries, g_earlierMenu_SelectPakOperationActionLabel, 7, 0, 0, 0, 0 },
    { g_earlierPakOperationItems, sizeof(g_earlierPakOperationItems) / sizeof(g_earlierPakOperationItems[0]), 0, addrLow_Pak_SelectPakOperationFour, 0, g_earlierMenu_DrawMenuEntries, g_earlierMenu_SelectPakOperationActionLabel, 7, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierCodeEntryItems[33] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000801, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[308], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x210041, 0, 20, { 0, 0, 255, 1 }, (int)g_earlierCodeEntryText, g_earlierEncoded_DrawTextEntryCursor, g_earlierEncoded_UpdateTextEntryCursor, g_earlierEncoded_TextEntryReturnZero, 0 },
    { 0, 0, 0x10050, 88, 20, { 6, 1, 255, 7 }, (int)&g_earlierMenuKeys[0], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 254, 7 }, (int)&g_earlierMenuKeys[1], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 253, 7 }, (int)&g_earlierMenuKeys[2], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 252, 7 }, (int)&g_earlierMenuKeys[3], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 251, 7 }, (int)&g_earlierMenuKeys[4], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 250, 7 }, (int)&g_earlierMenuKeys[5], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 250, 249, 7 }, (int)&g_earlierMenuKeys[6], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x10050, 88, 8, { 6, 1, 249, 7 }, (int)&g_earlierMenuKeys[7], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[8], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[9], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[10], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[11], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[12], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 250, 249, 7 }, (int)&g_earlierMenuKeys[13], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x10050, 88, 8, { 6, 1, 249, 7 }, (int)&g_earlierMenuKeys[14], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[15], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[16], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[17], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[18], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[19], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 250, 249, 7 }, (int)&g_earlierMenuKeys[20], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x10050, 88, 8, { 6, 1, 249, 8 }, (int)&g_earlierMenuKeys[21], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 7 }, (int)&g_earlierMenuKeys[22], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 6 }, (int)&g_earlierMenuKeys[23], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 5 }, (int)&g_earlierMenuKeys[24], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 4 }, (int)&g_earlierMenuKeys[25], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_InsertTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 1, 249, 3 }, (int)&g_earlierMenuKeys[37], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_DeletePreviousTextEntryCharacter, 0 },
    { 0, 0, 0x24050, 8, 0, { 255, 250, 249, 2 }, (int)&g_earlierMenuKeys[38], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierEncoded_ApplyCheatCode, 0 },
    { 0, 0, 0x11001, 0, 20, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, g_earlierEncoded_SetTextEntryResultLabel, 0, 0 },
    { 0, 0, 0x310201, 0, 24, { 0, 0, 254, 226 }, (int)&g_earlierMenuLabels[312], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierMenu_TryCreateMenu, 0 },
};

EarlierMenuScreen g_earlierCodeEntryScreens[1] = {
    { g_earlierCodeEntryItems, sizeof(g_earlierCodeEntryItems) / sizeof(g_earlierCodeEntryItems[0]), 0, g_earlierEncoded_ResetTextEntryResult, 0, g_earlierMenu_DrawMenuEntries, 0, 2, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierOptionBitsItems[20] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000801, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[305], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x411001, 0, 12, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[346], g_earlierMenu_DrawMenuItemLabel, g_earlierOption_UpdateOptionInvincibilityItem, g_earlierPak_ToggleTextChoice, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[348], g_earlierMenu_DrawMenuItemLabel, g_earlierOption_UpdateOptionInfiniteLivesItem, g_earlierOption_ToggleOptionInfiniteLives, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[350], g_earlierMenu_DrawMenuItemLabel, g_earlierOption_UpdateOptionAllWeaponsItem, g_earlierOption_ToggleOptionAllWeapons, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[352], g_earlierMenu_DrawMenuItemLabel, g_earlierOption_UpdateOptionUnlimitedAmmoItem, g_earlierOption_ToggleOptionUnlimitedAmmo, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[354], g_earlierMenu_DrawMenuItemLabel, g_earlierOption_UpdateOptionAllSpecialObjectsItem, g_earlierOption_ToggleOptionAllSpecialObjects, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[356], g_earlierMenu_DrawMenuItemLabel, g_earlierOption_UpdateOptionBigHeadModeItem, g_earlierOption_ToggleOptionBigHeadMode, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[358], g_earlierMenu_DrawMenuItemLabel, g_earlierOption_UpdateOptionTinyModeItem, g_earlierOption_ToggleOptionTinyMode, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[362], g_earlierMenu_DrawMenuItemLabel, g_earlierOption_UpdateOptionBigHandsFeetModeItem, g_earlierOption_ToggleOptionBigHandsFeetMode, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[360], g_earlierMenu_DrawMenuItemLabel, g_earlierOption_UpdateOptionStickModeItem, g_earlierCMenuProfile_EnableControllerPakAndClearState, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[364], g_earlierMenu_DrawMenuItemLabel, g_earlierOption_UpdateOptionPenAndInkModeItem, g_earlierOption_ToggleOptionPenAndInkMode, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[366], g_earlierMenu_DrawMenuItemLabel, g_earlierOption_UpdateOptionGouraudModeItem, g_earlierOption_ToggleOptionGouraudMode, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[368], g_earlierMenu_DrawMenuItemLabel, g_earlierOption_UpdateOptionJuansCheatItem, g_earlierOption_ToggleOptionJuansCheat, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[370], g_earlierMenu_DrawMenuItemLabel, g_earlierOption_UpdateOptionZachAttackCheatItem, g_earlierOption_ToggleOptionZachAttackCheat, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[372], g_earlierMenu_DrawMenuItemLabel, g_earlierOption_UpdateOptionAllMapItem, g_earlierOption_ToggleOptionAllMap, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[374], g_earlierMenu_DrawMenuItemLabel, g_earlierOption_UpdateOptionBlackoutItem, g_earlierOption_ToggleOptionBlackout, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[376], g_earlierMenu_DrawMenuItemLabel, g_earlierOption_UpdateOptionFrootyStripesItem, g_earlierOption_ToggleOptionFrootyStripes, 0 },
    { 0, 0, 0x411001, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, g_earlierMenu_SetSelectedLevelLabel, g_earlierEncoded_HandleUnlockedLevelSelection, 0 },
    { 0, 0, 0x201, 0, 192, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[312], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierMenu_TryCreateMenu, 0 },
};

EarlierMenuScreen g_earlierOptionBitsScreens[1] = {
    { g_earlierOptionBitsItems, sizeof(g_earlierOptionBitsItems) / sizeof(g_earlierOptionBitsItems[0]), 0, g_earlierOptionBitsInitializeScreen1, 0, g_earlierMenu_DrawMenuEntries, 0, 19, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierNameSpinnerItems[45] = {
    { 0, 0, 0x41, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[290], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x210101, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierPlayerNames[0], g_earlierSetup_DrawNameCursor, g_earlierSetup_UpdateNameCursor, 0, 0 },
    { 0, 0, 0x210101, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierPlayerNames[1], g_earlierSetup_DrawNameCursor, g_earlierSetup_UpdateNameCursor, 0, 0 },
    { 0, 0, 0x210101, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierPlayerNames[2], g_earlierSetup_DrawNameCursor, g_earlierSetup_UpdateNameCursor, 0, 0 },
    { 0, 0, 0x210101, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierPlayerNames[3], g_earlierSetup_DrawNameCursor, g_earlierSetup_UpdateNameCursor, 0, 0 },
    { 0, 0, 0x10110, 0, 10, { 7, 1, 32, 8 }, (int)&g_earlierMenuKeys[0], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierMenuKeys[1], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierMenuKeys[2], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierMenuKeys[3], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierMenuKeys[4], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierMenuKeys[5], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 32, 8 }, (int)&g_earlierMenuKeys[6], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 249, 32, 8 }, (int)&g_earlierMenuKeys[7], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x10110, 0, 4, { 7, 1, 248, 8 }, (int)&g_earlierMenuKeys[8], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[9], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[10], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[11], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[12], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[13], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[14], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 249, 248, 8 }, (int)&g_earlierMenuKeys[15], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x10110, 0, 4, { 7, 1, 248, 8 }, (int)&g_earlierMenuKeys[16], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[17], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[18], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[19], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[20], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[21], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[22], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 249, 248, 8 }, (int)&g_earlierMenuKeys[23], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x10110, 0, 4, { 7, 1, 248, 8 }, (int)&g_earlierMenuKeys[24], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[25], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[26], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[27], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[28], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[29], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 8 }, (int)&g_earlierMenuKeys[30], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 249, 248, 8 }, (int)&g_earlierMenuKeys[31], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x10110, 0, 4, { 7, 1, 248, 224 }, (int)&g_earlierMenuKeys[32], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierMenuKeys[33], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierMenuKeys[34], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierMenuKeys[35], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierMenuKeys[36], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_AppendNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 1, 248, 224 }, (int)&g_earlierMenuKeys[37], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_DeleteNameCharacter, 0 },
    { 0, 0, 0x24110, 6, 0, { 255, 249, 248, 224 }, (int)&g_earlierMenuKeys[38], g_earlierMenu_DrawLocalizedMenuItemText, 0, g_earlierSetup_CommitPlayerName, 0 },
};

EarlierMenuScreen g_earlierNameSpinnerScreens[1] = {
    { g_earlierNameSpinnerItems, sizeof(g_earlierNameSpinnerItems) / sizeof(g_earlierNameSpinnerItems[0]), 0, g_earlierSetup_SetupNameSpinner, 0, g_earlierMenu_DrawMenuEntries, g_earlierSetup_HasActiveGameCounters, 5, 0, 0, 0, 0 },
};
#endif
