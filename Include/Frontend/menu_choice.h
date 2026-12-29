#ifndef FRONTEND_MENU_CHOICE_H
#define FRONTEND_MENU_CHOICE_H
#include "Pr/ultratypes.h"
#include "types.h"

extern s32 Frontend_DispatchPlayModeEvent(void *actor, s32 event, s32 eventValue, s32 eventData, s32 eventContext);
s32 Frontend_ConsumePlayModeEvent(void);
s32 Frontend_HandlePlayModeShortcut(void *first, void *second, u32 event, s32 value);
s32 Frontend_ApplyModeChoice(void);
s32 Frontend_DestroyPlayModeMenu(void);
s32 Frontend_InitPlayModeMenu(void *menu);
s32 Frontend_UpdatePlayModeMenu(void);

#endif
