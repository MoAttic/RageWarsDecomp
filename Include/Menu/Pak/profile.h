#ifndef MENU_PAK_PROFILE_H
#define MENU_PAK_PROFILE_H
#include "Menu/pak_action_prompt.h"
#include "types.h"
#include "Frontend/frontend_address_symbols.h"
#include "Menu/menu_item_views.h"

struct PakActionPromptItemView;
extern void Pak_SelectPromptKindFive(void);
extern void Pak_EnableOperationHeading(void);
extern void Pak_SelectPromptKindTwelve(void);
extern void Pak_DisableOperationHeading(void);
extern void Pak_SelectPromptKindZero(void);
extern void Pak_SelectPromptKindTwo(void);
extern void Pak_SelectPromptKindEleven(void);
extern void Pak_SelectPromptKindThree(void);
extern void Pak_SelectProfilePromptWithSavePending(void);
extern int Pak_OpenProfileActionPrompt(int entry, struct PakActionPromptItemView *item);
extern void Pak_SelectPromptKindSeven(void);
extern void Pak_SelectPromptKindSix(void);
extern void Pak_SelectPromptKindFifteen(void);
extern void Pak_SelectPromptKindFour(void);
extern void Pak_SelectPromptKindEight(struct MenuBuildState *record);
extern void Pak_SelectPromptKindOne(void);
extern void Pak_SelectProfilePrompt(void);
extern void Pak_SelectPromptKindTen(void);
extern void Pak_SelectPromptKindFourteen(void);
extern void Pak_SelectPromptKindThirteen(void);
extern u16 g_pakProfileRankScore;

#if defined(VERSION_EU) || defined(VERSION_EU_X)
extern u8 *g_packedButtonOptionZeroTextTableEu[];
#endif

extern s32 g_controllerPakPromptKind;

extern void Menu_InitializeMenu(struct MenuBuildState *menu, void **allocation, struct MenuBuildDefinition *definition, s32 value18, s32 value1C, struct PakMenuInputStateView *input, s32 value24, struct MessageList *owner);

s32 Note_FindNoteByName(void *name, s32 channel, s32 *noteIndex);

#if (defined(VERSION_US) || defined(VERSION_US_REV1))
extern char *g_pakDefaultStatusText, *g_pakStatusAdonText, *g_pakStatusFirebornText, *g_pakStatusCampaignerText, *g_pakStatusTelsetText;
#endif
#endif
