#ifndef COMMON_GAME_PLAYER_AND_MENU_STATE_H
#define COMMON_GAME_PLAYER_AND_MENU_STATE_H
#include "types.h"
#include "Common/menu_match_globals.h"

struct Player;

/**
 * @behavior Game root holding the player records, the linked list of active players and the match globals. The match globals contain the modes block that pickup commands write.
 */
struct GamePlayerAndMenuState {
    struct Player * entries; /* player records */
    s32 count;
    IntrusiveList freePlayers;
    IntrusiveList activePlayers; /* active players, linked through next */
    s32 enteredAddonSaveLocation;
    s32 addonSaveLocationMenuEnabled;
    s32 teamTriangleTimer;
    s32 triangleSpin;
    s32 alignmentWord;
    MenuMatchGlobals game __attribute__((packed, aligned(4))); /* g_frontendScreenStatus. The menu owner follows the player list directly, so it is not aligned to eight bytes. */
};

extern struct GamePlayerAndMenuState g_gamePlayerAndMenuState;

#endif
