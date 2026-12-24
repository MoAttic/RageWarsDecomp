#ifndef COMMON_ALAUXBUS_S_H
#define COMMON_ALAUXBUS_S_H
#include "Common/audio_callbacks.h"
#include "types.h"
#include "Common/runtime_declarations.h"
struct ALFilter_s14;
struct ALPlayer_s14;
struct ALAuxBus_s;
typedef struct ALAuxBus_s ALAuxBus_s;

struct ALParam_s1C;
/**
 * Audio parameter update node of 0x1C bytes.
 * @behavior The synthesizer MUST recycle nodes through its free list.
 */
struct ALParam_s1C {
    /** Next node in the free or control list. @behavior MUST be null on the last node. */
    struct ALParam_s1C *next;
    /** Sample time of the update. @behavior The filter MUST NOT apply it earlier. */
    s32 delta;
    /** Filter update type. @behavior MUST select how the data words are read. */
    s16 type;
    /** First data word. @behavior MAY be read as required by the type. */
    s32 data;
    /** Second data word. @behavior MAY be read as required by the type. */
    s32 moredata;
    /** Third data word. @behavior MAY be read as required by the type. */
    s32 stillmoredata;
    /** Fourth data word. @behavior MAY be read as required by the type. */
    s32 yetstillmoredata;
};

struct ALParam_s1C;
typedef struct ALParam_s1C ALParam_s1C;

struct ALFilter_sC;
/**
 * Start of an audio filter node: its source and callbacks.
 * @behavior A filter MUST pull samples through its handler.
 */
struct ALFilter_sC {
    /** Upstream filter. @behavior MAY be null for a filter without input. */
    struct ALFilter_sC *source;
    /** Command list builder of the filter. @behavior MUST be set before audio frames are built. */
    ALCmdHandler handler;
    /** Parameter setter of the filter. @behavior MUST accept the updates sent to the filter. */
    ALSetParam setParam;
};

struct ALFilter_sC;
typedef struct ALFilter_sC ALFilter_sC;

struct ALSynth4C;
/**
 * State of the audio synthesizer driver.
 * @behavior The synthesizer MUST build each audio frame from this state.
 */
struct ALSynth4C {
    /** First client player. @behavior MUST be null when no player is added. */
    struct ALPlayer_s14 *head;
    /** Physical voices that are free. @behavior Allocation SHOULD take from this list after the lame list. */
    ListLink pFreeList;
    /** Physical voices in use. @behavior Voice stealing MUST search this list. */
    ListLink pAllocList;
    /** Voices waiting to be freed. @behavior Each frame MUST return them to the free list. */
    ListLink pLameList;
    /** Sample time of the next parameter update. @behavior MUST stay a multiple of 16. */
    s32 paramSamples;
    /** Samples generated so far. @behavior MUST advance with each frame. */
    s32 curSamples;
    /** Sample DMA setup callback. @behavior Every load filter MUST obtain its DMA from it. */
    void *dma;
    /** Audio heap. @behavior Synthesizer allocations MUST come from it. */
    void *heap;
    /** Free parameter update nodes. @behavior MUST be null when the pool is exhausted. */
    void *paramList;
    /** Main output bus. @behavior The output filter MUST pull from it. */
    void *mainBus;
    /** Effect send buses. @behavior The main bus SHOULD include their output. */
    void *auxBus;
    /** Filter that writes the output buffer. @behavior Each frame MUST start by pulling it. */
    struct ALFilter_sC *outputFilter;
    /** Number of physical voices. @behavior MUST equal the configured maximum. */
    s32 numPVoices;
    /** Number of effect buses. @behavior The driver constructor sets one; effect allocation does not check it. */
    s32 maxAuxBusses;
    /** Output sample rate in hertz. @behavior Time conversions MUST use it. */
    s32 outputRate;
    /** Largest sample count built in one pass. @behavior A frame MUST be split into passes of at most this size. */
    s32 maxOutSamples;
};

typedef void ( *SharedRecV12)(void *, signed int, void *);

struct ALAuxBus_s;
/**
 * An effect send bus mixing the voices routed to it.
 * @behavior The bus MUST mix every source added to it.
 */
struct ALAuxBus_s {
    /** Filter node of the bus. @behavior MUST lead the structure. */
    ALFilter_s14 filter;
    /** Number of sources added. @behavior MUST NOT exceed the capacity. */
    s32 sourceCount;
    /** Capacity of the source array. @behavior MUST be fixed at construction. */
    s32 maxSources;
    /** Source filters. @behavior The bus MUST pull each counted entry. */
    struct ALFilter_s14 **sources;
    /** Storage of the bus effect. @behavior Effect allocation MUST build the effect filter here. */
    char fx[0x4C - 0x20];
};

struct ALSave;
typedef struct ALSave ALSave;

struct ALMainBus_s;
/**
 * The main output bus.
 * @behavior The bus MUST mix every source added to it.
 */
struct ALMainBus_s {
    /** Filter node of the bus. @behavior MUST lead the structure. */
    ALFilter_s14 filter;
    /** Number of sources added. @behavior MUST NOT exceed the capacity. */
    s32 sourceCount;
    /** Capacity of the source array. @behavior MUST be fixed at construction. */
    s32 maxSources;
    /** Source filters. @behavior The bus MUST pull each counted entry. */
    struct ALFilter_s14 **sources;
};

struct ALSynth4C;
typedef struct ALSynth4C ALSynth4C;

struct PVoice_s;

struct ALEnvMixer4C;

struct Opaque_ALVoice_s;
struct PVoice_s;

struct ALMainBus_s;
typedef struct ALMainBus_s ALMainBus_s;

struct AudioStopVoiceUpdate;
typedef struct AudioStopVoiceUpdate AudioStopVoiceUpdate;

struct AudioStopVoiceUpdate;
/**
 * Parameter update that stops a voice.
 * @behavior The voice filter MUST stop at the delta time.
 */
struct AudioStopVoiceUpdate {
    /** Address of the next queued update. @behavior MUST be zero when queued alone. */
    s32 next;
    /** Sample time of the stop. @behavior The voice MUST NOT stop earlier. */
    s32 delta;
    /** Filter update type. @behavior MUST be the stop voice type. */
    s16 type;
};

struct ALSave;
/**
 * Filter that writes the mixed output to memory.
 * @behavior The synthesizer MUST set the output address before pulling it.
 */
struct ALSave {
    /** Filter node. @behavior MUST lead the structure. */
    ALFilter_s14 filter;
    /** Output buffer address. @behavior MUST be set for each pass. */
    s32 dramout;
    /** First pass flag. @behavior The constructor sets it to one; the save filter does not read it. */
    s32 first;
};
#endif
