#ifndef MENU_SESSIONOPTIONS_H
#define MENU_SESSIONOPTIONS_H
#include "types.h"
#include "Engine/Cache/mutex.h"
struct Holder;
extern s32 Menu_ForwardRulesLock(void *unusedContext, MenuRules *menuRules);
extern s32 Menu_HandleSessionOptionPage(void *menuOwner, struct Holder *holder);
#endif
