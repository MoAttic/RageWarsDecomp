#ifndef DATA_GFXDATA_SMPFRAMEANIM_DISPATCHEVENT_DATA_H
#define DATA_GFXDATA_SMPFRAMEANIM_DISPATCHEVENT_DATA_H
#include "Data/rest_source_records.h"
struct FlickerUpdateState;
struct MenuFadeWidget;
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
extern char addrLow_SmpSlider_DestroyController[];
extern char addrLow_SmpSlider_HighlightSliderItems[];
extern char addrLow_Smp_UpdateFadeProgress[];
extern char g_SmpButton_DestroyButtonControllerAddress[];
extern char g_SmpButton_DestroyListControllerAddress[];
extern char g_SmpButton_DimButtonItemsAddress[];
extern char g_SmpButton_DimButtonItemsWithSoundAddress[];
extern char g_SmpButton_DimListItemsAddress[];
extern char g_SmpButton_DimListItemsWithSoundAddress[];
extern char g_SmpButton_HighlightButtonItemsAddress[];
extern char g_SmpButton_HighlightListItemsAddress[];
extern char g_SmpButton_SelectNextListEntryAddress[];
extern char g_SmpButton_SelectPreviousListEntryAddress[];
extern char addrLow_SmpOverlay_FollowListSlotTarget_us[];
extern char addrLow_SmpOverlay_FollowTextSlotTarget_us[];
extern char addrLow_SmpOverlay_FollowChildSlotTarget_us[];
extern char addrLow_SmpOverlay_FollowOverlaySlotTarget_us[];
extern char g_SmpOverlay_ForwardSlotEventAddress[];
extern char g_SmpOverlay_FreeEventObjectAddress[];
extern char g_SmpOverlay_ReturnUnhandledEventAddress[];
extern char addrLow_SmpOverlay_SelectListWidgets_us[];
extern char g_SmpSlider_DimSliderItemsAddress[];
#if defined(VERSION_US)
#endif
extern s32 SmpFlicker_DestroyController(void *allocation);
extern s32 SmpFlicker_UpdateFlicker(struct FlickerUpdateState *flicker);
extern s32 SmpFrameAnim_DestroyController(void *allocation);
extern s32 SmpFrameAnim_UpdateFrameSequence(struct FrameSequence *sequence, s32 eventId, s32 elapsed);
extern s32 SmpList_DestroyController(void *allocation);
extern s32 SmpList_HandleDecrementInput(struct SliderStepRecord *menu, void *second, void *third, s32 active, s32 fifth);
extern s32 SmpList_HandleIncrementInput(struct SliderStepRecord *menu, void *second, void *third, s32 active, s32 fifth);
extern s32 SmpList_HandleStopEvent(struct SliderStepRecord *object, void *eventKind, u32 event, s32 value);
extern s32 SmpList_ResetEntryCommands(struct CommandListMenu *commandListMenu);
extern s32 SmpList_UpdateSliderMotion(struct SliderStepRecord *menu);
extern s32 SmpSlider_DestroyController(void *allocation);
struct MenuSliderWidget;
extern s32 SmpSlider_HighlightSliderItems(struct MenuSliderWidget *menu);
extern s32 Smp_UpdateFadeProgress(struct MenuFadeWidget *object);
#endif
