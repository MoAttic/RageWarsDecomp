#ifndef OVLGAME_OVLGAME_INITIALIZEPLAYERPOOL_H
#define OVLGAME_OVLGAME_INITIALIZEPLAYERPOOL_H
#include "types.h"
#include "Common/aiprofile.h"

/**
 * Player being activated at a spawn point.
 * @behavior Activation MUST mark the profile before the round reset.
 */
struct PlayerSpawnActivationActor {
    struct Player player; /* the whole player record */
};

/**
 * Menu player pool of 0x44 bytes.
 * @behavior A reset MUST empty both lists and clear every counter.
 */
struct MenuPlayerPoolRecord {
    s32 m_pmePlayers; /* player storage pointer */
    s32 m_Players; /* player count */
    s32 word8; /* cleared on reset */
    IntrusiveList m_FreeList; /* unused players */
    IntrusiveList m_ActiveList; /* active players */
    s32 m_bEnteredAdonSaveLocation; /* add on save location entered */
    s32 m_bAdonSaveLocationMenuEnabled; /* add on save menu allowed */
    s32 m_TeamTriangleTimer; /* team marker timer */
    s32 m_TriangleSpin; /* team marker spin */
};
struct CPlayerPool_t;
void Player_RefreshActivePlayerSceneState(struct CPlayerPool_t *pool);
struct MenuPlayerPoolRecord;
void Player_ResetMenuPool(struct MenuPlayerPoolRecord *record);
#endif
