#ifndef COMMON_LISTNODE_H
#define COMMON_LISTNODE_H
#include "Common/small_records.h"
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Audio/audio_chooseweightedsoundvariant.h"

struct ListNode;
/**
 * @behavior Doubly linked list node with prev and next links and a trailing value word at offset 0xBC.
 */
struct ListNode {
    struct ListNode *prev;
    struct ListNode *next;
    unsigned char pad08[0xB4];
    s32 valueBC;
};

struct ListNode;
typedef struct ListNode ListNode;

struct ListNode;

struct AudioPendingFlagsNode;
typedef struct AudioPendingFlagsNode AudioPendingFlagsNode;

struct AudioPendingFlagsNode;
/**
 * @behavior Pending sound list node with prev and next links and the flag word of the pending sound.
 */
struct AudioPendingFlagsNode {
    struct AudioPendingFlagsNode *prev;
    struct AudioPendingFlagsNode *next;
    char pad8[0xA4];
    s32 flags;
};

struct Lists;


struct AudioChannelVoiceNode;
typedef struct AudioChannelVoiceNode AudioChannelVoiceNode;

extern void Audio_ResolveInstrumentSectionOne(void *instrument, s16 index);

struct AudioSpatialVoiceManagerView;
typedef struct AudioSpatialVoiceManagerView AudioSpatialVoiceManagerView;


struct AudioVoiceListLinks;
typedef struct AudioVoiceListLinks AudioVoiceListLinks;

struct Lists;
typedef struct Lists Lists;

struct AudioPendingSoundLinks;
typedef struct AudioPendingSoundLinks AudioPendingSoundLinks;

struct AudioPrioritizedSoundNode;
/**
 * @behavior List node of a sound waiting by priority, holding a copied sound descriptor start, timer, priority, owner and world position.
 */
struct AudioPrioritizedSoundNode {
    struct AudioPrioritizedSoundNode *prev;
    struct AudioPrioritizedSoundNode *next;
    char soundDescriptorStart[0x14]; /* copy destination for the 204-byte sound descriptor */
    s32 timer;
    char pad20[0x20];
    s16 priority;
    char pad42[6];
    s32 owner;
    CVector3 position;
};

struct AudioPendingSoundLinks;
struct AudioPrioritizedSoundNode;
/**
 * @behavior Link pair holding the prev and next pointers of the prioritized pending sound list.
 */
struct AudioPendingSoundLinks {
    struct AudioPrioritizedSoundNode *prev;
    struct AudioPrioritizedSoundNode *next;
};

struct AudioDispatchBusySlot;
typedef struct AudioDispatchBusySlot AudioDispatchBusySlot;

struct AudioDispatchBusySlot;
/**
 * @behavior Sound dispatch slot of 0xD0 bytes that exposes a busy flag marking whether the slot is in use.
 */
struct AudioDispatchBusySlot {
    char pad0[0xAC];
    s32 busy;
    char padB0[0x1C];
};

struct AudioScene;
/**
 * @behavior Audio scene state holding the dispatch busy slots and the current and previous selection values with the active and pending selections.
 */
struct AudioScene {
    char pad0[0x1DBC];
    AudioDispatchBusySlot entries[1];
    char pad1E88[0x2A84 - 0x1E88];
    s32 selection;
    s32 previousSelection;
    char pad2A8C[0x28];
    s16 activeSelection;
    s16 pendingSelection;
};
struct AudioSpatialVoiceManagerView;
struct AudioScene;


struct AudioVoiceListLinks;


extern float g_listenerPanCenterAndRange;

struct NodeAudioWorldRecyclePendingSoundsExceptKey;
/**
 * @behavior Pending sound list node with prev and next links and the key that decides whether the sound is recycled.
 */
struct NodeAudioWorldRecyclePendingSoundsExceptKey {
    struct NodeAudioWorldRecyclePendingSoundsExceptKey *prev;
    struct NodeAudioWorldRecyclePendingSoundsExceptKey *next;
    char pad08[0xB0 - 0x8];
    s32 key;
};

struct NodeAudioWorldRecyclePendingSoundsExceptKey;
struct AudioPendingSoundListOwner;
/**
 * @behavior Owner of the pending sound lists, holding the active list links and the links of the other list.
 */
struct AudioPendingSoundListOwner {
    s32 reservedWord;
    struct NodeAudioWorldRecyclePendingSoundsExceptKey *activePrev;
    struct NodeAudioWorldRecyclePendingSoundsExceptKey *activeNext;
    char pad0C[0xD8 - 0xC];
    struct NodeAudioWorldRecyclePendingSoundsExceptKey *otherPrev;
};

struct Glyphs;
/**
 * @behavior Glyph set header that precedes the array of glyph bitmap handles.
 */
struct Glyphs {
    char pad0[0x10];
    s32 bitmaps[1];
};

struct Font;
struct Glyphs;
/**
 * @behavior Font record that holds a pointer to its glyph set.
 */
struct Font {
    char pad0[0xC];
    struct Glyphs *glyphs;
};
struct SoundContext;
struct Font;
/**
 * @behavior Sound and text context holding the font, texture block, sixteen slots, frame and sequence counters and the sound cell array.
 */
struct SoundContext {
    char pad0[0x7C];
    struct Font *font;
    char pad80[4];
    char textures[0xDC - 0x84];
    s16 slots[16];
    char padFC[0x104 - 0xFC];
    s32 frame;
    s32 sequence;
    char pad10C[0x1DB8 - 0x10C];
    char cells[1];
};

struct SlotAudioIsSoundInstanceLimitReached;
/**
 * @behavior Sound instance slot of 0xCC bytes that starts with the sound identifier counted against the instance limit.
 */
struct SlotAudioIsSoundInstanceLimitReached {
    int id;
    char pad[0xC8];
};

struct Cache;
typedef struct Cache Cache;

extern float g_listenerPanCenterRadiusConstants;

struct NodeAudioWorldRecyclePendingSoundsByIdentifier;
/**
 * @behavior Pending sound list node with prev and next links and the identifier value used to select sounds to recycle.
 */
struct NodeAudioWorldRecyclePendingSoundsByIdentifier {
    struct NodeAudioWorldRecyclePendingSoundsByIdentifier *prev;
    struct NodeAudioWorldRecyclePendingSoundsByIdentifier *next;
    s32 unused;
    s32 value;
};


struct SlotAudioIsSoundInstanceLimitReached;
typedef struct SlotAudioIsSoundInstanceLimitReached SlotAudioIsSoundInstanceLimitReached;

struct AudioInstanceLimitOwner;
/**
 * @behavior Owner record holding an owner id and the 17 sound instance slots used to enforce the per sound instance limit.
 */
struct AudioInstanceLimitOwner {
    char pad[0x102];
    short owner;
    char pad104[0x1E64 - 0x104];
    SlotAudioIsSoundInstanceLimitReached slots[17];
};


struct AudioInstrumentPackView;

struct AudioSoundCell;

struct NodeAudioWorldRecyclePendingSoundsByIdentifier;
typedef struct NodeAudioWorldRecyclePendingSoundsByIdentifier NodeAudioWorldRecyclePendingSoundsByIdentifier;

struct NodeAudioWorldRecyclePendingSoundsByIdentifier;


struct EntryAudioWorldDispatchPendingSounds;
/**
 * @behavior Pending sound entry waiting for dispatch, holding prev and next links, frame, delay, glyph, font, style and sequence values.
 */
struct EntryAudioWorldDispatchPendingSounds {
    struct EntryAudioWorldDispatchPendingSounds *prev;
    struct EntryAudioWorldDispatchPendingSounds *next;
    char body[16];
    s32 frame;
    s32 delay;
    char pad20[0x40 - 0x20];
    s16 glyph;
    s16 font;
    s16 style;
    s16 pad46;
    s32 sequence;
    char pad4C[0xA8 - 0x4C];
    s32 reservedWordA8;
};

struct AudioQueuedSoundNode;
/**
 * @behavior Queued sound voice node holding channel, volume, sample, gains, pitch, priority, group, position, pan, flags and mix values.
 */
struct AudioQueuedSoundNode {
    struct AudioQueuedSoundNode *prev;
    struct AudioQueuedSoundNode *next;
    char channel[4];
    s32 volume;
    char pad10[4];
    s32 handle;
    s32 frame;
    s32 sample;
    s32 gainA;
    s32 gainB;
    s16 pitch;
    char pad2A[2];
    s32 time;
    char pad30[0x10];
    s16 priority;
    s16 group;
    s16 volume16;
    char pad46[2];
    s32 voice;
    Vec3Words position;
    s32 playbackResetWord; /* cleared when the voice is queued */
    u8 pan;
    char pad5D[0x4F];
    s32 flags;
    char padB0[4];
    s32 mixResetWord; /* cleared when the voice is queued */
    char padB8[0x10];
    s32 mix;
};

struct LinkAudioWorldQueuePrioritizedSound;
struct AudioQueuedSoundNode;
/**
 * @behavior Link pair holding the prev and next queued sound node pointers of the prioritized sound queue.
 */
struct LinkAudioWorldQueuePrioritizedSound {
    struct AudioQueuedSoundNode *prev;
    struct AudioQueuedSoundNode *next;
};



struct AudioSoundCell;
typedef struct AudioSoundCell AudioSoundCell;

struct AudioInstanceLimitOwner;
typedef struct AudioInstanceLimitOwner AudioInstanceLimitOwner;



struct LinkAudioWorldQueuePrioritizedSound;
typedef struct LinkAudioWorldQueuePrioritizedSound LinkAudioWorldQueuePrioritizedSound;

struct AudioPriorityQueueManagerView;

struct NodeAudioWorldRecyclePendingSoundsExceptKey;
typedef struct NodeAudioWorldRecyclePendingSoundsExceptKey NodeAudioWorldRecyclePendingSoundsExceptKey;

struct AudioPriorityQueueManagerView;
typedef struct AudioPriorityQueueManagerView AudioPriorityQueueManagerView;

struct AudioChannelVoiceNode;
/**
 * @behavior Voice node of a channel set, pairing a list link with the voice header.
 */
struct AudioChannelVoiceNode {
    ListLink link;
    Header header;
};

struct ChannelSet;
/**
 * @behavior Set of 32 channel voice nodes with an owner, split between a free list and an active list, each with its own header.
 */
struct ChannelSet {
    s32 owner;
    ListLink free;
    Header freeHeader;
    ListLink active;
    Header activeHeader;
    AudioChannelVoiceNode voices[32];
};



struct AudioQueuedSoundNode;
typedef struct AudioQueuedSoundNode AudioQueuedSoundNode;

struct EntryAudioWorldDispatchPendingSounds;
struct ListHead;
/**
 * @behavior List head holding the prev and next pointers of pending sound entries.
 */
struct ListHead {
    struct EntryAudioWorldDispatchPendingSounds *prev;
    struct EntryAudioWorldDispatchPendingSounds *next;
};

struct ListHead;
typedef struct ListHead ListHead;

struct Cache;
struct SoundContext;
/**
 * @behavior Sound dispatch cache pointing to its sound context and holding the list heads of pending and done entries.
 */
struct Cache {
    struct SoundContext *context;
    ListHead pending;
    char padC[0xD8 - 0xC];
    ListHead done;
};



struct AudioPendingSoundListOwner;
typedef struct AudioPendingSoundListOwner AudioPendingSoundListOwner;


struct EntryAudioWorldDispatchPendingSounds;
typedef struct EntryAudioWorldDispatchPendingSounds EntryAudioWorldDispatchPendingSounds;


struct AudioPrioritizedSoundNode;
typedef struct AudioPrioritizedSoundNode AudioPrioritizedSoundNode;


struct LinkPair;
typedef struct LinkPair LinkPair;

struct Glyphs;
typedef struct Glyphs Glyphs;

struct SoundContext;
typedef struct SoundContext SoundContext;


struct LinkPair;

struct AudioInstrumentPackView;

struct ChannelSet;
typedef struct ChannelSet ChannelSet;

extern s16 SoundInfo_GetGroup(void *);
extern s16 SoundInfo_GetSample(void *);
extern s8 SoundInfo_GetPitch(void *);
struct RecordD90;
extern s16 Channel_SelectVoiceSlot(struct RecordD90 *, s32, s32, s16, s32);
#endif
