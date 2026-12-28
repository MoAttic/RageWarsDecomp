#ifndef MULTI_INITIAL_H
#define MULTI_INITIAL_H
#include "Menu/built_menu.h"
#include "Common/player_item_inventory.h"
#include "Common/aiprofile.h"
struct ControllerProfile;

extern s32 Initial_RequestTransitionWithPakDisabled(void *owner, struct MenuBuildState *dialog);
extern s32 Initial_OpenDialogAfterTimerReset(void *owner, struct MenuBuildState *dialog);
extern void Initial_ProbeMenuControllerPak(struct MenuBuildState *menu);
extern s32 Initial_OpenDialogWithControllerPak(void *owner, struct MenuBuildState *dialog);
extern void Initial_EnableMenuControllerPak(void *menu);

extern s32 Initial_ReturnSuccess(void);
extern void Initial_SelectInitialController(void *owner, struct MenuBuildState *menu);
extern s32 Initial_RequestSessionTransition(void);

/**
 * Player option record written by match setup.
 * @behavior Setup MUST mark the record of the controlling player.
 */
struct Part {
    AiProfile profile; /* loadFlagFirst is set */
};

#endif
