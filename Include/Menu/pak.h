#ifndef MENU_PAK_H
#define MENU_PAK_H
#include "types.h"
#include "Common/session_state.h"

extern void Menu_InitMenuMessageList(void *object);
extern void Menu_UpdateDialogList(MessageList *list);
struct MenuOption;
struct MenuOptionBox;
struct MenuOptionFade;
extern void Menu_DrawMenuOptionSprite(struct MenuOption *option, struct MenuOptionBox *box, s32 dir, struct MenuOptionFade *fadeState);
#endif
