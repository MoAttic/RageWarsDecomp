#ifndef COMMON_LISTHEADER_H
#define COMMON_LISTHEADER_H
struct ListHeader;
struct ListLink;
struct Shared_Actor;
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


struct LinkTriggerMessageView;
/**
 * @behavior Partial view of a trigger message exposing the platform index, sequence identifier, message kind and message state.
 */
struct LinkTriggerMessageView {
    char pad0[0x4];
    u16 platformIndex;
    char pad4[0xA - 0x4 - sizeof(u16)];
    u16 sequenceId;
    char padA[0x11 - 0xA - sizeof(u16)];
    u8 messageKind;
    char pad11[0x12 - 0x11 - sizeof(u8)];
    u8 messageState;
};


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





struct LinkTriggerMessageView;
typedef struct LinkTriggerMessageView LinkTriggerMessageView;


struct Trigger;
/**
 * @behavior Trigger record holding a mask, the actor, track argument, action and owner, a flag word with message state, and sound, table and entry bytes.
 */
struct Trigger {
    s32 mask;
    u16 actor;
    u16 trackArgument;
    u16 action;
    u16 owner;
    union {
        s32 word;
        struct {
            u16 messageArgument;
            u8 state;
            u8 id;
        } bytes;
    } flags;
    u8 sound;
    u8 table;
    u8 entry;
    u8 pad13;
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
