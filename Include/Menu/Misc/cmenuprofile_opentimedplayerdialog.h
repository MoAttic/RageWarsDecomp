#ifndef MENU_MISC_CMENUPROFILE_OPENTIMEDPLAYERDIALOG_H
#define MENU_MISC_CMENUPROFILE_OPENTIMEDPLAYERDIALOG_H
#include "Menu/playersettings.h"
struct Arg1Struct;
struct ControllerPortOwnerView;
extern s32 CMenuProfile_OpenTimedPlayerDialog(void *entry, struct Arg1Struct *menuContext);
extern void CMenuProfile_EnableControllerPakAndClearState(struct Shared_PakMenu *pakMenu);
extern void CMenuProfile_EnableOwnerControllerPak(struct ControllerPortOwnerView *menuOwner);
extern s32 CMenuProfile_HasProfileRoundProgress(void);
/**
 * Partial view of a menu owner whose controller pointer sits at offset 0x20.
 * @behavior Lets the profile menu reach the controller port of the owner when it enables the controller pak.
 */
typedef struct ControllerPortOwnerView {
    u8 pad0[0x20];
    struct ControllerPortView *controller;
} ControllerPortOwnerView;
/**
 * Partial view of the menu context of the timed player dialog, with its player at offset 0x1C and controller at 0x20.
 * @behavior Tells the timed dialog which player and controller opened it.
 */
typedef struct Arg1Struct {
    char pad0[0x1C];
    s32 player;
    char pad1[0x20 - 0x1C - 4];
    s32 controller;
} Arg1Struct;

#endif
