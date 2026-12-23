#ifndef COMMON_PLAYER_POOL_AND_INODE_CACHE_VIEWS_H
#define COMMON_PLAYER_POOL_AND_INODE_CACHE_VIEWS_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Pfs/INODE.H"
#include "Ovlgame/ovlgame_initializeplayerpool.h"


struct ControllerInitStatusBytes;
struct __OSInodeCache;
/**
 * @behavior Caches one Controller Pak inode page together with its bank number and a 256 byte block map.
 */
struct __OSInodeCache {
    __OSInode inode;
    u8 bank;
    u8 map[256];
};

typedef struct CPlayerPool_t CPlayerPool;
/**
 * @behavior Holds the player pool with its player array, a free list, an active list and the save location and team triangle state. Player_ResetMenuPool_GameSession clears the first 0x44 bytes and initializes both lists.
 */
struct CPlayerPool_t {
    void *m_pmePlayers;
    char *m_Players;
    s32 count;
    IntrusiveList m_FreeList;
    IntrusiveList m_ActiveList;
    s32 m_bEnteredAdonSaveLocation, m_bAdonSaveLocationMenuEnabled, m_TeamTriangleTimer, m_TriangleSpin;
};


extern void __osContGetInitData_pfs(u8 *valid, struct ControllerInitStatusBytes *data);

struct PlayerPoolModeStateView;


struct __OSPackId;
/**
 * @behavior Stores the Controller Pak identification block with its serial numbers, device id, bank count, version and checksum pair.
 */
struct __OSPackId {
    u32 repaired;
    u32 random;
    u64 serial_mid;
    u64 serial_low;
    u16 deviceid;
    u8 banks;
    u8 version;
    u16 checksum;
    u16 inverted_checksum;
};


struct __OSInodeCache;
typedef struct __OSInodeCache __OSInodeCache;



struct Body;
struct Character;
struct Controller;
struct Controls;
struct Ctrl;
struct Held;
struct Mode;
struct Model;
struct Mount;
struct Profile;
struct Rider;
struct Settings;
struct Shared_Body;
struct Shared_Hud;
struct Shared_Model;
struct Shared_Profile;
struct Shared_StateInfo;
struct Shared_Voice;
struct StateInfo;
struct TeamInfo;
struct View;
struct AiProfile;

extern u16 Pfs_SumBytes(u8 *bytes, s32 count);

struct PlayerSettingsRecordView;
typedef struct PlayerSettingsRecordView PlayerSettingsRecordView;

struct __OSPackId;
typedef struct __OSPackId __OSPackId;

struct PlayerSettingsRecordView;
/**
 * @behavior Overlays a player settings record to expose its slot, team and computer controlled flag.
 */
struct PlayerSettingsRecordView {
    char pad0[0x7F];
    signed char slot;
    char pad80;
    u8 team;
    char pad82[0xF];
    u8 computer;
};



struct Body;
struct Character;
struct Controller;
struct Controls;
struct Ctrl;
struct Held;
struct Mode;
struct Model;
struct Mount;
struct Profile;
struct PlayerSettingsRecordView;
struct Rider;
struct Settings;
struct Shared_Body;
struct Shared_Hud;
struct Shared_Model;
struct Shared_Profile;
struct Shared_StateInfo;
struct Shared_Voice;
struct StateInfo;
struct TeamInfo;
struct View;


struct PlayerPoolModeStateView;

struct CPlayerPool_t;


struct IntPair;

struct PlayerSpawnActivationActor;
struct Part;




struct MenuPlayerPoolRecord;

extern short g_playerStateDialogGroups[];


extern s32 Pfs_ComputeIdChecksums(u16 *ptr, u16 *csum, u16 *icsum);
extern s32 __osGetId(OSPfs *pfs);
#endif
