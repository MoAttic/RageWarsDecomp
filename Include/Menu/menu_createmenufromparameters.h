#ifndef MENU_MENU_CREATEMENUFROMPARAMETERS_H
#define MENU_MENU_CREATEMENUFROMPARAMETERS_H
#include "Common/session_state.h"
struct MenuBuildEntry;
struct MenuBuildItem;
int Menu_CountLineChars(struct MenuBuildEntry *item);
struct MenuBuildState;
extern void Menu_DrawStyledMenuText(struct MenuBuildEntry *option, struct MenuBuildEntry *entry, s32 unusedDirection, struct MenuBuildState *menu, void *text, s32 forceTileMode);
extern void Menu_DrawLocalizedMenuItemText(struct MenuBuildEntry *object, s32 second, s32 third, s32 fourth);
extern struct PreviewWidget *Menu_SelectPreviewModel(struct MenuBuildEntry *widget,int selection,int kind);

void *Menu_CreateMenuFromParameters(struct MessageList *owner, struct MenuBuildState *source);
#endif
