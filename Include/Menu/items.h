#ifndef MENU_ITEMS_H
#define MENU_ITEMS_H
#include "Common/resultsoptionsscreen.h"
#include "Common/runtime_declarations.h"
#include "Menu/built_menu.h"
#include "Pr/ultratypes.h"
#include "types.h"

struct ControllerProfile;
struct MenuBuildEntry;
struct MenuBuildState;
struct MessageList;
struct ObjectItemsDrawActorWithRedMenuEffect;
struct Player;

extern f32 Bound_ReadBoundValue(struct MenuBuildEntry *item);
extern void Bound_WriteBoundValue(struct MenuBuildEntry *item, float value);
extern void Bound_DrawActorWithMenuLighting(void *first, void *second, void *third);
extern void Bound_DrawActorWithRedMenuEffect(struct ObjectItemsDrawActorWithRedMenuEffect *object, void *context, void *lookup);
void Items_InvokeHandlerAndClearItemState(struct MenuBuildState *object);
void *Items_CreateMenu(struct MessageList *owner, MenuBuildDefinition *list, MenuBuildDefinition *returnDialog, struct Player *b, struct ControllerProfile *c, void *d);
void Items_DestroyMenu(void *list, struct MenuBuildState *item);
#if defined(VERSION_US_REV1)
void Items_MenuCreationNoOpUsRevisionOne(void);
#endif

#endif
