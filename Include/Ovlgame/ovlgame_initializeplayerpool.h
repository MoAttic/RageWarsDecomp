#ifndef OVLGAME_OVLGAME_INITIALIZEPLAYERPOOL_H
#define OVLGAME_OVLGAME_INITIALIZEPLAYERPOOL_H
#include "types.h"
/**
 * Mode flags of the player pool.
 * @behavior Player pool setup reads the frag tag and capture the flag modes through this layout.
 */
struct PlayerPoolModeStateView {
    char pad0[0x74];
    s32 fragTagMode;
    char pad74[0x84 - 0x74 - sizeof(s32)];
    s32 ctfMode;
};
typedef struct PlayerPoolModeStateView PlayerPoolModeStateView;
/**
 * Player fields used to activate a spawn.
 * @behavior Spawn activation reads the part and the two effect blocks of the player through this layout.
 */
struct PlayerSpawnActivationActor {
    char pad[0x2E8];
    char firstEffect[368]; /* 0x2E8 */
    char secondEffect[384]; /* 0x458 */
    struct Part *part;
};
/**
 * A 0x44-byte record: three leading words, two lists of 0x16DC/0x16E0-linked nodes, four trailing words.
 * @behavior The menu player pool keeps its player counts, free and active lists and flags in this record.
 */
struct MenuPlayerPoolRecord {
    s32 m_pmePlayers;
    s32 m_Players;
    s32 word8;
    IntrusiveList m_FreeList;
    IntrusiveList m_ActiveList;
    s32 m_bEnteredAdonSaveLocation;
    s32 m_bAdonSaveLocationMenuEnabled;
    s32 m_TeamTriangleTimer;
    s32 m_TriangleSpin;
};
struct CPlayerPool_t;
void Player_RefreshActivePlayerSceneState(struct CPlayerPool_t *pool);
struct MenuPlayerPoolRecord;
void Player_ResetMenuPool(struct MenuPlayerPoolRecord *record);
#endif
