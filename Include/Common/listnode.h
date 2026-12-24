#ifndef COMMON_LISTNODE_H
#define COMMON_LISTNODE_H
#include "Common/small_records.h"
#include "Common/channel_set.h"
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Audio/audio_chooseweightedsoundvariant.h"
#include "Common/audio_context.h"

struct ListNode;
/**
 * Queued voice seen by the owner key recycle.
 *
 * @behavior Holds the previous and next links of the pending sound lists and the voice record of the sound.
 */
struct ListNode {
    struct ListNode *prev; /* previous node */
    struct ListNode *next; /* next node */
    Voice voice; /* queued voice record */
};

struct ListNode;
typedef struct ListNode ListNode;

struct ListNode;

struct AudioPendingFlagsNode;
typedef struct AudioPendingFlagsNode AudioPendingFlagsNode;

struct AudioPendingFlagsNode;
/**
 * Front of a voice record through its delay, held by the flag recycle.
 *
 * @behavior Holds the sound handle slot, keys, levels, mix, pan, attenuation, priority, position and attenuation
 *    curve in the order of Voice up to its ramps.
 */
typedef struct VoiceMixState {
    s32 soundHandleIndex; /* slot of the context handle table */
    s32 sound; /* play id */
    s32 primaryKey; /* -1 marks a free record */
    s32 secondaryKey; /* serial of the voice */
    s32 key; /* frame the voice was started in */
    s32 delayFrames; /* frames left before the sound starts */
    s32 left; /* left level */
    s32 right; /* right level */
    s16 fxMix; /* effect send */
    u16 unusedAfterFxMix; /* alignment half no code reads */
    f32 pitch; /* playback pitch ratio */
    s16 pan; /* 0 left, 64 center, 127 right */
    u16 unusedAfterPan; /* alignment half no code reads */
    f32 attenuation; /* distance attenuation */
    f32 baseAttenuation; /* attenuation at start */
    f32 reservedFloat34; /* pitch factor, 1 until the pitch motion changes it */
    s16 priority; /* queue priority */
    s16 channel; /* exclusive key of the sound group */
    s16 variant; /* sound variant */
    u16 unusedAfterVariant; /* high half no code reads */
    s32 clearedBeforePosition; /* handle of a queued voice, -1 otherwise */
    CVector3 position; /* world position */
    s32 flag; /* address of a followed position */
    s8 distanceMode; /* attenuation curve */
    s32 clearedAfterDistanceMode; /* first pitch motion rate, cleared on reset */
    s32 clearedBeforeEnvelope; /* second pitch motion rate, cleared on reset */
} VoiceMixState;
/**
 * Pending sound list node seen by the flag recycle.
 *
 * @behavior Holds the list links and the front of the queued voice record through its flag word.
 */
struct AudioPendingFlagsNode {
    struct AudioPendingFlagsNode *prev; /* previous node */
    struct AudioPendingFlagsNode *next; /* next node */
    VoiceMixState mix; /* front of the voice record */
    VoicePitchSweep pitchSweep; /* pitch ramp */
    VoiceGainSweep gainSweep; /* volume ramp */
    VoicePanSweep panSweep; /* pan ramp */
    s32 pending; /* frames left before the voice starts */
    s32 flags; /* sound flags matched by the mask */
};

struct Lists;


extern void Audio_ResolveInstrumentSectionOne(void *instrument, s16 index);



struct AudioVoiceListLinks;

struct Lists;

struct AudioPendingSoundLinks;
typedef struct AudioPendingSoundLinks AudioPendingSoundLinks;

struct AudioPrioritizedSoundNode;
/**
 * List node of a sound waiting by priority.
 *
 * @behavior Holds the list links and a copy of the 204 byte voice record with its delay, priority, handle and world
 *    position.
 */
struct AudioPrioritizedSoundNode {
    struct AudioPrioritizedSoundNode *prev; /* previous node */
    struct AudioPrioritizedSoundNode *next; /* next node */
    Voice voice; /* copied voice record */
};

struct AudioPendingSoundLinks;
struct AudioPrioritizedSoundNode;
/**
 * @behavior Link pair holding the prev and next pointers of the prioritized pending sound list.
 */
struct AudioPendingSoundLinks {
    struct AudioPrioritizedSoundNode *prev; /* previous link */
    struct AudioPrioritizedSoundNode *next; /* next link */
};

struct AudioVoiceListLinks;


extern float g_listenerPanCenterAndRange;

struct NodeAudioWorldRecyclePendingSoundsExceptKey;
/**
 * Pending sound list node seen by the sound id recycles.
 *
 * @behavior Holds the list links and the queued voice record whose sound id decides whether it is recycled.
 */
struct NodeAudioWorldRecyclePendingSoundsExceptKey {
    struct NodeAudioWorldRecyclePendingSoundsExceptKey *prev; /* previous node */
    struct NodeAudioWorldRecyclePendingSoundsExceptKey *next; /* next node */
    Voice voice; /* queued voice record */
};

struct NodeAudioWorldRecyclePendingSoundsExceptKey;
struct AudioPendingSoundListOwner;
/**
 * Owner of the pending sound lists.
 *
 * @behavior Holds the owner word, the links of the active list, its sentinel voice and the links of the other list.
 */
struct AudioPendingSoundListOwner {
    s32 reservedWord; /* owning context address */
    struct NodeAudioWorldRecyclePendingSoundsExceptKey *activePrev; /* head link of the pending list */
    struct NodeAudioWorldRecyclePendingSoundsExceptKey *activeNext; /* first pending node */
    Voice activeSentinel; /* voice record of the list head */
    struct NodeAudioWorldRecyclePendingSoundsExceptKey *otherPrev; /* head link of the unused list */
};

struct Cache;
typedef struct Cache Cache;

extern float g_listenerPanCenterRadiusConstants;

struct NodeAudioWorldRecyclePendingSoundsByIdentifier;
/**
 * @behavior Pending sound list node with prev and next links and the identifier value used to select sounds to recycle.
 */
struct NodeAudioWorldRecyclePendingSoundsByIdentifier {
    struct NodeAudioWorldRecyclePendingSoundsByIdentifier *prev; /* previous link */
    struct NodeAudioWorldRecyclePendingSoundsByIdentifier *next; /* next link */
    s32 unused; /* voice slot word the recycle skips */
    s32 value; /* play id of the queued sound */
};


struct AudioInstanceLimitOwner;
/**
 * Audio context seen by the sound instance limit test.
 *
 * @behavior Holds the context whose selected slot and voice sound ids enforce the per sound instance limit.
 */
struct AudioInstanceLimitOwner {
    struct GameAudioContext context; /* audio context */
};


struct GameAudioContext;

struct AudioSoundCell;

struct NodeAudioWorldRecyclePendingSoundsByIdentifier;
typedef struct NodeAudioWorldRecyclePendingSoundsByIdentifier NodeAudioWorldRecyclePendingSoundsByIdentifier;

struct NodeAudioWorldRecyclePendingSoundsByIdentifier;


struct EntryAudioWorldDispatchPendingSounds;
/**
 * Pending sound entry waiting for dispatch.
 *
 * @behavior Holds the list links and the queued voice record that dispatch copies into a voice slot once its delay
 *    ends.
 */
struct EntryAudioWorldDispatchPendingSounds {
    struct EntryAudioWorldDispatchPendingSounds *prev; /* previous entry */
    struct EntryAudioWorldDispatchPendingSounds *next; /* next entry */
    Voice voice; /* queued voice record */
};

struct AudioQueuedSoundNode;
/**
 * Queued sound voice node.
 *
 * @behavior Holds the list links and the voice record of a sound queued by priority.
 */
struct AudioQueuedSoundNode {
    struct AudioQueuedSoundNode *prev; /* previous node */
    struct AudioQueuedSoundNode *next; /* next node */
    Voice voice; /* queued voice record */
};

struct LinkAudioWorldQueuePrioritizedSound;
struct AudioQueuedSoundNode;
/**
 * @behavior Link pair holding the prev and next queued sound node pointers of the prioritized sound queue.
 */
struct LinkAudioWorldQueuePrioritizedSound {
    struct AudioQueuedSoundNode *prev; /* previous link */
    struct AudioQueuedSoundNode *next; /* next link */
};



struct AudioSoundCell;

struct AudioInstanceLimitOwner;
typedef struct AudioInstanceLimitOwner AudioInstanceLimitOwner;



struct LinkAudioWorldQueuePrioritizedSound;
typedef struct LinkAudioWorldQueuePrioritizedSound LinkAudioWorldQueuePrioritizedSound;


struct NodeAudioWorldRecyclePendingSoundsExceptKey;
typedef struct NodeAudioWorldRecyclePendingSoundsExceptKey NodeAudioWorldRecyclePendingSoundsExceptKey;





struct AudioQueuedSoundNode;
typedef struct AudioQueuedSoundNode AudioQueuedSoundNode;

struct EntryAudioWorldDispatchPendingSounds;
struct ListHead;
/**
 * @behavior List head holding the prev and next pointers of pending sound entries.
 */
struct ListHead {
    struct EntryAudioWorldDispatchPendingSounds *prev; /* previous link */
    struct EntryAudioWorldDispatchPendingSounds *next; /* next link */
};

struct ListHead;
typedef struct ListHead ListHead;

struct Cache;
/**
 * Sound dispatch cache.
 *
 * @behavior Points to its audio context and holds the list heads of pending and done entries with the sentinel voice
 *    between them.
 */
struct Cache {
    struct GameAudioContext *context; /* audio context */
    ListHead pending; /* entries waiting for dispatch */
    Voice pendingSentinel; /* voice record of the pending list head */
    ListHead done; /* recycled entries */
};



struct AudioPendingSoundListOwner;
typedef struct AudioPendingSoundListOwner AudioPendingSoundListOwner;


struct EntryAudioWorldDispatchPendingSounds;
typedef struct EntryAudioWorldDispatchPendingSounds EntryAudioWorldDispatchPendingSounds;


struct AudioPrioritizedSoundNode;
typedef struct AudioPrioritizedSoundNode AudioPrioritizedSoundNode;


struct LinkPair;

struct LinkPair;

struct GameAudioContext;

extern s16 SoundInfo_GetGroup(void *);
extern s16 SoundInfo_GetSample(void *);
extern s8 SoundInfo_GetPitch(void *);
struct VoicePool;
extern s16 Channel_SelectVoiceSlot(struct VoicePool *, s32, s32, s16, s32);
#endif
