#ifndef GAME_PLAYER_RULES_H
#define GAME_PLAYER_RULES_H
#include "types.h"
typedef struct Rules Rules;
/**
 * Match rule fields.
 * @behavior Player code reads the team count and the team rule of the match through this layout.
 */
struct Rules {
    char pad0[0x24];
    s32 teams;
    char pad28[0x78 - 0x28];
    s32 teamRule;
};
#endif
