#ifndef MENU_PAK_SNAPSHOT_SNAPSHOT_RESTORESAVEBLOCK_SYMBOLS_H
#define MENU_PAK_SNAPSHOT_SNAPSHOT_RESTORESAVEBLOCK_SYMBOLS_H
#include "Menu/built_menu.h"
#include "Menu/Items/Option/option_symbols.h"
#include "Frontend/frontend_address_symbols.h"
#include "types.h"
extern struct MenuBuildDefinition g_pakRestoreBlockPromptText[];
extern f32 g_controllerPakPreviewSeconds[];
extern f32 g_controllerPakPreviewMinutes[];
extern f32 g_controllerPakPreviewHours[];
extern u8 g_frontendSavedVideoModeIndex[]; /* g_gameSettings+0x580, kept across the options reload */
#endif
