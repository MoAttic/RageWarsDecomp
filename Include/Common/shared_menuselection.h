#ifndef COMMON_SHARED_MENUSELECTION_H
#define COMMON_SHARED_MENUSELECTION_H
#include "types.h"
#include "Menu/built_menu.h"
/**
 * A live menu that links the owning player to the controller that selects.
 * @behavior Gives menu handlers the player and the port of the selecting controller.
 */
typedef struct Shared_MenuHandle {
    /** Cursor, placement and entries of the menu block. @behavior MUST stay the first member. */
    MenuBlockHead head;
    /** Definition the menu was built from. @behavior Handlers MAY read it. */
    struct MenuBuildDefinition *definition;
    /** Dialog to return to, or null. @behavior The builder MUST set it. */
    struct MenuBuildDefinition *returnDialog;
    /** Player of the menu. @behavior Handlers MUST act on this player. */
    struct Player *owner;
    /** Controller of the menu. @behavior Its port MUST pick the label set. */
    struct ControllerProfile *selection;
} Shared_MenuHandle;
/**
 * A live menu as input handlers read it.
 * @behavior Exposes the controller of the menu to the input tests.
 */
typedef struct Shared_MenuInput {
    /** Cursor, placement and entries of the menu block. @behavior MUST stay the first member. */
    MenuBlockHead head;
    /** Definition the menu was built from. @behavior Handlers MAY read it. */
    struct MenuBuildDefinition *definition;
    /** Dialog to return to, or null. @behavior The builder MUST set it. */
    struct MenuBuildDefinition *returnDialog;
    /** Player of the menu. @behavior MUST NOT change during input. */
    s32 player;
    /** Controller of the menu, as a word. @behavior Input tests MUST receive it. */
    s32 buttons;
} Shared_MenuInput;

#include "Common/runtime_declarations.h"



#endif
