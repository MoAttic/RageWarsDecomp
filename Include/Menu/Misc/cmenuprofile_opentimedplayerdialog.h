#ifndef MENU_MISC_CMENUPROFILE_OPENTIMEDPLAYERDIALOG_H
#define MENU_MISC_CMENUPROFILE_OPENTIMEDPLAYERDIALOG_H
#include "Menu/playersettings.h"
#include "Menu/built_menu.h"
#include "Common/aiprofile.h"
struct Arg1Struct;
struct MenuBuildState;
extern s32 CMenuProfile_OpenTimedPlayerDialog(void *entry, struct Arg1Struct *menuContext);
extern void CMenuProfile_EnableControllerPakAndClearState(struct Shared_PakMenu *pakMenu);
extern void CMenuProfile_EnableOwnerControllerPak(struct MenuBuildState *menuOwner);
extern s32 CMenuProfile_HasProfileRoundProgress(void);
/**
 * A live menu as the timed player dialog reads it.
 * @behavior Tells the timed dialog which player and controller opened it.
 */
typedef struct Arg1Struct {
    /** Cursor, placement and entries of the menu block. @behavior MUST stay the first member. */
    MenuBlockHead head;
    /** Definition the menu was built from. @behavior Handlers MAY read it. */
    struct MenuBuildDefinition *definition;
    /** Dialog to return to, or null. @behavior The builder MUST set it. */
    struct MenuBuildDefinition *returnDialog;
    /** Player of the menu. @behavior MUST be passed to the dialog. */
    struct Player *player;
    /** Controller of the menu, as a word. @behavior MUST be passed to the dialog. */
    struct ControllerProfile *controller;
} Arg1Struct;

/**
 * A player record as the player dialog menus read it.
 * @behavior Gives the player dialog menus the fields they read to open a dialog for a player.
 */
struct Obj1C {
    /** Both views of the record. @behavior MUST alias the same player. */
    union {
        /** The full player record. @behavior MUST be the player the menu acts on. */
        struct Player player;
        struct {
            u8 pad0[0x858];
            /** Nonzero opens the alternate form of the dialog. @behavior The open handlers MUST set it. */
            s32 alternateDialogFlag;
        };
    };
};
typedef struct Obj1C Obj1C;

#endif
