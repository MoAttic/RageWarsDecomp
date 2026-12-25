#ifndef MULTI_INITIAL_H
#define MULTI_INITIAL_H
#include "Menu/built_menu.h"
#include "Common/player_item_inventory.h"
#include "Common/aiprofile.h"
typedef struct ControllerPakDialogContext ControllerPakDialogContext;
typedef struct MultiplayerAvailabilityItem MultiplayerAvailabilityItem;

struct Arg1Struct;
struct ControllerPakDialogContext;
struct ControllerProfile;

/**
 * Menu whose player and fade values drive the item availability icons.
 * @behavior The menu player word MUST hold a player pointer.
 */
struct HolderMultiIsPlayerItemAvailable {
    struct MenuBuildState menu; /* player, openA fade and openB alpha are read */
};

/**
 * Menu whose third entry offers multiplayer.
 * @behavior The cursor MUST leave the multiplayer entry when it becomes unavailable.
 */
struct MultiplayerAvailabilityItem {
    struct MenuBuildState menu; /* selected cursor and entries are changed */
};

/**
 * Menu that opens a Controller Pak dialog.
 * @behavior The input profile MUST name the port whose pak is used.
 */
struct ControllerPakDialogContext {
    struct MenuBuildState menu; /* player and input profile are read */
};
extern s32 Initial_RequestTransitionWithPakDisabled(void *owner, struct MenuBuildState *dialog);
extern s32 Initial_OpenDialogAfterTimerReset(void *owner, struct Arg1Struct *dialog);
extern void Initial_ProbeMenuControllerPak(struct Shared_PakMenu *menu);
extern s32 Initial_OpenDialogWithControllerPak(void *owner, struct ControllerPakDialogContext *dialog);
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
