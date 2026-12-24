#ifndef COMMON_GAME_PLAYER_AND_MENU_STATE_H
#define COMMON_GAME_PLAYER_AND_MENU_STATE_H
#include "types.h"
#include "Common/menu_match_globals.h"

struct Player;

/**
 * Player pool record followed by the resident frontend state.
 * @behavior The layout MUST match the adjacent pool and frontend objects in memory.
 */
struct GamePlayerAndMenuState {
    struct Player * entries; /* player records */
    s32 count; /* number of records */
    IntrusiveList freePlayers; /* unused player records */
    IntrusiveList activePlayers; /* active players, linked through next */
    s32 enteredAddonSaveLocation; /* pool flag cleared on reset */
    s32 addonSaveLocationMenuEnabled; /* pool flag cleared on reset */
    s32 teamTriangleTimer; /* team marker timer */
    s32 triangleSpin; /* team marker spin */
    s32 alignmentWord; /* separates the pool from the frontend state */
    MenuMatchGlobals game __attribute__((packed, aligned(4))); /* g_frontendScreenStatus, not eight byte aligned from here */
};

extern struct GamePlayerAndMenuState g_gamePlayerAndMenuState;

#endif
