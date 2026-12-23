#ifndef COMMON_ALAUXBUS_S_H
#define COMMON_ALAUXBUS_S_H
#include "Common/audio_callbacks.h"
#include "types.h"
#include "Common/runtime_declarations.h"
struct ALFilter_s14;
struct ALPlayer_s14;
struct ALAuxBus_s;
typedef struct ALAuxBus_s ALAuxBus_s;

struct ALLoadFilter;
typedef struct ALLoadFilter ALLoadFilter;

struct ALParam_s1C;
/**
 * @behavior Audio parameter update node of 0x1C bytes. Holds the next link, delta time, update type and up to four data words.
 */
struct ALParam_s1C {
    struct ALParam_s1C *next;
    s32 delta;
    s16 type;
    s32 data;
    s32 moredata;
    s32 stillmoredata;
    s32 yetstillmoredata;
};


struct ALResampler;
typedef struct ALResampler ALResampler;

struct ALParam_s1C;
typedef struct ALParam_s1C ALParam_s1C;

struct ALLoadFilter;
/**
 * @behavior Audio filter that loads sample data. Occupies 0x48 bytes whose fields are not accessed by name.
 */
struct ALLoadFilter {
    char pad[0x48];
};

struct ALFilter_sC;
/**
 * @behavior Base audio filter node of 0xC bytes. Holds the upstream source filter, command handler and parameter setter.
 */
struct ALFilter_sC {
    struct ALFilter_sC *source;
    ALCmdHandler handler;
    ALSetParam setParam;
};

struct ALFilter_sC;
typedef struct ALFilter_sC ALFilter_sC;

struct ALSynth4C;
/**
 * @behavior Audio synthesizer driver state. Holds the free, allocated and lame voice lists, sample counters, DMA and heap pointers, bus pointers and the output rate.
 */
struct ALSynth4C {
    struct ALPlayer_s14 *head;
    ListLink pFreeList;
    ListLink pAllocList;
    ListLink pLameList;
    s32 paramSamples;
    s32 curSamples;
    void *dma;
    void *heap;
    void *paramList;
    void *mainBus;
    void *auxBus;
    struct ALFilter_sC *outputFilter;
    s32 numPVoices;
    s32 maxAuxBusses;
    s32 outputRate;
    s32 maxOutSamples;
};

typedef void ( *SharedRecV12)(void *, signed int, void *);

struct ALEnvMixer4C;


struct ALAuxBus_s;
/**
 * @behavior Auxiliary audio bus. Holds its filter, the count and capacity of source filters, the source array and the effect storage.
 */
struct ALAuxBus_s {
    ALFilter_s14 filter;
    s32 sourceCount;
    s32 maxSources;
    struct ALFilter_s14 **sources;
    char fx[0x4C - 0x20];
};

struct ALResampler;
/**
 * @behavior Audio resampler filter. Occupies 0x34 bytes whose fields are not accessed by name.
 */
struct ALResampler {
    char pad[0x34];
};



struct ALSave;
typedef struct ALSave ALSave;

struct ALMainBus_s;
/**
 * @behavior Main audio bus. Holds its filter, the count and capacity of source filters and the source array.
 */
struct ALMainBus_s {
    ALFilter_s14 filter;
    s32 sourceCount;
    s32 maxSources;
    struct ALFilter_s14 **sources;
};


struct ALSynth4C;
typedef struct ALSynth4C ALSynth4C;





struct PVoice_s;
typedef struct PVoice_s PVoice_s;

struct ALEnvMixer4C;
typedef struct ALEnvMixer4C ALEnvMixer4C;

struct Opaque_ALVoice_s;
struct PVoice_s;

struct ALMainBus_s;
typedef struct ALMainBus_s ALMainBus_s;

struct AudioStopVoiceUpdate;
typedef struct AudioStopVoiceUpdate AudioStopVoiceUpdate;


struct AudioStopVoiceUpdate;
/**
 * @behavior Parameter update that stops a voice. Holds the next link, the delta time and the update type.
 */
struct AudioStopVoiceUpdate {
    s32 next;
    char pad0[0x4 - 0x0 - sizeof(s32)];
    s32 delta;
    char pad4[0x8 - 0x4 - sizeof(s32)];
    s16 type;
};



struct ALSave;
/**
 * @behavior Audio save filter that writes mixed output to memory. Holds its filter, the DRAM output address and a first run flag.
 */
struct ALSave {
    ALFilter_s14 filter;
    s32 dramout;
    s32 first;
};
#endif
