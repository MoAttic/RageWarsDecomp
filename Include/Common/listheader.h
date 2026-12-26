#ifndef COMMON_LISTHEADER_H
#define COMMON_LISTHEADER_H
struct ListHeader;
struct ListLink;
struct LevelActor;
#ifndef COMMON_LISTHEADER_BODY_H
#define COMMON_LISTHEADER_BODY_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Actionai/action_updatebreakableproximity.h"
struct NavigationPlatform;
extern struct NavigationPlatform *g_navigationPlatformActors;

struct ListLinkHeader;
/**
 * @behavior Header of a doubly linked list of list links, holding the head pointer, the tail pointer and an entry count.
 */
struct ListLinkHeader {
    struct ListLink *head;
    struct ListLink *tail;
    int count;
};

struct ListHeader;
typedef struct ListHeader ListHeader;

struct ListHeader;
/**
 * @behavior Untyped list header holding the head pointer, the tail pointer and an entry count.
 */
struct ListHeader {
    void *head;
    void *tail;
    s32 count;
};

extern s16 Lists_ChooseWeightedEntry(s16 *weightedEntries);

struct Lists18;
typedef struct Lists18 Lists18;




struct Trigger;
typedef struct Trigger Trigger;


struct ListLinkHeader;
typedef struct ListLinkHeader ListLinkHeader;

struct Lists18;
/**
 * @behavior Pair of list headers that separates active entries from inactive entries.
 */
struct Lists18 {
    ListLinkHeader active;
    ListLinkHeader inactive;
};



struct WeightedTable;
/**
 * @behavior Weighted choice table of 0x68 bytes holding an entry count and up to 24 weighted choices plus a terminating entry.
 */
struct WeightedTable {
    s16 count;
    s16 entries[25][2]; /* 24 choices and the terminating entry */
    s16 reserved; /* Complete 0x68-byte caller storage. */
};





extern void Lists_InitFromPool(struct ListHeader *lists, void *pool, s32 stride, s32 count);







/**
 * The 20 byte trigger record of a level, also the record a solid face is stored in.
 *
 * @behavior Holds a mask, the actor, track argument, action and owner, a word with the message state and kind, and the sound, table, entry and level bit bytes.
 */
struct Trigger {
    /** Event mask. @behavior Dispatch MUST match events against it. */
    s32 mask;
    /** Actor number. @behavior Handlers MUST address the actor by it. */
    u16 actor;
    /** Argument of a track, music or sound action. @behavior Handlers MUST read it. */
    u16 trackArgument;
    /** Action number. @behavior Dispatch MUST request a track for 2 or more. */
    u16 action;
    /** Owner number. @behavior Dispatch MUST choose the primary callback for the active link sequence. */
    u16 owner;
    /** Message and state word. @behavior The word MUST alias the three fields behind it. */
    union {
        s32 word;
        struct {
            /** Message argument, or the lifetime of a timed trigger. */
            u16 messageArgument;
            /** State bits. */
            u8 state;
            /** Trigger kind, or the global flag number of a load time trigger; 0 for none. */
            u8 id;
        } bytes;
    } flags;
    /** Message sound number. @behavior Dispatch MUST post its message when nonzero. */
    u8 sound;
    /** Dispatch table number. @behavior Dispatch MUST choose its handlers by it. */
    u8 table;
    /** Entry of the dispatch table. */
    u8 entry;
    /** Bit index of the trigger in the level bit section. */
    u8 bitIndex;
};

struct WeightedTable;
typedef struct WeightedTable WeightedTable;



struct ActorMotionState;
struct Player;


extern CVector3 g_particleZeroVector;

#endif
#include "Engine/trigger_links.h"
#include "Engine/Audio/T2SoundElement.h"
#endif
