#ifndef MENU_TITLE_MENU_DISPATCHTITLEBUTTONCOLUMNEVENT_SYMBOLS_H
#define MENU_TITLE_MENU_DISPATCHTITLEBUTTONCOLUMNEVENT_SYMBOLS_H
#include "types.h"
typedef s32 (*TitleButtonColumnEventHandler)(void *, s32, s32, s32, s32);
#if (defined(VERSION_DE))
extern TitleButtonColumnEventHandler g_titleButtonColumnEventHandlers;
#endif
#endif
