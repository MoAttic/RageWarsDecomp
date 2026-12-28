#ifndef MENU_ENCODED_H
#define MENU_ENCODED_H
#include "types.h"
#include "Common/cheatcode.h"
#include "Menu/Pak/pak_menu_entries.h"
#include "Menu/built_menu.h"
#include "Menu/levelselect_types.h"
#include "Menu/menu_item_views.h"
extern void Encoded_UpdateLevelSelectionAvailability(LevelSelectOwner *owner);
extern void Encoded_DrawTextEntryCursor(void *menu, union SetupScreenModel *item, void *third, MenuBuildState *style);
extern s32 Encoded_UpdateTextEntryCursor(void *entry, struct MenuBuildState *menu);
extern s32 Encoded_TextEntryReturnZero(void);
extern s32 Encoded_InsertTextEntryCharacter(struct PakNoteTextEntry *textEntry);
extern s32 Encoded_DeletePreviousTextEntryCharacter(void);
extern s32 Encoded_CheckEncodedText(u8 *input);
extern s32 Encoded_SetTextEntryResultLabel(MenuBuildEntry *labelItem);
extern s32 Encoded_FindUnlockedLevel(s32 index, s32 step, s32 mode);
extern s32 Level_GetSelectedResourceIdGerman(void);
extern void Encoded_ResetTextEntryResult(void);
extern s32 Encoded_ApplyCheatCode(void);
#if defined(VERSION_DE)
extern char g_encodedCheatTextWords[180];
#endif
#if defined(VERSION_EU)
extern unsigned int g_encodedLevelHandlersAndCheatTextEu[1];
#endif
#if defined(VERSION_US)
extern unsigned int g_encodedLevelHandlersAndCheatTextUs[1];
#endif

extern s32 Level_GetSelectedResourceId(void);

#endif
