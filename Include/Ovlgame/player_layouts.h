#ifndef OVLGAME_PLAYER_LAYOUTS_H
#define OVLGAME_PLAYER_LAYOUTS_H
#include "types.h"
#include "Common/aiprofile.h"

/**
 * Player record as the respawn reset sees it.
 * @behavior Respawn MUST restore health and clear timers, effects and the carried object through the canonical player record.
 */
typedef struct RespawnPlayer {
    union {
        /** Canonical player record. @behavior Every named field respawn touches MUST be read and written through it. */
        Player record;
        struct {
            char pad0[0x13DC];
            /** Word at 0x13DC. @behavior Respawn MUST clear it. */
            s32 respawnClearedWord;
        };
    };
} RespawnPlayer;
#endif
