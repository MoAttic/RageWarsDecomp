#ifndef COMMON_AUDIO_CONTEXT_H
#define COMMON_AUDIO_CONTEXT_H
#include "types.h"
#include "Common/channel_set.h"
#include "Common/cartridgereadworker.h"
#include "Common/sound_player_parameter_events.h"
#include "Common/albank_s.h"
#include "Engine/Cache/mutex.h"
struct AudioMetadataRecord;
struct GameplayCamera;
typedef struct GameAudioContext GameAudioContext;
/**
 * Metadata record of the sound bank.
 *
 * @behavior One 12 byte entry of a metadata section; its layout depends on the section that holds it.
 */
typedef struct AudioMetadataRecord {
    u8 bytes[12]; /* record bytes, read through the section's own layout */
} AudioMetadataRecord;
/**
 * Voice waiting in the context queue.
 *
 * @behavior Holds the previous and next links of a priority ordered list and the voice record that waits. The list
 *    head is a sentinel node inside the context.
 */
typedef struct VoiceQueueNode {
    struct VoiceQueueNode *prev; /* previous node */
    struct VoiceQueueNode *next; /* next node */
    Voice voice; /* waiting voice record */
} VoiceQueueNode;
/**
 * Global audio context of the game.
 *
 * @behavior Holds the sound bank, player and voice pool, selected sound state, sequence and instrument data,
 *    metadata sections and mix settings.
 * @invariant The voice pool starts at 0x1DB8 and the spare record is voice 16.
 */
struct GameAudioContext {
    u8 unusedAtStart[0x24]; /* bytes before the player configuration that no code reads */
    s32 maximumSoundCount; /* first word of the sound player configuration */
    s32 eventCount; /* event queue length of the sound player */
    ALHeap *soundHeap; /* heap of the sound player */
    u8 unusedAfterSoundHeap[0x4C]; /* bytes between the configuration and the bank that no code reads */
    ALBank *font; /* first bank in the relocated bank file */
    ALBankFile *resource; /* bank file */
    ALSndPlayer list[1]; /* +0x84, a single SDK sound player */
    s32 soundState; /* +0xD8, separately cleared before player construction */
    s16 handles[16]; /* +0xDC, sound handle of each voice slot, -1 when free */
    u16 allocatedSoundCount; /* +0xFC, sounds allocated since start */
    u16 unusedAfterSoundCount[2]; /* halves no code reads */
    s16 selectedHandle; /* +0x102, slot being started, -1 idle */
    s32 frame; /* 0x104 */
    s32 soundCounter; /* +0x108, serial of the next voice */
    s32 playIdCounter; /* recursive-lock protected playback id */
    MenuRules lock; /* context lock queue */
    s32 lastInstrument; /* previous randomized variant */
    s32 track; /* 0x134, sound replayed periodically */
    ChannelSet pendingSounds; /* +0x138, the queue of sounds waiting by priority and its 32 voice nodes */
    u8 musicTrack[0x44]; /* +0x1D64, music track record (struct Track) with its sequence table */
    ALHeap frames[1]; /* +0x1DA8; probe 20261019T012542972565Z */
    VoicePool pool; /* 0x1DB8: the voices start at 0x1DBC */
    void *soundData; /* +0x2B48, loaded sound and sequence pack */
    s32 *instrumentIndex; /* instrument entry table */
    void *sequenceIndex; /* sequence entry table */
    s32 instrumentCount; /* number of instrument entries */
    s32 *instrumentData; /* sorted sound ids of the entries */
    s32 *envelopeData; /* pick weight of each entry */
    s32 *sequenceData; /* sorted sequence ids */
    s32 sequenceCount; /* number of sequences */
    u8 unusedBeforeMetadataSections[8]; /* bytes no code reads */
    struct AudioMetadataRecord *metadataSectionThree; /* volume envelope presets */
    struct AudioMetadataRecord *metadataSectionFour; /* pitch ramp presets */
    struct AudioMetadataRecord *metadataSectionFive; /* pan envelope presets */
    s32 metadataSectionThreeCount, metadataSectionFourCount, metadataSectionFiveCount; /* record counts of the three preset sections */
    u8 *selectedEntry; /* section 0 of the playing variant (gain range, Channel_InitializeVoiceMix) */
    s16 selectedSound; /* sound-bank entry being started, -1 idle */
    s32 selectedOwner; /* owner id while its voices start, -1 otherwise */
    u8 randomPan; /* random 0..127 pan of the last sound effect (0x40 centre) */
    struct GameplayCamera *listenerCamera; /* listener, Channel_InitializeVoiceMix */
    s32 effectMixOffset; /* added to the effect send of every voice */
    f32 red; /* sound effect volume */
    f32 green; /* music volume */
    f32 blue; /* dialog volume */
    s32 voiceMixValue; /* mix value given to newly queued sounds */
    s32 spatialPanMode; /* nonzero pans by position */
    s32 spatialAudioEnabled; /* nonzero replays the track sound */
    s32 dialogEnabled; /* nonzero ducks music for dialog */
    f32 alpha; /* volume scale of sounds being started */
    char dialog[1]; /* start of the dialog player record */
};
/* The game's audio context: SoundElement_InitializeContext initialises it through Sound_InitializeContext. */
extern struct GameAudioContext g_soundElementContext;

#endif
