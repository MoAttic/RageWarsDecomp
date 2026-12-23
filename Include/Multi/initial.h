#ifndef MULTI_INITIAL_H
#define MULTI_INITIAL_H
#include "Menu/built_menu.h"
#include "Common/player_item_inventory.h"

struct Arg1Struct;
struct ControllerPakDialogContext;
struct ControllerPortOwnerView;
struct ControllerPortView;
/**
 * Holder of the player item availability.
 * @behavior The item availability code reads the player, fade and alpha through this layout.
 */
struct HolderMultiIsPlayerItemAvailable {
    char pad[0x1C];
    struct PlayerItemInventoryView *player;
    char pad20[0x30 - 0x20];
    f32 fade;
    f32 alpha;
};
/**
 * Menu item of multiplayer availability.
 * @behavior The availability code reads the availability state and the item widget through this layout.
 */
struct MultiplayerAvailabilityItem {
    s16 availability;
    u8 pad2[10];
    struct Flagged *widget;
};
/**
 * Item view of the availability list.
 * @behavior The availability list reads the resource and the item definition through this layout.
 */
struct MultiplayerItemAvailabilityView {
    char pad[0x14];
    s32 resource;
    struct ItemDef *def;
};
/**
 * Context of the controller pak dialogs.
 * @behavior The pak dialogs read the player and the controller port through this layout.
 */
struct ControllerPakDialogContext {
    u8 pad0[0x1C];
    s32 player;
    struct ControllerPortView *controller;
};
/**
 * Menu widget that holds a typed variable.
 * @behavior The debug variable menu reaches its variable through this layout.
 */
struct TypedMenuVariableView {
    char pad[0x14];
    struct Variable *variable;
};
extern s32 Initial_RequestTransitionWithPakDisabled(void *owner, struct ControllerPortOwnerView *dialog);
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
    char pad[0x78];
    u8 active;
};

#endif
