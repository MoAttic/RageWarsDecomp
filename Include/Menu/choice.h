#ifndef MENU_CHOICE_H
#define MENU_CHOICE_H
#include "types.h"
struct FadeMeterRecord;
struct Meter;
extern s32 Menu_CreatePakActionMenu(s32 root);
extern s32 Menu_DestroyPakActionMenu(void);
extern s32 Menu_UpdatePakActionMenu(void);
extern s32 Menu_ChoosePakActionOption(void);
extern s32 Menu_CancelPakActionMenu(void);
extern s32 Menu_DispatchPakActionEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree);
extern s32 Menu_GetFadeMeterDone(struct Meter *record);
extern void Menu_SetFadeMeterDirection(struct Meter *timer, s32 mode);
extern s32 Menu_AdvanceFadeMeter(struct Meter *meter, s32 step);
extern void Menu_InitializeFadeMeter(struct FadeMeterRecord *record, s32 value);
#endif
