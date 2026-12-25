#ifndef MENU_EXTERNS_H
#define MENU_EXTERNS_H
#include "types.h"
#include "Common/resident_event_handler.h"

extern struct ResidentEventHandlerEntry g_titleButtonEventTable[];
extern s32 g_titleButtonEventActorKinds[][3];
#if !(defined(VERSION_US) || defined(VERSION_US_REV1))
extern WidgetEventHandler g_titleButtonEventHandlers;
#endif

#endif
