#ifndef MULTI_SETUP_SETUPNAMESPINNER_H
#define MULTI_SETUP_SETUPNAMESPINNER_H
#include "Common/pak_enter_player_options.h"
#include "Common/aiprofile.h"
typedef struct NameSpinnerEntry NameSpinnerEntry;
typedef struct PlayerOptionsEntry PlayerOptionsEntry;
typedef struct NameSpinnerMenu NameSpinnerMenu;
struct ControllerProfile;
struct MenuBuildDefinition;
struct NameSpinnerEntry;
struct NameSpinnerMenu;
struct Player;
/**
 * The front of a live menu block as the name entry callbacks use it, up to the second opening factor.
 * @behavior The name editors read the cursor row, entries, player, input and fade of their menu through this record.
 */
struct NameSpinnerMenu {
    /** Cursor, placement and entries of the menu. @behavior The name entry row is active while it is selected. */
    MenuBlockHead head;
    /** Definition the menu was built from. @behavior The name editors leave it unchanged. */
    struct MenuBuildDefinition *definition;
    /** Dialog to return to, or null. @behavior The name editors leave it unchanged. */
    struct MenuBuildDefinition *returnDialog;
    /** Player the menu belongs to. @behavior It selects the name entry and settings record that are edited. */
    union {
        /** The player as a word. @behavior It is the argument of the player index lookup. */
        s32 player;
        /** The player record. @behavior Committing an empty name reads its settings record. */
        struct Player *profileOwner;
    };
    /** Controller that drives the menu. @behavior Its left and right presses move the name cursor. */
    struct ControllerProfile *input;
    /** Extra word given to the menu. @behavior The name editors leave it unchanged. */
    s32 extraArgument;
    /** Open and close state. @behavior The name editors leave it unchanged. */
    s16 state;
    /** Rotation slot of the owning list. @behavior The name editors leave it unchanged. */
    u16 ownerSlot;
    /** Fade level and the two opening factors. @behavior The cursor alpha is scaled by openA and openB. */
    f32 fade, openA, openB;
};
/**
 * The front of the player options menu block: cursor, placement and entries.
 * @behavior Opening the menu selects a cursor row and changes the flags of two entries.
 */
struct PlayerOptionsEntry {
    /** Cursor row of the menu. @behavior Opening the menu sets it to 2. */
    s16 state;
    /** Vertical offset and kind of the menu. @behavior Opening the menu leaves them unchanged. */
    s16 y, kind;
    /** Allocation handle of the menu block. @behavior Opening the menu leaves it unchanged. */
    void **allocation;
    /** Entries of the menu. @behavior Opening the menu shows or hides entries 3 and 4. */
    struct ActorPakEnterPlayerOptions *actor;
};
/**
 * Name entry state of one player.
 * @behavior The name entry keeps the cursor value, blink timer, character count and text of the name in this record.
 */
struct NameSpinnerEntry {
    /** Cursor position in the name. @behavior It stays between 0 and count. */
    s32 value;
    /** Blink timer of the cursor. @behavior Editing restarts it. */
    f32 timer;
    /** Number of characters in the name. @behavior Appending stops at 8. */
    s32 count;
    /** Name being typed. @behavior It is null terminated. */
    u8 text[12];
};
/* The eight name entry states: cursor position, blink timer, character count and the text being typed. */
extern struct NameSpinnerEntry g_multiplayerNameEntryStates[8];
extern void Setup_SetupNameSpinner(struct NameSpinnerMenu *menu);
#endif
