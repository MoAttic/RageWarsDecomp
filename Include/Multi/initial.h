#ifndef MULTI_INITIAL_H
#define MULTI_INITIAL_H
#include "Menu/built_menu.h"
#include "Common/player_item_inventory.h"
#include "Common/aiprofile.h"
typedef struct ControllerPakDialogContext ControllerPakDialogContext;
typedef struct MultiplayerAvailabilityItem MultiplayerAvailabilityItem;

struct Arg1Struct;
struct ControllerPakDialogContext;
struct PakMenuSlot;
/**
 * Holder of the player item availability.
 * @behavior The item availability code reads the player, fade and alpha through this layout.
 */
struct HolderMultiIsPlayerItemAvailable {
    struct MenuBuildState menu;
};
/**
 * Menu item of multiplayer availability.
 * @behavior The availability code reads the availability state and the item widget through this layout.
 */
struct MultiplayerAvailabilityItem {
    struct MenuBuildState menu;
};
/**
 * Context of the controller pak dialogs.
 * @behavior The pak dialogs read the player and the controller port through this layout.
 */
struct ControllerPakDialogContext {
    struct MenuBuildState menu;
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
 * Part with an active flag.
 * @behavior Setup code reads whether the part is active through this layout.
 */
struct Part {
    AiProfile profile;
};

#endif
