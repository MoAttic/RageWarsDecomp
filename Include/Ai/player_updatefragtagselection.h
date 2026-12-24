#ifndef AI_PLAYER_UPDATEFRAGTAGSELECTION_H
#define AI_PLAYER_UPDATEFRAGTAGSELECTION_H
#include "types.h"
#include "Common/small_records.h"
#include "Common/level_actor.h"

struct Block;
/**
 * The second actor part of a player, the one that holds the weapon.
 * @behavior The frag tag selection sets flags on the part's actor.
 */
struct Block {
    LevelActor actor; /**< The actor record of the part. */
};
typedef struct Block Block;

struct Round;
struct Root;
struct Shared_World;
extern s32 Player_CheckScoreLimit(struct Round *world);
extern s32 Player_CheckTotalScoreWin(struct Root *world);
extern s32 Player_CheckTeamPointWin(struct Shared_World *world);
#endif
