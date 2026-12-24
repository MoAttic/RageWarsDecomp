#ifndef FRONTEND_PAKPROFILE_H
#define FRONTEND_PAKPROFILE_H
#include "Frontend/menuimage.h"
#include "types.h"
#include "Common/virtual_pager.h"
#include "Menu/options_types.h"
#include "types.h"
extern void Tsmos_SetTimerState(s32);
extern s32 Frontend_ReturnProfileEventZero(void);
extern s32 Frontend_UpdatePakScreenExit(void *element, void *eventId, s32 event);
extern s32 Frontend_UpdatePakScreenPanels(s32 element, s32 eventId, s32 event);
extern s32 Frontend_DestroyPakProfileScreen(void);
extern s32 Frontend_HandlePakProfileInput(s32 a, s32 b, u32 event, s32 key);
extern int Frontend_ResetNameRepeatOnEvent(int element, int eventId, unsigned int message, int arg);
extern s32 Frontend_CreatePakProfileScreen(void *screen);
#endif
