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
    /** Player records. @behavior MUST hold count records. */
    struct Player * entries;
    /** Number of records. @behavior Walks over entries MUST stay below it. */
    s32 count;
    /** Unused player records. @behavior New players MUST be taken from it. */
    IntrusiveList freePlayers;
    /** Active players, linked through next. @behavior Walks over active players MUST start at its head. */
    IntrusiveList activePlayers;
    /** Pool flag cleared on reset. @behavior A pool reset MUST clear it. */
    s32 enteredAddonSaveLocation;
    /** Pool flag cleared on reset. @behavior A pool reset MUST clear it. */
    s32 addonSaveLocationMenuEnabled;
    /** Team marker timer. @behavior The team marker MUST be timed by it. */
    s32 teamTriangleTimer;
    /** Team marker spin. @behavior The team marker MUST rotate by it. */
    s32 triangleSpin;
    char pad40[0x4];
    /** The frontend state, g_frontendScreenStatus, only four byte aligned here. @behavior MUST start 0x44 bytes into the object. */
    MenuMatchGlobals game __attribute__((packed, aligned(4)));
};

extern struct GamePlayerAndMenuState g_gamePlayerAndMenuState;

#endif
