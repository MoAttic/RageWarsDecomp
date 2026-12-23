#ifndef COMMON_GAME_PLAYER_AND_MENU_STATE_H
#define COMMON_GAME_PLAYER_AND_MENU_STATE_H
#include "types.h"
#include "Common/menu_match_globals.h"

struct SharedPlayer;

typedef struct SpecialPickupMatchModeView SpecialPickupMatchModeView;
/**
 * @behavior Overlay of the match mode block that the special pickup commands read, exposing team mode and the flag pickup, return, carried and dropped state.
 */
struct SpecialPickupMatchModeView {
    char pad0[0x24];
    s32 teamMode;
    char pad28[0x2C];
    s32 flagPickupEnabled;
    char pad58[0x1C];
    s32 flagReturnState;
    char pad78[0x8];
    s32 flagCarried;
    s32 flagDropped;
};

typedef struct SpecialPickupLinkedPlayerOptions SpecialPickupLinkedPlayerOptions;
/**
 * @behavior Partial view of a player's option record that exposes only the team byte the special pickups compare.
 */
struct SpecialPickupLinkedPlayerOptions {
    char pad0[0x92];
    u8 team;
};

typedef struct SpecialPickupLinkedPlayerView SpecialPickupLinkedPlayerView;
/**
 * @behavior Partial view of a linked player record used by pickup effects, exposing options, message camera, bonus duration, reaction flags and the next player link.
 */
struct SpecialPickupLinkedPlayerView {
    char pad0[0x5D8];
    struct SpecialPickupLinkedPlayerOptions * options;
    void * messageCamera;
    char pad5E0[0xBFC];
    f32 bonusDuration;
    char pad11E0[0x4C];
    s32 reactionFlags;
    char pad1230[0x4B0];
    struct SpecialPickupLinkedPlayerView * nextPlayer;
    char pad16E4[0x4];
};

/**
 * @behavior Game root holding the player records, the linked list of active players and the match globals. The match globals contain the modes block that pickup commands write.
 */
struct GamePlayerAndMenuState {
    struct SharedPlayer * entries; /* player records */
    s32 count;
    u8 pad8[0x14];
    struct SpecialPickupLinkedPlayerView * players; /* active players, linked through nextPlayer */
    u8 pad20[0x24];
    union {
        MenuMatchGlobals match; /* g_frontendScreenStatus */
        struct {
            u8 pad0[0x1818];
            SpecialPickupMatchModeView modes; /* g_gameSettings.counters */
        } view;
    } game __attribute__((packed, aligned(4))); /* The menu owner follows the player list directly, so it is not aligned to eight bytes. */
};

extern struct GamePlayerAndMenuState g_gamePlayerAndMenuState;

#endif
