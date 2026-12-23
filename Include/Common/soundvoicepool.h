#ifndef COMMON_SOUNDVOICEPOOL_H
#define COMMON_SOUNDVOICEPOOL_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
/**
 * @behavior Pool of sound voices that move between an available list and a playing list, with a state word.
 */
typedef struct SoundVoicePool {
    IntrusiveList available;
    IntrusiveList playing;
    s32 state;
} SoundVoicePool;

struct SongHeader;







extern float g_dialogPlaybackTimingConstants;

extern int g_lastPausedPoolSoundHandle;



struct CLoopingSoundData_t;
/**
 * @behavior Looping sound node linked to a next entry, with a state and a world position or position pointer for the source.
 */
struct CLoopingSoundData_t {
    s32 previous;
    struct CLoopingSoundData_t *next;
    s32 value;
    s32 state;
    CVector3 m_vSoundPos; /* 0x10: sound source in world coordinates */
    void *m_vSoundPosPtr; /* 0x1C */
};

struct CLoopingSoundData_t;

extern const float g_dialogTempoScale;





struct Track;
typedef struct Track Track;



extern void SoundVoicePool_ResetNodeNoOp(void);

extern int g_lastStoppedPoolSoundHandle;


struct Resource;
typedef struct Resource Resource;


struct BankAudioStartDialogGroup;
/**
 * @behavior Partial view of an audio bank exposing the dialog group table and its entry count at offset 0x2B60.
 */
struct BankAudioStartDialogGroup {
    char pad0[0x2B60];
    s32 table;
    s32 count;
};

struct BankAudioStartDialogGroup;
struct DialogGroupPlayer;



extern double g_dialogUnsignedTimeCorrection;




struct AudioVoiceControlSlotView;

struct AudioPlaybackContextView;
typedef struct AudioPlaybackContextView AudioPlaybackContextView;





struct SongHeader;
typedef struct SongHeader SongHeader;

struct Bank;
/**
 * @behavior Partial view of an audio bank exposing its song table pointer at offset 0x2B50.
 */
struct Bank {
    char pad0[0x2B50];
    void *songs;
};

struct DialogPlaybackPlayer;

extern int g_lastStartedPoolSoundHandle;

struct Resource;
/**
 * @behavior Audio resource entry holding a base volume and the high word of its duration.
 */
struct Resource {
    s32 baseVolume;
    u16 durationHighWord;
};

struct DialogGroupPlayer;
typedef struct DialogGroupPlayer DialogGroupPlayer;

struct AudioPlaybackContextView;
/**
 * @behavior Partial view of the audio playback context with song table, resource index table, volume percent and music attenuation flag.
 */
struct AudioPlaybackContextView {
    char pad[0x2B50];
    s32 songs;
    char p54[12];
    s32 resourceIndexTable;
    s32 resourceIndexCount;
    char p68[60];
    f32 volumePercent;
    char pa8[16];
    s32 musicAttenuated;
};

struct QueueRec;
typedef struct QueueRec QueueRec;

extern void SoundVoicePool_ResetNode(void *cLoopingSoundData);

struct CLoopingSoundData_t;
typedef struct CLoopingSoundData_t CLoopingSoundData;

struct QueueRec;
/**
 * @behavior Sequence queue record with a sequence pointer, a kind byte and head and tail positions.
 */
struct QueueRec {
    void *sequence;
    s32 head;
    u8 kind;
    s32 tail;
};

struct BankAudioStartDialogGroup;
typedef struct BankAudioStartDialogGroup BankAudioStartDialogGroup;




extern int g_lastResumedPoolSoundHandle;

struct AudioPlaybackContextView;
struct IntPair;
struct Track;
/**
 * @behavior Music track state with its sequence and player, playback flags, base and current volume, and fade parameters.
 */
struct Track {
    struct AudioPlaybackContextView *context;
    s32 sequenceLoaded;
    struct IntPair *sequenceTable;
    ALCMidiHdr *midiHeader;
    struct ALCSeq_s *sequence;
    s32 sequencePlayer;
    s32 playbackState;
    s32 playbackFlags;
    s32 fadeStartVolume;
    s32 baseVolume;
    s32 requestedSequence;
    f32 currentVolume;
    f32 fadeDuration;
    f32 fadeStep;
    s32 gainOverride;
    f32 overrideGain;
    f32 fadeResetValue; /* fade reset value */
};











struct DialogPlaybackPlayer;
typedef struct DialogPlaybackPlayer DialogPlaybackPlayer;




/**
 * @behavior Audio heap bounds holding a start pointer, an allocation cursor and a total size.
 */
struct AudioHeapD844 {
    u8 *start;
    u8 *cursor;
    u32 size;
};
/**
 * @behavior Partial view of the audio root exposing its heap descriptor at offset 0x1DA8.
 */
struct AudioRootD844 {
    char pad0[0x1DA8];
    struct AudioHeapD844 heap;
};
#endif
