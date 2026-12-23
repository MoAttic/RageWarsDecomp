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

struct PlayerSettingsOwnerView;
/**
 * A player's owner record with its settings pointer.
 * @behavior The frag tag selection reaches a player's settings through this layout.
 */
struct PlayerSettingsOwnerView {
    char pad[0x5D8];
    struct PlayerOptions *settings; /* its name text comes first */
};

#include "types.h"

struct Round;
struct Root;
struct Shared_World;
extern s32 Player_CheckScoreLimit(struct Round *world);
extern s32 Player_CheckTotalScoreWin(struct Root *world);
extern s32 Player_CheckTeamPointWin(struct Shared_World *world);
#endif
