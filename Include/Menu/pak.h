#ifndef MENU_PAK_H
#define MENU_PAK_H
#include "types.h"
#include "Common/session_state.h"

extern void Menu_InitMenuMessageList(void *object);
extern void Menu_UpdateDialogList(MessageList *list);
struct MenuBuildEntry;
struct MenuOptionBox;
struct MenuBuildState;
extern void Menu_DrawMenuOptionSprite(struct MenuBuildEntry *option, struct MenuOptionBox *box, s32 dir, struct MenuBuildState *fadeState);
#endif
