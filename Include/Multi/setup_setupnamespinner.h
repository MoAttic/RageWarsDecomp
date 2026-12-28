#ifndef MULTI_SETUP_SETUPNAMESPINNER_H
#define MULTI_SETUP_SETUPNAMESPINNER_H
#include "Common/pak_enter_player_options.h"
#include "Common/aiprofile.h"
typedef struct NameSpinnerEntry NameSpinnerEntry;
typedef struct PlayerOptionsEntry PlayerOptionsEntry;
struct MenuBuildState;
struct ControllerProfile;
struct MenuBuildDefinition;
struct NameSpinnerEntry;
struct Player;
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
extern void Setup_SetupNameSpinner(struct MenuBuildState *menu);
#endif
