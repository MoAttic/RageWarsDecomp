#ifndef GAME_PLAYER_RULES_H
#define GAME_PLAYER_RULES_H
#include "types.h"
#include "Common/session_state.h"
typedef struct Rules Rules;
/**
 * The match rules.
 * @behavior Player code reads the team count and the team rule of the match through match.
 */
struct Rules {
    GameRules match; /**< Rules and running match state. */
};
#endif
