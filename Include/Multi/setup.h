#ifndef MULTI_SETUP_H
#define MULTI_SETUP_H
#include "types.h"
extern float g_multiplayerNameEntryStatesTimerDe;
extern s32 g_multiplayerNameEntryStatesCount;
extern char g_playerNameBytesEu[];

#include "Common/menu_screen_setup.h"
#include "Engine/Cache/mutex.h"
#include "Menu/built_menu.h"
#include "Pr/ultratypes.h"
#include "types.h"

struct MenuBuildState;

extern void Setup_SetupNameSpinner(struct MenuBuildState *menu);
#if defined(VERSION_DE)
void Setup_LoadNameEditBuffer(MenuBuildState *menu);
#endif
#if !(defined(VERSION_US) || defined(VERSION_US_REV1))
s32 Setup_UpdateNameCursor(void *owner, MenuBuildState *menu);
#endif
#if defined(VERSION_US) || defined(VERSION_US_REV1)
s32 Setup_UpdateNameCursor(void *owner, MenuBuildState *menu);
#endif
s32 Setup_AppendNameCharacter(MenuBuildEntry *textEntry, MenuRules *menuRules);
s32 Setup_CompareByteSequence(u8 *a, u8 *b, s32 count);
void Setup_DrawNameCursor(void *menu, SetupScreenModel *item, void *third, MenuBuildState *style);
s32 Setup_DeleteNameCharacter(s32 owner, MenuBuildState *menuEntry);
s32 Setup_CommitPlayerName(s32 first, MenuBuildState *second, s32 third);
s32 Setup_HasActiveGameCounters(void);

#endif
