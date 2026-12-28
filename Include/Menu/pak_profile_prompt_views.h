#ifndef MENU_PAK_PROFILE_PROMPT_VIEWS_H
#define MENU_PAK_PROFILE_PROMPT_VIEWS_H
struct ControllerProfile;
struct Player;
struct Player;
struct Player;
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Menu/built_menu.h"
typedef struct MenuPakConfirmProfileOrDeleteNote MenuPakConfirmProfileOrDeleteNote;
typedef struct MenuPakBeginProfileLoad MenuPakBeginProfileLoad;
/**
 * A live pak prompt menu, with its player, pak controller and follow up dialog.
 * @behavior Gives pak prompt handlers the player, controller and dialog that they act on.
 */
struct PakPromptContext {
    /** Cursor, placement and entries of the menu block. @behavior MUST stay the first member. */
    MenuBlockHead head;
    /** Definition the menu was built from. @behavior Handlers MAY read it. */
    struct MenuBuildDefinition *definition;
    /** Dialog to return to, or null. @behavior The builder MUST set it. */
    struct MenuBuildDefinition *returnDialog;
    /** Player the menu belongs to. @behavior Handlers MUST act on this player. */
    struct Player *player;
    /** Controller of the menu. @behavior Its port MUST select the pak. */
    struct ControllerProfile *slot;
    /** Dialog to reopen after the action. @behavior It MAY be null. */
    struct MenuBuildDefinition *prompt;
};
typedef struct PakPromptContext PakPromptContext;
/**
 * A live pak note browser menu, with its player and pak controller.
 * @behavior Gives note browser handlers the player and controller whose notes they list.
 */
struct PakNoteBrowserContext {
    /** Cursor, placement and entries of the menu block. @behavior MUST stay the first member. */
    MenuBlockHead head;
    /** Definition the menu was built from. @behavior Handlers MAY read it. */
    struct MenuBuildDefinition *definition;
    /** Dialog to return to, or null. @behavior The builder MUST set it. */
    struct MenuBuildDefinition *returnDialog;
    /** Player the menu belongs to. @behavior Handlers MUST act on this player. */
    struct Player *player;
    /** Controller of the menu. @behavior Its port MUST select the pak. */
    struct ControllerProfile *slot;
};
typedef struct PakNoteBrowserContext PakNoteBrowserContext;
/**
 * A menu entry whose text is a table of per language strings.
 * @behavior Maps an entry to the strings the pak note screens show for it.
 */
struct PakNoteTextEntry {
    /** Position of the entry in the menu. @behavior MUST match its table row. */
    s32 id;
    /** Kind of the entry. @behavior MUST be copied from the item. */
    s16 type;
    /** Layout, style and behaviour bits. @behavior Drawing and input MUST honour them. */
    s32 flags;
    /** Position of the entry. @behavior Drawing MUST add the menu offset. */
    s16 x, y;
    /** Colour of the entry. @behavior Drawing MUST apply it. */
    u8 red, green, blue, alpha;
    /** String table of the entry. @behavior Handlers MUST write within the string. */
    u8 **text;
};
typedef struct PakNoteTextEntry PakNoteTextEntry;
/**
 * A live pak menu from its first profile load prompt onwards.
 * @behavior Gives the load handlers the player, controller and dialog of the profile being loaded.
 */
struct MenuPakBeginProfileLoad {
    /** Cursor, placement and entries of the menu block. @behavior MUST stay the first member. */
    MenuBlockHead head;
    /** Definition the menu was built from. @behavior Handlers MAY read it. */
    struct MenuBuildDefinition *definition;
    /** Dialog to return to, or null. @behavior The builder MUST set it. */
    struct MenuBuildDefinition *returnDialog;
    /** Player the menu belongs to. @behavior Handlers MUST act on this player. */
    struct Player *player;
    /** Controller of the menu. @behavior Its port MUST select the pak. */
    struct ControllerProfile *slot;
    /** Dialog to reopen after the check. @behavior It MAY be null. */
    struct MenuBuildDefinition *prompt;
};
/**
 * A live confirm profile or delete note menu.
 * @behavior Gives the confirmation handlers the player, controller and dialog they act on.
 */
struct MenuPakConfirmProfileOrDeleteNote {
    /** Cursor, placement and entries of the menu block. @behavior MUST stay the first member. */
    MenuBlockHead head;
    /** Definition the menu was built from. @behavior Handlers MAY read it. */
    struct MenuBuildDefinition *definition;
    /** Dialog to return to, or null. @behavior The builder MUST set it. */
    struct MenuBuildDefinition *returnDialog;
    /** Player the menu belongs to. @behavior Handlers MUST act on this player. */
    struct Player *player;
    /** Controller of the menu. @behavior Its port MUST select the pak. */
    struct ControllerProfile *slot;
    /** Dialog to reopen after the action. @behavior It MAY be null. */
    struct MenuBuildDefinition *prompt;
};
/**
 * Four decimal digit characters.
 * @behavior Holds the digits that the pak screens print for a count.
 */
struct Digits {
    /** Digit characters, most significant first. @behavior MUST be copied as one block. */
    char c[4];
};
typedef struct Digits Digits;
#endif
