#ifndef UI_TSMOS_SMP_SMP_LIST_H
#define UI_TSMOS_SMP_SMP_LIST_H
#include "Pr/ultratypes.h"
#include "types.h"

struct CommandListMenu;
struct MenuSliderWidget;

extern s32 SmpList_DestroyController(void *allocation);
extern s32 SmpList_HandleDecrementInput(struct MenuSliderWidget *menu, void *second, void *third, s32 active, s32 fifth);
extern s32 SmpList_HandleIncrementInput(struct MenuSliderWidget *menu, void *second, void *third, s32 active, s32 fifth);
extern s32 SmpList_HandleStopEvent(struct MenuSliderWidget *object, void *eventKind, u32 event, s32 value);
extern s32 SmpList_ResetEntryCommands(struct CommandListMenu *commandListMenu);
extern s32 SmpList_UpdateSliderMotion(struct MenuSliderWidget *menu);
extern void SmpList_RegisterListClass(void);

#endif
