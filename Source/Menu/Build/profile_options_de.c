#if defined(VERSION_DE)
#include "Menu/Build/earlier_menu.h"

/* Paged targets of the earlier image. The field names describe the
 * same menu positions in the two retained builds. */
extern char g_earlierCMenuProfile_AdjustControllerSelection[];
extern char g_earlierCMenuProfile_BindSelectedDebugField[];
extern char g_earlierCMenuProfile_EnableControllerPakAndClearStateVariant2[];
extern char g_earlierCMenuProfile_EnableOwnerControllerPak[];
extern char g_earlierCMenuProfile_FormatProfileQuantityLabel[];
extern char g_earlierCMenuProfile_GameSpeedReturnZero[];
extern char g_earlierCMenuProfile_HasDialogRoundProgress[];
extern char g_earlierCMenuProfile_HasProfileRoundProgress[];
extern char g_earlierCMenuProfile_HasRoundProgress[];
extern char g_earlierCMenuProfile_HasSavedRoundProgress[];
extern char g_earlierCMenuProfile_OpenAlternatePlayerDialog[];
extern char g_earlierCMenuProfile_OpenPrimaryPlayerDialog[];
extern char g_earlierCMenuProfile_OpenPrimaryProfileMenu[];
extern char g_earlierCMenuProfile_OpenSecondaryProfileMenu[];
extern char g_earlierCMenuProfile_OpenTimedPlayerDialog[];
extern char g_earlierCMenuProfile_ProfileModeReturnZero[];
extern char g_earlierCMenuProfile_ToggleProfileMode[];
extern char g_earlierCMenuProfile_UpdatePlayerAnimationChoice[];
extern char g_earlierCMenuProfile_UpdateProfileModeLabel[];
extern char g_earlierControllerProfileSelectItem9[];
extern char g_earlierControllerReturnInitializeScreen1[];
extern char g_earlierInitial_EnableMenuControllerPak[];
extern char g_earlierInitial_OpenDialogAfterTimerReset[];
extern char g_earlierInitial_OpenDialogBottomRow_eu[];
extern char g_earlierInitial_OpenDialogMiddleRow_eu[];
extern char g_earlierInitial_OpenDialogTopRow_eu[];
extern char g_earlierInitial_OpenDialogWithControllerPak[];
extern char g_earlierInitial_OpenLocalPlayerSetup[];
extern char g_earlierInitial_OpenMatchSetupMenu[];
extern char g_earlierInitial_OpenTrackPreviewMenu[];
extern char g_earlierInitial_ProbeMenuControllerPak[];
extern char g_earlierInitial_RequestTransitionWithPakDisabled[];
extern char g_earlierInitial_ResetPlayerGameOverTimer[];
extern char g_earlierInitial_SelectInitialController[];
extern char g_earlierInitial_ToggleMenuRowOption[];
extern char g_earlierInitial_UpdateMultiplayerAvailability[];
extern char g_earlierItems_ForwardRulesLock[];
extern char g_earlierItems_HandleSessionOptionPage[];
extern char g_earlierItems_PrepareControllerReturn[];
extern char g_earlierItems_ResetScreenModeFadeCooldown[];
extern char g_earlierItems_SelectOptionRowLabel[];
extern char g_earlierMenu_DrawMenuEntries[];
extern char g_earlierMenu_DrawMenuItemLabel[];
extern char g_earlierMenu_DrawMenuModel[];
extern char g_earlierMenu_DrawMenuOptionSprite[];
extern char g_earlierMenu_TryCreateMenu[];
extern char g_earlierMulti_CompleteGameOverDelay[];
extern char g_earlierMulti_CreateMenuWithDefaultMusicGain[];
extern char g_earlierMulti_DecreaseGameOverTimer[];
extern char g_earlierMulti_EmptyItemHook[];
extern char g_earlierMultiplayerDrawItem4[];
extern char g_earlierPak_AdjustMusicVolume[];
extern char g_earlierPak_AdjustSfxVolume[];
extern char g_earlierPak_AdjustThirdVolume[];
extern char g_earlierPak_EnterPlayerOptions[];
extern char g_earlierPak_FormatMusicPreview[];
extern char g_earlierPak_FormatSfxVolume[];
extern char g_earlierPak_RenderMenuEntryCallback[];
extern char g_earlierPak_RestoreAudioAndCloseMenu[];
extern char g_earlierPak_RestoreControllerSetup[];
extern char g_earlierPak_SelectMusicPreview[];
extern char g_earlierPak_SetRecordTypeFour[];
extern char g_earlierPak_StopMusicAndResetMatch[];
extern char g_earlierPak_UpdateMusicVolumeLabel[];
extern char g_earlierPak_UpdateSpeechVolumeLabel[];
extern char g_earlierPlayerOptionsSelectItem10[];
extern char g_earlierPlayerOptionsSelectItem3[];
extern char g_earlierPlayerOptionsSelectItem4[];
extern char g_earlierPlayerOptionsSelectItem5[];
extern char g_earlierPlayerOptionsSelectItem6[];
extern char g_earlierPlayerOptionsSelectItem7[];
extern char g_earlierPlayerOptionsSelectItem8[];
extern char g_earlierPlayerOptionsSelectItem9[];
extern char g_earlierPlayer_ConfigureAndProbeControllerPak[];
extern char g_earlierPlayer_ConfigureControllerPakMenu[];
extern char g_earlierPlayer_ConfigurePlayerMenuFlags[];
extern char g_earlierPlayer_DrawPulsingMenuSprite[];
extern char g_earlierPlayer_FormatPlayerPartnerStatus[];
extern char g_earlierPlayer_RespawnItemPlayer[];
extern char g_earlierPlayer_UpdatePlayerRespawnDelay[];
extern char g_earlierSceneMaskSelectItem10[];
extern char g_earlierSceneMaskSelectItem11[];
extern char g_earlierSceneMaskSelectItem12[];
extern char g_earlierSceneMaskSelectItem13[];
extern char g_earlierSceneMaskSelectItem14[];
extern char g_earlierSceneMaskSelectItem3[];
extern char g_earlierSceneMaskSelectItem4[];
extern char g_earlierSceneMaskSelectItem5[];
extern char g_earlierSceneMaskSelectItem6[];
extern char g_earlierSceneMaskSelectItem7[];
extern char g_earlierSceneMaskSelectItem8[];
extern char g_earlierSceneMaskSelectItem9[];
extern char g_earlierSceneMaskUpdateItem10[];
extern char g_earlierSceneMaskUpdateItem11[];
extern char g_earlierSceneMaskUpdateItem12[];
extern char g_earlierSceneMaskUpdateItem13[];
extern char g_earlierSceneMaskUpdateItem14[];
extern char g_earlierSceneMaskUpdateItem3[];
extern char g_earlierSceneMaskUpdateItem4[];
extern char g_earlierSceneMaskUpdateItem5[];
extern char g_earlierSceneMaskUpdateItem6[];
extern char g_earlierSceneMaskUpdateItem7[];
extern char g_earlierSceneMaskUpdateItem8[];
extern char g_earlierSceneMaskUpdateItem9[];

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

extern EarlierMenuScreen g_earlierSavedProfileScreens[1];
extern EarlierMenuScreen g_earlierOwnerPakScreens[2];
extern EarlierMenuScreen g_earlierMatchSetupScreens[1];
extern EarlierMenuScreen g_earlierInitialPlayersScreens[1];
extern EarlierMenuScreen g_earlierPlayerOptionsScreens[1];
extern EarlierMenuScreen g_earlierSceneMaskScreens[1];

EarlierMenuItem g_earlierRulesItems[3] = {
    { 0, 0, 0x21, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[313], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10081, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[303], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierItems_ForwardRulesLock, 0 },
    { 0, 0, 0x10081, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[304], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierItems_HandleSessionOptionPage, 0 },
};

EarlierMenuScreen g_earlierRulesScreens[1] = {
    { g_earlierRulesItems, sizeof(g_earlierRulesItems) / sizeof(g_earlierRulesItems[0]), 0, 0, 0, g_earlierMenu_DrawMenuEntries, 0, 1, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierControllerProfileItems[9] = {
    { 0, 0, 0x11001, 0, 0, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[49], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[50], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[51], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[52], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[53], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[54], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[55], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x11001, 0, 0, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[56], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[48], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierControllerProfileSelectItem9, 0 },
};

EarlierMenuScreen g_earlierControllerProfileScreens[1] = {
    { g_earlierControllerProfileItems, sizeof(g_earlierControllerProfileItems) / sizeof(g_earlierControllerProfileItems[0]), 0, 0, 0, g_earlierMenu_DrawMenuEntries, g_earlierCMenuProfile_HasRoundProgress, 8, 0, 0, 0, &g_earlierSavedProfileScreens[0] },
};

EarlierMenuItem g_earlierSavedProfileItems[5] = {
    { 0, 0, 0x11001, 0, 0, { 0, 0, 255, 2 }, (int)&g_earlierMenuLabels[37], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierCMenuProfile_OpenPrimaryProfileMenu, 0 },
    { 0, 0, 0x10101, 0, 8, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[38], g_earlierMenu_DrawMenuItemLabel, g_earlierCMenuProfile_BindSelectedDebugField, 0, 0 },
    { 0, 0, 0x411001, 0, 8, { 0, 0, 254, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, g_earlierCMenuProfile_FormatProfileQuantityLabel, g_earlierCMenuProfile_AdjustControllerSelection, 0 },
    { 0, 0, 0x411001, 0, 2, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[45], g_earlierMenu_DrawMenuItemLabel, g_earlierCMenuProfile_UpdateProfileModeLabel, g_earlierCMenuProfile_ToggleProfileMode, 0 },
    { 0, 0, 0x10041, 0, 5, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[48], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierCMenuProfile_OpenSecondaryProfileMenu, 0 },
};

EarlierMenuScreen g_earlierSavedProfileScreens[1] = {
    { g_earlierSavedProfileItems, sizeof(g_earlierSavedProfileItems) / sizeof(g_earlierSavedProfileItems[0]), 0, 0, 0, g_earlierMenu_DrawMenuEntries, g_earlierCMenuProfile_HasSavedRoundProgress, 4, 0, 0, 0, &g_earlierOwnerPakScreens[0] },
};

EarlierMenuItem g_earlierOwnerPakItems[3] = {
    { 1, 0, 0x30000000, 0, 0, { 0, 0, 255, 1 }, 903, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 3, 0, 0x410021, 0, 0, { 0, 0, 255, 1 }, (int)&g_menuSpinningModelView, g_earlierMenu_DrawMenuModel, g_earlierCMenuProfile_GameSpeedReturnZero, g_earlierCMenuProfile_UpdatePlayerAnimationChoice, 0 },
    { 0, 0, 0x10081, 0, 25, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[36], g_earlierMenu_DrawMenuItemLabel, g_earlierCMenuProfile_ProfileModeReturnZero, g_earlierCMenuProfile_OpenTimedPlayerDialog, 0 },
};

EarlierMenuScreen g_earlierOwnerPakScreens[2] = {
    { g_earlierOwnerPakItems, sizeof(g_earlierOwnerPakItems) / sizeof(g_earlierOwnerPakItems[0]), 0, g_earlierCMenuProfile_EnableOwnerControllerPak, 0, g_earlierMenu_DrawMenuEntries, g_earlierCMenuProfile_HasProfileRoundProgress, 1, 0, 0, 0, 0 },
    { g_earlierOwnerPakItems, sizeof(g_earlierOwnerPakItems) / sizeof(g_earlierOwnerPakItems[0]), 0, g_earlierCMenuProfile_EnableControllerPakAndClearStateVariant2, 0, g_earlierMenu_DrawMenuEntries, g_earlierCMenuProfile_HasProfileRoundProgress, 1, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierProfileDialogItems[4] = {
    { 1, 0, 0x30000000, 0, 0, { 0, 0, 255, 1 }, 903, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x10081, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[57], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10101, 0, 12, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[58], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierCMenuProfile_OpenPrimaryPlayerDialog, 0 },
    { 0, 0, 0x10101, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[59], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierCMenuProfile_OpenAlternatePlayerDialog, 0 },
};

EarlierMenuScreen g_earlierProfileDialogScreens[1] = {
    { g_earlierProfileDialogItems, sizeof(g_earlierProfileDialogItems) / sizeof(g_earlierProfileDialogItems[0]), 0, 0, 0, g_earlierMenu_DrawMenuEntries, g_earlierCMenuProfile_HasDialogRoundProgress, 2, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierSessionOptionsItems[11] = {
    { 1, 0, 0x10000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000201, 0, 12, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[474], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x410041, 0, 30, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, g_earlierItems_SelectOptionRowLabel, g_earlierInitial_ToggleMenuRowOption, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, g_earlierItems_SelectOptionRowLabel, g_earlierInitial_ToggleMenuRowOption, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, g_earlierItems_SelectOptionRowLabel, g_earlierInitial_ToggleMenuRowOption, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, g_earlierItems_SelectOptionRowLabel, g_earlierInitial_ToggleMenuRowOption, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, g_earlierItems_SelectOptionRowLabel, g_earlierInitial_ToggleMenuRowOption, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, g_earlierItems_SelectOptionRowLabel, g_earlierInitial_ToggleMenuRowOption, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, g_earlierItems_SelectOptionRowLabel, g_earlierInitial_ToggleMenuRowOption, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[528], g_earlierMenu_DrawMenuItemLabel, g_earlierItems_SelectOptionRowLabel, g_earlierInitial_ToggleMenuRowOption, 0 },
    { 0, 0, 0x10201, 0, 45, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[312], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierMenu_TryCreateMenu, 0 },
};

EarlierMenuScreen g_earlierSessionOptionsScreens[1] = {
    { g_earlierSessionOptionsItems, sizeof(g_earlierSessionOptionsItems) / sizeof(g_earlierSessionOptionsItems[0]), 0, 0, 0, g_earlierMenu_DrawMenuEntries, 0, 10, 0, 0, 0, &g_earlierMatchSetupScreens[0] },
};

EarlierMenuItem g_earlierMatchSetupItems[4] = {
    { 1, 0, 0x10000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000801, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[431], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10081, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[474], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierInitial_OpenMatchSetupMenu, 0 },
    { 0, 0, 0x10201, 0, 56, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[312], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierMenu_TryCreateMenu, 0 },
};

EarlierMenuScreen g_earlierMatchSetupScreens[1] = {
    { g_earlierMatchSetupItems, sizeof(g_earlierMatchSetupItems) / sizeof(g_earlierMatchSetupItems[0]), 0, 0, 0, g_earlierMenu_DrawMenuEntries, 0, 2, 0, 0, 0, &g_earlierInitialPlayersScreens[0] },
};

EarlierMenuItem g_earlierInitialPakItems[5] = {
    { 1, 0, 0x10000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000021, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[427], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10081, 0, 54, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[428], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierInitial_OpenDialogWithControllerPak, 0 },
    { 0, 0, 0x10081, 0, 4, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[429], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierInitial_OpenDialogAfterTimerReset, 0 },
    { 0, 0, 0x10201, 0, 73, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[34], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierInitial_RequestTransitionWithPakDisabled, 0 },
};

EarlierMenuScreen g_earlierInitialPakScreens[2] = {
    { g_earlierInitialPakItems, sizeof(g_earlierInitialPakItems) / sizeof(g_earlierInitialPakItems[0]), 0, g_earlierInitial_ProbeMenuControllerPak, 0, g_earlierMenu_DrawMenuEntries, 0, 2, 0, 0, 0, 0 },
    { g_earlierInitialPakItems, sizeof(g_earlierInitialPakItems) / sizeof(g_earlierInitialPakItems[0]), 0, g_earlierInitial_EnableMenuControllerPak, 0, g_earlierMenu_DrawMenuEntries, 0, 2, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierInitialBackdropItems[1] = {
    { 1, 0, 0x10000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
};

EarlierMenuScreen g_earlierInitialBackdropScreens[1] = {
    { g_earlierInitialBackdropItems, sizeof(g_earlierInitialBackdropItems) / sizeof(g_earlierInitialBackdropItems[0]), 0, 0, 0, g_earlierMenu_DrawMenuEntries, 0, 2, 0, 0, 0, &g_earlierInitialPlayersScreens[0] },
};

EarlierMenuItem g_earlierInitialPlayersItems[7] = {
    { 1, 0, 0x10000000, 0, 0, { 0, 0, 255, 1 }, 900, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x81, 0, 30, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[427], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierInitial_SelectInitialController, 0 },
    { 0, 0, 0x10081, 0, 12, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[430], g_earlierMenu_DrawMenuItemLabel, g_earlierInitial_UpdateMultiplayerAvailability, g_earlierInitial_OpenLocalPlayerSetup, 0 },
    { 0, 0, 0x10081, 0, 12, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[308], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierInitial_OpenDialogTopRow_eu, 0 },
    { 0, 0, 0x10081, 0, 12, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[501], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierInitial_OpenDialogMiddleRow_eu, 0 },
    { 0, 0, 0x10081, 0, 12, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[500], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierInitial_OpenDialogBottomRow_eu, 0 },
    { 0, 0, 0x10081, 0, 12, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[504], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierInitial_OpenTrackPreviewMenu, 0 },
};

EarlierMenuScreen g_earlierInitialPlayersScreens[1] = {
    { g_earlierInitialPlayersItems, sizeof(g_earlierInitialPlayersItems) / sizeof(g_earlierInitialPlayersItems[0]), 0, 0, 0, g_earlierMenu_DrawMenuEntries, 0, 1, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierGameOverItems[2] = {
    { 1, 0, 0, 0, 0, { 0, 0, 0, 0 }, 100, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x89, 0, 40, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[619], g_earlierMenu_DrawMenuItemLabel, g_earlierMulti_DecreaseGameOverTimer, 0, 0 },
};

EarlierMenuScreen g_earlierGameOverScreens[1] = {
    { g_earlierGameOverItems, sizeof(g_earlierGameOverItems) / sizeof(g_earlierGameOverItems[0]), 0, g_earlierInitial_ResetPlayerGameOverTimer, 0, g_earlierMenu_DrawMenuEntries, g_earlierMulti_CompleteGameOverDelay, 1, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierMultiplayerItems[49] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000801, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[73], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10080, 35, 22, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[530], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2000, g_earlierMultiplayerDrawItem4, 0, 0, 0x10D60000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2000, g_earlierMultiplayerDrawItem4, 0, 0, 0x10D60001 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2000, g_earlierMultiplayerDrawItem4, 0, 0, 0x10D60002 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2001, g_earlierMultiplayerDrawItem4, 0, 0, 0x10E00000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2001, g_earlierMultiplayerDrawItem4, 0, 0, 0x10E00001 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2001, g_earlierMultiplayerDrawItem4, 0, 0, 0x10E00002 },
    { 1, 0, 0x24010, 41, 0, { 0, 0, 0, 0 }, 2020, g_earlierMultiplayerDrawItem4, 0, 0, 0x11080000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2080, g_earlierMultiplayerDrawItem4, 0, 0, 0x11940000 },
    { 0, 0, 0x10080, 35, 3, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[531], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2002, g_earlierMultiplayerDrawItem4, 0, 0, 0x10EA0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2002, g_earlierMultiplayerDrawItem4, 0, 0, 0x10EA0001 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2002, g_earlierMultiplayerDrawItem4, 0, 0, 0x10EA0002 },
    { 1, 0, 0x24010, 60, 0, { 0, 0, 0, 0 }, 2061, g_earlierMultiplayerDrawItem4, 0, 0, 0x11320000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2041, g_earlierMultiplayerDrawItem4, 0, 0, 0x111E0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2021, g_earlierMultiplayerDrawItem4, 0, 0, 0x11090000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2080, g_earlierMultiplayerDrawItem4, 0, 0, 0x11940001 },
    { 0, 0, 0x10080, 35, 3, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[532], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2003, g_earlierMultiplayerDrawItem4, 0, 0, 0x10F40000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2003, g_earlierMultiplayerDrawItem4, 0, 0, 0x10F40001 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2003, g_earlierMultiplayerDrawItem4, 0, 0, 0x10F40002 },
    { 1, 0, 0x24010, 60, 0, { 0, 0, 0, 0 }, 2063, g_earlierMultiplayerDrawItem4, 0, 0, 0x11300000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2040, g_earlierMultiplayerDrawItem4, 0, 0, 0x111C0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2022, g_earlierMultiplayerDrawItem4, 0, 0, 0x110A0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2080, g_earlierMultiplayerDrawItem4, 0, 0, 0x11940002 },
    { 0, 0, 0x10080, 35, 3, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[533], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2004, g_earlierMultiplayerDrawItem4, 0, 0, 0x10FE0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2004, g_earlierMultiplayerDrawItem4, 0, 0, 0x10FE0001 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2004, g_earlierMultiplayerDrawItem4, 0, 0, 0x10FE0002 },
    { 1, 0, 0x24010, 60, 0, { 0, 0, 0, 0 }, 2062, g_earlierMultiplayerDrawItem4, 0, 0, 0x11340000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2044, g_earlierMultiplayerDrawItem4, 0, 0, 0x11200000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2023, g_earlierMultiplayerDrawItem4, 0, 0, 0x110B0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2080, g_earlierMultiplayerDrawItem4, 0, 0, 0x11940003 },
    { 0, 0, 0x10080, 35, 3, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[534], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2004, g_earlierMultiplayerDrawItem4, 0, 0, 0x10FE0003 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2004, g_earlierMultiplayerDrawItem4, 0, 0, 0x10FE0004 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2004, g_earlierMultiplayerDrawItem4, 0, 0, 0x10FE0005 },
    { 1, 0, 0x24010, 60, 0, { 0, 0, 0, 0 }, 2060, g_earlierMultiplayerDrawItem4, 0, 0, 0x11330000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2043, g_earlierMultiplayerDrawItem4, 0, 0, 0x111F0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2024, g_earlierMultiplayerDrawItem4, 0, 0, 0x110C0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2080, g_earlierMultiplayerDrawItem4, 0, 0, 0x11940004 },
    { 0, 0, 0x10080, 35, 3, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[535], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 1, 0, 0x24010, 117, 0, { 0, 0, 0, 0 }, 2064, g_earlierMultiplayerDrawItem4, 0, 0, 0x11310000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2042, g_earlierMultiplayerDrawItem4, 0, 0, 0x111D0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2025, g_earlierMultiplayerDrawItem4, 0, 0, 0x110D0000 },
    { 1, 0, 0x24010, 3, 0, { 0, 0, 0, 0 }, 2080, g_earlierMultiplayerDrawItem4, 0, 0, 0x11940005 },
    { 0, 0, 0x10081, 0, 30, { 0, 0, 0, 0 }, (int)&g_earlierMenuLabels[74], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierMulti_CreateMenuWithDefaultMusicGain, 0 },
};

EarlierMenuScreen g_earlierMultiplayerScreens[1] = {
    { g_earlierMultiplayerItems, sizeof(g_earlierMultiplayerItems) / sizeof(g_earlierMultiplayerItems[0]), 0, g_earlierMulti_EmptyItemHook, 0, g_earlierMenu_DrawMenuEntries, 0, 48, 0, 0, 0, &g_earlierPlayerOptionsScreens[0] },
};

EarlierMenuItem g_earlierControllerReturnItems[1] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
};

EarlierMenuScreen g_earlierControllerReturnScreens[2] = {
    { g_earlierControllerReturnItems, sizeof(g_earlierControllerReturnItems) / sizeof(g_earlierControllerReturnItems[0]), 0, g_earlierControllerReturnInitializeScreen1, 0, g_earlierMenu_DrawMenuEntries, 0, 9, 0, 0, 0, &g_earlierSceneMaskScreens[0] },
    { g_earlierControllerReturnItems, sizeof(g_earlierControllerReturnItems) / sizeof(g_earlierControllerReturnItems[0]), 0, g_earlierItems_PrepareControllerReturn, 0, g_earlierMenu_DrawMenuEntries, 0, 9, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierPlayerOneItems[3] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x401, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[391], g_earlierMenu_DrawMenuItemLabel, g_earlierPlayer_FormatPlayerPartnerStatus, 0, 0 },
    { 1, 0, 0x20010001, 0, 0, { 0, 0, 0, 1 }, 301, g_earlierPlayer_DrawPulsingMenuSprite, 0, g_earlierPlayer_RespawnItemPlayer, 0 },
};

EarlierMenuItem g_earlierPlayerTwoItems[3] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x401, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[399], g_earlierMenu_DrawMenuItemLabel, g_earlierPlayer_FormatPlayerPartnerStatus, 0, 0 },
    { 1, 0, 0x20010001, -20, 0, { 236, 0, 0, 1 }, 301, g_earlierPlayer_DrawPulsingMenuSprite, 0, g_earlierPlayer_RespawnItemPlayer, 0 },
};

EarlierMenuItem g_earlierPlayerThreeItems[3] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x401, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[407], g_earlierMenu_DrawMenuItemLabel, g_earlierPlayer_FormatPlayerPartnerStatus, 0, 0 },
    { 1, 0, 0x20010001, 0, 0, { 0, 0, 0, 1 }, 301, g_earlierPlayer_DrawPulsingMenuSprite, 0, g_earlierPlayer_RespawnItemPlayer, 0 },
};

EarlierMenuItem g_earlierPlayerFourItems[3] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x401, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[415], g_earlierMenu_DrawMenuItemLabel, g_earlierPlayer_FormatPlayerPartnerStatus, 0, 0 },
    { 1, 0, 0x20010001, 0, 0, { 0, 0, 0, 1 }, 301, g_earlierPlayer_DrawPulsingMenuSprite, 0, g_earlierPlayer_RespawnItemPlayer, 0 },
};

EarlierMenuScreen g_earlierPlayerScreens[12] = {
    { g_earlierPlayerOneItems, sizeof(g_earlierPlayerOneItems) / sizeof(g_earlierPlayerOneItems[0]), 0, g_earlierPlayer_ConfigurePlayerMenuFlags, 0, g_earlierMenu_DrawMenuEntries, g_earlierPlayer_UpdatePlayerRespawnDelay, 2, 0, 0, 0, 0 },
    { g_earlierPlayerTwoItems, sizeof(g_earlierPlayerTwoItems) / sizeof(g_earlierPlayerTwoItems[0]), 0, g_earlierPlayer_ConfigurePlayerMenuFlags, 0, g_earlierMenu_DrawMenuEntries, g_earlierPlayer_UpdatePlayerRespawnDelay, 2, 0, 0, 0, 0 },
    { g_earlierPlayerThreeItems, sizeof(g_earlierPlayerThreeItems) / sizeof(g_earlierPlayerThreeItems[0]), 0, g_earlierPlayer_ConfigurePlayerMenuFlags, 0, g_earlierMenu_DrawMenuEntries, g_earlierPlayer_UpdatePlayerRespawnDelay, 2, 0, 0, 0, 0 },
    { g_earlierPlayerFourItems, sizeof(g_earlierPlayerFourItems) / sizeof(g_earlierPlayerFourItems[0]), 0, g_earlierPlayer_ConfigurePlayerMenuFlags, 0, g_earlierMenu_DrawMenuEntries, g_earlierPlayer_UpdatePlayerRespawnDelay, 2, 0, 0, 0, 0 },
    { g_earlierPlayerOneItems, sizeof(g_earlierPlayerOneItems) / sizeof(g_earlierPlayerOneItems[0]), 0, g_earlierPlayer_ConfigureAndProbeControllerPak, 0, g_earlierMenu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerTwoItems, sizeof(g_earlierPlayerTwoItems) / sizeof(g_earlierPlayerTwoItems[0]), 0, g_earlierPlayer_ConfigureAndProbeControllerPak, 0, g_earlierMenu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerThreeItems, sizeof(g_earlierPlayerThreeItems) / sizeof(g_earlierPlayerThreeItems[0]), 0, g_earlierPlayer_ConfigureAndProbeControllerPak, 0, g_earlierMenu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerFourItems, sizeof(g_earlierPlayerFourItems) / sizeof(g_earlierPlayerFourItems[0]), 0, g_earlierPlayer_ConfigureAndProbeControllerPak, 0, g_earlierMenu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerOneItems, sizeof(g_earlierPlayerOneItems) / sizeof(g_earlierPlayerOneItems[0]), 0, g_earlierPlayer_ConfigureControllerPakMenu, 0, g_earlierMenu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerTwoItems, sizeof(g_earlierPlayerTwoItems) / sizeof(g_earlierPlayerTwoItems[0]), 0, g_earlierPlayer_ConfigureControllerPakMenu, 0, g_earlierMenu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerThreeItems, sizeof(g_earlierPlayerThreeItems) / sizeof(g_earlierPlayerThreeItems[0]), 0, g_earlierPlayer_ConfigureControllerPakMenu, 0, g_earlierMenu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
    { g_earlierPlayerFourItems, sizeof(g_earlierPlayerFourItems) / sizeof(g_earlierPlayerFourItems[0]), 0, g_earlierPlayer_ConfigureControllerPakMenu, 0, g_earlierMenu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierSceneMaskItems[15] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000021, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[500], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x400041, 0, 47, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[0], g_earlierMenu_DrawMenuItemLabel, g_earlierSceneMaskUpdateItem3, g_earlierSceneMaskSelectItem3, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[3], g_earlierMenu_DrawMenuItemLabel, g_earlierSceneMaskUpdateItem4, g_earlierSceneMaskSelectItem4, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[6], g_earlierMenu_DrawMenuItemLabel, g_earlierSceneMaskUpdateItem5, g_earlierSceneMaskSelectItem5, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[8], g_earlierMenu_DrawMenuItemLabel, g_earlierSceneMaskUpdateItem6, g_earlierSceneMaskSelectItem6, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[11], g_earlierMenu_DrawMenuItemLabel, g_earlierSceneMaskUpdateItem7, g_earlierSceneMaskSelectItem7, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[15], g_earlierMenu_DrawMenuItemLabel, g_earlierSceneMaskUpdateItem8, g_earlierSceneMaskSelectItem8, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[19], g_earlierMenu_DrawMenuItemLabel, g_earlierSceneMaskUpdateItem9, g_earlierSceneMaskSelectItem9, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[21], g_earlierMenu_DrawMenuItemLabel, g_earlierSceneMaskUpdateItem10, g_earlierSceneMaskSelectItem10, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[23], g_earlierMenu_DrawMenuItemLabel, g_earlierSceneMaskUpdateItem11, g_earlierSceneMaskSelectItem11, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[25], g_earlierMenu_DrawMenuItemLabel, g_earlierSceneMaskUpdateItem12, g_earlierSceneMaskSelectItem12, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[26], g_earlierMenu_DrawMenuItemLabel, g_earlierSceneMaskUpdateItem13, g_earlierSceneMaskSelectItem13, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[32], g_earlierMenu_DrawMenuItemLabel, g_earlierSceneMaskUpdateItem14, g_earlierSceneMaskSelectItem14, 0 },
    { 0, 0, 0x10201, 0, 30, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[34], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierMenu_TryCreateMenu, 0 },
};

EarlierMenuScreen g_earlierSceneMaskScreens[1] = {
    { g_earlierSceneMaskItems, sizeof(g_earlierSceneMaskItems) / sizeof(g_earlierSceneMaskItems[0]), 0, g_earlierItems_ResetScreenModeFadeCooldown, 0, g_earlierMenu_DrawMenuEntries, 0, 14, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierRecordTypeItems[5] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000041, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[72], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x101, 0, 93, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[301], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10101, 0, 10, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[303], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierPak_StopMusicAndResetMatch, 0 },
    { 0, 0, 0x10101, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[304], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierMenu_TryCreateMenu, 0 },
};

EarlierMenuScreen g_earlierRecordTypeScreens[1] = {
    { g_earlierRecordTypeItems, sizeof(g_earlierRecordTypeItems) / sizeof(g_earlierRecordTypeItems[0]), 0, g_earlierPak_SetRecordTypeFour, 0, g_earlierMenu_DrawMenuEntries, 0, 4, 0, 0, 0, &g_earlierPlayerOptionsScreens[0] },
};

EarlierMenuItem g_earlierVolumeItems[7] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8002001, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[504], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x410041, 0, 50, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[508], g_earlierMenu_DrawMenuItemLabel, g_earlierPak_UpdateMusicVolumeLabel, g_earlierPak_AdjustMusicVolume, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[512], g_earlierMenu_DrawMenuItemLabel, g_earlierPak_FormatSfxVolume, g_earlierPak_AdjustSfxVolume, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[516], g_earlierMenu_DrawMenuItemLabel, g_earlierPak_UpdateSpeechVolumeLabel, g_earlierPak_AdjustThirdVolume, 0 },
    { 0, 0, 0x410041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[517], g_earlierMenu_DrawMenuItemLabel, g_earlierPak_FormatMusicPreview, g_earlierPak_SelectMusicPreview, 0 },
    { 0, 0, 0x410401, 0, 68, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[34], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierPak_RestoreAudioAndCloseMenu, 0 },
};

EarlierMenuScreen g_earlierVolumeScreens[1] = {
    { g_earlierVolumeItems, sizeof(g_earlierVolumeItems) / sizeof(g_earlierVolumeItems[0]), 0, 0, 0, g_earlierMenu_DrawMenuEntries, 0, 2, 0, 0, 0, 0 },
};

EarlierMenuItem g_earlierPlayerOptionsItems[10] = {
    { 1, 0, 0x50000000, 0, 0, { 0, 0, 255, 1 }, 901, g_earlierMenu_DrawMenuOptionSprite, 0, 0, 0 },
    { 0, 0, 0x8000041, 0, 8, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[64], g_earlierMenu_DrawMenuItemLabel, 0, 0, 0 },
    { 0, 0, 0x10041, 0, 40, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[65], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem3, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[66], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem4, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[68], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem5, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[70], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem6, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[504], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem7, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[308], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem8, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[71], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem9, 0 },
    { 0, 0, 0x10041, 0, 0, { 0, 0, 255, 1 }, (int)&g_earlierMenuLabels[72], g_earlierMenu_DrawMenuItemLabel, 0, g_earlierPlayerOptionsSelectItem10, 0 },
};

EarlierMenuScreen g_earlierPlayerOptionsScreens[1] = {
    { g_earlierPlayerOptionsItems, sizeof(g_earlierPlayerOptionsItems) / sizeof(g_earlierPlayerOptionsItems[0]), 0, g_earlierPak_EnterPlayerOptions, g_earlierPak_RestoreControllerSetup, g_earlierPak_RenderMenuEntryCallback, 0, 2, 0, 0, 0, 0 },
};
#endif
