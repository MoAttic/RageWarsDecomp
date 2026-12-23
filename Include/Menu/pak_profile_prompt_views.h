#ifndef MENU_PAK_PROFILE_PROMPT_VIEWS_H
#define MENU_PAK_PROFILE_PROMPT_VIEWS_H
struct PakMenuSlot;
struct Player;
struct SharedPlayer;
struct Player;
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
/**
 * Partial view of a pak prompt with its player at offset 0x1C, its pak slot and its prompt text.
 * @behavior Gives pak prompt handlers the player, slot and text that they act on.
 */
struct PakPromptContext {
    char pad0[0x1C];
    struct PlayerMessageMenuView *player;
    struct PakMenuSlot *slot;
    char *prompt;
};
typedef struct PakPromptContext PakPromptContext;
/**
 * Partial view of the pak note browser with its player at offset 0x1C and its pak slot.
 * @behavior Gives note browser handlers the player and slot whose notes they list.
 */
struct PakNoteBrowserContext {
    char pad0[0x1C];
    struct SharedPlayer *player;
    struct PakMenuSlot *slot;
};
typedef struct PakNoteBrowserContext PakNoteBrowserContext;
/**
 * Partial view of a player whose trailing value sits at offset 0x60C.
 * @behavior Lets pak code read the timer value that follows a player's data.
 */
struct PlayerPakTimerView {
    unsigned char padding_0[1548];
    s32 trailerValue;
};
typedef struct PlayerPakTimerView PlayerPakTimerView;
/**
 * A pak note text entry with an id and a text list at offset 0x14.
 * @behavior Maps a note id to the strings the pak note screens show for it.
 */
struct PakNoteTextEntry {
    s32 id;
    char pad4[0x10];
    u8 **text;
};
typedef struct PakNoteTextEntry PakNoteTextEntry;
/**
 * Partial view of the begin profile load menu with its state, owner, dialog data, player, slot and prompt dialog.
 * @behavior Tracks a profile load from its first prompt and gives the handlers the player and slot being loaded.
 */
struct MenuPakBeginProfileLoad {
    s16 state;
    char pad2[0xA];
    struct OwnerPakBeginProfileLoad *owner;
    char pad10[4];
    char *dialogData; /* 0x14 */
    char pad18[4];
    struct Player *player;
    struct PakMenuSlot *slot;
    struct Dialog *prompt; /* 0x24: dialog resource */
};
/**
 * Partial view of the confirm profile or delete note menu with its player at offset 0x1C, pak slot and prompt text.
 * @behavior Gives the confirmation handlers the player, slot and prompt they act on.
 */
struct MenuPakConfirmProfileOrDeleteNote {
    char pad0[0x1C];
    struct SharedPlayer *player;
    struct PakMenuSlot *slot;
    char *prompt;
};
/**
 * Four decimal digit characters.
 * @behavior Holds the digits that the pak screens print for a count.
 */
struct Digits {
    char c[4];
};
typedef struct Digits Digits;
#endif
