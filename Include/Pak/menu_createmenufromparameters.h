#ifndef PAK_MENU_CREATEMENUFROMPARAMETERS_H
#define PAK_MENU_CREATEMENUFROMPARAMETERS_H
#include "types.h"
#include "Common/virtual_pager.h"
#include "Common/animation.h"
struct Field;
extern void Menu_DrawLocalizedMenuItemText(struct Field *object, s32 second, s32 third, s32 fourth);

extern void Menu_DispatchMenuListCallback(struct MenuCallbackListOwner *owner);
#endif
