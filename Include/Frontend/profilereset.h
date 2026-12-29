#ifndef FRONTEND_PROFILERESET_H
#define FRONTEND_PROFILERESET_H
#include "Frontend/frontend.h"
#include "Pr/ultratypes.h"
#include "types.h"

struct MenuWidget;

extern s32 Frontend_DispatchProfileResetEvent(struct MenuWidget *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
#if defined(VERSION_EU_X)
s32 Frontend_CreateProfileResetScreenExtended(MenuWidget *tree);
#endif
#if defined(VERSION_US) || defined(VERSION_US_REV1)
s32 Frontend_CreateProfileResetScreen(MenuWidget *tree);
#endif
#if defined(VERSION_DE)
s32 Frontend_CreateProfileResetScreenGerman(MenuWidget *tree);
#endif
s32 Frontend_FreeProfileResetScreen(void);
s32 Frontend_PulseProfileResetWidget(s32 element, s32 eventId, s32 phaseStep);
s32 Frontend_HandleProfileResetConfirm(void *first, void *second, u32 event, s32 value);
s32 Frontend_AcknowledgeProfileResetEvent(void);
s32 ProfileReset_ReturnUnhandledEvent(void);

#endif
