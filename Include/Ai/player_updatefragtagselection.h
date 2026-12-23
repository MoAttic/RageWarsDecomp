#ifndef AI_PLAYER_UPDATEFRAGTAGSELECTION_H
#define AI_PLAYER_UPDATEFRAGTAGSELECTION_H
#include "types.h"
#include "Common/small_records.h"

struct Block;
/**
 * A world block with its flags and value.
 * @behavior The frag tag selection reads a block's flags and value through this layout.
 */
struct Block {
    u8 pad000[0x100];
    s32 flags;
    u8 pad104[0x1DC];
    s32 value;
};
typedef struct Block Block;

#include "types.h"

struct Round;
struct Root;
struct Shared_World;
extern s32 Player_CheckScoreLimit(struct Round *world);
extern s32 Player_CheckTotalScoreWin(struct Root *world);
extern s32 Player_CheckTeamPointWin(struct Shared_World *world);
#endif
