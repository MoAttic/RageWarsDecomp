#ifndef FRONTEND_ADDRESS_SYMBOLS_H
#define FRONTEND_ADDRESS_SYMBOLS_H
#include "Frontend/frontend.h"
#include "Common/format.h"
#include "Data/Overlays/Portal/linktables_addresses.h"
#include "Menu/Unlocklist/menu_updatescrollingchoicescreen_symbols.h"
#include "Common/packed_callback_symbols.h"
#include "Data/Overlays/Menu/linktables_addresses.h"
#include "Engine/lighting.h"
#include "frontend_symbols.h"
#include "Engine/Unicol/unicol.h"
#include "Common/menu_screen_setup.h"
#include "Common/globals.h"
#include "Common/shared_menureply.h"
#include "Common/sessionhandlerrow.h"
#include "Common/triple.h"
#include "Data/CharacterPreview/character_preview.h"
#include "Achieve/achieve_address_symbols.h"
#include "Data/Overlays/Credits/objectdata_addresses.h"
#include "Ai/nav_symbols.h"
#include "Ai/ai_shared_symbols.h"
#include "Engine/cheats.h"
#include "Engine/Instance/gobjinst.h"
#include "Common/legacy_collision_actor.h"
#include "Common/effectrender.h"
#include "Ai/player_symbols.h"
#include "Common/characterselectionroot.h"
#include "Frontend/player_menu_records.h"
#include "Common/menu_options_and_results.h"
#include "Common/frontend_video_mode.h"
#include "Common/osviscale.h"
#include "Common/runtime_declarations.h"
#include "Common/match_settings.h"
#include "Common/archive_chunk_images.h"
#include "Common/vector.h"
#include "Common/widget_tree.h"
#include "Frontend/screen.h"
#include "Common/menu_model_preview.h"
#include "Common/resident_event_handler.h"
#include "Frontend/join_player_names.h"
typedef s32 (*CompactOptionsEventHandler)(void *, s32, s32, s32, s32);
typedef s32 (*TabOptionsEventHandler)(void *, s32, s32, s32, s32);
typedef s32 (*MatchOptionsEventCallback)(void *, s32, s32, s32, s32);
typedef s32 (*PlayModeEventHandler)(void *, s32, s32, s32, s32);
typedef s32 (*EquipmentEventHandler)(void *, s32, s32, s32, s32);
typedef s32 (*PlayerCountEventHandler)(void *, s32, s32, s32, s32);
typedef s32 (*TrialCatalogueEventHandlerFn)(void *, s32, s32, s32, s32);
typedef s32 (*TrialOptionsEventHandlerFn)(void *, s32, s32, s32, s32);
typedef s32 (*ResultsEventHandler)(void *, s32, s32, s32, s32);
typedef s32 (*PauseMenuEventHandler)(void *, s32, s32, s32, s32);
typedef s32 (*ConfirmationMenuEventHandler)(void *, s32, s32, s32, s32);
typedef s32 (*NodePairMenuEventHandler)(void *, s32, s32, s32, s32);
typedef s32 (*PakProfileEventHandler)(void *, s32, s32, s32, s32);
typedef s32 (*ResidentActorEventHandler)(void *, s32, s32, s32, s32);
struct BatchRec;
struct FrontendVideoDimensions;
struct InstanceHdr;
struct PlayerRecord;
struct ResidentEventHandlerEntry;
struct ArchiveTextureEntry;
struct MatchScoreScreen;
struct Pulse;
/* Symbols that exist only at a fixed ROM address; each is referenced through its address. */
extern char g_SelectModalPromptLabelStateOtherText[];
extern char g_bloodColorOffText[];
extern char g_collisionSurfaceExcludedFromTrace[];
extern s32 g_globalGameplayFlags[];
extern char g_menuOptionGouraudModeDisabledText[];
extern char g_menuOptionJuansCheatDisabledText[];
extern char g_menuOptionZachAttackCheatDisabledText[];
extern char g_menuOptionAllMapDisabledText[];
extern char g_menuOptionBlackoutDisabledText[];
extern char g_menuOptionFrootyStripesDisabledText[];
extern char g_menuOptionAllWeaponsDisabledText[];
extern char g_menuOptionUnlimitedAmmoDisabledText[];
extern char g_menuOptionAllSpecialObjectsDisabledText[];
extern char g_menuOptionBigHeadModeDisabledText[];
extern char g_menuOptionTinyModeDisabledText[];
extern char g_menuOptionStickModeDisabledText[];
extern char g_menuOptionBigHandsFeetModeDisabledText[];
extern char g_menuOptionPenAndInkModeDisabledText[];
extern char g_pakAlternateActionLabel[];
extern char g_pakConfirmationDefaultLabel[];
extern char g_pakOwnerChannelLabelFixed[];
extern char g_pakPreviewKindLabelProfile[];
extern char g_pakStatusLabelTemplate[];
extern char g_weaponSelectNormalText[];
extern char g_playerOptionControlSideLeftText[];
extern char s_nodeDefaultFieldText[];
extern int g_loadoutBonusWeaponItems[];
extern int g_loadoutSpecialWeaponItems[];
extern struct PlayerRecord g_profileUnlockFlagBase[];
extern struct OptionsCommitContext *g_optionsPage;
typedef s32 (*GameOptionsEventHandler)(void *, s32, s32, s32, s32);
extern GameOptionsEventHandler g_gameOptionsEventHandlers;
extern CompactOptionsEventHandler g_compactOptionsEventHandlers;
extern struct CompactOptionsCommitContext *g_gameOptionsScreenState;
extern TabOptionsEventHandler g_tabOptionsEventHandlers;
extern void *g_destinationColorBuffer;
extern void *g_sourceColorBuffer;
extern u32 g_sourceEncodedColor;
extern u32 g_destinationEncodedColor;
extern u8 g_destinationColorMiddleByte;
extern void (*g_readSourceIndex)();
extern char g_setupNameCursorLabelText[];
extern char *g_syraNameLocalized[];
extern char g_joinCharacterPreviewLabelText[];
extern struct PlayerJoinRequestEntry g_joinRequestRanks[];
extern unsigned char g_joinRequestRankBytes[];
/**
 * Score thresholds for one rank, indexed by the number of active entries minus one.
 * @behavior Gives the results screen the five score thresholds of a rank, so it can tell which reward a player's score reaches.
 */
typedef struct RewardBudgetRow {
    s32 thresholds[5];
} RewardBudgetRow;
extern RewardBudgetRow g_rewardScoreBudgets[5];
extern struct FrontendKeySlotEntry g_frontendKeyUnlockEntries[];
extern struct CharacterData_t g_frontendKeyEntries[];
extern struct MatchOptionsScreen *g_matchOptionsScreen;
extern MatchOptionsEventCallback g_matchOptionsEventCallbacks;
extern char g_Frontend_ActivateMatchOptionActionPackedAddress_eu[];
extern char g_Frontend_CreateMatchOptionsPackedAddress_eu[];
extern char g_Frontend_ExitMatchOptionsPackedAddress_eu[];
extern char g_Frontend_MatchOptionsScenarioSetupHandlerPackedAddress[];
extern char g_Frontend_RefreshMatchSlotsOnZeroEventAltPackedAddress_eu[];
extern char g_Frontend_RefreshMatchSlotsOnZeroEventPackedAddress_eu[];
extern char g_Frontend_ResetMatchOptionOnEventPackedAddress_eu[];
extern char g_Frontend_ReturnMatchOptionsEventZeroPackedAddress_eu[];
extern char addrLow_Frontend_ActivateMatchOptionAction[];
extern char addrLow_Frontend_CreateMatchOptions[];
extern char addrLow_Frontend_ExitMatchOptions[];
extern char addrLow_Frontend_MatchOptionsEvent0E03ScenarioSetupEvent0E08Handler[];
extern char addrLow_Frontend_RefreshMatchSlotsOnZeroEventAlt[];
extern char addrLow_Frontend_RefreshMatchSlotsOnZeroEvent[];
extern char addrLow_Frontend_ResetMatchOptionOnEvent[];
extern char addrLow_Frontend_ReturnMatchOptionsEventZero[];
extern PlayModeEventHandler g_playModeEventHandlers;
extern s8 g_profileSlotEnabledFlags[];
extern u8 g_profileUnlockGroupFlags[];
extern EquipmentEventHandler g_equipmentEventHandlers;
extern struct WidgetRect g_frontendClipBounds;
extern struct ManagerFrontendReleaseAllChunkImages g_frontendResourceScreenCount;
extern struct ArchiveTextureEntry *g_frontendResourceTextures;
extern struct FrontendTextureTimerEntry *g_frontendResourceTextureTimers;
extern char s_frontendResourceOpenMode;
extern void Frontend_ConfigureOwnedImage(struct Config *out, int type, short x, short y, int a, int b, int enable1, int d, int e, int enable2, int f, int g, int last);
extern void *g_frontendResourceFonts;
extern s32 g_pakUseScannedChannel;
extern s32 g_pakPlayerMessagePending;
extern struct LinkedProfileOwnerRecord g_profileSlotResetWord[];
extern struct PlayerSettingsOptionRow g_characterPortraitRecords[];
extern struct StateFlags g_equipmentPanelWidgetIds[][19];
extern f32 g_fourPlayerBadgeScale;
extern f32 g_fourPlayerBadgeCardScale;
extern f32 g_fourPlayerBadgeAngularVelocity;
extern f32 g_fourPlayerBadgeLowerRowY;
extern f32 g_fourPlayerBadgeUpperY;
extern f32 g_fourPlayerBadgeLowerY;
extern Gfx *g_displayListCursor;
extern PlayerCountEventHandler g_playerCountEventHandlers;
extern void Random_InitGameStatus(f32,s32,s32,s32,s32,s32,s32);
extern TrialCatalogueEventHandlerFn g_trialCatalogueEventHandlers;
extern TrialOptionsEventHandlerFn g_trialOptionsEventHandlers;
extern struct MatchScoreScreen *g_matchResultBadgeScreen;
extern ResultsEventHandler g_resultsEventHandlers;
extern s32 g_simpleObjectPauseState;
extern struct ResultsHeadingCharacter g_resultCharacterHeadings[];
extern s32 g_frontendCurrentVideoModeIndex;
extern struct FrontendVideoDimensions g_frontendRegionVideoModes[2][5];
extern struct FrontendVideoModeParameters g_frontendDefaultVideoModes[];
extern struct FrontendRenderConfig g_frontendVideoModeRenderConfigs[];
extern u8 g_frontendSavedVideoModeIndex[];
extern unsigned short g_frontendVideoModeId;
extern Modep g_frontendVideoMode;
extern Modep g_videoModeLabels[];
extern int g_frontendActiveVideoModeIndex;
extern int g_frontendScreenModeHiRezLabel;
extern int g_frontendScreenModeHiRezLetterboxLabel;
extern int g_frontendScreenModeLoRezLetterboxLabel;
extern char g_SmpButton_DestroyButtonControllerPackedAddress[];
extern char g_SmpButton_DestroyListControllerPackedAddress[];
extern char g_SmpButton_DimButtonItemsPackedAddress[];
extern char g_SmpButton_DimButtonItemsWithSoundPackedAddress[];
extern char g_SmpButton_DimListItemsPackedAddress[];
extern char g_SmpButton_DimListItemsWithSoundPackedAddress[];
extern char g_SmpButton_HighlightButtonItemsPackedAddress[];
extern char g_SmpButton_HighlightListItemsPackedAddress[];
extern char g_SmpButton_SelectNextListEntryPackedAddress[];
extern char g_SmpButton_SelectPreviousListEntryPackedAddress[];
extern char addrLow_SmpButton_DestroyButtonController[];
extern char addrLow_SmpButton_DestroyListController[];
extern char addrLow_SmpButton_DimButtonItems[];
extern char addrLow_SmpButton_DimButtonItemsWithSound[];
extern char addrLow_SmpButton_DimListItems[];
extern char addrLow_SmpButton_DimListItemsWithSound[];
extern char addrLow_SmpButton_HighlightButtonItems[];
extern char addrLow_SmpButton_HighlightListItems[];
extern char addrLow_SmpButton_SelectNextListEntry[];
extern char addrLow_SmpButton_SelectPreviousListEntry[];
extern char addrLow_SmpFlicker_DestroyController[];
extern char addrLow_SmpFlicker_UpdateFlicker[];
extern char addrLow_SmpFrameAnim_DestroyController[];
extern char addrLow_SmpFrameAnim_UpdateFrameSequence[];
extern char addrLow_SmpList_DestroyController[];
extern char addrLow_SmpList_HandleDecrementInput[];
extern char addrLow_SmpList_HandleIncrementInput[];
extern char addrLow_SmpList_HandleStopEvent[];
extern char addrLow_SmpList_ResetEntryCommands[];
extern char addrLow_SmpList_UpdateSliderMotion[];
extern char addrLow_SmpOverlay_FollowListSlotTarget_eu[];
extern char addrLow_SmpOverlay_FollowTextSlotTarget_eu[];
extern char addrLow_SmpOverlay_FollowChildSlotTarget_eu[];
extern char addrLow_SmpOverlay_FollowOverlaySlotTarget_eu[];
extern char g_SmpOverlay_ForwardSlotEventPackedAddress[];
extern char g_SmpOverlay_FreeEventObjectPackedAddress[];
extern char g_SmpOverlay_ReturnUnhandledEventPackedAddress[];
extern char addrLow_SmpOverlay_SelectListWidgets_eu[];
extern char addrLow_SmpSlider_DestroyController[];
extern char g_SmpSlider_DimSliderItemsPackedAddress[];
extern char addrLow_SmpOverlay_FollowSlotTarget2c[];
extern char addrLow_SmpOverlay_FollowSlotTarget30[];
extern char addrLow_SmpOverlay_FollowSlotTarget34[];
extern char addrLow_SmpOverlay_FollowSlotTarget38[];
extern char addrLow_SmpOverlay_ForwardSlotEvent[];
extern char addrLow_SmpOverlay_FreeEventObject[];
extern char addrLow_SmpOverlay_ReturnUnhandledEvent[];
extern char addrLow_SmpOverlay_SetListWidgetFlag40[];
extern char addrLow_SmpSlider_DimSliderItems[];
extern char addrLow_SmpSlider_HighlightSliderItems[];
extern char addrLow_Smp_UpdateFadeProgress[];
extern char g_smpFrameAnim_DestroyControllerEntry[];
extern PauseMenuEventHandler g_pauseMenuEventHandlers;
extern ConfirmationMenuEventHandler g_confirmationMenuEventHandlers;
extern NodePairMenuEventHandler g_nodePairMenuEventHandlers;
extern struct BatchRec g_textBatches[];
extern u8 *g_optionsOffLabels[];
extern char *g_optionsResolutionLoRezChoiceLabels[];
extern char *g_optionsResolutionHiRezChoiceLabels[];
extern char *g_optionsResolutionLetterboxChoiceLabels[];
extern struct ResidentEventHandlerEntry g_joinOptionsEventHandlers[];
extern struct TextEntry g_rewardItemTiers[][17];
extern struct PlayerJoinRequestEntry g_joinRequestEntries[3];
extern struct JoinNameEntry g_joinPlayerNamesLocalized[];
/* One 12-byte row per menu event: the event id, the actor kind it applies to (30000 matches any) and its handler. */
extern struct ResidentEventHandlerEntry g_matchMenuEventIds[];
/* German build: the same 12-byte rows as g_matchMenuEventIds. */
extern struct ResidentEventHandlerEntry g_germanMatchMenuEventIds[];
/* The seven match-options list labels in screen order: two for the select list, five for the cursor list
   (the third cursor label, the normal cursor, is also read by the player settings screens). Each is its own
   word: the screen loads each label by its own address. eu keeps one pointer per language in each row. */
extern char *g_matchOptionsSelectFirstLabel;
extern char *g_matchOptionsSelectSecondLabel;
extern char *g_matchOptionsCursorFirstLabel;
extern char *g_matchOptionsCursorSecondLabel;
extern char *g_matchOptionsCursorNormalLabel[1];
extern char *g_matchOptionsCursorFourthLabel;
extern char *g_matchOptionsCursorFifthLabel;
#if defined(VERSION_EU)
extern char *g_matchOptionsListLabelsByLanguage[7][4];
#elif defined(VERSION_EU_X)
extern char *g_matchOptionsListLabelsByLanguage[7][3];
#endif
extern char *g_matchOptionsCursorNormalLabelByLanguage[];
extern char g_Frontend_CreateMatchOptionsPackedAddress_us_us_rev1[];
extern char g_Frontend_DestroyMatchOptionsPackedAddress[];
extern char g_Frontend_ReturnMatchOptionsEventZeroPackedAddress_us_us_rev1[];
extern char g_Frontend_ResetMatchOptionOnEventPackedAddress_us_us_rev1[];
extern char g_Frontend_ActivateMatchOptionActionPackedAddress_us_us_rev1[];
extern char g_Frontend_ExitMatchOptionsPackedAddress_us_us_rev1[];
extern char g_Frontend_RefreshMatchSlotsOnZeroEventPackedAddress_us_us_rev1[];
extern char g_Frontend_RefreshMatchSlotsOnZeroEventAltPackedAddress_us_us_rev1[];
extern char addrLow_Frontend_CreateMatchOptions2[];
extern char addrLow_Frontend_DestroyMatchOptions[];
extern char addrLow_Frontend_ReturnMatchOptionsEventZero2[];
extern char addrLow_Frontend_ResetMatchOptionOnEvent2[];
extern char addrLow_Frontend_ActivateMatchOptionAction2[];
extern char addrLow_Frontend_ExitMatchOptions2[];
extern char addrLow_Frontend_RefreshMatchSlotsOnZeroEvent2[];
extern char addrLow_Frontend_RefreshMatchSlotsOnZeroEventAlt2[];
extern char addrLow_Snapshot_BeginProfileSave[];
extern char addrLow_Snapshot_BeginProfileLoad[];
extern char addrLow_Snapshot_CheckControllerPak[];
extern char addrLow_Snapshot_BeginSnapshotSave[];
extern char addrLow_Snapshot_BeginBlockLoad[];
extern char addrLow_Snapshot_SelectNote[];
extern char addrLow_Snapshot_UpdateNoteLabel[];
extern char addrLow_Snapshot_UpdateSpaceLabel[];
extern char addrLow_Snapshot_HandleMenuAction[];
extern char addrLow_Snapshot_CloseNoteBrowser[];
extern char addrLow_Snapshot_UpdateThresholdLabel[];
extern char g_Pak_ConfirmProfileOrDeleteNotePackedAddress[];
extern char g_Pak_ClosePromptByKindPackedAddress[];
extern char g_Pak_ConfirmPendingOperationPackedAddress[];
extern char g_Timer_CancelPendingOperationPackedAddress[];
extern char g_Timer_CheckMenuPakChangePackedAddress[];
extern char g_Timer_CheckChangedMenuChannelPackedAddress[];
extern char g_Timer_UpdateManagerStatusPackedAddress[];
extern char g_Timer_UpdateManagerChannelLabelPackedAddress[];
extern char addrLow_Timer_UpdateOwnerChannelLabel[];
extern char addrLow_Timer_UpdateOperationChoiceLabel[];
extern char g_Timer_SetManagerHeadingPackedAddress[];
extern char g_Timer_EnableAlternatePromptPackedAddress[];
extern char g_Timer_DisableAlternatePromptPackedAddress[];
extern char g_Timer_UpdateAlternatePromptLabelPackedAddress[];
extern char g_Timer_UpdatePreviewDepthLabelPackedAddress[];
extern char g_Timer_FormatPreviewPageCountPackedAddress[];
extern char g_Timer_FormatPreviewValuePackedAddress[];
extern char addrLow_Timer_FormatPreviewDottedTriple[];
extern char g_Timer_FormatPreviewDottedTriplePackedAddress[];
extern char g_Timer_UpdateAlternateActionLabelPackedAddress[];
extern char g_Timer_OpenSelectedPromptPackedAddress[];
extern char g_Timer_EnableProfilePreviewPackedAddress[];
extern char g_Timer_ClearProfilePreviewPackedAddress[];
extern char g_Timer_EnableAlternatePromptPackedAddress_Objectdata[];
extern char g_Timer_UpdatePreviewKindLabelPackedAddress[];
extern char g_Status_FormatRightAlignedPreviewNamePackedAddress[];
extern char g_Status_UpdateStatusTextPackedAddress[];
extern char addrLow_Pak_FormatPreviewFourDigitValue[];
extern char g_Pak_UpdateProfileActionLabelPackedAddress[];
extern char g_Pak_OpenProfileActionPromptPackedAddress[];
extern char g_Pak_SelectPromptKindZeroPackedAddress[];
extern char addrLow_Pak_ConfirmProfileOrDeleteNote[];
extern char addrLow_Pak_ClosePromptByKind[];
extern char addrLow_Pak_ConfirmPendingOperation[];
extern char addrLow_Timer_CancelPendingOperation[];
extern char addrLow_Timer_CheckMenuPakChange[];
extern char addrLow_Timer_CheckChangedMenuChannel[];
extern char addrLow_Timer_UpdateManagerStatus[];
extern char addrLow_Timer_UpdateManagerChannelLabel[];
extern char addrLow_Timer_SetManagerHeading[];
extern char addrLow_Timer_EnableAlternatePrompt[];
extern char addrLow_Timer_DisableAlternatePrompt[];
extern char addrLow_Timer_UpdateAlternatePromptLabel[];
extern char addrLow_Timer_UpdatePreviewDepthLabel[];
extern char addrLow_Timer_FormatPreviewPageCount[];
extern char addrLow_Timer_FormatPreviewValue[];
extern char addrLow_Timer_UpdateAlternateActionLabel[];
extern char addrLow_Timer_OpenSelectedPrompt[];
extern char addrLow_Timer_EnableProfilePreview[];
extern char addrLow_Timer_ClearProfilePreview[];
extern char addrLow_Timer_EnableAlternatePrompt_Objectdata[];
extern char addrLow_Timer_UpdatePreviewKindLabel[];
extern char addrLow_Status_FormatRightAlignedPreviewName[];
extern char addrLow_Status_UpdateStatusText[];
extern char addrLow_Pak_UpdateProfileActionLabel[];
extern char addrLow_Pak_OpenProfileActionPrompt[];
extern char addrLow_Pak_SelectPromptKindZero[];
extern char addrLow_Pak_SelectPromptKindOne[];
extern char addrLow_Pak_SelectPromptKindTwo[];
extern char addrLow_Pak_SelectPromptKindThree[];
extern char addrLow_Pak_SelectPromptKindFour[];
extern char addrLow_Pak_SelectPromptKindFive[];
extern char addrLow_Pak_SelectPromptKindSix[];
extern char addrLow_Pak_SelectPromptKindSeven[];
extern char addrLow_Pak_SelectPromptKindEight[];
extern char addrLow_Pak_SelectPromptKindNine[];
extern char addrLow_Pak_SelectPromptKindNinePending[];
extern char addrLow_Pak_SelectPromptKindTen[];
extern char addrLow_Pak_SelectPromptKindEleven[];
extern char addrLow_Pak_SelectPromptKindTwelve[];
extern char addrLow_Pak_SelectPromptKindThirteen[];
extern char addrLow_Pak_SelectPromptKindFourteen[];
extern char addrLow_Pak_SelectPromptKindFifteen[];
extern char g_Pak_SelectPromptActionHeadingPackedAddress[];
extern char addrLow_Pak_SelectPromptActionHeading[];
extern char addrLow_Pak_SelectPromptTextGroupOne[];
extern char addrLow_Pak_SelectPromptTextGroupTwo[];
extern char addrLow_Pak_SelectPromptTextGroupThree[];
extern char addrLow_Pak_SelectPromptTextGroupFour[];
extern char addrLow_Pak_SelectPromptTextGroupFive[];
extern char g_Pak_SelectModalPromptLabelPackedAddress[];
extern char g_Pak_CheckOperationPakChangePackedAddress[];
extern char g_Pak_EnableOperationHeadingPackedAddress[];
extern char addrLow_Pak_FormatOperationChannelLabel[];
extern char g_Pak_SelectOperationHeadingPackedAddress[];
extern char g_Pak_SelectOperationDescriptionPackedAddress[];
extern char g_Pak_FormatOperationChannelLabelPackedAddress[];
extern char g_Pak_OpenPakChannelPackedAddress[];
extern char g_Pak_OpenPakStatusPromptPackedAddress[];
extern char g_Pak_CancelPakActionPackedAddress[];
extern char g_Pak_SelectPakLoadHeadingPackedAddress[];
extern char g_Pak_CheckPakActionChangePackedAddress[];
extern char g_Pak_SelectPakOperationZeroPackedAddress[];
extern char addrLow_Pak_SelectModalPromptLabel[];
extern char addrLow_Pak_CheckOperationPakChange[];
extern char addrLow_Pak_EnableOperationHeading[];
extern char addrLow_Pak_SelectOperationHeading[];
extern char addrLow_Pak_SelectOperationDescription[];
extern char addrLow_Pak_OpenPakChannel[];
extern char addrLow_Pak_OpenPakStatusPrompt[];
extern char addrLow_Pak_CancelPakAction[];
extern char addrLow_Pak_SelectPakLoadHeading[];
extern char addrLow_Pak_CheckPakActionChange[];
extern char addrLow_Pak_SelectPakOperationZero[];
extern char addrLow_Pak_SelectPakOperationOne[];
extern char addrLow_Pak_SelectPakOperationTwo[];
extern char addrLow_Pak_SelectPakOperationThree[];
extern char addrLow_Pak_SelectPakOperationFour[];
extern char addrLow_Pak_SelectPakOperationTextOne[];
extern char addrLow_Frontend_SelectPakOperationTextTwo[];
extern char addrLow_Frontend_SelectPakOperationTextThree[];
extern char addrLow_Frontend_SelectPakOperationTextFour[];
extern char addrLow_Frontend_SelectPakOperationTextFive[];
extern char g_Frontend_SelectPakConfirmationLabelPackedAddress[];
extern char g_Frontend_SelectPakActionLabelPackedAddress[];
extern char g_Encoded_HandleUnlockedLevelSelectionPackedAddress_us[];
extern char g_Encoded_ResetTextEntryResultPackedAddress[];
extern char g_Encoded_DrawTextEntryCursorPackedAddress_us[];
extern char g_Encoded_UpdateTextEntryCursorPackedAddress[];
extern char addrLow_Encoded_TextEntryReturnZero_us[];
extern char g_Encoded_InsertTextEntryCharacterPackedAddress_us[];
extern char g_Encoded_DeletePreviousTextEntryCharacterPackedAddress_us[];
extern char g_Encoded_ApplyCheatCodePackedAddress_us[];
extern char g_Encoded_SetTextEntryResultLabelPackedAddress_us[];
extern char g_Menu_SetSelectedLevelLabelPackedAddress_us[];
extern char g_Pak_ToggleTextChoicePackedAddress_us[];
extern char g_Encoded_HandleUnlockedLevelSelectionPackedAddress_Objectdata[];
extern char g_Menu_ForwardRulesLockPackedAddress_us[];
extern char g_Menu_HandleSessionOptionPagePackedAddress_us[];
extern char g_Items_SelectToggleRowTextGermanPackedAddress[];
extern char g_CMenuProfile_HasRoundProgressPackedAddress_us[];
extern char g_CMenuProfile_ResetPlayerControllerProfilePackedAddress_us[];
extern char g_CMenuProfile_HasSavedRoundProgressPackedAddress_us[];
extern char g_CMenuProfile_AdjustControllerSelectionPackedAddress_us[];
extern char g_CMenuProfile_FormatProfileQuantityLabelPackedAddress_us[];
extern char g_CMenuProfile_ToggleProfileModePackedAddress_us[];
extern char addrLow_CMenuProfile_OpenPrimaryProfileMenu_us[];
extern char g_CMenuProfile_BindSelectedDebugFieldPackedAddress_us[];
extern char addrLow_CMenuProfile_OpenSecondaryProfileMenu_us[];
extern char g_CMenuProfile_EnableOwnerControllerPakPackedAddress_us[];
extern char g_CMenuProfile_EnableControllerPakAndClearStatePackedAddress_us[];
extern char g_CMenuProfile_HasProfileRoundProgressPackedAddress_us[];
extern char g_CMenuProfile_OpenTimedPlayerDialogPackedAddress_us[];
extern char addrLow_CMenuProfile_ProfileModeReturnZero_us[];
extern char g_CMenuProfile_UpdatePlayerAnimationChoicePackedAddress_us[];
extern char addrLow_CMenuProfile_GameSpeedReturnZero_us[];
extern char g_CMenuProfile_HasDialogRoundProgressPackedAddress_us[];
extern char g_CMenuProfile_OpenPrimaryPlayerDialogPackedAddress_us[];
extern char g_CMenuProfile_OpenAlternatePlayerDialogPackedAddress_us[];
extern char addrLow_Initial_OpenDialogWithControllerPak[];
extern char addrLow_Initial_OpenMatchSetupMenu_us[];
extern char g_Initial_ProbeMenuControllerPakPackedAddress_us[];
extern char g_Initial_EnableMenuControllerPakPackedAddress_us[];
extern char g_Initial_OpenDialogWithControllerPakPackedAddress_us[];
extern char g_Initial_OpenDialogAfterTimerResetPackedAddress_us[];
extern char g_Initial_RequestTransitionWithPakDisabledPackedAddress_us[];
extern char g_Initial_SelectInitialControllerPackedAddress_us[];
extern char g_Initial_UpdateMultiplayerAvailabilityPackedAddress_us[];
extern char g_Initial_OpenLocalPlayerSetupPackedAddress_us[];
extern char addrLow_Initial_OpenDialogBottomRow_us[];
extern char addrLow_Initial_OpenDialogTopRow_us[];
extern char addrLow_Initial_OpenDialogMiddleRow_us[];
extern char g_Initial_OpenTrackPreviewMenuPackedAddress_us[];
extern char g_Multi_CompleteGameOverDelayPackedAddress_us[];
extern char g_CMenuProfile_ResetPlayerControllerProfilePackedAddress_Objectdata[];
extern char addrLow_Multi_EmptyItemHook_us[];
extern char g_Multi_CreateMenuWithDefaultMusicGainPackedAddress_us[];
extern char g_Menu_DrawMenuOptionSpritePackedAddress_us[];
extern char g_Menu_DrawMenuModelPackedAddress_us[];
extern char g_Menu_DrawMenuEntriesPackedAddress_us[];
extern char g_Menu_DrawMenuItemLabelPackedAddress_us[];
extern char g_Menu_DrawLocalizedMenuItemTextPackedAddress_us[];
extern char g_Menu_TryCreateMenuPackedAddress_us[];
extern char g_Items_PrepareMenuReturnUsPackedAddress[];
extern char g_Items_PrepareControllerReturnPackedAddress[];
extern char g_Player_FormatPlayerPartnerStatusPackedAddress_us[];
extern char g_Player_RespawnItemPlayerPackedAddress_us[];
extern char g_Player_DrawPulsingMenuSpritePackedAddress_us[];
extern char g_Player_UpdatePlayerRespawnDelayPackedAddress_us[];
extern char g_Player_ConfigurePlayerMenuFlagsPackedAddress_us[];
extern char g_Player_ConfigureAndProbeControllerPakPackedAddress_us[];
extern char g_Player_ConfigureControllerPakMenuPackedAddress_us[];
extern char g_Items_ResetScreenModeFadeCooldownPackedAddress[];
extern char g_Items_CycleSceneMaskPackedAddress_us[];
extern char g_Items_SelectSceneMaskTextPackedAddress[];
extern char addrLow_Items_AdjustPlayerOption7B_us[];
extern char addrLow_Items_SelectPlayerOption7BText_us[];
extern char addrLow_Items_AdjustPlayerOption7C_us[];
extern char addrLow_Items_SelectPlayerOption7CText_us[];
extern char addrLow_Items_AdjustPlayerOption7D_us[];
extern char addrLow_Items_SelectPlayerOption7DText_us[];
extern char addrLow_Items_AdjustPlayerOption7E_us[];
extern char addrLow_Items_SelectPlayerOption7EText_us[];
extern char addrLow_Items_AdjustBloodColor[];
extern char addrLow_Items_SelectBloodColorText[];
extern char addrLow_Items_AdjustGameOption1F_us[];
extern char addrLow_Items_SelectGameOption1FText_us[];
extern char g_Items_FormatPackedGameOptionPackedAddress_us[];
extern char g_Items_AdjustPackedGameOptionPackedAddress_us[];
extern char addrLow_Items_AdjustPlayerOption79_us[];
extern char addrLow_Items_FormatPlayerOption79Step_us[];
extern char addrLow_Items_AdjustPlayerOption7A_us[];
extern char addrLow_Items_FormatPlayerOption7AStep_us[];
extern char addrLow_Items_SelectPlayerFlag82Text_us[];
extern char addrLow_Items_TogglePlayerFlag82_us[];
extern char g_Items_UpdateScreenModeMenuItemPackedAddress_us[];
extern char g_Items_RequestScreenModeFadePackedAddress_us[];
extern char g_Pak_AdjustPackedButtonOptionPackedAddress_us[];
extern char g_Pak_FormatPackedButtonOptionPackedAddress_us[];
extern char g_Frontend_TabOptionsPlayModeHandlerPackedAddress[];
extern char g_Frontend_DestroyPlayModeMenuPackedAddress_us_rev1[];
extern char g_Frontend_HandlePlayModeShortcutPackedAddress_us_rev1[];
extern char g_Frontend_ConsumePlayModeEventPackedAddress_us_rev1[];
extern char addrLow_Frontend_SelectPakConfirmationLabel[];
extern char addrLow_Frontend_SelectPakActionLabel[];
extern char addrLow_Encoded_HandleUnlockedLevelSelection[];
extern char addrLow_Encoded_ResetTextEntryResult[];
extern char addrLow_Encoded_DrawTextEntryCursor[];
extern char addrLow_Encoded_UpdateTextEntryCursor[];
extern char addrLow_Encoded_TextEntryReturnZero_PlaymodeRegionalStorage3[];
extern char addrLow_Encoded_InsertTextEntryCharacter[];
extern char addrLow_Encoded_DeletePreviousTextEntryCharacter[];
extern char addrLow_Encoded_ApplyCheatCode[];
extern char addrLow_Encoded_SetTextEntryResultLabel[];
extern char addrLow_Menu_SetSelectedLevelLabel[];
extern char addrLow_Pak_ToggleTextChoice[];
extern char addrLow_Option_UpdateOptionInvincibilityItem[];
extern char addrLow_Option_ToggleOptionInfiniteLives[];
extern char addrLow_Option_UpdateOptionInfiniteLivesItem[];
extern char addrLow_Option_ToggleOptionAllWeapons[];
extern char addrLow_Encoded_HandleUnlockedLevelSelection_Objectdata[];
extern char addrLow_Option_ToggleOptionUnlimitedAmmo[];
extern char addrLow_Option_UpdateOptionUnlimitedAmmoItem[];
extern char addrLow_Option_ToggleOptionAllSpecialObjects[];
extern char addrLow_Option_UpdateOptionAllSpecialObjectsItem[];
extern char addrLow_Option_ToggleOptionBigHeadMode[];
extern char addrLow_Option_UpdateOptionBigHeadModeItem[];
extern char addrLow_Option_ToggleOptionTinyMode[];
extern char addrLow_Option_UpdateOptionTinyModeItem[];
extern char addrLow_Option_ToggleOptionStickMode[];
extern char addrLow_Option_UpdateOptionStickModeItem[];
extern char addrLow_Option_ToggleOptionBigHandsFeetMode[];
extern char addrLow_Option_UpdateOptionBigHandsFeetModeItem[];
extern char addrLow_Option_ToggleOptionPenAndInkMode[];
extern char addrLow_Option_UpdateOptionPenAndInkModeItem[];
extern char addrLow_Option_ToggleOptionGouraudMode[];
extern char addrLow_Option_UpdateOptionBit10Item_PlaymodeRegionalStorage3[];
extern char addrLow_Option_ToggleOptionJuansCheat[];
extern char addrLow_Option_UpdateOptionJuansCheatItem[];
extern char addrLow_Option_ToggleOptionZachAttackCheat[];
extern char addrLow_Option_UpdateOptionZachAttackCheatItem[];
extern char addrLow_Option_ToggleOptionAllMap[];
extern char addrLow_Option_UpdateOptionBit13Item_PlaymodeRegionalStorage3[];
extern char addrLow_Option_ToggleOptionBlackout[];
extern char addrLow_Option_UpdateOptionBlackoutItem[];
extern char addrLow_Option_ToggleOptionFrootyStripes[];
extern char addrLow_Option_UpdateOptionFrootyStripesItem[];
extern char addrLow_Menu_ForwardRulesLock[];
extern char addrLow_Menu_HandleSessionOptionPage[];
extern char addrLow_Items_SelectToggleRowTextGerman[];
extern char addrLow_CMenuProfile_HasRoundProgress[];
extern char addrLow_CMenuProfile_ResetPlayerControllerProfile[];
extern char addrLow_CMenuProfile_HasSavedRoundProgress[];
extern char addrLow_CMenuProfile_AdjustControllerSelection[];
extern char addrLow_CMenuProfile_FormatProfileQuantityLabel[];
extern char addrLow_CMenuProfile_ToggleProfileMode[];
extern char addrLow_CMenuProfile_OpenPrimaryProfileMenu_PlaymodeRegionalStorage3[];
extern char addrLow_CMenuProfile_BindSelectedDebugField[];
extern char addrLow_CMenuProfile_OpenSecondaryProfileMenu_PlaymodeRegionalStorage3[];
extern char addrLow_Option_UpdateOptionBit7Item_Objectdata[];
extern char addrLow_CMenuProfile_EnableOwnerControllerPak[];
extern char addrLow_CMenuProfile_EnableControllerPakAndClearState[];
extern char addrLow_CMenuProfile_HasProfileRoundProgress[];
extern char addrLow_CMenuProfile_OpenTimedPlayerDialog[];
extern char addrLow_CMenuProfile_ProfileModeReturnZero_PlaymodeRegionalStorage3[];
extern char addrLow_CMenuProfile_UpdatePlayerAnimationChoice[];
extern char addrLow_CMenuProfile_GameSpeedReturnZero_PlaymodeRegionalStorage3[];
extern char addrLow_CMenuProfile_HasDialogRoundProgress[];
extern char addrLow_CMenuProfile_OpenPrimaryPlayerDialog[];
extern char addrLow_CMenuProfile_OpenAlternatePlayerDialog[];
extern char addrLow_Initial_OpenMatchSetupMenu_PlaymodeRegionalStorage3[];
extern char addrLow_Initial_ProbeMenuControllerPak[];
extern char addrLow_Initial_EnableMenuControllerPak[];
extern char addrLow_Initial_OpenDialogAfterTimerReset[];
extern char addrLow_Initial_RequestTransitionWithPakDisabled[];
extern char addrLow_Initial_SelectInitialController[];
extern char addrLow_Initial_UpdateMultiplayerAvailability[];
extern char addrLow_Initial_OpenLocalPlayerSetup[];
extern char addrLow_Initial_OpenDialogBottomRow_PlaymodeRegionalStorage3[];
extern char addrLow_Initial_OpenDialogTopRow_PlaymodeRegionalStorage3[];
extern char addrLow_Initial_OpenDialogMiddleRow_PlaymodeRegionalStorage3[];
extern char addrLow_Initial_OpenTrackPreviewMenu[];
extern char addrLow_Multi_CompleteGameOverDelay[];
extern char addrLow_CMenuProfile_ResetPlayerControllerProfile_Objectdata[];
extern char addrLow_Multi_EmptyItemHook_PlaymodeRegionalStorage3[];
extern char addrLow_Multi_CreateMenuWithDefaultMusicGain[];
extern char addrLow_Menu_DrawMenuOptionSprite2[];
extern char addrLow_Menu_DrawMenuModel[];
extern char addrLow_Menu_DrawMenuEntries2[];
extern char addrLow_Menu_DrawMenuItemLabel2[];
extern char addrLow_Timer_FormatPreviewDottedTriple_us[];
extern char addrLow_Pak_FormatOperationChannelLabel_us[];
extern char addrLow_Initial_OpenDialogWithControllerPak_us[];
extern char addrLow_Menu_DrawLocalizedMenuItemText[];
extern char addrLow_Menu_TryCreateMenu[];
extern char addrLow_Items_PrepareMenuReturnUs[];
extern char addrLow_Items_PrepareControllerReturn[];
extern char addrLow_Player_FormatPlayerPartnerStatus[];
extern char addrLow_Player_RespawnItemPlayer[];
extern char addrLow_Player_DrawPulsingMenuSprite[];
extern char addrLow_Player_UpdatePlayerRespawnDelay[];
extern char addrLow_Player_ConfigurePlayerMenuFlags[];
extern char addrLow_Player_ConfigureAndProbeControllerPak[];
extern char addrLow_Player_ConfigureControllerPakMenu[];
extern char addrLow_Items_ResetScreenModeFadeCooldown[];
extern char addrLow_Items_CycleSceneMask[];
extern char addrLow_Items_SelectSceneMaskText[];
extern char addrLow_Items_AdjustPlayerOptionControlType[];
extern char addrLow_Items_SelectPlayerOptionControlTypeText[];
extern char addrLow_Items_AdjustPlayerOptionControlSide[];
extern char addrLow_Items_SelectPlayerOptionControlSideText[];
extern char addrLow_Items_AdjustPlayerOptionLookSpring[];
extern char addrLow_Items_SelectPlayerOptionLookSpringText[];
extern char addrLow_Items_AdjustPlayerOptionAutoAim[];
extern char addrLow_Items_SelectPlayerOptionAutoAimText[];
extern char addrLow_Items_AdjustSplitScreenPreference[];
extern char addrLow_Items_SelectSplitScreenPreferenceText[];
extern char addrLow_Items_FormatPackedGameOption[];
extern char addrLow_Items_AdjustPackedGameOption[];
extern char addrLow_Items_AdjustPlayerOptionStickHorizontal[];
extern char addrLow_Items_FormatPlayerOptionStickHorizontalStep[];
extern char addrLow_Items_AdjustPlayerOptionStickVertical[];
extern char addrLow_Items_FormatPlayerOptionStickVerticalStep[];
extern char addrLow_Items_SelectQuickWeaponSelectText[];
extern char addrLow_Items_ToggleQuickWeaponSelect[];
extern char addrLow_Items_UpdateScreenModeMenuItem[];
extern char addrLow_Items_RequestScreenModeFade[];
extern char addrLow_Pak_AdjustPackedButtonOption[];
extern char addrLow_Pak_FormatPackedButtonOption[];
extern char addrLow_Frontend_TabOptionsEvent02PlayModeEvent01Handler[];
extern char addrLow_Frontend_DestroyPlayModeMenu2[];
extern char addrLow_Frontend_HandlePlayModeShortcut2[];
extern char addrLow_Frontend_ConsumePlayModeEvent2[];
extern s32 g_pakProfileControllerPort;
extern s32 g_pakProfileOperationPhase;
extern PakProfileEventHandler g_pakProfileHandlers;
extern struct PlayerCountScreenState *g_playerCountScreen;
extern float g_menuModelPreviewPitchSpeedScale;
extern float g_menuModelPreviewRollAndRotationScales[4]; /* roll speed, pitch, yaw and roll rotation scales */
extern struct Pulse *g_profileResetScreen;
extern ResidentActorEventHandler g_residentActorEventHandlers;
extern struct GameOptions g_gameOptions;
extern struct ResultsHeadingCharacter g_resultCharacterHeadingTranslations[];
/**
 * An encoded cheat text block of three header words and 168 bytes of encoded text.
 * @behavior Holds the encoded cheat code text that the options screen decodes and shows, one block per region build.
 */
struct EncodedCheatText {
    unsigned int header[3];
    unsigned char text[168];
};
extern struct EncodedCheatText g_encodedCheatTextAndHeaderUs;
extern struct EncodedCheatText g_encodedCheatTextAndHeaderEu;
extern char *g_pakStatusTelsetText;
/* Pause menu rules object the timed pause confirmation reads and clears. */
extern struct MenuRules *g_pauseTimedMenu;
/* Profile slot index per player, one byte each. */
extern s8 g_profileSlotIndices[][400]; /* first byte of each 400-byte profile slot record */
extern s32 g_frontendVideoModeVariantBit;
/* Starts the texture pool: count, texture entries, timer count and timer entries; g_frontendResourceTextures and g_frontendResourceTextureTimers are the same words by name. */
extern struct ArchiveImageReleasePool g_frontendResourceTextureCount;
extern struct StateFlags g_equipmentPrimaryWidgetIds[][19]; /* widget id per player and equipment column */
extern u8 *g_optionsLocalizedShortcutText[]; /* options shortcut label per language */
/**
 * A text table entry pairing an id with its string list.
 * @behavior Maps a text id to the strings shown for it, which menu screens look up by id.
 */
typedef struct TextEntry {
    s32 id;
    char **text;
} TextEntry;

#endif
