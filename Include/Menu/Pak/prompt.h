#ifndef MENU_PAK_PROMPT_H
#define MENU_PAK_PROMPT_H
#include "types.h"
#include "Common/pak_profile_load.h"
#include "Common/player_message_menu.h"
extern s32 Pak_ConfirmProfileOrDeleteNote(void *entry, MenuPakConfirmProfileOrDeleteNote *menu);
extern s32 Pak_ClosePromptByKind(void *owner, PakPromptContext *menu);
extern s32 Pak_ConfirmPendingOperation(void *owner, PakPromptContext *menu, void *arg);
#endif
